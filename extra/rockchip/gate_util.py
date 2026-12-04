"""Shared comparison for the logits gates: two arms, same workload, printed as numbers.

The gates run in separate processes (each needs its own model and, for decode, its own cache state),
so the comparison crosses processes through `.npy` files. That is deliberate: a same-process
comparison would have to share the caches, and sharing them is exactly how the earlier decode gate
ended up hashing a stale capture (mistake.md M98).

Bit-equality is not the expected result when one arm is INT8 and the other is fp32, so the gate
reports the *size* of the difference and the decision agreement, and leaves the tolerance to the
caller (`--tol`, default 2% of the reference's max magnitude, the measured INT8 error of one GEMM).
"""
from __future__ import annotations

import json
import pathlib

import numpy as np


def digest(a: np.ndarray) -> str:
  import hashlib
  return hashlib.sha256(np.ascontiguousarray(a).tobytes()).hexdigest()[:16]


def describe(name: str, a: np.ndarray) -> str:
  return (f"{name:<18} {digest(a)}  shape {a.shape}  abs-sum {float(np.abs(a).sum()):.6g}  "
          f"max {float(np.abs(a).max()):.6g}  argmax {int(np.argmax(a))}  "
          f"finite {bool(np.isfinite(a).all())}")


def health(a: np.ndarray, shape: tuple[int, ...] | None = None) -> list[str]:
  """Non-degeneracy checks a gate must refuse to certify without."""
  bad = []
  if not np.isfinite(a).all():
    bad.append(f"non-finite values ({int((~np.isfinite(a)).sum())})")
  if not np.any(a != 0):
    bad.append("ALL ZERO, so the gate certifies nothing")
  if shape is not None and tuple(a.shape) != shape:
    bad.append(f"shape {tuple(a.shape)} != {shape}")
  return bad


def compare(reference: np.ndarray, candidate: np.ndarray, tol_frac: float = 0.02) -> tuple[list[str], str]:
  """Compare two arms on the same workload; returns failures and a printable summary."""
  if reference.shape != candidate.shape:
    return [f"shape mismatch {reference.shape} vs {candidate.shape}"], ""
  scale = float(np.abs(reference).max()) or 1.0
  diff = np.abs(reference.astype(np.float64) - candidate.astype(np.float64))
  worst = float(diff.max())
  denom = np.maximum(np.abs(reference.astype(np.float64)), 1e-12)
  cos = float((reference.ravel().astype(np.float64) @ candidate.ravel().astype(np.float64)) /
              (np.linalg.norm(reference) * np.linalg.norm(candidate) + 1e-30))
  same_top1 = int(np.argmax(reference)) == int(np.argmax(candidate))
  top1, top1_c = int(np.argmax(reference)), int(np.argmax(candidate))
  worst_rel = float((diff / denom).max())
  summary = (f"fused vs stock: max|diff| {worst:.6g} ({100*worst/scale:.2f}% of |max|)  "
             f"max rel {worst_rel:.4g}  median rel {float(np.median(diff/denom)):.4g}  "
             f"cosine {cos:.8f}  argmax {top1} vs {top1_c} {'(agree)' if same_top1 else '(DIFFER)'}")
  failures = []
  if worst > tol_frac * scale:
    failures.append(f"max|diff| {100*worst/scale:.2f}% exceeds the {100*tol_frac:.0f}% INT8 tolerance")
  if cos < 0.999:
    failures.append(f"cosine {cos:.6f} < 0.999")
  return failures, summary


def save(directory: str | None, arm: str, phase: str, a: np.ndarray) -> pathlib.Path | None:
  if not directory:
    return None
  out = pathlib.Path(directory)
  out.mkdir(parents=True, exist_ok=True)
  path = out / f"{arm}-{phase}.npy"
  np.save(path, a)
  return path


def save_with_meta(directory: str | None, arm: str, phase: str, a: np.ndarray,
                   meta: dict) -> pathlib.Path | None:
  """`save` plus a `<arm>-<phase>.json` sidecar: the array never travels without its provenance."""
  path = save(directory, arm, phase, a)
  if path is None:
    return None
  path.with_suffix(".json").write_text(json.dumps(meta, indent=1, sort_keys=True), encoding="utf-8")
  return path


def load_other(directory: str, arm: str, phase: str) -> np.ndarray | None:
  """The other arm's saved array, if it exists."""
  other = "stock" if arm.startswith("fused") else "fused"
  path = pathlib.Path(directory) / f"{other}-{phase}.npy"
  return np.load(path) if path.exists() else None
