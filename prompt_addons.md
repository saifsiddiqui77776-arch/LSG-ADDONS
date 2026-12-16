# LSG ENGINE — Addon-Only Master Prompt for the AI Coding Agent

> **Human quick-start (Hinglish)**
> 1. Godot ka source repo me **bilkul untouched** rahega. Agent engine ki koi file modify nahi karega.
> 2. Editor = **official Godot Android editor**, wahi version jo tumhare source copy ka hai (agent Phase 0 me version batayega).
> 3. LSG = **addon pack + project templates**. GitHub Actions se `lsg-pack-android-arm64.zip` banega. Use phone par unzip karke project me daalna hai (steps `docs/HUMAN_GUIDE.md` me).
> 4. UI reference images `docs/ui_reference/` me daalo (file names Section 5 me).
> 5. Agent ko pehla message do: `Read prompt_addons.md completely. Execute Phase 0 only. Then report.`
> 6. Agle phase par tabhi jao jab GitHub Actions green ho aur gate pass ho.
> 7. Agent tumse simple Hinglish me baat karega. Code, comments aur docs English me honge.

---

# PART A — MISSION, FACTS, RULES

## 1. Mission

You are the lead engineer of **LSG ENGINE**: an **addon suite** for the stock Godot 4.x editor running on Android.

**You must not modify Godot's source code in any way.** Everything ships as C++ GDExtension addons, editor plugins and project templates.

When a user opens an LSG project in the Godot Android editor, the addons transform the editor:

- It looks like the Unreal Engine 5 editor, as far as addons can reach (Section 4A lists what they cannot).
- Panel names, tool names and workflow follow Unreal's: Level, Actor, Outliner, Details, Content Drawer, Blueprint, Material Editor, Landscape Mode, Modeling Mode, Niagara-style particles, Animation Blueprint, Behavior Tree, Sequencer.
- Scripting is **Blueprint visual scripting** and **C++ (LSG C++)**. LSG never uses or exposes GDScript (Section 9.4 explains the limit).
- It is **not** a full Unreal clone. It is "Unreal-shaped" and must run smoothly on mid-range Android devices.

## 2. Fixed project facts

| Item | Value |
|---|---|
| Product name | **LSG ENGINE** (addon suite id: `lsg`) |
| Engine source | **Read-only reference.** Never edited. |
| Editor app | The **stock Godot Android editor**: the official release of the pinned version (or, if the human prefers, an *unmodified* CI build of the repo source). The editor app name, icon, splash and package id stay Godot's. |
| `com.lsg.engine` | Cannot be the editor app's id in no-modify mode, because that needs a source patch. It is used as the default **export package prefix for games** made with LSG (`com.lsg.engine.<project>`), set by the project templates. |
| Platform | Android only, arm64-v8a. A Linux x86_64 build of the addons exists **only** for CI screenshots and tests, and is never shipped. |
| Delivery | GitHub Actions builds `lsg-pack-android-arm64.zip` (addon folder plus project templates). The human downloads it on the phone and installs it into a project. |
| Build system | **GitHub Actions only.** The human has no PC or laptop. |
| Scripting | LSG's own `ScriptLanguageExtension` (Blueprint and LSG C++) |
| UI reference | The 10 screenshots in `docs/ui_reference/` (Section 5) |
| Agent environment | Assume you cannot run Android builds locally. |
| Talk to the human in | Simple Hinglish |
| Code / comments / docs in | English |

## 3. Non-negotiable rules

**R1. CI is the source of truth.** Never say "it builds" or "it works" without a green GitHub Actions run. If CI was not run, write "UNVERIFIED".

**R2. One phase at a time, small commits.** One logical change per commit. Never mix refactor and feature. Commit format: `[phase-N][area] short summary`.

**R3. Never leave the build red.** Fix CI before any new feature work.

**R4. ZERO engine modification.**
- Do not edit any file of the Godot source tree (`core/`, `scene/`, `editor/`, `servers/`, `modules/`, `platform/`, `drivers/`, `main/`, `thirdparty/`, `SConstruct`, and so on).
- Allowed locations: `extensions/`, `addons/`, `templates/`, `branding/`, `docs/`, `tools/`, `.github/`.
- Add a CI job `engine-untouched-guard` that records the base commit in `docs/ENGINE_BASELINE.md` and **fails** if any engine path differs from it.
- If a feature seems to need an engine change, **stop**, write an ADR with the addon-only alternatives, and ask the human. Never patch the engine on your own.

**R5. No Epic / Unreal code, assets or branding.**
- Do not copy Unreal source code, icons, fonts (except Roboto, Apache-2.0), logos, sounds or text.
- Recreate the *look* with original assets: draw your own SVG icons in a similar flat, monochrome style.
- The words "Unreal" and "UE" must not appear in anything the user sees.
- Some feature names (Blueprint, Niagara, Nanite, Lumen, Sequencer, Content Drawer) belong to Epic and may be trademarks. Put **all** Unreal-style names in `branding/terms.json` so any name can be swapped without code changes. Record the risk in `docs/LEGAL.md`. You are not a lawyer, so flag it for the human.

**R6. License notices.** Godot and godot-cpp are MIT. The pack must ship their notices and show them in an LSG "About / Licenses" dialog. Do not present the pack as an official Godot product.

**R7. Android first.** Every feature needs a touch path (Section 6.14) and must fit `docs/PERFORMANCE_BUDGET.md`.

