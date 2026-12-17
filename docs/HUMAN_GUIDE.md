# Phone par LSG template install

1. Official Godot **4.8-stable Android editor** install karo.
2. GitHub Actions mein latest green `build-pack` run kholo aur `lsg-pack-android-arm64` artifact download karo.
3. ZIP ko Documents mein extract karo. `LSGTemplates.zip` ko bhi extract karo.
4. Godot mein **Import** chuno aur `LSGTemplates/ThirdPerson/project.godot` open karo.
5. Play dabao. Screen par move aur jump controls dikhne chahiye; WASD aur Space keyboard se bhi kaam karte hain.
6. First Person aur Blank templates ke liye `FirstPerson/project.godot` ya `Blank/project.godot` import karo.

Har template ke `addons/lsg` folder mein Android arm64 GDExtension included hai. Templates Godot ke mobile compatible renderer ka use karte hain.

## Addon update

Naye pack ke `addons/lsg` folder ko apne project ke `addons/` folder mein copy karke purana `lsg` folder replace karo. Pehle apne project ka backup rakhna.

## GDExtension note

Phone par Godot project kholne ke liye Android arm64 library chahiye. Linux library sirf CI/QA ke liye hai. Is pack mein game export templates nahi hain.
