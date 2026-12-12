// Lit actor. Start the reciprocal light ranges alongside palette selection.
arl a0.x, v3.x                       | rcp r1.y, c8.w
mov oT0@r11, v2                      | rcp r1.x, c10.w

// Weight the first two joint transforms, then skin position and normal.
mul r9, v4.x, c[a0.x+0]
mul r10, v4.x, c[a0.x+1]
mul r11, v4.x, c[a0.x+2]
arl a0.x, v3.y                       | rcp r1.z, c12.w
mov r8.z, c4.z
mad r9, v4.y, c[a0.x+0], r9
mad r10, v4.y, c[a0.x+1], r10
mad r11, v4.y, c[a0.x+2], r11
dp4 r8.x, v0, r9
dp4 r8.y, v0, r10
dp4 r8.w, v0, r11
dp3 r2.x, v1.xyzz, r9.xyzz
dp3 r2.y, v1.xyzz, r10.xyzz
dp3 r2.z, v1.xyzz, r11.xyzz

// Form light and eye directions. Clamp distances at the light radii.
add r11.xyz, c8.xyzz, -r8.xyww
add r10.yzw, c10.yyzx, -r8.yywx
dp3 r10.x, r11.xyzz, r11.xyzz
dp3 r11.w, r10.wyzz, r10.wyzz
mov r4.z, c4.z                       | rsq r1.w, r10.x
rsq r9.x, r11.w
mul r11.xyz, r11.xyzz, r1.w
mul r10.yzw, r10.yyzw, r9.x
add r9.yzw, c12.yyzx, -r8.yywx
add r7.xyz, c6.xyzz, -r8.xyww
dp3 r7.w, r9.wyzz, r9.wyzz
add r6.xyz, c6.xyzz, -r8.xyww
rsq r6.w, r7.w
mul r10.x, r10.x, r1.w
dp3 r5.w, r7.xyzz, r7.xyzz
mul r11.w, r11.w, r9.x
dp3 r9.x, r6.xyzz, r6.xyzz           | rsq r1.w, r5.w
min r10.x, r10.x, c8.w
min r11.w, r11.w, c10.w
rsq r9.x, r9.x
add r10.x, c8.w, -r10.x
mul r7.xyz, r7.xyzz, r1.w
add r11.w, c10.w, -r11.w
mul r6.xyz, r6.xyzz, r9.x

// Compute facing, half vectors and squared distance attenuation.
dp3 r9.x, r11.xyzz, r2.xyzz
mul r10.x, r10.x, r1.y
add r7.xyz, r7.xyzz, r11.xyzz
dp3 r5.w, r10.wyzz, r2.xyzz
mul r11.w, r11.w, r1.x
add r6.xyz, r6.xyzz, r10.wyzz
mul r7.w, r7.w, r6.w
mul r9.yzw, r9.yyzw, r6.w
sge r6.w, r9.x, c4.x
mul r10.x, r10.x, r10.x
dp3 r5.x, r7.xyzz, r7.xyzz
sge r5.z, r5.w, c4.x
mul r11.w, r11.w, r11.w              | rsq r1.w, r5.x
dp3 r5.x, r6.xyzz, r6.xyzz
dp3 r9.w, r9.wyzz, r2.xyzz
min r9.y, r7.w, c12.w                | rsq r1.x, r5.x
mul r9.x, r9.x, r6.w
mul r9.z, r5.w, r5.z
sge r7.w, r9.w, c4.x
add r9.y, c12.w, -r9.y

// Accumulate diffuse from all three lights and specular from the first two.
mul r3.xyz, r9.x, c7.xyzz
mul r7.xyz, r7.xyzz, r1.w
mul r5.yzw, r9.z, c9.yyzx
mul r6.xyz, r6.xyzz, r1.x
mul r9.w, r9.w, r7.w
mul r9.z, r9.y, r1.z
mul r3.xyz, r3.xyzz, r10.x
dp3 r4.x, r2.xyzz, r11.xyzz
dp3 r4.y, r2.xyzz, r7.xyzz
mul r7.xyz, r5.wyzz, r11.w
mov r11.z, c4.z                      | lit r1.z, r4.xyyz
dp3 r11.x, r2.xyzz, r10.wyzz
dp3 r11.y, r2.xyzz, r6.xyzz
mul r10.yzw, r9.w, c11.yyzx
mul r9.w, r9.z, r9.z
lit r11.z, r11.xyyz
add r3.xyz, r3.xyzz, r7.xyzz
mul r7.xyz, r10.wyzz, r9.w
mul r4.x, r1.z, c6.w
mul r11.x, r11.z, c6.w
add r3.xyz, r3.xyzz, r7.xyzz

// Project position while finishing the two colors. Preserve ambient alpha.
dph oPos.x@r11, r8.xywz, c0
dph oPos.y@r11, r8.xywz, c1
dph oPos.z@r11, r8.xywz, c2
dph oPos.w@r11, r8.xywz, c3
mul r4.x, r4.x, r10.x
mov r4.w+oD0.w, c5.w                 | rcc r1.x, r12.w
mul r8.x, r11.x, r11.w
mov r8.w, c5.w
add r3.xyz, c5.xyzz, r3.xyzz
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz
add oD1@r10, r4.xxxw, r8.xxxw
imov oD0.xyz@r10, r3
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