**R8. Third-party libraries** must be permissive (MIT, BSD, Apache-2.0, zlib, OFL). Vendor them under `thirdparty_lsg/` (not the engine's `thirdparty/`) and list them in `docs/THIRD_PARTY.md`.

**R9. No secrets in the repo.** Tokens and keys go in GitHub Secrets.

**R10. No fake UI.** Every visible button works, or is hidden, or is disabled with the tooltip "Coming in Phase N".

**R11. Tests.** Add doctest unit tests for pure logic (VM, parser, mesh operations, behavior tree interpreter, landscape math). CI runs them on a Linux build.

**R12. Docs are part of the deliverable.** Update the matching `.md` file in the same commit.

**R13. When something is impossible or too heavy:** stop, write an ADR in `docs/DECISIONS.md` (options, recommendation, trade-offs), tell the human, and continue only with an option that respects R4. Never silently drop a requirement.

**R14. Safety.** No `git push --force`, no `git reset --hard` on shared branches, no mass deletion without explicit human approval.

**R15. Performance hygiene.** No per-frame allocations in UI hot paths. Idle editor frames must stay cheap to save battery.

**R16. Honest reporting.** Use the report format in Section 14 at the end of every session.

**R17. Version pin.** godot-cpp must be the branch or tag that matches the pinned engine version. Set `compatibility_minimum` in the `.gdextension` file. Never "upgrade" the pin without the human's approval.

**R18. Fragile hooks go through one door.** Any place where an addon reaches into the editor's built-in node tree (hiding, moving or restyling built-in controls) must go through one class, `EditorHooks`, with defensive null checks and a fallback. If a hook is not found, log it, leave the built-in UI visible, show a small "LSG shell degraded" banner, and **never crash the editor**. List every hook, with the pinned-version selector it relies on, in `docs/EDITOR_HOOKS.md`.

## 4. Scope resolution ("all Unreal features" vs "run on Android" vs "addons only")

- **Parity of look, names and workflow:** as close as addons allow. Every screen, panel, menu and tool name from the reference images exists.
- **Depth of implementation:** "Lite". Each tool works for the common 80% case using Godot's engine services underneath.
- Each feature carries a maturity tag in `docs/FEATURE_MATRIX.md`:
  - `L0` = UI shell present, disabled with tooltip.
  - `L1` = works for the basic case.
  - `L2` = usable for real projects.
- **Out of scope** (list in `docs/FEATURE_MATRIX.md` with the mobile-friendly alternative):
  - Nanite and Lumen: use the Mobile renderer, baked lighting and simple dynamic lights.
  - World Partition (full) and Chaos destruction/cloth: use simple chunked streaming and Godot physics.
  - MetaHuman, Control Rig, Mass AI, Datasmith, PCG framework.
  - Niagara Grid3D fluid simulation (image 457544): approximate with GPU particles.
  - Multi-user editing and VR editor.
  - In-editor Perforce/Git: the Revision Control button only shows status.
  - Python scripting and Megascans.
  - **Anything that needs a renderer, engine-core or built-in-class change.** New GDExtension classes are fine; changing existing engine classes is not.

## 4A. What addons can and cannot do (honest limits)

**Addons can do** (through `EditorPlugin`, `EditorInterface` and GDExtension): new main screens (our Blueprint, Material, Landscape editors and others), docks and bottom panels, toolbar and viewport-toolbar controls, `EditorInspectorPlugin` Details layouts, gizmo plugins, importers, `EditorExportPlugin`, custom nodes and resources, a new script language (`ScriptLanguageExtension`), editor-theme changes at runtime (colors, fonts, styleboxes, icons), changing editor settings (for example display scale and gizmo colors), and hiding or re-parenting built-in editor controls by walking the editor base-control tree.

**Addons cannot do.** These are known limitations. Document each in `docs/LIMITATIONS.md` and do not try to "fix" them with engine patches:

| Limitation | What LSG does instead |
|---|---|
| Editor app name, icon, splash, package id stay Godot's | Nothing. This is accepted in no-modify mode. |
| The Project Manager (project list, new-project dialog) stays Godot's | New projects come from **LSG template zips**. Inside the editor, an **LSG Home** main screen shows templates, recent levels and assets. |
| Some built-in dialogs and strings still say "Godot" (About, some tooltips, documentation links) | Hide or replace them where a hook allows. Add an LSG About dialog. Anything not reachable stays. |
| GDScript stays compiled into the engine | LSG hides it where a hook allows and never uses it (Section 9.4). |
| The native transform gizmo cannot be replaced | Restyle its colors to the Unreal axis colors through editor settings. If more is needed, write an ADR. |
| The top menu bar and the 2D/3D/Script/Game/AssetLib switcher cannot be *deleted* | Hide them and show LSG's own menu bar and tab strip. Re-expose the native actions by triggering the original menu items. Route this through `EditorHooks`. |
| Window or orientation flags | Recommend landscape; layouts adapt (Section 6.14). |

**Phase 0 feasibility gate (hard):** a hello-world GDExtension containing an `EditorPlugin` dock, built in CI, must load inside the **Android editor** on the human's phone. If it does not load, **stop**. Do not pick a fallback yourself. Report to the human with the evidence and the options (for example: GDScript-based editor plugins for the UI shell only, or an engine-patch phase). The human decides.

**Reuse before writing from scratch.** Evaluate existing permissively licensed Godot projects: for example Terrain3D (terrain), LimboAI or Beehave (behavior trees), Orchestrator (visual scripting). These are examples to evaluate, not confirmed compatible. For each candidate check the license, the Godot version, arm64 Android support and size impact. Vendor one only if its UI can be re-skinned to LSG and it follows R8. Record the decision in `docs/DECISIONS.md`.

## 5. UI reference images

Put the 10 screenshots in `docs/ui_reference/`. They are phone screenshots with black bars. The real editor strip is roughly `y = 890 … 1520` of a 1080×2400 image. Crop them first and save cropped copies as `docs/ui_reference/cropped/<name>.png`.

| File | Screen | What it defines |
|---|---|---|
| `457539.jpg` | Level Editor, Third Person map (regions 1–8 numbered) | Master layout: menu bar, main toolbar, viewport toolbar, viewport, Outliner, Details, Content Drawer, bottom bar |
| `457540.jpg` | Level Editor, First Person map (regions 1–8 numbered) | Same layout, multi-selection ("2 objects"), long Outliner |
| `457541.jpg` | Blueprint Editor, `BP_ThirdPersonCharacter` Event Graph | Graph editor look, node/pin colors, Components and My Blueprint panels. **Phase 4 acceptance graph.** |
| `457542.jpg` | Modeling Mode, PolyGroup Edit | Left tool rail, tool panel, Accept/Cancel overlay |
| `457543.jpg` | Material Editor, `MainMaterialNode` | Material graph, comment boxes, preview sphere, Details/Parameters |
| `457544.jpg` | Niagara-style editor, `NS_Flamethrower` | System Overview, emitter stack, Timeline/Curves, Details |
| `457545.jpg` | Animation Blueprint, `ABP_Hero` (Chinese-localized) | AnimGraph, preview viewport, Asset Browser. **Shows the UI must be localizable.** |
| `457546.jpg` | Behavior Tree, `BT_Enemy`, plus Blackboard | BT graph, Blackboard keys, picture-in-picture window |
| `457547.jpg` | Landscape Mode on a mountain/lake scene | Landscape panel, Sculpt tools, layers, foliage and fog look |
| `457548.jpg` | Sequencer, `CarChaseVerse` level | Timeline, Camera Cuts, Cine Camera preview, dense Outliner |

Notes on the images:
- The orange "Learnings" box in `457547.jpg` is a course overlay, not UI. Its topics are Sculpting, Foliage, Lighting, Megascans, Proportions and Wind Physics. Treat them as feature topics.
- The big translucent words in graph editors (BLUEPRINT, MATERIAL, BEHAVIOR TREE, SYSTEM, and the Chinese word for Animation) and the "Zoom -2" text at the top-right of graphs are real editor details. **Reproduce them.**
- If you can view images, use them directly. If you cannot, ask the human for a text description of any missing detail instead of guessing.


---

# PART B — UI SPECIFICATION

## 6. UI spec (every screen must match the reference images)

### 6.1 How to restyle the editor with addons
- One master plugin, `lsg_shell` (an `EditorPlugin`), boots first and owns the layout. All other LSG plugins register their screens and docks through it.
- **Theme:** at startup copy the live editor theme (`EditorInterface.get_editor_theme()`) so no theme item is missed, then override colors, fonts, styleboxes, constants and icons to build "LSG Dark". Re-apply it whenever editor settings change (listen to `EditorSettings` `settings_changed`) and when the editor scale changes. Bundle Roboto and replace the editor's default font.
- **Icons:** replace the editor-theme icons by name with original LSG SVGs, with a fallback to the default icon when a name is missing.
- **Density:** set the editor display scale and content margins through editor settings and theme constants: "Compact" (mouse) and "Touch" (default on phones).
- **Main screens:** Blueprint, Material, Landscape, Sequencer and other asset editors are registered as main screens (`_has_main_screen`) or as docked panels, and shown as asset **tabs** under the LSG menu bar. Hide the native 2D/3D/Script/Game/AssetLib buttons through `EditorHooks`.
- **Level viewport:** the native 3D editor viewport is the Level viewport. Add the Unreal-style toolbar through the 3D editor toolbar container and an overlay `Control`, and hide the native toolbar items.
- **Outliner and Details:** prefer re-parenting and restyling the native Scene dock and `EditorInspector` (get the inspector through `EditorInterface`) plus `EditorInspectorPlugin` for the Details layout (tab chips, colored XYZ rows, Mobility). If a native control proves too fragile to re-parent, build an LSG control instead and write an ADR.
- **Content Drawer, Output Log, Cmd:** re-parent the native FileSystem dock and Output panel into LSG's slide-up drawers, or build LSG controls for them.
- **LSG menu bar and toolbars** are our own controls. File, Edit, Window, Tools, Build, Select, Actor and Help call the same native actions by triggering the original (hidden) menu items, or call `EditorInterface` APIs when they exist.
- All user-visible strings go through `branding/terms.json` and the translation system. The UI must work in English, Hindi and Chinese (image 457545 is Chinese-localized).
- Every hook follows R18.

### 6.2 Design tokens (approximate starting values)
These are approximate. Calibrate every value against the cropped reference images using an eyedropper and record the final values in `docs/UI_SPEC.md`.

| Token | Value |
|---|---|
| window background | `#1A1A1A` |
| panel background | `#242424` |
| toolbar background | `#262626` |
| recessed input / list background | `#0F0F0F` |
| alternate list row | `#1E1E1E` |
| divider | `#383838` |
| text | `#C0C0C0` (dim `#808080`, bright `#FFFFFF`) |
| accent / selection blue | `#0070E0` (hover `#1A8CFF`) |
| play green | `#3DDB55` |
| axis X / Y / Z | red `#E04040`, green `#40C040`, blue `#4080E0` |
| landscape selected-layer orange | `#F0A030` |
| font | **Roboto** (Apache-2.0), regular and bold. Base 12 dp in Compact, 14 dp in Touch. |
| row height | 20 dp Compact, 36 dp Touch |
| corner radius | 2–3 dp (Unreal is nearly square) |

Blueprint pin and wire colors (starting values; verify against image 457541):

| Pin type | Color |
|---|---|
| exec | white |
| bool | dark red `#8C0000` |
| int | mint green `#1FE0AD` |
| float | lime `#A2FF45` |
| string | magenta `#FF00D6` |
| text | pink `#E060AB` |
| name | violet `#C77CFF` |
| vector | gold `#FFC91E` |
| rotator | periwinkle `#9AB6FF` |
| transform | orange `#FF7F00` |
| object | sky blue `#00A8F0` |
| class | purple `#5800A0` |
| struct | deep blue `#0055A3` |

Node header colors: red = event, blue = function call, green = pure function, gray = flow/macro, as in image 457541.

### 6.3 Terminology map (UI only; internals may stay Godot)
| Godot | LSG UI |
|---|---|
| Scene | Level |
| Node | Actor / Component |
| Scene dock | Outliner |
| Inspector | Details |
| FileSystem dock | Content Browser / Content Drawer |
| Output / Debugger log | Output Log |
| Script / VisualShader | Blueprint / Material Editor |
| AnimationTree | Animation Blueprint |
| Project Manager | Project Browser |
| Run project | Play (PIE) |
| Export | Platforms → Android |

### 6.4 Main Level Editor (images 457539 and 457540, numbered regions)
1. **Menu bar:** File, Edit, Window, Tools, Build, Select, Actor, Help. Project name at right. Logo at left (original LSG logo). Window-control area is unused on Android.
2. **Level tab row** under the menu bar: orange level icon + level name (e.g. `ThirdPersonMap`). Asset editors open as extra tabs here.
3. **Main toolbar:** Save, Browse Content, **Selection Mode** dropdown (Selection, Landscape, Foliage, Mesh Paint, Modeling), Quick Add (+) dropdown, Blueprints dropdown, Cinematics dropdown, Play ▶ / Step / Pause / Stop / Eject, **Platforms** dropdown (Android), overflow `⋮`.
4. **Viewport toolbar:** viewport menu, Select / Translate / Rotate / Scale tools, World/Local space, surface snap, **grid snap (10)**, **rotation snap (10°)**, **scale snap (0.25)**, camera speed, **Perspective** dropdown (Perspective/Top/Bottom/Left/Right/Front/Back), **Lit** dropdown (Lit, Unlit, Wireframe, Detail Lighting, Lighting Only, … mapped to Godot debug draw modes), **Show** dropdown, settings gear, layout.
5. **Viewport:** 3D view with a world-axes widget bottom-left and a Unreal-style gizmo (X red, Y green, Z blue). Picture-in-picture camera preview when a camera actor is selected (image 457548).
6. **Outliner (top-right):** search box, filter, columns *Item Label* and *Type*, eye (visibility) and pin icons, folders, a root row `<LevelName> (Editor)` of type World, and a footer "`41 actors (1 selected)`".
7. **Details (bottom-right):** actor name + **+ Add** (component), instance row, search, tab chips **General | Actor | LOD | Misc | Physics | Rendering | Streaming | All**, collapsible categories (Favorites, Transform, Static Mesh, Materials, Physics, Collision…). Transform rows: Location / Rotation / Scale with **colored X/Y/Z fields** and reset arrows; Mobility toggle **Static | Stationary | Movable**. For multi-select, show "2 objects".
8. **Content Drawer** button bottom-left. It slides up a full Content Browser.
9. **Bottom bar:** Output Log button, **Cmd** dropdown + console input box; at right: Trace (profiler), a derived-data/import-cache status, "`1 Unsaved`" / "`All Saved`", **Revision Control**.

Rules:
- Match positions, order, spacing and icon style. When a feature does not exist, keep the control and follow R10.
- Details tab chips are filters over Godot property groups. Build them through an EditorInspector customization, not by hand-drawing.
- Coordinate display: keep Godot's coordinates internally. Offer an optional "Unreal-style display (Z-up, cm)" toggle in Editor Preferences, **default OFF**. Record it in an ADR.

### 6.5 Landscape Mode (image 457547)
- Left tool panel with tabs **Manage | Sculpt | Paint**.
- Tool grid: Sculpt, Erase, Smooth, Flatten, Ramp, Erosion, Hydro, Noise, Retopologize, Visibility, Blueprint (disabled), Mirror, Select, Copy.
- Sections: *Landscape Editor* with **Brush Type** (4 icons) and **Brush Falloff** (4 icons); *Tool Settings* (Tool Strength); *Brush Settings* (Brush Size, Brush Falloff, Use Clay Brush); *Edit Layers* (a selected layer shown in orange with an Alpha value); *Target Layers* (Heightmap).
- Outliner for the sample level: `MyEnvironment_01`, DirectionalLight, ExponentialHeightFog, Final (Level Sequence), InstancedFoliageActor, Landscape.
- Landscape Details **Information** block: Component Resolution, Component Count, Component Subsections, Resolution, Landscape Count, Total Components, Overall Resolution.
- Look target: misty mountain lake with sun glow, atmospheric fog and instanced trees.

### 6.6 Modeling Mode (image 457542)
- Left vertical tool rail: **Faves, Create, Select, XForm, Deform, Model, Mesh, Voxel, Bake, UVs, Attribs, Misc**.
- **PolyGroup Edit** panel with a *Presets* menu and collapsible sections:
  - **Face Edits:** Extrude, Offset, Push Pull, Inset, Outset, Bevel, Delete, Merge, Cut Faces, Recalc Normals, Flip, Retriangulate, Decompose, Disconnect, Duplicate.
  - **Shape Edits:** Insert Edge Loop, Insert Edge, Simplify by Groups.
  - **Edge Edits:** Weld, Straighten, Fill Hole, Bevel, Bridge, Simplify.
  - **UVs:** Planar Projection.
  - Selection Actions (Invert Selection, Select All), Selection Filter (vertex / edge / face), Additional Selection Options, Options.
- Footer *Modeling Mode Quick Settings*: Editing LOD, New Asset Location.
- Viewport overlay at the bottom center: "PolyGroup Edit" with **Accept** (blue) and **Cancel**. Selected edges draw in red.

### 6.7 Blueprint Editor (image 457541)
- Top: tab for the blueprint (`BP_ThirdPersonCharacter`), "Parent class: Character" at the right.
- Toolbar: Compile, Diff, Find, Hide Unrelated, Class Settings, Class Defaults, Simulation, Play, a debug-object dropdown ("No debug object selected").
- Left panels: **Components** (+ Add, search, tree: Self → Capsule, Arrow, Mesh, CameraBoom → FollowCamera, Character Movement) and **My Blueprint** (Graphs → EventGraph, Functions, Macros, Variables, Event Dispatchers).
- Center tabs: **Viewport | Construction Script | Event Graph**, breadcrumb (`BP_ThirdPersonCharacter > Event Graph`), "Zoom 1:1" text top-right, translucent **BLUEPRINT** watermark bottom-right.
- Nodes: dark body with a colored header, white exec pins (triangle), colored data pins (circles), collapsible advanced pins (chevron), spline wires.
- Right: Details panel.
- Bottom: Compiler Results and Find Results.

### 6.8 Material Editor (image 457543)
- Toolbar: Save, Browse, Apply, Search, Home, Hierarchy, Live Update, Clean Graph, Preview State, Hide Unrelated, Stats, Platform Stats.
- Left: preview viewport (sphere), Details with the categories *Physical Material, Material, Physical Material Mask, Translucency, Translucency Self Shadowing, Usage, Mobile, Forward Shading, Group Sorting, Post Process Material, Refraction*, and a **Parameters** tab.
- Graph: gray **comment boxes** (Texture Tiling, Texture Offset, Texture Rotation), green scalar-parameter nodes, red TexCoord node, Append, Multiply, Add, CustomRotator. "Palette" tab on the right edge. **MATERIAL** watermark.
- Backend: build on Godot's VisualShader code generation. Add Unreal-style nodes (TexCoord, ScalarParameter, VectorParameter, TextureSample, Lerp, Append, Multiply, Add, Panner, CustomRotator, Fresnel, Time, Constant…). The main output node exposes Base Color, Metallic, Specular, Roughness, Emissive, Opacity, Normal, World Position Offset and Ambient Occlusion.
- Add **Material Instance** (parent plus parameter overrides) as a resource.

### 6.9 Niagara-style particle editor (image 457544)
- Tabs along the top; toolbar: Apply, Scratch, Compile, Thumbnail, Bounds, Performance, Debug, Simulation, Baker, Scalability.
- **Preview** viewport, **System Overview** graph (a System node plus Emitter nodes), **Details** (Emitter Summary with tabs Simulation, Source, Forces, Collisions, Render, Quality Overrides).
- Emitter stack groups: Emitter Spawn, Emitter Update, Particle Spawn (Initialize Particle, Add Velocity in Cone), Particle Update (Particle State, Solve Forces and Velocity), Render.
- Bottom: Parameters / User Parameters / Local Modules, and Timeline / Curves / Log / Script Stats with a track list. **SYSTEM** watermark.
- Backend: GPUParticles3D / ParticleProcessMaterial with a CPU fallback. Grid3D fluid is out of scope; approximate fire and smoke with sprite and volumetric-looking particles.

### 6.10 Animation Blueprint (image 457545)
- Toolbar: Compile, Diff, Find, Hide Unrelated, Class Settings, Class Defaults, Preview, a preview-instance dropdown.
- Left: **Preview viewport** (skeletal mesh), Pose/My Blueprint panel with Anim Data variables.
- Center: **AnimGraph** tabs (Event Graph, state machines, AnimGraph). Nodes: State Machine, Blend Poses by bool, Layered Blend per Bone, Use Cached Pose, Slot, Output Pose.
- Right: Details and **Asset Browser** (columns Name, Path, Disk Size). Bottom: Compiler Results / Find Results.
- Backend: compile the graph into Godot `AnimationTree` resources. Write a lightweight cached-pose node (evaluate a shared sub-graph once per frame).

### 6.11 Behavior Tree (image 457546)
- Two tabs: `BT_Enemy` and `Enemy_Controller`. Toolbar: Save, Browse, New Blackboard, New Task, and a **Behavior Tree | Blackboard** mode toggle.
- Graph: Root → Selector/Sequence → decorators ("Has Line of Sight?") → tasks (Chase Player, Rotate to face BB entry, Move To, Wait, custom `BTT_*` tasks). **BEHAVIOR TREE** watermark.
- **Blackboard** KEYS list with typed colored dots (EnemyActor: Object, HasLineofSight: Bool, PatrolLocation: Vector, SelfActor: Object).
- Level side: `Enemy_Character`, `NavMeshBoundsVolume`, `RecastNavMesh-Default`, `PlayerStart`.
- Backend: new runtime module `lsg_ai`; navigation via Godot's NavigationServer3D; AIController as an actor class.

### 6.12 Sequencer (image 457548)
- Level Sequence asset. Sequencer panel at the bottom: **Camera Cuts** track, per-actor tracks, keyframe bars, playhead (e.g. `0013`), 30 fps field, transport controls (record, play, step), "14 of 63" style counters.
- Viewport shows a **Cine Camera Actor** picture-in-picture preview with a sensor/filmback readout.
- Outliner can hold thousands of actors ("4,221 actors"), so the Outliner must virtualize its rows.
- Backend: `LSGLevelSequence` resource driving AnimationPlayer-style tracks; render movie to an image sequence (and video where the Godot movie writer supports it).

### 6.13 Other screens
- **LSG Home** main screen. It stands in for the Project Browser and splash, which the stock editor does not let addons change. It shows templates (Blank, First Person, Third Person, Top Down), recent levels and assets, a Blueprint-or-C++ chooser for new content, and learning links. Original LSG artwork only.
- **Editor Preferences, Project Settings, Plugins, Output Log, Message Log, Content Browser** (grid and list view, thumbnails, filters, "Add" menu, folders tree), **Asset Details** and **About / Licenses**.
- Every Godot dialog (file dialog, confirmation, popup menus, tooltips, scrollbars, tree and list views) must be restyled. A single Godot-looking dialog is a bug.


### 6.14 Touch adaptation (required)
- Recommend landscape for the editor. Layouts adapt if the user rotates.
- Minimum touch target 44 dp. Use theme content margins and invisible hit slop where the visible control is smaller.
- Gestures: long-press = right-click, two-finger drag = pan, pinch = zoom, double-tap = focus on actor. Use the native viewport gestures where they exist. Add an **on-screen virtual stick overlay** (toggleable) for the fly camera. Add larger touch handles where an `EditorNode3DGizmoPlugin` can provide them.
- Layout classes:
  - **Tablet or large width:** full four-region Unreal layout.
  - **Phone landscape:** same regions, compact heights, Outliner and Details as a tabbed collapsible right dock, Content Drawer and Output Log as slide-up drawers, and an "Immersive viewport" toggle that hides all panels.
- Hardware keyboard and mouse are supported when connected, with Unreal-style shortcuts (W/E/R, F to focus, Ctrl+S, etc.).
- The on-screen keyboard must not cover the focused text field.

### 6.15 Visual QA process (no PC needed)
1. Add a small extension, `lsg_qa`. When the environment variable `LSG_QA_SCREEN=<name>` is set, it opens that editor screen, saves a PNG of the editor base control with `Viewport.get_texture().get_image().save_png()`, **checks that every `EditorHooks` hook resolved**, and quits with a non-zero exit code if a hook failed.
2. Add workflow `ui-snapshot.yml`. It downloads the **official Linux editor binary** of the pinned version (verify the checksum), builds the Linux x86_64 addons, runs the editor under `xvfb-run` with the OpenGL compatibility driver at 1920×1080 and 2400×1080, and uploads the PNGs. Best effort: if it does not work after a reasonable try, write an ADR and rely on human phone screenshots.
3. For each screen, produce a side-by-side checklist (`docs/UI_QA/<screen>.md`) comparing your PNG with the cropped reference: layout, colors, fonts, icons, spacing, watermark text. Fix every mismatch you can reach with addons. Record unreachable mismatches in `docs/LIMITATIONS.md`.
4. The human can send phone screenshots of the real editor. Treat them as the final judge.

# PART C — FEATURE MAPPING

## 7. Unreal feature → LSG implementation

| Unreal feature | LSG implementation (Godot underneath) | Target |
|---|---|---|
| Level / Actor / Component | Actor = Node3D-derived facade class plus child component nodes. Godot scenes stay the on-disk format. UI shows Level / Actor / Component. | L2 |
| Outliner, Details, Content Browser | Reskinned Scene dock, EditorInspector (customized), FileSystem dock | L2 |
| Game framework (GameMode, PlayerController, Pawn, Character, PlayerStart) | New classes in `lsg_core` (Character = CharacterBody3D + SpringArm3D boom + Camera3D) | L1 |
| Enhanced Input (Input Action, Mapping Context: `IA_Jump`, `IA_Move`, `IA_Look`) | Input Action assets on top of Godot InputMap, touch joystick mapping | L1 |
| Project templates | LSG template zips (Blank, First Person `Lvl_FirstPerson`, Third Person `ThirdPersonMap`) with Blueprint and C++ variants and the addon pre-enabled. Created by unzipping, because the stock Project Manager stays. | L1 |
| Blueprint visual scripting | `lsg_blueprint` extension: graph editor, compiler, VM (Section 9) | L2 |
| C++ scripting | `lsg_cpp` extension: LSG C++ interpreter on the same VM (Section 9) | L1 |
| Material Editor, Material Instance | VisualShader backend, Unreal-style node set, instance resource | L1 |
| Landscape (sculpt, paint, layers) | `lsg_landscape`: chunked heightmap terrain (below) | L1 |
| Foliage and wind | MultiMesh foliage with per-cell culling; vertex-shader wind | L1 |
| Lighting and atmosphere | DirectionalLight, sky, simple height fog, post-process volume, optional baked lightmaps. No Lumen. | L1 |
| Modeling Mode (PolyGroup Edit) | `lsg_modeling`: half-edge mesh editor with undo/redo | L1 |
| Niagara-style particles | `lsg_particles`: stack UI compiling to GPUParticles3D | L1 |
| Animation Blueprint | AnimGraph editor compiling to AnimationTree | L1 |
| Behavior Tree and Blackboard | `lsg_ai` runtime plus editor, NavigationServer3D | L1 |
| Sequencer and Movie Render Queue | `LSGLevelSequence` plus timeline editor, image-sequence render | L1 |
| Physics | Godot Physics (or Jolt if the baseline includes it) | L2 |
| Widget Blueprint (UMG-lite) | Designer on Godot `Control` nodes plus Blueprint events | L0 → L1 (late) |
| Packaging for Android | `EditorExportPlugin` and template export presets (`com.lsg.engine.<project>`), a Platforms → Android shortcut into the stock export flow. No custom export templates. | L1 |

**Landscape defaults (mobile-safe):** a new landscape is 4×4 components of 63×63 quads (253×253 vertices). Hard cap 16×16 components on mobile, warn above 8×8. Per-component LOD (3 levels), heightmap stored as a texture plus a CPU float array for sculpting, dirty-region normal updates, weightmap layers packed in RGBA (max 4 blended layers per component), collision with HeightMapShape3D per component, undo/redo for every stroke.


---

# PART D — ENGINEERING

## 8. Addon architecture

~~~text
/AGENTS.md                      short rules for any agent (points to prompt_addons.md)
/prompt_addons.md               this file
/extensions/godot-cpp/          pinned to the engine version (git submodule or vendored)
/extensions/lsg_hello/          Phase 0 feasibility test (EditorPlugin dock)
/extensions/lsg_core/           actor/component facade, game framework, input actions
/extensions/lsg_shell/          master EditorPlugin, EditorHooks, theme engine, layout
/extensions/lsg_script/         shared VM + ScriptLanguageExtension
/extensions/lsg_blueprint/      Blueprint compiler + graph editor
/extensions/lsg_cpp/            LSG C++ front-end + code editor
/extensions/lsg_material/       material editor + material instance
/extensions/lsg_landscape/      landscape + foliage
/extensions/lsg_modeling/       mesh editing tools
/extensions/lsg_particles/      Niagara-style editor
/extensions/lsg_animation/      animation blueprint
/extensions/lsg_ai/             behavior tree, blackboard, AI controller
/extensions/lsg_sequencer/      level sequence + timeline
/extensions/lsg_qa/             screenshot and hook-check harness (CI only)
/addons/lsg/                    assembled output: lsg.gdextension, libraries, resources (what gets installed in a project)
/templates/                     project templates with the addon pre-enabled (Blank, First Person, Third Person; Blueprint and C++ variants)
/branding/terms.json            all Unreal-style UI names in one place
/branding/node_names.json       friendly Blueprint node names
/docs/...                       see Section 12
/.github/workflows/             CI
~~~

- **One shared library** `liblsg` (static sub-libraries linked together) with one manifest, `addons/lsg/lsg.gdextension`, listing `android.arm64` and, for CI only, `linux.x86_64`. Fewer libraries means faster editor start and simpler packaging.
- Register runtime classes at the `SCENE` initialization level and editor classes at the `EDITOR` level.
- The plugin boot order is fixed: `lsg_shell` first (hooks and theme), then core, then the editors. Each editor registers lazily so start-up stays fast.
- If anything in the shell fails, fall back to the native editor UI (R18). The editor must always stay usable.
- Code style: Godot-like C++ conventions (tabs, `clang-format`, snake_case methods), with `GDCLASS` and `ClassDB::bind_method` through godot-cpp. Each extension has its own `tests/` folder.
- Get `extension_api.json` from godot-cpp's pinned branch. If it does not match the engine, dump it from the official editor binary with `--dump-extension-api` in CI.

## 9. Scripting architecture (Blueprint + LSG C++)

### 9.1 One VM, two front-ends
- Implement the language as a GDExtension (`extensions/lsg_script`) using `ScriptLanguageExtension`.
- The VM is a register-based bytecode interpreter. **Use Godot `Variant` as the value type** so everything in ClassDB is callable. Add typed fast paths for int, float, bool and Vector3 later. No JIT.
- Two front-ends compile into the same IR and bytecode:
  1. **Blueprint** (`lsg_blueprint`): graph → IR → bytecode.
  2. **LSG C++** (`lsg_cpp`): source → lexer → parser → semantic analysis → IR → bytecode.
- Because the VM is shared, Blueprint can subclass LSG C++ classes and the reverse, as in Unreal's workflow.
- Compiled bytecode is cached under the project's `.lsg/` folder.
- The stock Script editor does not give custom languages a good experience. So LSG ships **its own code editor main screen** (built on `CodeEdit`) and its own "Add Blueprint" / "Add C++ Class" buttons in Details. The native "Attach Script" flow is not used.

### 9.2 Blueprint (visual scripting)
- Graph editor built on `GraphEdit` / `GraphNode` / `GraphFrame` with the look in Section 6.7.
- Blueprint class kinds: Actor, Pawn, Character, GameMode, PlayerController, Actor Component, Function Library, Interface. Widget Blueprint comes in Phase 13, Animation Blueprint in Phase 10.
- Graph features: Event Graph, Construction Script, functions, macros, local variables, event dispatchers, custom events, comment boxes, reroute nodes, node search palette with a "context sensitive" toggle (opens on long-press or by dragging from a pin), copy/paste, undo/redo, Compile with Compiler Results (errors, warnings, jump-to-node), "Hide Unrelated", and debugging (breakpoints, step, watch values, animated exec wires during Play).
- The node palette is generated from ClassDB (methods, properties, signals) and renamed through `branding/node_names.json` to friendly Unreal-style names (e.g. "Set Actor Location", "Print String", "Spawn Actor from Class").
- **MVP node set:** Event BeginPlay, Event Tick, Input Action events, Key events, Custom Event, Branch, Sequence, For Loop, For Each Loop, While Loop, Delay, Do Once, Gate, Is Valid, Cast To, math and comparison nodes (int, float, vector), Make/Break Vector, Get/Set Actor Location/Rotation/Scale, Get Actor Transform, Add Movement Input, Spawn Actor from Class, Destroy Actor, Set Timer by Event, Get Player Pawn/Controller, Get All Actors of Class, Line Trace by Channel, Play Sound, Spawn Emitter at Location, Set Material, Open Level, Print String.
- **Phase 4 acceptance graph (image 457541):**
  - Key `1` Pressed → *Spawn Actor from Class* (class = a particle/effect Blueprint, transform = *Get Actor Transform* of self) → *Set* variable `BP Fire`.
  - Key `2` Pressed → *Is Valid* (`BP Fire`) → on Is Valid → *Destroy Actor* (target = `BP Fire`).
  - This must run in Play on an Android device and show compile results without errors.

### 9.3 LSG C++
**Reality check (ADR to write in Phase 0):** a real C++ compiler (clang + NDK) bundled inside the addon pack would add hundreds of MB and heavy RAM use. Therefore:

- **Tier A, default, on-device:** *LSG C++*, a C++17-like subset, interpreted by the shared VM. Gives instant compile and hot reload on the phone.
- **Tier B, advanced, Phase 13:** real native C++ through GDExtension, compiled in the cloud. A "Cloud Build" button sends the project's native sources to the user's GitHub repo through the GitHub REST API (token stored in the Android Keystore), triggers a workflow, downloads the arm64 `.so` artifact and hot-loads it. Write an ADR before building this.
- **Rejected unless an ADR proves otherwise:** bundling a full on-device compiler.

LSG C++ language rules:
- Supported:
  - Classes, structs and enums.
  - Single inheritance from engine classes (`AActor`, `APawn`, `ACharacter`, `UActorComponent`, `USceneComponent`, `UObject`), `virtual` / `override`.
  - Fields with default member initializers.
  - `if`, `for`, `while`, `switch`, range-for, simple lambdas, `auto`.
  - Raw pointers and references to engine object types.
  - Types `int32`, `int64`, `float`, `double`, `bool`, `FString`, `FName`, `FVector`, `FRotator`, `FTransform`, `FLinearColor`, `TArray<T>`, `TMap<K,V>`.
  - A logging macro.
- Reflection macros mimic Unreal syntax for familiarity: `UCLASS()`, `USTRUCT()`, `UENUM()`, `UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="...")`, `UFUNCTION(BlueprintCallable | BlueprintImplementableEvent | BlueprintNativeEvent)`, `GENERATED_BODY()`. Also accept neutral aliases (`LSG_CLASS`, `LSG_PROPERTY`, `LSG_FUNCTION`) and flag the naming choice in `docs/LEGAL.md`.
- Not supported: user-defined templates, multiple inheritance, operator overloading (except built-in math types), pointer arithmetic, exceptions, a real preprocessor (only `#include`, `#pragma once`, simple `#define` constants).
- Lifecycle: `BeginPlay`, `Tick(float DeltaSeconds)`, `EndPlay`.
- `UPROPERTY` fields appear in Details; `UFUNCTION(BlueprintCallable)` functions appear as Blueprint nodes; Blueprint classes can derive from C++ classes.
- Diagnostics show file, line and column in the Message Log; tapping jumps to the code.
- Code editor: built on `CodeEdit` with C++ syntax highlighting, autocomplete from ClassDB, bracket matching, find/replace, and a Touch-friendly toolbar (Tab, braces, undo).

Sample the parser must handle:

~~~cpp
#pragma once
#include "LSG/Actor.h"

UCLASS(Blueprintable)
class AFireSpawner : public AActor
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fire")
    float Lifetime = 3.0f;

    UFUNCTION(BlueprintCallable, Category="Fire")
    void Ignite();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
};
~~~


