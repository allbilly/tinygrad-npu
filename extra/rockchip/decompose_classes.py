#!/usr/bin/env python3
"""The class-level decomposition table, derived from artefacts instead of typed by hand.

Every version of this table in the docs was assembled by hand from two artefacts, and each pass
produced a different mistake: a geometry misspelled, an IOMMU domain counted twice, a `median` of an
empty list. This derives it.

Sources
  ours   `MANIFEST.md` from `dump_decode_kernels.py`: per kernel calls, wall ms, submit ms, host ms
  theirs `ref-calls.jsonl`: the 1,700-label decode blocks of the reference tree, one block per token

The mapping in `PAIRS` is the only hand-written part: which of our calls correspond to which of the
reference's labels. It is printed with the table so a reader can reject it.

  python extra/rockchip/decompose_classes.py [MANIFEST.md]
"""
import collections, json, pathlib, re, statistics as st, sys

MANIFEST = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else
                        "docs/rknpu/results/decode-kernels/MANIFEST.md")
REF = pathlib.Path("docs/rknpu/results/ref-calls.jsonl")

# our kernel name -> ref geometry label. A group of our calls stands in for one of their labels.
PAIRS = [
    ("GDN qkv+gate+alpha+beta", ("rockchip_linear_1_8192_2560", "rockchip_linear_1_4096_2560",
                                 "rockchip_linear_1_64_2560"), "rockchip_int8_1_12352_2560"),
    ("gate/up", ("rockchip_linear_1_9216_2560",), "rockchip_int8_1_18432_2560"),
    ("ffn_down", ("rockchip_linear_1_2560_4096",), "rockchip_int8_1_2560_4096"),
    ("lm_head", ("rockchip_linear_1_24576_2560",), "rockchip_int8_1_24384_2560"),
    ("ssm_out", ("rockchip_linear_1_2560_1024",), "rockchip_int8_1_2560_1024"),
    ("out_proj 10240", ("rockchip_linear_1_10240_2560",), "rockchip_int8_1_10240_2560"),
    ("tail 2560x2560", ("rockchip_linear_1_2560_2560",), "rockchip_int8_1_4480_2560"),
]

# | `name` | class | calls | ms | us/call | submit ms | cpu ms | source |
ROW = re.compile(r"^\| `([^`]+)` \| ([^|]+?) \| *(\d+) \| *([\d.]+) \| *([\d.]+) \| *([\d.]+) \| *([\d.]+) \|")


def ours() -> dict[str, dict]:
    rows = {}
    for line in MANIFEST.read_text().splitlines():
        if (m := ROW.match(line)):
            rows[m.group(1)] = dict(cls=m.group(2).strip(), calls=int(m.group(3)), ms=float(m.group(4)),
                                    us=float(m.group(5)), submit=float(m.group(6)), cpu=float(m.group(7)))
    if not rows:
        raise SystemExit(f"no kernel rows matched in {MANIFEST}")
    return rows


def theirs() -> tuple[dict[str, float], dict[str, float], dict[str, int], int]:
    """Per-token median of each label, split into device and host, plus the call count."""
    dev, host = collections.defaultdict(list), collections.defaultdict(list)
    counts: collections.Counter = collections.Counter()
    for line in REF.read_text().splitlines():
        block = json.loads(line)
        if len(block.get("calls", ())) != 1700:
            continue
        agg = collections.defaultdict(float)
        for label, ns in block["calls"]:
            agg[label] += ns / 1e6
        for label, ms in agg.items():
            (dev if label.startswith("ROCKCHIP:") else host)[label].append(ms)
    if not dev:
        raise SystemExit(f"no 1700-label blocks in {REF}")
    first = next(json.loads(l) for l in REF.read_text().splitlines() if len(json.loads(l).get("calls", ())) == 1700)
    for label, _ in first["calls"]:
        counts[label] += 1
    used = max(len(v) for v in dev.values())
    dev = {k: st.median(v) for k, v in dev.items()}
    host = {k: st.median(v) for k, v in host.items()}
    # the same GEMM class can live in several IOMMU domains; sum the domains, keyed by geometry
    by_geom = collections.defaultdict(float)
    for k, v in dev.items():
        by_geom[k.split(":")[-1]] += v
    return by_geom, host, counts, used


def main() -> None:
    o = ours()
    ref_geom, ref_host, ref_calls, blocks = theirs()
    print(f"# class decomposition\n\nours: `{MANIFEST}`   theirs: `{REF}` "
          f"({blocks} x 1,700-label blocks)\n")
    print("| class | ours dev | theirs dev | Δ dev | ours host | theirs host | Δ host |")
    print("| --- | --: | --: | --: | --: | --: | --: |")
    tot = [0.0] * 6
    for name, keys, geom in PAIRS:
        od = sum(o[k]["submit"] for k in keys if k in o)
        td = ref_geom.get(geom, 0.0)
        # our host for the same calls is duration minus submit; theirs has no per-label split for a
        # group, so host is only comparable as a total (below)
        oh = sum(o[k]["cpu"] for k in keys if k in o)
        vals = (od, td, od - td, oh, float("nan"), float("nan"))
        tot = [a + (0.0 if b != b else b) for a, b in zip(tot, vals)]
        print(f"| {name} | {od:.2f} | {td:.2f} | {od-td:+.2f} | {oh:.2f} | — | — |")
    print(f"| **device total** | **{tot[0]:.2f}** | **{tot[1]:.2f}** | **{tot[0]-tot[1]:+.2f}** | | | |")
    ref_h = sum(v for k, v in ref_host.items() if k.startswith(("CPU:", "COPY:")))
    our_h = sum(v["cpu"] for v in o.values())
    print(f"\n| | ours | theirs |\n| --- | --: | --: |")
    print(f"| device (submit ioctl) | {tot[0]:.2f} | {tot[1]:.2f} |")
    print(f"| host in every kernel (ours `cpu` col, theirs CPU+COPY labels) | {our_h:.2f} | {ref_h:.2f} |")
    print(f"| submits / token | {sum(v['calls'] for v in o.values() if v['cls'].startswith('fused'))} "
          f"fused calls | {sum(1 for l in ref_calls if l.startswith('ROCKCHIP:'))} device labels |")
    print("\n## our per-kernel host\n")
    print("| kernel | calls | wall ms | submit ms | host ms | us host/call |")
    print("| --- | --: | --: | --: | --: | --: |")
    for k, v in sorted(o.items(), key=lambda kv: -(kv[1]["ms"] - kv[1]["submit"])):
        print(f"| `{k}` | {v['calls']} | {v['ms']:.2f} | {v['submit']:.2f} | {v['ms']-v['submit']:.2f} | "
              f"{1000*(v['ms']-v['submit'])/v['calls']:.1f} |")
    print(f"| **total** | {sum(v['calls'] for v in o.values())} | {sum(v['ms'] for v in o.values()):.2f} | "
          f"{sum(v['submit'] for v in o.values()):.2f} | {sum(v['ms']-v['submit'] for v in o.values()):.2f} | |")
    print("\n## their host labels (median per token)\n")
    print("| label | ms | calls | us/call |\n| --- | --: | --: | --: |")
    for k, v in sorted(ref_host.items(), key=lambda kv: -kv[1]):
        print(f"| `{k}` | {v:.3f} | {ref_calls[k]} | {1000*v/max(ref_calls[k],1):.1f} |")
    print(f"| **total** | {ref_h:.2f} | | |")


if __name__ == "__main__":
    main()
