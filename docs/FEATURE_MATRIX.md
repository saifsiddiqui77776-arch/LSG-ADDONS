# Feature matrix

| Feature | LSG implementation | Maturity | Phase | Status |
|---|---|---:|---:|---|
| Editor shell theme | Live theme clone, LSG palette, density preference, Roboto, original icon overrides | L1 | 1 | CI snapshot passes; phone visual QA pending |
| Level menu and tabs | Touch-sized File/Window actions; active scene and selected-resource tabs; Home level list | L1 | 2 | CI green; phone landscape visual gate passed; interaction follow-up pending |
| Save Level / Play | Calls Godot editor's current-scene save and main-scene play APIs | L1 | 2 | Implemented; CI pending |
| Outliner | Native Scene dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Details | Native Inspector dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Content Browser | Native FileSystem dock renamed and revealed by Browse Content | L1 | 2 | Implemented; hook QA pending |
| Output Log | Native Output dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Cmd | C++ command field supports `help`, `save`, `play`, `stop` | L1 | 2 | Implemented; CI pending |
| Viewport transform toolbar | Phone dock visibility and Immersive toggles; transform controls disabled with phase tooltips | L1/L0 | 2/3 | Phone toggles added; CI green; interaction follow-up pending |
| LSG Home | Open-level dock and scene navigation | L1 | 2 | Implemented; template creation is planned in Phase 3 |
| Actor / Component | `LSGActor` Node3D facade, child `LSGActorComponent`, component creation and lookup | L1 | 3 | Implemented in local Phase 3 work; CI pending |
| Game framework | `LSGPawn`, `LSGCharacter`, `LSGPlayerController`, `LSGPlayerStart`, `LSGGameMode` | L0/L1 | 3 | Runtime class skeleton registered; touch template and gameplay QA pending |
| Touch controls | Viewport-sized directional buttons and jump mapped to LSG InputMap actions | L1 | 3 | Implemented in local Phase 3 work; CI and phone play check pending |
| Project templates | Blank, First Person, Third Person with the Android arm64 addon included in the pack | L1 | 3 | Template sources and pack step added; CI pending |

Full feature phases and out-of-scope alternatives are in `prompt_addons.md`, Sections 4 and 13.