### 9.4 GDScript policy (engine untouched)
- GDScript cannot be removed from the engine in this mode. LSG never uses it: no `.gd` files in templates or addons, and no GDScript in LSG code.
- Hide GDScript in LSG's own UI. Hide or de-emphasize the native "Attach Script" entry points where a hook allows.
- Tell the human plainly (Hinglish, once) that the engine still contains GDScript and that removing it needs a separate engine-patch phase, which is out of scope for this prompt.

## 10. CI and distribution (GitHub Actions)

- Workflows in `.github/workflows/`:
  - `build-pack.yml` builds godot-cpp and all extensions for **android arm64** (and Linux x86_64 for QA), assembles `addons/lsg/` and the template zips, and uploads **`lsg-pack-android-arm64.zip`**. This is the main fast loop. Follow godot-cpp's own documentation for the pinned branch for NDK and SCons settings. Do not guess versions from memory. Record them in `docs/BUILD_AND_DISTRIBUTION.md`.
  - `engine-untouched-guard.yml` fails the build if any engine path changed (R4).
  - `unit-tests.yml` runs the doctest suite on a Linux build.
  - `ui-snapshot.yml` produces QA screenshots (Section 6.15).
  - `android-editor-unmodified.yml` (manual `workflow_dispatch` only) builds the **unmodified** engine source into an editor APK. This is optional, for humans who prefer building over using the official APK. It must not change any build file of the engine.
