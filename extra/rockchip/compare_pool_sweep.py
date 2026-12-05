#!/usr/bin/env python3
"""Gate a saved 12-row pool sweep against clean2. No hardware is needed."""
from __future__ import annotations
import ast, json, math, pathlib, statistics, sys
from decimal import Decimal
if __package__:
  from .pinned_table import REF
else:
  from pinned_table import REF

ROOT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"
LOG_OVERRIDES = {"clean2-qwen35-4b": "clean2-qwen35-4b-rerun.log"}


def positive(x): return type(x) in (float, int) and math.isfinite(x) and x > 0


def read_run(prefix, model, *, pool):
  name = f"{prefix}-{model}"
  report = json.loads((ROOT / name / "report.json").read_text())
  gen = 64 if model == "deepseekocr-3b" else 63
  expected = dict(name=name, runs=3, warmups=3, trials_completed=3, generated_tokens=gen, prompt_tokens=128, context=512, problems=[])
  if report['complete'] is not True or any(report[k] != v for k, v in expected.items()): raise ValueError("incomplete or wrong protocol")
  ids = report['generated_ids']
  if not isinstance(ids, list) or len(ids) != 3 or any(not isinstance(row, list) or len(row) != gen or
      any(type(i) is not int or i < 0 for i in row) for row in ids): raise ValueError("invalid generated_ids")
  if not ids[0] == ids[1] == ids[2]: raise ValueError("generated_ids differ between trials")
  first = report.get('first_token_ids')
  if first is not None and (not isinstance(first, list) or len(first) != 3 or any(type(i) is not int or i < 0 for i in first)
                            or len(set(first)) != 1): raise ValueError("invalid or inconsistent first_token_ids")

  lines = (ROOT / LOG_OVERRIDES.get(name, f"{name}.log")).read_text().splitlines()
  records = [json.loads(line) for line in lines if line.startswith('{"')]
  events = [r for r in records if r.get('event') == 'run']
  if [r['index'] for r in events] != list(range(6)): raise ValueError("missing or misordered logged trials")
  summaries = [r for r in records if 'median_ttft_ms' in r]
  if len(summaries) != 1 or summaries[0]['name'] != name: raise ValueError("missing or wrong log summary")
  medians = []
  for field, logged, places in [('ttft_ms', 'first_token_ms', 2), ('decode_tokens_per_second', 'decode_tps', 4)]:
    values = [r[logged] for r in events[3:]]
    if not all(positive(x) for x in values): raise ValueError(f"invalid logged {field}")
    if report[field] != [round(x, places) for x in values] or not all(positive(x) for x in report[field]):
      raise ValueError(f"{field} trials disagree with log")
    median = statistics.median(values)
    key = f'median_{field}'
    if not (positive(report[key]) and report[key] == summaries[0][key] == round(median, places)): raise ValueError(f"inconsistent {key}")
    medians.append(Decimal(str(median)))

  stats = {}
  if pool:
    marker = '[thread_split] pool '
    stats_lines = [line[len(marker):] for line in lines if line.startswith(marker)]
    if len(stats_lines) != 1: raise ValueError("expected one pool stats line")
    stats = ast.literal_eval(stats_lines[0])
    if type(stats['calls']) is not int or stats['calls'] <= 0 or not positive(stats['dispatch_us']): raise ValueError("invalid pool activity")
    if type(stats['refused']) is not int or stats['refused'] < 0 or type(stats['failed']) is not bool: raise ValueError("invalid pool status")
  return (*medians, ids[0], first, report['checkpoint_sha256'], stats)


def main() -> int:
  prefix = sys.argv[1] if len(sys.argv) > 1 else 'pool3'
  header = ['model', 'TTFT clean2', 'TTFT pool', 'ΔTTFT', 'decode clean2', 'decode pool', 'Δdecode', 'calls', 'refused', 'µs/call', 'ids', 'gate']
  rows, bad, deltas = [], [], []
  for model in sorted(REF):
    try:
      arm = 'clean2'
      t0, d0, ids0, first0, sha0, _ = read_run(arm, model, pool=False)
      arm = prefix
      t1, d1, ids1, first1, sha1, st = read_run(arm, model, pool=True)
      if not sha0 or sha0 != sha1: raise ValueError('checkpoint mismatch')
    except (OSError, ValueError, SyntaxError, TypeError, KeyError, OverflowError) as e:
      bad.append(f'{arm}-{model}: {e}')
      continue
    dt, dd = 100*(t1-t0)/t0, 100*(d1-d0)/d0
    deltas.append((dt, dd))
    same = ids0 == ids1 and (first0 is None or first0 == first1)
    failures = [label for label, failed in [('TTFT', dt > 2), ('decode', dd < -2), ('ids', not same),
                                           ('refused', st['refused'] != 0), ('pool failed', st['failed'])] if failed]
    if failures: bad.append(f"{model}: {', '.join(failures)}")
    rows.append([model, f'{t0:.2f}', f'{t1:.2f}', f'{dt:+.2f}%', f'{d0:.4f}', f'{d1:.4f}', f'{dd:+.2f}%', str(st['calls']),
                 str(st['refused']), f"{st['dispatch_us']:.2f}", ('decode' if first0 is None else 'all') if same else 'DIFF', 'FAIL' if failures else 'PASS'])

  widths = [max(map(len, col)) for col in zip(header, *rows)]
  for row in [header, ['-'*w for w in widths], *rows]:
    print('| ' + ' | '.join(cell.ljust(w) if i == 0 else cell.rjust(w) for i, (cell, w) in enumerate(zip(row, widths))) + ' |')
  print(f'\nrows {len(rows)}/{len(REF)}', end='')
  if deltas: print(f'  worst ΔTTFT {max(t for t, _ in deltas):+.2f}%  worst Δdecode {min(d for _, d in deltas):+.2f}%', end='')
  print()
  for reason in bad: print('BLOCKED', reason)
  return int(bool(bad))


if __name__ == '__main__': sys.exit(main())
