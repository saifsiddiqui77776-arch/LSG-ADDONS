# LSG ENGINE (addon-only)
Spec: `prompt_addons.md`. These overrides win over the spec:
- Editor: official Godot 4.8-stable (Android).
- No engine source in this repo. The guard fails if engine folders appear.
- godot-cpp is fetched in CI at the pinned SHA (see docs/ENGINE_BASELINE.md), not committed.

Rules: CI is the truth; one phase at a time; never force-push; no fake UI; talk to the human in simple Hinglish.

Start of session: read docs/ROADMAP.md, docs/TASKS.md, docs/PROGRESS.md, then check CI.