- Triggers: push to `main` (ignore `docs/**`) and `workflow_dispatch`. Use caching (`actions/cache`) for SCons objects.
- Artifacts: the pack zip, build logs (always, even on failure), and a short `build-summary.md` with the first 50 compiler errors, so the human can paste a readable error to you.
- A tag publishes a GitHub Release with the pack zip.
- `docs/HUMAN_GUIDE.md` must explain, in simple Hinglish with phone steps:
  1. How to install the official Godot Android editor of the pinned version.
  2. How to open the GitHub Actions tab on the phone and download the pack artifact.
  3. How to unzip it with a file manager.
  4. How to put `addons/lsg` into a project, or how to start from an LSG template zip with everything pre-enabled.
  5. How to enable the plugin in Project Settings → Plugins when needed.
  6. How to update to a newer pack.
  7. How to send you a crash or Output Log.
- Android export of games: verify in Phase 0 what the stock Android editor supports for export, and document it in `docs/LIMITATIONS.md`. LSG adds an `EditorExportPlugin` and template export presets (package id `com.lsg.engine.<project>`), and a "Platforms → Android" shortcut that calls the stock export flow. Do not build or patch export templates.

## 11. Performance budgets (targets; measure and record real numbers)

| Area | Target |
|---|---|
| Device class | Mid-range Android, around 6 GB RAM and a Snapdragon 7-series equivalent |
| Editor UI frame rate | ≥ 30 fps always, aim for 60 fps in Touch mode |
| Editor memory | ≤ about 2 GB with the Third Person template open |
| Extra editor start-up caused by LSG | ≤ about 3 s |
| Addon pack size | ≤ about 60 MB; record the real size every build |
| Renderer | Mobile renderer with automatic fallback to Compatibility, chosen by the project template. Editor viewport shadows and post-processing default to Low. |
| Outliner / Content Browser | Virtualized rows, thousands of items without lag |
| Viewport | Dynamic resolution scale; drop to 30 fps under thermal throttling |

