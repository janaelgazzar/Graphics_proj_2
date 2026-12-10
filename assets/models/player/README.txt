PLAYER MODEL - doctor in a white coat (3D scan, arms already beside the body)

player.obj + player.mtl + material_0_baseColor.png. Keep them together in assets/models/player/.
Units: metres, 1.75 m tall. Feet at y = 0, centred on x = z = 0, facing +Z
(Player.cpp turns a +Z-facing model toward the walking direction).

Changes from the original: the front and back halves of the scan were joined into one mesh,
the scan was reduced from 203k to 51k triangles (looks the same, much lighter to draw every
frame), and it was scaled from 1.90 m to 1.75 m so the first person eye height (1.6 m) fits.

CREDIT (CC-BY-4.0 - put this in your README/video):
"Doctor in a White Coat" by restore50
https://sketchfab.com/3d-models/doctor-in-a-white-coat-d9c145cc60e64dcc8605dbcf79543711
licensed under CC-BY-4.0 (http://creativecommons.org/licenses/by/4.0/)
