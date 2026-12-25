# Lost Signal

A first-person shooter written from scratch in **C++20 and OpenGL 4.1**, with no game engine. You are a stormtrooper guarding the gate of an Imperial base on Tatooine, and the droids don't stop coming.

![Lord Vader at the gate](docs/gate.jpg)

It started as a scene for a university computer graphics project and grew into a playable game with enemy AI, pathfinding, waves, a tutorial mission, sound, an HDR renderer and automated tests that play the game on their own.

> **Fan project.** Star Wars and its characters belong to Lucasfilm and Disney. This is a free, non-commercial project and is not affiliated with or endorsed by them.

## Status

The game is finished and playable, but **a fresh clone builds but does not start**. Most of the 3D models (town, base, characters, vehicles) and the sky images come from sources that don't clearly allow redistribution, so they are not in this repository. Without them the game stops while loading.

The repository has all the code, shaders and sounds, plus the models I made: the droids, the relay, the droid network panel, the first-person hands and the courier's backpack. See [ASSETS.md](ASSETS.md).

## Game modes

### Defend the Gate

Endless waves. The run ends when the gate shield falls or you go down.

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

The game rules, the droid AI and the navigation don't depend on OpenGL, so they have unit tests that run without the models:

```
ctest --test-dir build -C Release
```

The game can also test itself. It plays in a hidden window by sending key presses: it finishes the tutorial by fighting and by sneaking, survives waves at the gate, loses on purpose and goes through the menus. It exits with code 0 if every step worked and saves screenshots in the given folder. This one needs all the models. The last two arguments are the frame rate and the part to run (`aparare` for the gate, `misiune` for the tutorial, `meniu` for the menus):

```
PGproject --proba output 60 aparare
```

For a single screenshot at a given position:

```
PGproject --captura photo.png [seconds] [x y z yaw pitch] [furtuna]
```

`furtuna` turns on the sandstorm.

## License

My code and models are under the [MIT License](LICENSE). Third-party code and assets keep their own licenses, listed in [ASSETS.md](ASSETS.md). Star Wars names and characters are not covered by it.