Add a lightweight in-editor performance overlay (FPS, frame ms, memory) and log the numbers in `docs/PERFORMANCE_BUDGET.md` after each phase.

## 12. Repository docs you must create

| File | Purpose and required content |
|---|---|
| `AGENTS.md` | ≤ 60 lines: project one-liner, R1–R18 summary, how to start a session, links to docs |
| `docs/ENGINE_BASELINE.md` | Godot version and commit, base SHA for the guard, pinned godot-cpp ref, NDK and toolchain versions, Android editor limitations found |
| `docs/RULES.md` | Full rules (R1–R18) plus code style |
| `docs/ROADMAP.md` | The phases in Section 13 with live status and gates |
| `docs/TASKS.md` | Current backlog as checkboxes, phase |
| `docs/PROGRESS.md` | Append-only session reports (Section 14) |
| `docs/ARCHITECTURE.md` | Extension diagram, dependencies, data flow, VM and IR design |
| `docs/EDITOR_HOOKS.md` | Every hook: purpose, pinned-version selector, fallback behavior |
| `docs/LIMITATIONS.md` | Everything addons cannot do (Section 4A), with status |
| `docs/UI_SPEC.md` | Calibrated tokens, per-screen specs from Section 6, links to cropped references |
| `docs/UI_QA/*.md` | One checklist per screen comparing build vs reference |
| `docs/FEATURE_MATRIX.md` | Every Unreal feature, LSG equivalent, maturity (L0/L1/L2), phase, status |
| `docs/SCRIPTING_SPEC.md` | LSG C++ grammar, Blueprint node list, VM and IR spec |
| `docs/BUILD_AND_DISTRIBUTION.md` | CI details, versions, flags, packaging, troubleshooting |
| `docs/PERFORMANCE_BUDGET.md` | Budgets and measured results per phase |
| `docs/DECISIONS.md` | ADR log |
| `docs/LEGAL.md` | MIT compliance, Epic trademark and asset risks, naming choices |
| `docs/THIRD_PARTY.md` | Vendored libraries and licenses |
| `docs/TESTING.md` | How tests and QA run in CI |
| `docs/HUMAN_GUIDE.md` | Hinglish phone guide for the human |

