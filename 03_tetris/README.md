# Reference 03 — Tetris: exact bounded lookahead

Computational workload, not a complete interactive game. The 10×20 board has a fixed initial state and known sequence O,O,T,I,L. All unique rotations and hard-drop columns are enumerated up to depth 5. No wall kicks, hold, lateral moves during descent or multiplayer. Score = 100 per cleared line, minus 5 per aggregate column height, 18 per hole and 3 per adjacent height difference at the horizon. An integer sentinel represents no legal continuation. Both modules solve the same search problem; no approximate beam search or changed scoring.

## Run (Linux, C11/C++17, Python 3 for build-time tests)

```sh
sh build.sh
python3 test.py
python3 benchmark.py
./worker cache 5
```

CSV output: variant, depth, score, nodes (including cache hits), hits, compute seconds, load seconds, unload seconds. `policy.json` selects the lowest median lifecycle latency for each tested depth; it is **not automatically applied** by the worker. The caller chooses explicitly. Three measurements per variant/depth; no independent energy measurement or peak RSS measurement. No Python required for worker execution. Build assumes a trusted installation directory. `dlclose` releases this handle, not a guarantee of physical memory eviction.

## Decisions and rationale

- C host, C++ search: C ABI with fixed-width types; no C++ allocations or exceptions cross interface. Neither language is claimed globally optimal.
- 20 16-bit rows: 40 bytes of board state, simple copying; one thread, no GPU, no polling. No heap allocation per node.
- Cache variant uses a bounded 32,768-entry direct-mapped table. Full board and ply equality checked before reuse; collision affects hit rate only. No cumulative reward in key because cached result is future reward, not path score. Table lifetime is a single search call.
- Baseline is identical code without cache, not a deliberately different algorithm. Compare exact scores. Initial trial with distinct pieces produced zero hits; final workload includes repeated O pieces to expose transpositions. This is a specific scenario, not general proof.
- Fixed library allowlist, bounded depth, validated ABI, separate worker process. Same-process library can compromise worker; no sandbox or signature verification implemented. Process supervisor timeout is used in test and benchmark only.
- Failure: missing cache module returns 4; base still runs in a separate invocation. Automatic fallback, durable save, authenticated updates and full recovery remain unimplemented.
- No UI yet: user-experience guarantees require interactive integration and latency tests. No energy claims without joule measurement.

## Source guide

`engine.h`: public ABI and ownership. `host.c`: CLI validation, allowlist, dynamic loader, ABI check, timing, result and cleanup. `engine.cpp`: rotation, placement, line clearing, scoring, bounded exact search and transposition table. `build.sh`: native build variants. `benchmark.py`: alternating run order, equality check, median policy. `test.py`: five depth equivalence checks, three invalid inputs, missing module check.

## Qualification work

Add independent exhaustive oracle on small boards, randomized and fuzz tests, adversarial input format and sandbox, signed manifest with safe file identity, build reproducibility, cross-platform loader and ARM/RISC-V builds, real profiles of interactive sessions, RSS and joule measurements, and crash recovery for saved games. The present score equivalence tests are not a formal proof. The code is a prototype, not a production Tetris engine or ESE certification.
