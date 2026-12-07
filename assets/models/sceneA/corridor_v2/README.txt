HOSPITAL CORRIDOR (SCENE A) - 9 MODELS (8 props + corridor)
==========================================================

Style based on "Hospital Hall" by bboycafard (Sketchfab). The corridor itself was
built from scratch to look like it (that model is not downloadable).

Units: metres. Axes: OpenGL style (Y is up). The floor is at Y = 0.
The corridor is centred on (0, 0, 0). Walkable inside area:
    X  -1.7 .. 1.7      Z  -10.0 .. 10.0      ceiling at Y = 3.0
The blue EXIT double doors are at the far end (Z = -10); the elevator is on
the right wall. A player starting near Z = +8.5 looking toward -Z sees the
whole corridor.

Every model is its own folder: .obj + .mtl + its texture images.

Each prop's pivot is at its bottom-centre. The hospital door's pivot is on
its HINGE, so rotating it around Y swings it open (positive angles open it
into the corridor). Behind it is a small dark room.

To rebuild the corridor exactly as in the previews:
    model = translate(position)      (no rotation or scale needed)

MODEL              POSITION (x, y, z)          SIZE W x H x D (m)   TRIANGLES
corridor           ( 0.000, 0.0, -0.000)       6.05 x 3.10 x 20.40     1186
elevator           ( 1.593, 0.0, -4.400)       0.21 x 2.45 x 1.86      222
hospital_door      (-1.800, 0.0,  1.500)       0.41 x 2.10 x 1.10      740
wheelchair         (-1.094, 0.0,  6.432)       1.01 x 0.95 x 0.74    13896
stretcher          (-1.268, 0.0,  4.696)       0.58 x 1.00 x 1.81    75112
benches            ( 1.322, 0.0,  3.732)       0.70 x 0.82 x 4.14     6248
trash_can          ( 1.377, 0.0,  1.060)       0.55 x 0.75 x 0.48     1894
sanitizer_station  (-1.394, 0.0,  0.783)       0.41 x 1.60 x 0.43      588
fire_extinguisher  ( 1.547, 0.0, -6.368)       0.19 x 0.60 x 0.34    10204

The corridor model holds the walls, floor, ceiling, light panels, handrails,
skirting, the 6 decorative blue doors, the EXIT double doors and sign, the
notice boards and the dark room behind the hospital door.

TEXTURES
All corridor textures were made for this project (floor_vinyl, wall_paint,
ceiling_tiles, door_blue, ...). Files ending in _gen.png are textures made
from the original material colour for props that came without textures.

CREDITS (required by the CC-BY-4.0 licences - put these in your README/video):
- Corridor style inspired by "Hospital Hall" by bboycafard
  https://sketchfab.com/3d-models/hospital-hall-5500410c2cd94a78a917ebe3b3ebc694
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
