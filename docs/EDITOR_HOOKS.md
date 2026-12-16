# Editor hooks — Godot 4.8

All access to the editor's built-in node tree goes through `EditorHooks` in `extensions/lsg_shell/editor_hooks.cpp`. Hook calls use the public `EditorPlugin::get_editor_interface()` instance.

| Hook | Selector | Purpose | Fallback |
|---|---|---|---|
| Editor base control | Public `EditorInterface.get_base_control()` API; no internal child-name selector | Apply the copied LSG theme and host a degraded-mode notice | If unavailable, log a warning and leave the native editor UI untouched. If theme retrieval fails, leave the current theme and show “LSG shell degraded” when the base control exists. |
| Native dock labels | Public `EditorInterface.get_dock_by_name()` selectors `Scene`, `Inspector`, `FileSystem`, `Output` | Rename to Outliner, Details, Content Browser, Output Log | If a selector is missing, log it, leave that dock unchanged, and show an LSG degraded notice. Restore original titles when the plugin exits. |
| Toolbar containers | Public `EditorPlugin.add_control_to_container()` / `remove_control_from_container()` with `CONTAINER_TOOLBAR` and `CONTAINER_SPATIAL_EDITOR_MENU` | Add LSG menu/action and viewport tool rows | If the plugin or control reference is missing, log and leave native controls in place. Do not remove or re-parent native controls. |

Do not add direct editor tree traversal in plugins. Each future hook must list its Godot 4.8 selector here and check every returned object before use.
