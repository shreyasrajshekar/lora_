# data/outdoor

Output of `tools/outdoor_test/`. Empty until a real field test is run.

* `raw/<test_id>/`       - raw serial logs (PC-timestamped), segment markers, session metadata. The evidence.
* `processed/<test_id>/` - `events.csv`, `segments.csv`, `summary.json`, `sync.json` (regenerated from raw).
* `reports/<test_id>/`   - `report.md`, `report.html`, plots (regenerated from raw).

Nothing in this folder is synthetic. Test fixtures for the tools live in `tools/outdoor_test/tests/`.
