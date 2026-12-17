# Level Editor shell QA

Reference crops: `../ui_reference/cropped/457539.png` and `../ui_reference/cropped/457540.png`.

## Screenshot review — 2026-12-17

The human supplied a landscape Android editor screenshot in chat. It shows the Level workspace, Outliner, Content Browser, Details, central native 3D viewport, and bottom Output Log/Cmd area with LSG labels. The screenshot confirms the editor loaded and these panels are present. Device form factor has not yet been identified; one screenshot does not close the phone-and-tablet layout gate. Interactive actions and portrait sizing remain unverified.

## Phase 2 checks

- [ ] Native editor starts with LSG theme and no crash.
- [ ] Scene, Inspector, FileSystem, and Output panels show LSG terminology; missing hooks show a degraded notice and keep native panels usable.
- [ ] Save Level saves the current scene.
- [ ] Browse Content reveals the native content dock.
- [ ] Play requests the project's main scene; Cmd supports help/save/play/stop and reports unknown commands.
- [ ] Open multiple scenes and verify Level tabs switch between the matching scenes.
- [ ] Outliner selects actors and native Details updates.
- [ ] Disabled controls expose a `Coming in Phase N` tooltip.
- [ ] Touch density remains usable in portrait and landscape; compare against the reference crops on phone/tablet.
