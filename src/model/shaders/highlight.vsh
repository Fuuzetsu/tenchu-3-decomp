// Highlight pass. Keep the original UVs for the first texture.
add r11.xyz, c8.xyzz, -v0.xyzz
add r10.yzw, c10.yyzx, -v0.yyzx
dp3 r10.x, r11.xyzz, r11.xyzz        | rcp r1.y, c8.w
dp3 r11.w, r10.wyzz, r10.wyzz        | rcp r1.x, c10.w
mov r4.z, c4.z                       | rsq r1.z, r10.x
mov r8.z, c4.z                       | rsq r1.w, r11.w
mul r11.xyz, r11.xyzz, r1.z          | imov oT0, v2
mul r10.yzw, r10.yyzw, r1.w

// Include a third diffuse light and two specular half vectors.
add r9.xyz, c12.xyzz, -v0.xyzz
add r7.yzw, c6.yyzx, -v0.yyzx
dp3 r9.w, r9.xyzz, r9.xyzz
add r6.xzw, c6.yyzx, -v0.yyzx
rsq r8.w, r9.w
mul r10.x, r10.x, r1.z
dp3 r7.x, r7.wyzz, r7.wyzz           | rcp r1.z, c12.w
mul r11.w, r11.w, r1.w
dp3 r7.x, r6.wxzz, r6.wxzz           | rsq r1.w, r7.x
min r10.x, r10.x, c8.w
min r11.w, r11.w, c10.w
rsq r7.x, r7.x
add r10.x, c8.w, -r10.x
mul r7.yzw, r7.yyzw, r1.w
add r11.w, c10.w, -r11.w
mul r6.xyz, r6.wxzz, r7.x
dp3 r7.x, r11.xyzz, v1.xyzz
mul r10.x, r10.x, r1.y
add r7.yzw, r7.yyzw, r11.yyzx
dp3 r6.w, r10.wyzz, v1.xyzz
mul r11.w, r11.w, r1.x
add r6.xyz, r6.xyzz, r10.wyzz
mul r9.w, r9.w, r8.w
mul r9.xyz, r9.xyzz, r8.w
sge r8.w, r7.x, c4.x
mul r10.x, r10.x, r10.x
dp3 r5.w, r7.wyzz, r7.wyzz
sge r5.z, r6.w, c4.x
mul r11.w, r11.w, r11.w              | rsq r1.w, r5.w
dp3 r5.w, r6.xyzz, r6.xyzz
dp3 r9.x, r9.xyzz, v1.xyzz
min r9.y, r9.w, c12.w                | rsq r1.x, r5.w
mul r9.w, r7.x, r8.w
mul r9.z, r6.w, r5.z
sge r8.w, r9.x, c4.x
add r9.y, c12.w, -r9.y

// Apply the facing masks and distance falloff to the light colors.
mul r3.xyz, r9.w, c7.xyzz
mul r7.yzw, r7.yyzw, r1.w
mul r5.xzw, r9.z, c9.yyzx
mul r6.xzw, r6.yyzx, r1.x
mul r9.w, r9.x, r8.w
mul r9.z, r9.y, r1.z
mul r3.xyz, r3.xyzz, r10.x
dp3 r4.x, v1.xyzz, r11.xyzz
dp3 r4.y, v1.xyzz, r7.wyzz
mul r7.xyz, r5.wxzz, r11.w
dp3 r8.x, v1.xyzz, r10.wyzz          | lit r1.z, r4.xyyz
dp3 r8.y, v1.xyzz, r6.wxzz
mul r11.xyz, r9.w, c11.xyzz
mul r10.w, r9.z, r9.z
lit r8.z, r8.xyyz
add r3.xyz, r3.xyzz, r7.xyzz
mul r7.xyz, r11.xyzz, r10.w
mul r4.x, r1.z, c6.w
mul r8.x, r8.z, c6.w
add r3.xyz, r3.xyzz, r7.xyzz

// Project the unskinned position. Scroll the second texture by c17.
dph oPos.x@r11, v0, c0
dph oPos.y@r11, v0, c1
dph oPos.z@r11, v0, c2
dph oPos.w@r11, v0, c3
mul r4.x, r4.x, r10.x
mov r4.w+oD0.w, c5.w                 | rcc r1.x, r12.w
mul r8.x, r8.x, r11.w
mov r8.w, c5.w
add r3.xyz, c5.xyzz, r3.xyzz
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz
add oD1@r11, r4.xxxw, r8.xxxw
imov oD0.xyz@r10, r3
add oT1@r10, v2, c17
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
