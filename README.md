# Graphics Project 2: 3D World Navigation (with horror effect)
DMET 502 Computer Graphics, Winter 2026, Team: [names]
Deadline: Saturday, December 12th 2026 @ 11:59 PM

Theme: [choose: museum / house / town / ...]. Room 1 = SceneA, Room 2 = SceneB (rename them).

## Build
- Windows: Visual Studio → File → Open → Folder → this folder → select the .exe → F5
- Mac: once, in Terminal: `brew install assimp`. Then VS Code → Open Folder → kit "Clang" → Build → Run
- New vs Project 1: Assimp. Windows uses the prebuilt files in external/assimp (already there);
  Mac uses the Homebrew one (CMakeLists.txt picks the right one automatically).

## Controls (fill in the keys you pick in game/Config.h)
| Key | Action |
|---|---|
| W / S | forward / backward |
| A / D | left / right |
| Arrow keys | turn view left/right/up/down |
| E | interact with nearest object (only inside its range + angle) |
| 1 / 2 | switch to Scene A / Scene B (any time, any order) |
| T / F / G / P (or click) | Top / Front / Side / Perspective buttons (P in normal view = first ↔ third person) |
| H | horror mode on/off |
| + / − (hold) | lamps brighter / dimmer |
| Esc | pause menu (volume, music/effects on-off, continue, quit) |

## Folder map (Project 1 → Project 2)
| Project 1 | Project 2 | What's in it |
|---|---|---|
| main.cpp | main.cpp | window, GL 3.3 core, main loop (+ depth test) |
| core/ | core/ | Shader, Texture, Input, GameTime (deltaTime), Text, Colors |
| characters/ | model/ + player/ | imported .obj/.fbx models (Assimp) + the player character |
| world/ | world/ | SceneObject (own model matrix), Ground, Boundaries, SceneA, SceneB, SceneManager |
| game/Lanes, Combat | interaction/ | Interactable (range + angle + camera pose), Animations, InteractionSystem |
| (new) | camera/ | FPS/TPS Camera, Top/Front/Side views, smooth camera move to objects |
| (new) | lighting/ | directional + point + spot lights, key/auto intensity changes |
| (new) | horror/ | horror toggle: camera shake, creepy lights, objects moving alone |
| ui/ | ui/ | 4 view buttons, HUD ("Press E"), 2D drawing |
| states/ | (not needed) | no menus required in Project 2 |
| cutscene/ | (not needed) | no cutscene required in Project 2 |
| audio/ | audio/ | same miniaudio wrapper; bonus = 5 different sounds |
| game/ | game/ | Config (constants + keys), Game (update/render order) |
| (shaders inside code) | shaders/ | lighting.vert/.frag (all lighting here), ui, text |

## Which lab each part comes from
| Part of Project 2 | Lab | LearnOpenGL page |
|---|---|---|
| Window, main loop, depth test | Lab 1, Model Loading main.cpp | Getting-started/Hello-Window |
| Model matrix (translate·rotate·scale), animations, tint | Lab 2 | Getting-started/Transformations |
| VAO/VBO/EBO, keyboard + mouse callbacks, button hit test + highlight | Lab 3 | Getting-started/Hello-Triangle, GLFW input guide |
| Camera: yaw/pitch, arrows, deltaTime, lookAt, ortho vs perspective (Top/Front/Side) | Lab 4 | Getting-started/Camera, Coordinate-Systems |
| Shader class, Mesh, Model, Assimp, textures on models | Model Loading lab | Model-Loading/Assimp, Mesh, Model |
| Textures (wrap, filter, mipmaps) for the ground | Lab 5 (recap page) | Getting-started/Textures |
| Phong, normal matrix, materials, lighting maps | Lab 5 ch.1–4 | Lighting/Basic-Lighting, Materials, Lighting-maps |
| Directional + point + spot, multiple lights, animated light colour | Lab 5 ch.3, 5, 6 | Lighting/Light-casters, Multiple-lights |
| Text on screen | Project 1 + fonts zip | In-Practice/Text-Rendering |
| Interaction angle check | same math as Lab 5 spotlight cutOff | Lighting/Light-casters |

Not directly in a lab (small new ideas): third-person camera (just a different lookAt eye),
camera fly-to (glm::mix), Top-view up vector, horror shake (offset added to the eye).

Shortcut: shader.h, mesh.h, model.h from the labs are header-only. You can copy them into
src/core and src/model as they are and leave Shader.cpp / Mesh.cpp / Model.cpp empty or delete them.

## Requirements checklist → where
- [ ] Models imported from files, all textured → model/Model, core/Texture
- [ ] Each model has its own model matrix → world/SceneObject
- [ ] Ground + boundaries (left/right/forward/back) → world/Ground, world/Boundaries
- [ ] 2 scenes, ≥ 8 different models each, no repeats → world/SceneA, SceneB, model/ModelLibrary
- [ ] Player model → player/Player
- [ ] Time-based WASD + arrow keys → player/Player, core/GameTime
- [ ] 4 interactive objects, own range + angle + camera pose, E only in range → interaction/*
- [ ] Multiple animation types, camera moves to object, object resets after → interaction/Animations, camera/CameraTransition
- [ ] Scene switch by key, any time, any order → world/SceneManager
- [ ] First-person + third-person cameras → camera/Camera
- [ ] Top / Front / Side / Perspective buttons, frame whole scene, player still moves → ui/ViewButtons, camera/CameraViews
- [ ] 3 light types computed in shaders, intensities change → lighting/*, shaders/lighting.frag
- [ ] Horror toggle: camera + lights + object animations → horror/HorrorMode
- [ ] Bonus: 5 sounds → audio/Sound
- [ ] Video 2–5 min, required order of title slides

## Who owns which files
- Person A (Engine & camera): main.cpp · core/* · camera/* · game/*
- Person B (Models & scenes): model/* · world/* (SceneA, SceneB, Boundaries, SceneManager)
- Person C (Player & interactions): player/* · interaction/*
- Person D (Lights, horror, UI, sound): lighting/* · shaders/* · horror/* · ui/* · audio/*

Shared contracts (change only with the whole team): Config.h, Game.h, Scene.h, SceneObject.h, Camera.h, Lights.h

## Submission
Only code files (.h, .cpp, shaders) in `[Team name]-[Name of one team member].zip`; no assets needed.
If you keep the shaders as separate files, include the shaders/ folder in the zip.

## Credits
- (add every downloaded model/texture/sound: source, license, what you changed)
- font: Rubik Wet Paint by NaN, Luke Prowse, from Google Fonts (copied from Project 1; replace if your theme needs another)
