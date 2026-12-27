# Assets

Models by other artists keep their own licenses. They are listed, with authors and links, in [3D models and credits](README.md#3d-models-and-credits). The changes made to them: simplified, re-posed, cut into pieces or with their textures combined into one image. The Death Star is the original mesh, only converted to OBJ with its textures combined. It is licensed CC BY-NC-ND, and the weapon racks CC BY-NC, so they can't be used commercially. The troop transport is shared under the same license as its original, CC BY-SA 4.0. The sky images in `PGproject/objects/skybox/` were rendered in Blender for this game.

The files in the table below are my own work, CC0 or OFL.

| Asset | Folder | Author | License | Source |
|---|---|---|---|---|
| Sentinel droid | `PGproject/objects/santinela/` | project author | MIT | made in Blender |
| Fast droid | `PGproject/objects/droid_rapid/` | project author | MIT | made in Blender |
| Heavy droid | `PGproject/objects/droid_greu/` | project author | MIT | made in Blender |
| First-person hands | `PGproject/objects/maini_fps/` | project author | MIT | made in Blender |
| Communications relay | `PGproject/objects/releu/` | project author | MIT | made in Blender |
| Courier's backpack | `PGproject/objects/curier_rucsac/` | project author | MIT | made in Blender |
| Droid network panel | `PGproject/objects/panou_retea/` | project author | MIT | made in Blender |
| Sounds: weapons, explosions, doors, footsteps, hits | `PGproject/sunete/` | Kenney | CC0 | [Sci-Fi Sounds](https://kenney.nl/assets/sci-fi-sounds), [Impact Sounds](https://kenney.nl/assets/impact-sounds) |
| Sounds: wind, storm, crowd, hum, alarms, signals, shield, Force, saber, breathing | `PGproject/sunete/` | project author | MIT | synthesized |
| Rajdhani font | `PGproject/objects/font_hud/` | Indian Type Foundry | [SIL OFL 1.1](PGproject/objects/font_hud/OFL.txt) | [Google Fonts](https://fonts.google.com/specimen/Rajdhani) |

## Third-party code in this repository

| Code | Files | License |
|---|---|---|
| [stb](https://github.com/nothings/stb) | `stb_image.h`, `stb_image_write.h`, `stb_truetype.h`, `stb_vorbis.c` | MIT or public domain |
| [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) | `tiny_obj_loader.h` | MIT |
| [miniaudio](https://miniaud.io) | `miniaudio.h` | MIT-0 or public domain |
| Lab skeleton from the CGIS computer graphics course | `Shader.*` and `SkyBox.*` (they keep the original copyright header); parts of `Camera.*`, `Mesh.*` and `Model3D.*` | © CGIS, not covered by the MIT license |

CMake downloads [GLFW](https://github.com/glfw/glfw) (zlib), [GLM](https://github.com/g-truc/glm) (MIT) and [GLEW](https://github.com/Perlmint/glew-cmake) (BSD/MIT).
