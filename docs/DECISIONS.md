# Decisions
## ADR-1 C++ strategy
On-device interpreted LSG C++ first; cloud-built GDExtension in Phase 13. No compiler bundled.
## ADR-2 Coordinates
Keep Godot coordinates. Optional Z-up/cm display, default OFF.
## ADR-3 Getting the addon into projects
Phase 0 ships a ready test project (template). Manual copy of addons/lsg also works.
## ADR-4 Android export
Not yet verified on the stock editor. Check before Phase 13. The Phase 0 pack has editor libraries only, no export template libraries.

## ADR-5 Level workspace host on Godot 4.8
- Context: Godot 4.8 deprecates `EditorInterface.get_editor_main_screen()` and the legacy `_has_main_screen()` workflow. The current task needs a safe Level workspace without engine changes.
- Options: use the deprecated main-screen API; attach controls to editor toolbar containers; host the workspace in an `EditorDock` and use public editor APIs.
- Decision: host the menu, Level tab, and actions in an `EditorDock` named `Level`; keep the native 3D viewport and use only the spatial toolbar container for disabled controls.
- Trade-offs: the dock is usable and follows the 4.8 dock model, but the current shell does not replace the entire editor screen or native viewport layout. Continue to hide or restyle native controls only through `EditorHooks`.
