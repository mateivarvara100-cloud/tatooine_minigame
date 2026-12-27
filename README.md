# Lost Signal

A first-person shooter written from scratch in **C++20 and OpenGL 4.1**, with no game engine. You are a stormtrooper guarding the gate of an Imperial base on Tatooine, and the droids don't stop coming.

[![Gameplay preview](docs/gameplay.webp)](docs/gameplay.mp4)

**[Watch the full gameplay video](docs/gameplay.mp4)** (1:10, 60 fps, with sound)

It started as a scene for a university computer graphics project and grew into a playable game with enemy AI, pathfinding, waves, a tutorial mission, sound, an HDR renderer and automated tests that play the game on their own.

> **Fan project.** Star Wars and its characters belong to Lucasfilm and Disney. This is a free, non-commercial project and is not affiliated with or endorsed by them.

## Status

The game is finished and playable. **Everything it needs is in this repository**: clone it, [build it](#building) and start it. The models take about 300 MB, so the clone needs a few minutes.

Most of the 3D models were made by other artists. They are all listed, with links and licenses, in [3D models and credits](#3d-models-and-credits).

## Game modes

### Defend the Gate

Endless waves. The run ends when the gate shield falls or you go down.

![Lord Vader at the gate](docs/gate.jpg)

| | |
|---|---|
| ![Fighting a sentinel droid](docs/fight.jpg) | ![Force Blast in a sandstorm](docs/storm.jpg) |

- **Three droid types**

  | Droid | Health | First wave | What it does |
  |---|---|---|---|
  | Sentinel | 100 | 1 | Hovers, strafes and shoots at you or at the shield |
  | Fast droid | 40 | 2 | Rushes in a zigzag and explodes on contact |
  | Heavy droid | 300 | 4 | Slow, and its shots break the shield quickly |

- **A sandstorm** every fourth wave. You see less, so watch for the red lights.
- **Force Blast.** After every 10 droids you destroy, Lord Vader lends you a shock wave that throws back everything around you. Charges add up, so you can save them.
- **One bonus after each wave**: more health, a blaster that heats up 20% slower, one more stormtrooper at your side, or shield repairs when the shield is damaged. Bonuses have no upper limit, and neither do the waves.
- **No ammo to count.** The blaster overheats after 15 quick shots, so you have to pause between bursts. Health comes back if you stay out of fire.
- **Score combo.** Quick kills in a row multiply the score up to x4. The best score is saved.

![Choosing a bonus between waves](docs/bonus.jpg)

### Tutorial

A short mission that teaches the controls. A faulty relay in the market has taken over the guard droids, and you have to bring back its memory core. There are two ways to do it:

- **Fight** the three droids that guard the relay.
- **Sneak.** Get the shutdown code from the cantina barman and use it at the control panel behind the round house.

The droids see, hear your shots and call for help. If you took the core by force, hunter droids follow you home through a sandstorm. The mission saves checkpoints along the way, and the result screen shows your time, accuracy and badges.

| | |
|---|---|
| ![The relay in the market](docs/relay.jpg) | ![The cantina](docs/cantina.jpg) |

### Free roam

Walk or ride a speeder around the town, the desert and the base with no enemies. You can also fly a free camera, start a camera tour and switch the visual effects on and off.

## Controls

| Key | Action | Modes |
|---|---|---|
| `W A S D`, mouse | Move, look | all |
| `Shift` | Run | all |
| `Space` | Jump | all |
| Left click | Fire | all |
| `T` | Flashlight | all |
| `Esc` | Pause | all |
| `F11` | Fullscreen | all |
| `V` | V-Sync on or off | all |
| `F` | Force Blast | Defend the Gate |
| `1` `2` `3` `4` | Pick a bonus | Defend the Gate |
| `E` | Talk, take, open doors | Tutorial, Free roam |
| `B` | Get on or off the speeder | Tutorial, Free roam |
| `G` | Sandstorm on or off | Free roam |
| `F`, `H` | Fog, bloom | Free roam |
| `Q`, `C` | Free camera, camera tour | Free roam |

Free roam also has debug keys: `U` shadows, `I` lighting, `1` `2` `3` solid, wireframe or points, `4` flat shading, `P` prints the position.

The game is in English, and Romanian can be chosen from the menu.

## Building

You need [CMake](https://cmake.org) 3.24 or newer, a C++20 compiler and Git. CMake downloads GLFW, GLM and GLEW the first time. It is developed and tested on Windows with Visual Studio 2026.

```
cmake -S . -B build
cmake --build build --config Release
```

With Visual Studio the game is `build\Release\PGproject.exe`. It finds the `objects`, `shaders` and `sunete` folders by itself, so you can start it from anywhere inside the project.

## How it works

### Game loop

The simulation runs at a fixed 120 steps per second, independent of the frame rate. Each frame is drawn between the last two simulation states, so movement is smooth on any monitor and the game plays the same at 30 or 144 fps.

### Rendering

A frame is drawn in this order:

1. **Shadow maps.** Two maps follow the player: a sharp one for the area nearby and a wide one for the rest of the map. The cantina has its own atlas with one tile for each of its eight lamps. Shadow edges are softened with 3x3 PCF.
2. **Scene.** Moonlight plus up to eight point lights, the flashlight, fog and the sandstorm, into a 4x multisampled 16-bit float buffer. Characters are animated on the GPU with 10 bones, posed in code instead of using recorded animations.
3. **Glass, energy shield, lasers, sparks, smoke, blown sand**, and the blaster on top.
4. **Post-processing.** Bloom through six smaller copies of the image, then a tone curve that only touches the brightest parts, and the ripple of the Force Blast.
5. **HUD.** Drawn in one batch, with text from a signed distance field atlas that stays sharp at any resolution.

### Droid AI

- **Senses.** Sight has a range, an angle and a line-of-sight check, and sandstorms shorten it. Awareness builds up gradually, so you have a moment to hide. Shots and running can be heard.
- **States.** Patrol, search, attack and return. A droid that spots you calls for help for two seconds. Destroy it in time and no alarm goes off.
- **Navigation.** The walkable area is turned into a 2-unit grid at startup, and droids find their way with A*.
- **Fair fights.** A droid shows a warning light before it fires, and only a few of them may aim at you at the same time. That number grows with the waves.

### Collisions

Triangles from the scene are stored in a uniform grid. The same grid handles walls, ground height, blaster hits and the droids' line of sight.

### Sound

miniaudio plays positioned sounds from `sunete/`. Weapons, doors and footsteps are by Kenney (CC0). Wind, alarms, the shield, the Force and the breathing are synthesized for this game.

## Project structure

Names in the code are in Romanian. This table shows where things are.

| Path | What it does |
|---|---|
| `PGproject/main.cpp` | Window, input, player, scene drawing, main loop |
| `Aparare.*`, `aparare.h` | Defend the Gate: rules, then the connection to the scene |
| `Misiune.*`, `joc.h` | Tutorial mission rules, shared game state and dialogs |
| `Santinela.*`, `Navigatie.*` | Droid AI, navigation grid and A* |
| `lupta.h`, `Arma.hpp`, `Raze.hpp` | Combat, blaster heat, health, ray tests |
| `lume.h` | Collision world |
| `Resurse.*` | Finds the game files and reads the model pack |
| `interfata.h`, `Hud.*`, `texte.h` | Menus, HUD, all on-screen text in both languages |
| `Postprocesare.*`, `Efecte.*`, `Scut.*`, `Nisip.*`, `Furtuna.hpp` | HDR and bloom, particles and lasers, energy shield, blown sand, storm |
| `Sunet.*`, `sunete.h` | Audio engine, world sounds |
| `cetateni.h`, `patrule.h`, `animale.h`, `piete.h`, `animatie.h` | Townspeople, patrols, animals, markets, character poses |
| `tatooine.h` | Position of every building, prop and character |
| `Shader.*`, `SkyBox.*`, `Camera.*`, `Mesh.*`, `Model3D.*` | Basic OpenGL classes |
| `proba.h`, `Captura.*` | Automatic play test, screenshots |
| `PGproject/shaders`, `sunete`, `objects` | Shaders, sounds, models |
| `tests/` | Unit tests |

## Tests

The game rules, the droid AI and the navigation don't depend on OpenGL, so they have unit tests that run without a window:

```
ctest --test-dir build -C Release
```

The game can also test itself. It plays in a hidden window by sending key presses: it finishes the tutorial by fighting and by sneaking, survives waves at the gate, loses on purpose and goes through the menus. It exits with code 0 if every step worked and saves screenshots in the given folder. The last two arguments are the frame rate and the part to run (`aparare` for the gate, `misiune` for the tutorial, `meniu` for the menus):

```
PGproject --proba output 60 aparare
```

For a single screenshot at a given position:

```
PGproject --captura photo.png [seconds] [x y z yaw pitch] [furtuna]
```

`furtuna` turns on the sandstorm.

## 3D models and credits

The scene uses models by other artists, simplified, re-posed and re-textured in Blender. Each one is linked to its original page. Thank you to everyone who shared their work.

Most models are in `PGproject/objects/`, one folder each, as OBJ, MTL and PNG. The town buildings, the Lars homestead, Thrawn and everything that contains the E-11 blaster come under terms that don't allow sharing them as separate files, so they are packed in `PGproject/objects/modele.pak`, which only the game reads. To use any of these models in your own project, get it from its author's page.

### Characters and creatures

| In the game | Original model | Author | License |
|---|---|---|---|
| Darth Vader | [\[UE4\] Darth Vader (Rigged + Game Ready)](https://sketchfab.com/3d-models/ue4-darth-vader-rigged-game-ready-619159e3586f4461b94c76f94aee2c8e) | SanForge Studio | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Vader's lightsaber hilt | [Darth Vader 2 7](https://sketchfab.com/3d-models/darth-vader-2-7-b5265ab4fbbd465bbffa54944e489916) | HarrisonHag1 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Starkiller | [Starkiller](https://sketchfab.com/3d-models/starkiller-f4481647515f47b4ba43c457bca64f80) | photon (that one larry) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Stormtroopers | [SWBF2 Stormtrooper model pre rigged](https://sketchfab.com/3d-models/swbf2-stormtrooper-model-pre-rigged-efeafb2d841d4999b837c02d7a8b34e7) | starwars_modelcollecter | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Grand Admiral Thrawn | [Grand Admiral Thrawn](https://sketchfab.com/3d-models/grand-admiral-thrawn-4939efc40ae44556894a56d95dbb1d36) | Tigerar1 | Sketchfab Free Standard |
| Imperial technicians | [Death Star Troopers Navy Imperials](https://sketchfab.com/3d-models/death-star-troopers-navy-imperials-4985b55812924bd2ae76fcff0f1d14e6) | spr855 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Jawas | [Star Wars Jawa (rigged)](https://sketchfab.com/3d-models/star-wars-jawa-rigged-05a4a4a71a974430867e707299410198) | tegnemaskin | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Rodians | [Star Wars Rodian](https://sketchfab.com/3d-models/star-wars-rodian-ba7389be15774e7786b50d9ff839f51f) | LarsH. | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Twi'leks (female) | [Star Wars Female Twilek](https://sketchfab.com/3d-models/star-wars-female-twilek-9c5ac54884db4c108d20ec023d0352c2) | LarsH. | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Twi'leks (male) | [Star Wars Male Twilek](https://sketchfab.com/3d-models/star-wars-male-twilek-90ec48d3d4e04bfa98243d2733d90d25) | LarsH. | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Town droid | [Star Wars Droid 1](https://sketchfab.com/3d-models/star-wars-droid-1-4d478a8e98f34c6193ee5d57817b3d9f) | LarsH. | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Medical droid | [2-1B Medical Droid](https://sketchfab.com/3d-models/2-1b-medical-droid-b68b6a7ebcf54f27bfc64f514f7e9da5) | Mind Mulch for The Masses | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Eopies | [Eopie Star Wars](https://sketchfab.com/3d-models/eopie-star-wars-029de9e7d0264119bbc4cbff45b8ed04) | michael50 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Dewbacks | [Dewback](https://sketchfab.com/3d-models/dewback-b84145ed48d143ff8746eda2623b3bd8) | michael50 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

### Vehicles and ships

| In the game | Original model | Author | License |
|---|---|---|---|
| Star Destroyer | [Star Wars: Imperial II Star Destroyer](https://sketchfab.com/3d-models/star-wars-imperial-ii-star-destroyer-b8bd2d35f7604670ab85242c06c6d280) | Daniel | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Death Star | [Death Star - Star Wars](https://sketchfab.com/3d-models/death-star-star-wars-3d5f01485e9e4e8b9d995d7764341afe) | SebastianSosnowski | [CC BY-NC-ND 4.0](https://creativecommons.org/licenses/by-nc-nd/4.0/) |
| TIE fighters | [Tie Fighter](https://sketchfab.com/3d-models/tie-fighter-08ce13a1a4cf4f4b89d280ea08653068) | SrPegasus | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| AT-ST walkers | [Star Wars At-St Walker](https://sketchfab.com/3d-models/star-wars-at-st-walker-b897ca918557427188e97c59700a568a) | juditriera | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Troop transports | [Star Wars Empire Troop Transport \| Andor](https://sketchfab.com/3d-models/star-wars-empire-troop-transport-andor-a33a4d5fceb74b929dbabb3cb5506b29) | Losss | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) |
| Speeder bikes | [-Star Wars- BARC Speeder Bike](https://sketchfab.com/3d-models/star-wars-barc-speeder-bike-56ff0b8c18744664aa121db5d2039eb3) | ARKON MAREK | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Landspeeder | [X34 Landspeeder](https://sketchfab.com/3d-models/x34-landspeeder-914ef42fd8d2450db97e84c950d94fb1) | perceval-66 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Sandcrawler | [Sandcrawler](https://sketchfab.com/3d-models/sandcrawler-af4b4facdc504e5fac8a96abf4bb770d) | sviatoslav.tereshchenko | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

### Town and desert

| In the game | Original model | Author | License |
|---|---|---|---|
| Town buildings, tents, crates and tanks | [Tatooine Buildings Asset Pack](https://chuckcg.gumroad.com/l/pqxjm) | ChuckCG | free download, terms on the product page |
| Town building | [Tatooine building](https://www.cgtrader.com/free-3d-models/exterior/house/tatooine-building-04d5d5f1-98e7-467b-a93d-013eef9c9f75) | jwolf73 | CGTrader Custom License (no AI) |
| Cantina and its cups | [Mos Eisley Cantina Star Wars](https://sketchfab.com/3d-models/mos-eisley-cantina-star-wars-b7a8cd1783c9403486a216bdd16f3124) | AndreOrla | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Moisture farms | [Tatooine Styled House V2](https://sketchfab.com/3d-models/tatooine-styled-house-v2-66893ef6ad5f434e9db954b1f5496dfc) | haykal12321 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Lars homestead | [Star Wars The Lars Homestead](https://sketchfab.com/3d-models/star-wars-the-lars-homestead-6143007fb48b431a90823e8ce9606f3d) | tegnemaskin | Sketchfab Free Standard |
| Market stalls | [Tatooine_shop_tente](https://sketchfab.com/3d-models/tatooine-shop-tente-820b86cbdeaf488a868c62e0314bff3b) | michael50 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Desert posts | [Star Wars Tatooine Moisture Vaporator](https://sketchfab.com/3d-models/star-wars-tatooine-moisture-vaporator-b011015fbbc942c6b8824a94cbfa11da) | Himar Bravo González | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Cliffs | [Low Poly Desert Cliff](https://sketchfab.com/3d-models/low-poly-desert-cliff-5c9e40bfada94e2d8196d12eddd02c36) | Talha Riaz | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Rocks | [Desert \| Rocks \| Stones \| Pack](https://sketchfab.com/3d-models/desert-rocks-stones-pack-c2208f5ccc004f1681d27de67fe75799) | YadroGames | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

### Imperial base

| In the game | Original model | Author | License |
|---|---|---|---|
| Base | [Star war imperial base](https://sketchfab.com/3d-models/star-war-imperial-base-e9951f0c712a43dcb8adc7c8cebc968a) | photon (that one larry) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Button panels | [Death Star Assets- Pack 001](https://sketchfab.com/3d-models/death-star-assets-pack-001-6bb7aff75a554b4b9b6e8815bb5a2d49) | Philip Gilbert | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Consoles | [Star Wars Imperial Computers Consoles Pack](https://sketchfab.com/3d-models/star-wars-imperial-computers-consoles-pack-0197597e46c4423e9fa53932a860df7d) | honky | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Power generators | [Sci-fi generator](https://sketchfab.com/3d-models/sci-fi-generator-32c5436e8e9c459eac7471dce7c3878f) | aksinia0987 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Operating table | [Hospital Bed](https://sketchfab.com/3d-models/hospital-bed-02ab679ff3f24018a8bcaf30b3b2cd47) | CobbleGames | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Bacta tanks | [Sci-Fi Medical Tank with Frost](https://sketchfab.com/3d-models/sci-fi-medical-tank-with-frost-ada70d98c95b40ea8a6a0b9b88313e08) | SebastianLee | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Medical instruments | [Medical Supplies Collection](https://sketchfab.com/3d-models/medical-supplies-collection-eae9fc470e674c458791cf00b892340f) | Miguel Adão | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

### Weapons and armory

| In the game | Original model | Author | License |
|---|---|---|---|
| E-11 blaster | [E-11 Blaster](https://sketchfab.com/3d-models/e-11-blaster-bba403537cc04f708737cbf93632ce0c) | Juani Forn | Sketchfab Free Standard |
| Blaster pistols | [DL-44 heavy blaster pistol / Han Solo](https://sketchfab.com/3d-models/dl-44-heavy-blaster-pistol-han-solo-4b03568919934a8a9dfa85a111d52f4c) | Charles Cloutier | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Heavy blaster | [DLT-19 Blaster Rifle (modified) \| DLT-19S](https://sketchfab.com/3d-models/dlt-19-blaster-rifle-modified-dlt-19s-6fd2620687a54ca88df009ef826cbf02) | Jan Keller | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Rocket launchers | [Rocket Launcher - Republic Arsenal - Star Wars](https://sketchfab.com/3d-models/rocket-launcher-republic-arsenal-star-wars-b26708166adb40c18de5c7df584c9376) | ForkyForklift | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Weapon racks | [Weapons Rack Empire](https://sketchfab.com/3d-models/weapons-rack-empire-cecd106ef5494b3e882dd46807f02eb3) | El Guido | [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/) |
| Thermal detonators | [Star Wars Thermal Detonator](https://sketchfab.com/3d-models/star-wars-thermal-detonator-798cbdf75a684885b7b9ab72945b856d) | LarsH. | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Ammo boxes | [Sci-fi ammo box](https://sketchfab.com/3d-models/sci-fi-ammo-box-4c6909a31e5346fe8e3a5e216b447d81) | Andrii_Tsymbal | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Imperial crates | [Star Wars Imperial Crate](https://sketchfab.com/3d-models/star-wars-imperial-crate-c148bb00b7ba4c838fb2697aae9c009f) | Ioana Oprisan | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Large crates | [Crate Large Impérial](https://sketchfab.com/3d-models/crate-large-imperial-939c65e55bec4a27978f1480462d78de) | michael50 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

### Made for this game

The sentinel, fast and heavy droids, the communications relay, the droid network panel, the first-person hands and the courier's backpack were made in Blender for this project and are included here under the MIT License.

### Sounds and font

| Used for | Source | Author | License |
|---|---|---|---|
| Weapons, explosions, doors | [Sci-Fi Sounds](https://kenney.nl/assets/sci-fi-sounds) | Kenney | CC0 |
| Footsteps and hits | [Impact Sounds](https://kenney.nl/assets/impact-sounds) | Kenney | CC0 |
| Interface text | [Rajdhani](https://fonts.google.com/specimen/Rajdhani) | Indian Type Foundry | [SIL OFL 1.1](PGproject/objects/font_hud/OFL.txt) |

## License

My code and models are under the [MIT License](LICENSE). Third-party code and assets keep their own licenses, listed in [ASSETS.md](ASSETS.md). Star Wars names and characters are not covered by it.