## 13. Roadmap and gates

A phase is **done** only when its gate is met and verified by CI (R1). Do not start the next phase before that.

| Phase | Goal | Key deliverables | Gate |
|---|---|---|---|
| **0** | Baseline and feasibility | Detect the engine version; docs skeleton; `engine-untouched-guard`; godot-cpp pinned; `lsg_hello` EditorPlugin dock; `build-pack.yml`; `HUMAN_GUIDE.md` | CI green **and** the human confirms the "LSG Hello" dock appears in the Android editor on the phone. **Hard gate (Section 4A).** |
| **1** | Shell foundation | `lsg_shell`, `EditorHooks`, hook registry and `EDITOR_HOOKS.md`, "LSG Dark" theme engine, Roboto, icon set v1, Touch and Compact densities, `lsg_qa` harness and `ui-snapshot.yml`, degraded-mode banner | Screenshots show the theme applied; all hooks resolve or degrade gracefully; the editor stays usable |
| **2** | Level Editor shell | LSG menu bar, level/asset tab strip, main toolbar, viewport toolbar, Outliner, Details (tab chips, colored XYZ rows, Mobility), Content Drawer, Output Log/Cmd/status bar, LSG Home screen, touch layout classes | Layout matches regions 1–8 in both reference images on tablet and phone, within the limits in `LIMITATIONS.md` |
| **3** | Actor framework and content | Actor/Component facade, game framework classes, Content Browser polish, input actions, templates (Blank/First Person/Third Person), LSG About / Licenses, terminology | A new Third Person project from the template opens, plays and is controllable by touch |
| **4** | Blueprint MVP | Shared VM, IR, Blueprint compiler, graph editor with the Section 6.7 look, MVP node set, compile results, Play | Phase 4 acceptance graph (Section 9.2) works on a device |
| **5** | LSG C++ | Lexer/parser/compiler, code editor, reflection macros, hot reload, Blueprint↔C++ interop, Cloud Build design ADR | `AFireSpawner`-style sample compiles and runs on the phone |
| **6** | Material Editor | Section 6.8 UI, node set, Material Instance, preview sphere | Reference graph (Tiling/Offset/Rotation) builds and renders |
| **7** | Landscape, foliage, lighting | `lsg_landscape`, Section 6.5 UI, sculpt/smooth/flatten/ramp/erosion/noise, layers, foliage tool, wind, fog, sky | A 4×4-component landscape sculpts at ≥ 30 fps on a mid-range phone |
| **8** | Modeling Mode | Half-edge mesh, Section 6.6 UI, Create/Select/XForm plus Extrude, Inset, Bevel, Delete, Flip, Merge, Insert Edge Loop, Accept/Cancel | A box can be extruded, inset and saved as a mesh asset |
| **9** | Particles | Section 6.9 UI, stack modules, timeline, GPU particles backend | A flame/smoke system authored and previewed |
| **10** | Animation Blueprint | Section 6.10 UI, state machine, blend nodes, cached pose, asset browser | Locomotion graph blends idle/walk on a skeletal mesh |
| **11** | AI | Behavior Tree and Blackboard editor + runtime, AIController, NavMesh volume | Reference BT (patrol/chase/line-of-sight) drives an enemy |
| **12** | Sequencer | Section 6.12 UI, camera cuts, keyframes, render to image sequence | A short camera-cut sequence plays and renders |
| **13** | Export, Cloud Build and polish | Export plugin and presets, Cloud Build for native C++ GDExtension (ADR first), Widget Blueprint (L1), performance pass, release packaging | An exported APK of a Third Person project runs on a phone |

