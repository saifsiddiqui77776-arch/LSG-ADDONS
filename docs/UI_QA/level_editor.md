# Level Editor shell QA

Reference crops: `../ui_reference/cropped/457539.png` and `../ui_reference/cropped/457540.png`.

## Screenshot review — 2026-12-17

The human supplied a landscape Android phone editor screenshot in chat (2048×922). It shows the Level workspace, Outliner, Content Browser, Details, central native 3D viewport, and bottom Output Log/Cmd area with LSG labels. The human confirmed phone-only scope on 2026-12-17; tablet and portrait sizing are out of scope. Interactive actions remain unverified.

## Phase 2 checks

- [ ] Native editor starts with LSG theme and no crash.
- [ ] Scene, Inspector, FileSystem, and Output panels show LSG terminology; missing hooks show a degraded notice and keep native panels usable.
- [ ] Save Level saves the current scene.
- [ ] Browse Content reveals the native content dock.
- [ ] Play requests the project's main scene; Cmd supports help/save/play/stop and reports unknown commands.
- [ ] Open multiple scenes and verify Level tabs switch between the matching scenes.
- [ ] Outliner selects actors and native Details updates.
- [ ] Disabled controls expose a `Coming in Phase N` tooltip.
- [x] Phone landscape layout: supplied screenshot shows the editor regions and touch-sized controls; tablet and portrait are out of scope.
- [ ] Interactive checks: Save Level, Play, Cmd, scene/asset tabs, dock toggles, and Immersive mode.
