# Level Editor shell QA

Reference crops: `../ui_reference/cropped/457539.png` and `../ui_reference/cropped/457540.png`.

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
