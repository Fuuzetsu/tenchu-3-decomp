// Distant actor. Pass ambient color and the original UV through unchanged.
arl a0.x, v3.x                       | imov oD0, c5
mov r11.z, c4.z                      | imov oT0, v2

// Build the three rows of a two-joint skinning transform.
mul r9, v4.x, c[a0.x+0]
mul r10, v4.x, c[a0.x+1]
mul r8, v4.x, c[a0.x+2]
arl a0.x, v3.y
mad r9, v4.y, c[a0.x+0], r9
mad r10, v4.y, c[a0.x+1], r10
mad r8, v4.y, c[a0.x+2], r8

// Store the skinned position in r11.xyw and project it.
dp4 r11.x, v0, r9
dp4 r11.y, v0, r10
dp4 r11.w, v0, r8
dph oPos.x@r10, r11.xywz, c0
dph oPos.y@r10, r11.xywz, c1
dph oPos.z@r9, r11.xywz, c2
dph oPos.w@r9, r11.xywz, c3

// Scale, divide by clip W and add the viewport origin.
mul oPos.xyz@r10, r12.xyzz, c-38.xyzz
rcc r11.x, r12.w
mad oPos.xyz@r11, r12.xyzz, r11.x, c-37.xyzz
