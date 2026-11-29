# qwen2-05b reference: the configuration, from its own run_manifest.json

- tree: `/home/orangepi/tg-retime-pack-fix`
- head: `1107c67b268ca3b7bee7f6b20b2de892046e54fe`
- dirty: `b98eee0061aea3995cc738e7daf61a76c8dd146e58ecc29db020715eb30bd929`
- protocol: {'prompt_tokens': 128, 'output_tokens': 64, 'context': 512, 'warmups': 3, 'measured_runs': 5, 'device': 'CPU+ROCKCHIP', 'precision': 'int8', 'cache': 'empty KV history each request'}
- checkpoint sha256: see `report.json` (`a07bd33b…`, `/home/orangepi/vlm-bench/baseline-20261021/Qwen2-0.5B-Instruct-Q8_0.gguf`)
- flags: **35**

| flag | value |
| --- | --- |
| `ONPU_MLA_CAUSAL_WORK` | `1` |
| `ONPU_MLA_FUSED_SOFTMAX` | `1` |
| `ONPU_CPU_MLA_PROJECTION_POOL` | `1` |
| `ONPU_SWIGLU_PREFILL_ROWS` | `4` |
| `ONPU_FFN_PACKED_UPLOAD` | `1` |
| `ONPU_INT8_NATURAL2304` | `1` |
| `ONPU_INT8_SDK_PREFILL` | `0` |
| `ONPU_NPU_DOMAINS` | `3` |
| `ONPU_NPU_DOMAIN_BYTES` | `3221225472` |
| `ONPU_CPU_TOKEN_INPUTS` | `1` |
| `ONPU_ZERO_PAD_VIEWS` | `1` |
| `ONPU_REPLAY_BORROW_OUTPUTS` | `1` |
| `ONPU_REPLAY_BORROW_BATCH` | `1` |
| `ONPU_REPLAY_NATIVE_FROM` | `1` |
| `ONPU_REPLAY_NATIVE_FROM_LARGE` | `1` |
| `ONPU_INT8_DECODE_NARROW_CBUF` | `0` |
| `ONPU_SWIGLU_K_SPLIT` | `0` |
| `ONPU_SHARED_HOST_POOL` | `0` |
| `ONPU_MERGE_SUBMITS` | `2` |
| `ONPU_REPLAY_FAST_VALID` | `1` |
| `ONPU_BLOCK_DOMAIN_ORDER` | `1` |
| `ONPU_MLA_HEAD_BLOCK` | `4` |
| `ONPU_MLA_PROJ_BLOCKED` | `1` |
| `ONPU_MLA_QK_SOFTMAX` | `1` |
| `ONPU_MLA_FUSED_ATTN` | `1` |
| `ONPU_MLA_FUSED_QUERY` | `1` |
| `ONPU_SWIGLU_BATCHED_PACK` | `1` |
| `ONPU_SWIGLU_CHANNEL_SCRATCH` | `1` |
| `ONPU_EXP2_FAST_PATH` | `1` |
| `ONPU_EXP2_SCALE_BITS` | `1` |
| `ONPU_CPU_DECODE_POOL` | `1` |
| `ONPU_HOST_POOL_WFE` | `1` |
| `ONPU_CPU_RMS_ALL_ROWS` | `1` |
| `ONPU_GROUPED_DECODE_DOWN` | `1` |
| `ONPU_INT8_REUSE_ACTIVATION` | `1` |

These are the run's own flags. The tinyllama receipt (25 vars) is NOT this model's
configuration: it lacks ONPU_MERGE_SUBMITS and the MLA_SWIGLU sets, which is why a run borrowing
it died in `cycle detected in assign graph`. Recorded after M376 (wrong checkpoint) and a second
attempt with the wrong flags.