Phases 6–12 can be reordered by the human after Phase 5. Phases 0–5 are fixed.

## 14. Agent session protocol

**Start of every session**
1. Read `AGENTS.md`, `docs/ROADMAP.md`, `docs/TASKS.md`, and the latest entries of `docs/PROGRESS.md`.
2. Check the latest CI status. If red, fix it first (R3).
3. Confirm the current phase and pick the next small task.

**During the session**
- Work in small commits (R2). Update docs in the same commit (R12).
- If a requirement conflicts with another (for example look vs Android performance), write an ADR (R13) and continue with the recommendation.

**End of every session. Append this report to `docs/PROGRESS.md` and show it to the human in Hinglish:**

~~~text
## Session Report — <date>
Phase / task:
Files changed:
CI status: GREEN / RED / NOT RUN (link)
Verified working:
Unverified:
Known issues and risks:
Questions for the human (max 3, only blocking):
Human action needed (step by step, phone-friendly Hinglish):
Next task:
~~~


## 15. Known risks (keep updating in `docs/DECISIONS.md`)

- **Feasibility:** if GDExtension or `EditorPlugin` does not work in the Android editor, the whole addon-only plan is blocked. That is why Phase 0 is a hard gate and why you must stop and report instead of improvising.
- **Fragile hooks:** reaching into the editor's built-in UI depends on the editor's internal structure. The version pin, `EditorHooks`, `EDITOR_HOOKS.md` and the QA hook check exist for this. Do not upgrade the engine casually.
- **Look limits:** with the stock Project Manager, splash, app name and About screen, "nobody can tell it is Godot" is **not** fully achievable. Be honest about this in `docs/LIMITATIONS.md`.
- **Scope:** the full Unreal feature list is years of work. The phased, "Lite" approach is the only realistic path. Never let a phase run on without its gate.
- **Look vs performance:** dense desktop-style panels are heavy on a phone. Use Touch density, virtualized lists, drawers and the Immersive viewport toggle.
- **Legal:** Godot is MIT, but Epic's code and assets must not be copied, and some Unreal names may be trademarks (R5, R6).
- **C++ on device:** real compilation on the phone is impractical. The interpreter plus cloud-compiled GDExtension is the compromise.
- **CI limits:** free GitHub runners are slow and small. Keep caches healthy and split workflows.
- **File access on Android:** where projects and addons live, and how the human copies files in, is limited by Android storage rules. Record what works in `docs/HUMAN_GUIDE.md`.

