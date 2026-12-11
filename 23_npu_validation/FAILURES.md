# Failed and interrupted experiments

All timestamps in the run index are UTC. The latest-attempt index lists 22 workflow run IDs (14 successes and 8 failures). Stage 06 also has a separate failed first attempt, so there are at least 23 attempts in that indexed history. The invalid Stage 10A workflow never started a runner job.

| Stage | Run / job | Observed failure | Disposition |
|---|---|---|---|
| 02 | 48608255813 / 149373127945 | Guest boot marker timeout | Superseded by successful run 48609507835; not an inference failure |
| 03A | 48610309804 / 149380555328 | Fixture copy permission denied | Fixture access corrected |
| 03A | 48610560262 / 149381470781 | Precompiled SDP reference did not reach golden-match marker; last reported processor initiation returned status 0 | Unresolved |
| 03A | 48612553857 / 149388550915 | Same SDP timeout with DMI disabled | Unresolved; MNIST reference workload not reached |
| 06 attempt 1 | 48622882373 / 149425655705 | Runner received shutdown signal at 2026-12-10 19:02:09 UTC; Docker connection broke | Attempt 2 passed; exclude partial attempt from successful trial counts |
| 10A | 48728682302 / no job | Invalid workflow configuration | Corrected YAML, successful run 48728751436 |
| 10B | 48729570377 / 149795309336 | LE inference matched baseline; second runtime connection failed before inference | Port-release guard, successful run 48730695812; second port wait measured 59 seconds |
| 10C | 48733976183 / 149809770984 | Permission fault in ld-2.23.so, SIGSEGV before inference | Legacy loader linking and symbol resolution changed; subsequent startup succeeded |
| 10C | 48734474426 / 149811419494 | Help printed but success marker not emitted | Incorrect assumption of zero CLI help exit corrected; stock and preloaded help both returned 1 in successful run 48740270253 |

Stage 03A is not a validated upstream golden-reference workload. Stage 03B uses a separately compiled model and is not a successful rerun of 03A. No root cause is established for the SDP hang. Do not infer general NVDLA support or omit this unresolved case from the paper.

Stage 07's classifier predicts only 5 of 9 input labels correctly, including errors in the original baseline. All corresponding recovered outputs match baseline; classification accuracy and container fidelity are separate endpoints.

Historical workflow logs: https://github.com/syscall64-max/UEEC/actions (individual run URLs in evidence/run-index.csv). This document is a curated failure record, not a replacement for raw logs.
