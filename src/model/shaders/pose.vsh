// Test joint offsets x, w and y against the half-open interval in c16.xy.
sge r8.z, v3.x, c16.y
slt r8.w, v3.x, c16.x
sge r8.x, v3.w, c16.y
slt r8.y, v3.w, c16.x
add r8.w, r8.z, r8.w
sge r8.z, v3.y, c16.y
slt r11.w, v3.y, c16.x
add r8.x, r8.x, r8.y
slt r8.y, r8.w, c4.z                 | imov oT0, v2
add r8.w, r8.z, r11.w
slt r8.z, r8.x, c4.z
slt r8.x, r8.w, c4.z
add r8.y, r8.y, r8.z
rcp r10.y, c8.w
add r8.x, r8.y, r8.x
rcp r10.x, c10.w

// Normally weight x and y. Any offset in range forces the w joint alone.
slt r8.x, r8.x, c4.z
slt r8.y, r8.x, c4.z
mul r7.x, v3.x, r8.x                 | rcp r1.y, c12.w
mad r7.x, v3.w, r8.y, r7.x
mul r6.xy, v4.xyyy, r8.x
arl a0.x, r7.x
mad r6.x, c4.z, r8.y, r6.x
mov r11.z, c4.z

// Assemble the selected transform and apply it to position and normal.
mul r9, r6.x, c[a0.x+0]
mul r8, r6.x, c[a0.x+1]
mul r7, r6.x, c[a0.x+2]
arl a0.x, v3.y
mov r4.z, c4.z
mad r9, r6.y, c[a0.x+0], r9
mad r8, r6.y, c[a0.x+1], r8
mad r7, r6.y, c[a0.x+2], r7
dp4 r11.x, v0, r9
dp4 r11.y, v0, r8
dp4 r11.w, v0, r7
dp3 r2.x, v1.xyzz, r9.xyzz
dp3 r2.y, v1.xyzz, r8.xyzz
dp3 r2.z, v1.xyzz, r7.xyzz

// Measure the three light vectors and two eye vectors.
add r9.yzw, c8.yyzx, -r11.yywx
add r8.xzw, c10.yyzx, -r11.yywx
dp3 r10.w, r9.wyzz, r9.wyzz
dp3 r10.z, r8.wxzz, r8.wxzz
mov r7.z, c4.z                       | rsq r1.x, r10.w
mov r6.w+oD0.w, c5.w                 | rsq r1.z, r10.z
mul r9.xyz, r9.wyzz, r1.x
mul r8.yzw, r8.xxzw, r1.z
add r5.xzw, c12.yyzx, -r11.yywx
add r3.yzw, c6.yyzx, -r11.yywx
dp3 r9.w, r5.wxzz, r5.wxzz
add r0.xzw, c6.yyzx, -r11.yywx
dp3 r4.x, r2.xyzz, r9.xyzz
dp3 r7.x, r2.xyzz, r8.wyzz

// Project r11.xyw. The lighting work continues before the viewport transform.
dph oPos.x@r10, r11.xywz, c0
dph oPos.y@r10, r11.xywz, c1
dph oPos.z@r8, r11.xywz, c2
dph oPos.w@r8, r11.xywz, c3
mul r10.w, r10.w, r1.x               | rsq r1.w, r9.w
dp3 r11.w, r3.wyzz, r3.wyzz          | rcc r1.x, r12.w
mul r11.xyz, r5.wxzz, r1.w
mul r10.z, r10.z, r1.z
dp3 r11.w, r0.wxzz, r0.wxzz          | rsq r1.z, r11.w
min r10.w, r10.w, c8.w
min r10.z, r10.z, c10.w
rsq r11.w, r11.w
add r10.w, c8.w, -r10.w
mul r5.xzw, r3.yyzw, r1.z
add r10.z, c10.w, -r10.z
mul r3.yzw, r0.xxzw, r11.w
mul r10.y, r10.w, r10.y
add r5.xzw, r5.xxzw, r9.yyzx
mul r10.z, r10.z, r10.x
add r3.yzw, r3.yyzw, r8.yyzw
dp3 r10.w, r9.xyzz, r2.xyzz
mul r10.x, r10.y, r10.y
dp3 r9.x, r5.wxzz, r5.wxzz
dp3 r10.y, r8.wyzz, r2.xyzz
mul r10.z, r10.z, r10.z              | rsq r1.z, r9.x
dp3 r9.x, r3.wyzz, r3.wyzz
mul r11.w, r9.w, r1.w

// Reject back-facing lights, then combine diffuse and specular contributions.
sge r9.z, r10.w, c4.x                | rsq r1.w, r9.x
sge r9.x, r10.y, c4.x
dp3 r11.x, r11.xyzz, r2.xyzz
min r11.y, r11.w, c12.w
mul r9.w, r10.w, r9.z
mul r8.yzw, r5.xxzw, r1.z
mul r9.x, r10.y, r9.x
mul r5.xzw, r3.yyzw, r1.w
sge r9.z, r11.x, c4.x
add r10.y, c12.w, -r11.y
mul r3.xyz, r9.w, c7.xyzz
dp3 r4.y, r2.xyzz, r8.wyzz
mul r11.yzw, r9.x, c9.yyzx
dp3 r7.y, r2.xyzz, r5.wxzz           | lit r1.z, r4.xyyz
mul r9.w, r11.x, r9.z
mul r10.y, r10.y, r1.y
mul r3.xyz, r3.xyzz, r10.x
mul r11.yzw, r11.yyzw, r10.z
lit r8.z, r7.xyyz
mul r7.xyz, r9.w, c11.xyzz
mul r10.w, r10.y, r10.y
mul r4.x, r1.z, c6.w
mul r8.x, r8.z, c6.w
add r3.xyz, r3.xyzz, r11.wyzz
mul r7.xyz, r7.xyzz, r10.w
mul r6.y, r4.x, r10.x
mul r8.x, r8.x, r10.z
mov r8.w, c5.w
add r3.xyz, r3.xyzz, r7.xyzz
add r4.xw, r6.yyyw, r8.xxxw
add r3.xyz, c5.xyzz, r3.xyzz

// Write the two colors and the screen position.
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz
imov oD0.xyz@r10, r3
imov oD1@r10, r4.xxxw
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
