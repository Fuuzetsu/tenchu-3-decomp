// Project the unskinned vertex using an implicit W of one.
dph oPos.x@r11, v0, c0
dph oPos.y@r11, v0, c1
dph oPos.z@r11, v0, c2
dph oPos.w@r11, v0, c3

// Modulate packed color by c17 while preparing the perspective divide.
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz
mul oD0@r10, v1, c17                 | rcc r1.x, r12.w
imov oT0@r10, v2
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
