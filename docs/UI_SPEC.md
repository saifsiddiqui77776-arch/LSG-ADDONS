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
