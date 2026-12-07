HOSPITAL ROOM - 9 MODELS (8 props + room)
=========================================

Units: metres. Axes: OpenGL style (Y is up). The floor is at Y = 0.
The room is centred on (0, 0, 0): it spans X -3.35..3.35, Z -2.56..2.56,
and the ceiling is at Y = 2.43.

Every model is its own folder: .obj + .mtl + its texture images.
Keep each folder's files together.

Each prop's pivot (local origin) is at the bottom-centre of the object,
so rotations and scaling happen around the object itself.
The door is the exception: its pivot is on the HINGE edge, so a rotation
around Y swings it open like a real door.

To rebuild the room exactly as in the previews, draw each model with:
    model = translate(position)      (no rotation or scale needed)

MODEL            POSITION (x, y, z)            SIZE W x H x D (m)   TRIANGLES
room             ( 0.000, 0.0,  0.000)         6.71 x 2.43 x 5.11    8119
bed              (-2.136, 0.0,  0.022)         2.19 x 0.91 x 1.15    4940
door             ( 0.415, 0.0,  2.399)         0.80 x 1.83 x 0.12      92
privacy_screen   (-0.227, 0.0,  0.052)         0.05 x 1.60 x 1.37     440
iv_stand         (-2.946, 0.0,  0.761)         0.42 x 1.29 x 0.54    3442
heart_monitor    (-2.800, 0.0,  1.466)         0.51 x 1.31 x 0.75    3289
food_table       (-2.657, 0.0, -1.361)         1.00 x 0.75 x 0.44    1444
armchair         ( 1.809, 0.0, -1.937)         0.53 x 0.74 x 0.45    1484
sofa             ( 2.828, 0.0,  0.010)         0.77 x 0.84 x 1.96    2272

The room model holds the walls, door frame, window, floor, ceiling,
cabinets, shelf, bedside drawer, round table, oxygen tank rack,
wall sign, bed-head panel, TV arm and lamp.

Interaction ideas (pick any 4):
  door           - rotate around Y (pivot is the hinge), e.g. 0..90 degrees
  privacy_screen - slide along Z (translation)
  food_table     - roll along X (translation)
  armchair       - spin around Y (rotation)
  heart_monitor  - screen colour pulse (uniform colour multiply)
  iv_stand       - scale or move

The heart monitor also has a glow map (Machine_emissive.jpeg, map_Ke in
the .mtl) if you want its screen to light up.

CREDIT (required by the CC-BY-4.0 licence - put this in your README/video):
This work is based on "Hospital Room"
(https://sketchfab.com/3d-models/hospital-room-39d5f1555a26402ab1a54ffbaa8afec1)
by Ugur Yakisik (https://sketchfab.com/UgurYksk), licensed under CC-BY-4.0
(http://creativecommons.org/licenses/by/4.0/).
Changes: split into separate models, assembled walls/floor/ceiling into a
room, re-scaled to metres and exported as OBJ.
