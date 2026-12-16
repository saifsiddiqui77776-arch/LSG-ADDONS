# Feature matrix

| Feature | LSG implementation | Maturity | Phase | Status |
|---|---|---:|---:|---|
| Editor shell theme | Live theme clone, LSG palette, density preference, Roboto, original icon overrides | L1 | 1 | CI snapshot passes; phone visual QA pending |
| Level menu and tabs | File/Window menus and active Level label; future menus/actions disabled with phase tooltips | L0 | 2 | Implemented; CI pending |
| Save Level / Play | Calls Godot editor's current-scene save and main-scene play APIs | L1 | 2 | Implemented; CI pending |
| Outliner | Native Scene dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Details | Native Inspector dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Content Browser | Native FileSystem dock renamed and revealed by Browse Content | L1 | 2 | Implemented; hook QA pending |
| Output Log | Native Output dock renamed through public dock API | L1 | 2 | Implemented; hook QA pending |
| Cmd | C++ command field supports `help`, `save`, `play`, `stop` | L1 | 2 | Implemented; CI pending |
| Viewport transform toolbar | Visible disabled controls with phase tooltips | L0 | 2/3 | Shell present; actions planned for Phase 3 |
| LSG Home | Template and recent-project screen | L0 | 2 | Not started |

Full feature phases and out-of-scope alternatives are in `prompt_addons.md`, Sections 4 and 13.
