HOSPITAL CORRIDOR (SCENE A) - 9 MODELS (8 props + corridor)
==========================================================

Units: metres. Axes: OpenGL style (Y is up). The floor is at Y = 0.
The corridor is centred on (0, 0, 0). Walkable inside area:
    X  -2.44 .. 2.44      Z  -10.0 .. 10.0      ceiling at Y = 3.0
The elevator is at the far end (Z = -10), so a player starting near
Z = +9 and looking toward -Z sees the whole corridor.

Every model is its own folder: .obj + .mtl + its texture images.
Keep each folder's files together.

Each prop's pivot (local origin) is at its bottom-centre, so rotations
and scaling happen around the object itself.
The hospital door is the exception: its pivot is on the HINGE edge
(inside the left wall), so rotating it around Y swings it like a real
door. Try +90 and -90 degrees and keep the one that swings into the
corridor. When the door is open you see the dark space behind the
doorway, which suits the horror theme.

To rebuild the corridor exactly as in the previews, draw each model with:
    model = translate(position)      (no rotation or scale needed)

MODEL              POSITION (x, y, z)          SIZE W x H x D (m)   TRIANGLES
corridor           ( 0.000, 0.0,  0.000)       6.00 x 3.02 x 20.52   19574
elevator           ( 0.000, 0.0, -9.893)       1.86 x 2.45 x 0.21      222
hospital_door      (-2.570, 0.0, -1.771)       0.41 x 2.45 x 1.56      740
wheelchair         (-1.784, 0.0,  6.632)       1.01 x 0.95 x 0.74    13896
stretcher          (-1.948, 0.0,  3.496)       0.58 x 1.00 x 1.81    75112
benches            ( 2.062, 0.0,  1.932)       0.70 x 0.82 x 4.14     6248
trash_can          ( 2.137, 0.0, -0.740)       0.55 x 0.75 x 0.48     1894
sanitizer_station  (-2.114, 0.0, -2.817)       0.41 x 1.60 x 0.43      588
fire_extinguisher  ( 2.157, 0.0, -7.768)       0.19 x 0.60 x 0.34    10204

The corridor model holds the walls, floor, ceiling panels and ceiling
lights, plus the door frame the hospital door sits in.

Interaction ideas (pick any 4, mix the animation types):
  hospital_door     - rotate around Y (pivot is the hinge)
  wheelchair        - roll along Z (translation)
  stretcher         - roll along Z (translation)
  trash_can         - shake or scale (scaling)
  fire_extinguisher - spin or change colour
  elevator          - colour pulse (doors "arriving")

TEXTURES
Four of the downloads had no texture images at all (hospital door,
wheelchair, stretcher, trash can), and a few parts of the elevator,
sanitizer station and corridor were flat colours too. Each of those
materials now has its own small texture image (files ending in _gen.png),
made from the material's original colour with a light grain, so every
model is texture-mapped. If you want richer surfaces, you can swap any
_gen.png for a photo texture with the same file name.

CREDITS (required by the CC-BY-4.0 licences - put these in your README/video):
- "Hospital Corridor Modular" by Arsen Ismailov
  https://sketchfab.com/3d-models/hospital-corridor-modular-6caf145c8c554a2aa04b0d2733ab1811
- "elevator-door" by 1-3D.com
  https://sketchfab.com/3d-models/elevator-door-6704273f7f9644bfb875d978486494eb
- "Hospital Door" by anasrar
  https://sketchfab.com/3d-models/hospital-door-46e99d254ff34f45ad8ae7cb40321406
- "Hospital Benches" by Mouch
  https://sketchfab.com/3d-models/hospital-benches-d026d4d122bf45b480b7dbf32e839e0c
- "Wheelchair" by imnuts000
  https://sketchfab.com/3d-models/wheelchair-2eab99d6e3ec4514a46bca4482746cdd
- "Fire Extinguisher" by crow
  https://sketchfab.com/3d-models/fire-extinguisher-68068b0dcc9c45388f958aef24e26c92
- "Covid-19 Sanitizer Station" by Marco669966
  https://sketchfab.com/3d-models/covid-19-sanitizer-station-9b8dcfdf83404606bbdf070e6a8497b0
- "Trash Can with animations. Garbage Can animated" by AmongModels
  https://sketchfab.com/3d-models/trash-can-with-animations-garbage-can-animated-d4bed4900def46e7b2f098b0a9ec6209
- "Stretcher Model" by Atahan Gokturk
  https://sketchfab.com/3d-models/stretcher-model-1ffa0069c8e04ce1a18635fbfb987fad
All licensed under CC-BY-4.0 (http://creativecommons.org/licenses/by/4.0/).
Changes: re-scaled to metres, re-textured where textures were missing,
assembled into one corridor and exported as OBJ.
