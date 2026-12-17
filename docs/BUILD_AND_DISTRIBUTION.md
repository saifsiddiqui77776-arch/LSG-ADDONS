# BUILD_AND_DISTRIBUTION

## Android pack

- GitHub Actions fetches the pinned godot-cpp SHA, builds `platform=android arch=arm64 target=editor`, and packages the addon library.
- `lsg-pack-android-arm64` contains the `LSGHello` smoke project and `LSGTemplates.zip`.
- `LSGTemplates.zip` includes Blank, First Person, and Third Person projects. Each has the built Android arm64 `addons/lsg` folder.
- Linux x86_64 libraries are generated only by the UI snapshot workflow and are not included in the Android artifact.

## Phone install

Extract `lsg-pack-android-arm64.zip`, then extract `LSGTemplates.zip`. In the official Godot Android editor, import `LSGTemplates/ThirdPerson/project.godot` to launch the touch-enabled sample project.
