// Legacy props. Light positions and the eye are already in object space.
add r11.xyz, c8.xyzz, -v0.xyzz
add r10.yzw, c10.yyzx, -v0.yyzx
dp3 r10.x, r11.xyzz, r11.xyzz        | rcp r1.y, c8.w
dp3 r11.w, r10.wyzz, r10.wyzz        | rcp r1.x, c10.w
mov r3.z, c4.z                       | rsq r1.z, r10.x
mov r5.z, c4.z                       | rsq r1.w, r11.w
mul r11.xyz, r11.xyzz, r1.z          | imov oT0, v2
mul r10.yzw, r10.yyzw, r1.w

// Build the two half vectors and apply squared range falloff.
add r9.xyz, c6.xyzz, -v0.xyzz
add r8.yzw, c6.yyzx, -v0.yyzx
dp3 r9.w, r9.xyzz, r9.xyzz
dp3 r8.x, r8.wyzz, r8.wyzz
mul r10.x, r10.x, r1.z
mul r11.w, r11.w, r1.w               | rsq r1.z, r9.w
min r10.x, r10.x, c8.w               | rsq r1.w, r8.x
mul r9.xyz, r9.xyzz, r1.z
min r11.w, r11.w, c10.w
mul r8.yzw, r8.yyzw, r1.w
add r10.x, c8.w, -r10.x
add r9.xyz, r9.xyzz, r11.xyzz
add r11.w, c10.w, -r11.w
add r8.yzw, r8.yyzw, r10.yyzw
mul r10.x, r10.x, r1.y
dp3 r9.w, r9.xyzz, r9.xyzz
mul r11.w, r11.w, r1.x
dp3 r9.w, r8.wyzz, r8.wyzz           | rsq r1.w, r9.w
dp3 r8.x, r11.xyzz, v1.xyzz
mul r10.x, r10.x, r10.x              | rsq r1.x, r9.w
dp3 r9.w, r10.wyzz, v1.xyzz
mul r11.w, r11.w, r11.w
sge r7.z, r8.x, c4.x

// Combine the diffuse and specular response of both lights.
mul r9.xyz, r9.xyzz, r1.w
sge r7.x, r9.w, c4.x
mul r8.yzw, r8.yyzw, r1.x
mul r8.x, r8.x, r7.z
dp3 r3.x, v1.xyzz, r11.xyzz
dp3 r3.y, v1.xyzz, r9.xyzz
mul r9.w, r9.w, r7.x
dp3 r5.x, v1.xyzz, r10.wyzz          | lit r1.z, r3.xyyz
dp3 r5.y, v1.xyzz, r8.wyzz
mul r2.xyz, r8.x, c7.xyzz
mul r4.xyz, r9.w, c9.xyzz
lit r5.z, r5.xyyz
mul r2.xyz, r2.xyzz, r10.x
mul r3.x, r1.z, c6.w
mul r4.xyz, r4.xyzz, r11.w
mul r5.x, r5.z, c6.w
mul r3.x, r3.x, r10.x
mov r3.w+oD0.w, c5.w
mul r5.x, r5.x, r11.w
mov r5.w, c5.w
add r2.xyz, r2.xyzz, r4.xyzz

// Project the unskinned position and write the two colors.
dph oPos.x@r11, v0, c0
dph oPos.y@r11, v0, c1
dph oPos.z@r11, v0, c2
dph oPos.w@r11, v0, c3
add r3.xw, r3.xxxw, r5.xxxw
add r2.xyz, c5.xyzz, r2.xyzz
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz | rcc r1.x, r12.w
imov oD0.xyz@r10, r2
imov oD1@r10, r3.xxxw
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