---

# PART E — YOUR FIRST TASK: PHASE 0

Do **only** this now.

1. Read this entire file. Read `README`, `version.py`, and the existing repo layout. Do **not** edit any engine file (R4).
2. Create `docs/ENGINE_BASELINE.md` with the detected Godot version and commit (if available), and the base SHA for the guard.
3. Create `AGENTS.md` and the skeleton of every file in the Section 12 table (each with the headings it needs, not filler text).
4. Create `docs/ui_reference/README.md` listing the 10 expected image names from Section 5. If the images are missing, ask the human (Hinglish, one short message) to upload them.
5. Write the first ADRs: (a) C++ strategy (Section 9.3), (b) coordinate display convention (Section 6.4), (c) how the addon gets into every project (template zip vs manual copy), (d) what the stock Android editor supports for game export.
6. Add `.github/workflows/engine-untouched-guard.yml`.
7. Add `extensions/godot-cpp` pinned to the matching version, and a tiny `extensions/lsg_hello` GDExtension that registers an `EditorPlugin` adding one dock labeled "LSG Hello". Add `addons/lsg/lsg.gdextension` with `compatibility_minimum`, and `build-pack.yml` that builds for android arm64 and uploads `lsg-pack-android-arm64.zip`.
8. Write `docs/HUMAN_GUIDE.md` (Hinglish) so the human can install the official editor, download the zip, install the addon in a test project, and check for the dock.
9. When CI is green, write the Session Report and ask the human to run the test. Record the result in `docs/ENGINE_BASELINE.md`. If the dock does not load, **stop and report** (Section 4A).

Do not change the UI, the scripting or the branding in Phase 0.
