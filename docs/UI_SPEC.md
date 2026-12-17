# LSG UI specification

Reference crops are in [`ui_reference/cropped/`](ui_reference/cropped/). Current source references are listed in [`ui_reference/README.md`](ui_reference/README.md).

## Theme tokens

| Token | Value | Status |
|---|---|---|
| Window background | `#1A1A1A` | Starting token from master spec; final calibration pending image sampling |
| Panel background | `#242424` | Starting token |
| Toolbar background | `#262626` | Starting token |
| Recessed background | `#0F0F0F` | Starting token |
| Divider | `#383838` | Starting token |
| Text | `#C0C0C0` | Starting token |
| Accent | `#0070E0` | Applied to editor theme; screenshot verification pending |
| Touch font size | 14 dp | Applied through LSG density preference; screenshot verification pending |
| Compact font size | 12 dp | Applied through LSG density preference; screenshot verification pending |

## Phase 1 scope

- The shell clones the live editor theme before applying LSG overrides, preserving unspecified theme items.
- Density is selectable as `Touch` or `Compact` at `Editor Settings > lsg > interface > density`; default is `Touch`.
- `EditorHooks` owns access to the editor base control. A failed hook leaves the native editor controls available and reports degraded mode.
- Four original SVG icons and Roboto Regular/Bold fonts are bundled. Their appearance and editor-theme integration still need CI and device screenshot verification.

## Phase 2 Level workspace implementation

- The native Scene, Inspector, FileSystem, and Output docks are renamed through the public dock API. Their contents remain native and editable.
- Godot 4.8's legacy main-screen plugin path is deprecated; the working menu, level tab, and action controls live in a dock named Level. The native 3D viewport remains the central editor view.
- File, Window, and Cmd action buttons save the current scene, open Content Browser, and reveal the command dock. The Level dock tab strip reflects Godot's currently open scenes and opens a scene when its tab is selected. Select a resource in Content Browser and press `+ Asset` to open it in Godot's native resource editor and add a matching Level tab.
- Browse Content opens the native FileSystem dock. Play calls the editor's main-scene play action.
- The Cmd dock supports `help`, `save`, `play`, and `stop`; unknown commands show an error.
- Home opens an LSG Home dock with the currently open levels. Selecting a level opens it in the native scene editor.
- Toolbar controls use flow containers and 44 px minimum button height so controls wrap on narrower editor layouts. The native 3D viewport remains untouched; unavailable transform actions stay disabled with their planned phase tooltip.
- Phone viewport toolbar includes Outliner, Details, and Content visibility toggles plus an Immersive toggle backed by Godot's distraction-free mode API.
- Quick Add, Blueprint, Cinematics, Platforms, and viewport transform controls are disabled with their planned phase tooltip until their actions exist.
