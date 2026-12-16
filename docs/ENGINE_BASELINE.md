# Engine baseline
- Godot: 4.8-stable (official Android editor)
- godot-cpp: 7d69bf214ce5f4bd2a75ce9047f606bdd536e679, api_version 4.8
- Godot source commit: not applicable; this repository contains no engine source.
- Base SHA for guard: not needed under the addon-only guard; CI fails if engine source paths appear.
- NDK: default of the pinned godot-cpp

## Test results
- Linux editor 4.8 headless: LSG Hello dock code loaded (local run, not CI)
- Android arm64 CI build: GREEN on 2026-12-16 (see run link below)
- Android phone dock test: VERIFIED 2026-12-16; human screenshot shows `LSG Hello` dock in Godot 4.8.stable Android editor.
- Android game export through the stock editor: UNVERIFIED; no export templates are included in the addon pack.

## CI baseline — 2026-12-16
- Commit `0d91ffbf77347757b3a464bd7c31330d7d263f70`: build-pack GREEN; engine-untouched-guard GREEN.
- Android phone dock visibility: pending human verification.
