# Phone guide
1. godotengine.org se official Godot 4.8 Android editor install karo.
2. GitHub > LSG-ADDONS > Actions > latest green "build-pack" run > Artifacts > lsg-pack-android-arm64 download karo.
3. Zip ko Documents me unzip karo. `LSGHello` folder milega.
4. Godot > Import > `LSGHello/project.godot` > Open.
5. Left side me "LSG Hello" dock dikhna chahiye. Screenshot bhejo.
Dock na dikhe to Output panel ka screenshot bhejo.
# Phone par Phase 0 test

1. Official Godot **4.8-stable Android editor** install karo. App official Godot release honi chahiye.
2. Phone browser mein [latest build-pack run](https://github.com/saifsiddiqui77776-arch/LSG-ADDONS/actions/runs/49711771710) kholo. `lsg-pack-android-arm64` artifact download karo.
3. ZIP ko file manager se extract karo. Andar `LSGHello/project.godot` milega.
4. Godot kholo, **Import** chuno, aur extracted `LSGHello/project.godot` select karke project open karo.
5. Editor ke left dock area mein **LSG Hello** dekho. Dikhne par uska screenshot bhejo. Nahi dikhe to editor ke Output panel ka screenshot bhejo.
6. Phone check confirm hone tak agla phase start nahi hoga.

## Addon update

Naye pack ke `addons/lsg` folder ko apne project ke `addons/` folder mein copy karke purana `lsg` folder replace karo. Pehle apne project ka backup rakhna.

## GDExtension note

Phone par Godot project kholne ke liye Android arm64 library chahiye. Linux library sirf CI/QA ke liye hai. Is pack mein game export templates nahi hain.
