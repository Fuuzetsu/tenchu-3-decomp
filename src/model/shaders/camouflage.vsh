// Camouflage uses the captured screen as its texture. Output white for modulation.
arl a0.x, v3.x                       | imov oD0, c14
mov r11.x, c11.x
mul r9, v4.x, c[a0.x+0]
mul r10, v4.x, c[a0.x+1]
mul r8, v4.x, c[a0.x+2]
arl a0.x, v3.y
mad r9, v4.y, c[a0.x+0], r9
mad r10, v4.y, c[a0.x+1], r10
mad r8, v4.y, c[a0.x+2], r8

// Skin the vertex and keep the projected position for sampling.
dp4 r11.y, v0, r9
dp4 r11.z, v0, r10
dp4 r11.w, v0, r8
dp3 r2.x, v1.xyzz, r9.xyzz
dp4 r3.x, r11.yzwx, c0
dp4 r3.y, r11.yzwx, c1
dp4 r3.w+oPos.w, r11.yzwx, c3
dp3 r2.y, v1.xyzz, r10.xyzz
dp3 r2.z, v1.xyzz, r8.xyzz           | rcp r1.w, r3.w
dp4 r3.z, r11.yzwx, c2               | rcc r1.x, r12.w

// Map the projected XY into the capture, flipping Y. Transform the normal.
mul r11.yw, r3.yyyx, r1.w
dp3 r9.x, r2.xyzz, c4.xyzz           | imov oPos.xyz, r3
dp3 r9.y, -r2.xyzz, c5.xyzz
dp3 r9.z, r2.xyzz, c6.xyzz
mov r11.y, -r11.y
dp3 r9.w, r9.xyzz, r9.xyzz

// Scale by capture dimensions, then offset the UV by the normal over its squared length.
mad r3.xy, r11.wyyy, c11.y, c11.y
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz | rcp r1.w, r9.w
mul r3.xy, r3.xyyy, c13.xyyy
mul r9.xy, r9.xyyy, r1.w
mad oT0.xy@r10, -r9.xyyy, c12.xyyy, r3.xyyy
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
