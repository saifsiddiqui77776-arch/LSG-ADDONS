# Architecture

## Editor extension flow

```text
Godot 4.8 editor
  └─ addons/lsg/lsg.gdextension
      └─ liblsg
          ├─ LSGShellPlugin: copied theme, density preference, EditorHooks
          └─ LSGLevelPlugin: menu/action toolbar, Cmd dock, native dock labels
```

The shell registers first. `EditorHooks` wraps the public editor-base, dock lookup, and control-container APIs. The Level workspace calls `EditorInterface` for Save, Play, selection counts, and the content dock. Scene hierarchy and editable properties remain in Godot's native docks until LSG's own versions are built.

## Current editor data flow

- Editor scene changes update the active Level tab label and actor count.
- Editor selection changes update the actor selection summary.
- Outliner tree selection and Details editing stay native and use the editor's existing selection/inspector path.
- Cmd accepts only `help`, `save`, `play`, and `stop`; unknown input returns an explanatory message.

No GDScript files are used by the addon. The shared C++ library uses the pinned godot-cpp API in `docs/ENGINE_BASELINE.md`.
