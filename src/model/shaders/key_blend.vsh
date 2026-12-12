// Blend two key meshes using c17.xy. Transform both with the first joint.
mov r6.z, c4.z
arl a0.x, v3.x                       | rcp r1.y, c8.w
mul r7, c17.x, v0
mad r7, c17.y, v5, r7
mul r9, r6.z, c[a0.x+0]
mul r10, r6.z, c[a0.x+1]
mul r11, r6.z, c[a0.x+2]
dp4 r8.x, r7, r9                     | rcp r1.x, c10.w
dp4 r8.y, r7, r10                    | rcp r1.z, c12.w
dp4 r8.w, r7, r11

// Interpolate normals, then prepare the light and eye vectors.
mul r7.yzw, c17.x, v1.yyzx
mad r7.yzw, c17.y, v6.yyzx, r7.yyzw
add r5.xzw, c8.yyzx, -r8.yywx
dp3 r2.x, r7.wyzz, r9.xyzz
dp3 r2.y, r7.wyzz, r10.xyzz
dp3 r2.z, r7.wyzz, r11.xyzz
add r11.xyz, c10.xyzz, -r8.xyww
dp3 r10.w, r5.wxzz, r5.wxzz
dp3 r10.x, r11.xyzz, r11.xyzz
mov r8.z, c4.z                       | rsq r1.w, r10.w
rsq r10.y, r10.x
mul r9.yzw, r5.xxzw, r1.w
mul r11.xyz, r11.xyzz, r10.y
add r7.xzw, c12.yyzx, -r8.yywx
add r5.yzw, c6.yyzx, -r8.yywx
dp3 r10.z, r7.wxzz, r7.wxzz
add r4.xzw, c6.yyzx, -r8.yywx
rsq r11.w, r10.z
mul r10.w, r10.w, r1.w
dp3 r9.x, r5.wyzz, r5.wyzz
mul r10.y, r10.x, r10.y
dp3 r9.x, r4.wxzz, r4.wxzz           | rsq r1.w, r9.x
min r10.x, r10.w, c8.w
min r10.y, r10.y, c10.w
rsq r9.x, r9.x
add r10.x, c8.w, -r10.x
mul r5.yzw, r5.yyzw, r1.w
add r10.y, c10.w, -r10.y
mul r4.xzw, r4.xxzw, r9.x
dp3 r10.w, r9.wyzz, r2.xyzz
mul r10.x, r10.x, r1.y
add r5.yzw, r5.yyzw, r9.yyzw

// Attenuate the three diffuse lights and the two specular terms.
dp3 r9.x, r11.xyzz, r2.xyzz
mul r10.y, r10.y, r1.x
add r4.xzw, r4.xxzw, r11.yyzx
mul r10.z, r10.z, r11.w
mul r7.yzw, r7.xxzw, r11.w
sge r11.w, r10.w, c4.x
mul r10.x, r10.x, r10.x
dp3 r7.x, r5.wyzz, r5.wyzz
sge r6.w, r9.x, c4.x
mul r10.y, r10.y, r10.y              | rsq r1.w, r7.x
dp3 r7.x, r4.wxzz, r4.wxzz
dp3 r7.w, r7.wyzz, r2.xyzz
min r10.z, r10.z, c12.w              | rsq r1.x, r7.x
mul r11.w, r10.w, r11.w
mul r9.x, r9.x, r6.w
sge r10.w, r7.w, c4.x
add r10.z, c12.w, -r10.z
mul r7.xyz, r11.w, c7.xyzz
mul r5.yzw, r5.yyzw, r1.w
mul r3.yzw, r9.x, c9.yyzx
mul r4.xzw, r4.xxzw, r1.x
mul r9.x, r7.w, r10.w
mul r10.z, r10.z, r1.z
mul r7.yzw, r7.yyzx, r10.x
dp3 r6.y, r2.xyzz, r9.wyzz
dp3 r6.x, r2.xyzz, r5.wyzz
mul r9.yzw, r3.yyzw, r10.y
mov r6.z, c4.z                       | lit r1.z, r6.yxxz
dp3 r6.w, r2.xyzz, r11.xyzz
dp3 r6.x, r2.xyzz, r4.wxzz
mul r11.xyz, r9.x, c11.xyzz
mul r10.w, r10.z, r10.z
lit r10.z, r6.wxxz
add r4.xyz, r7.wyzz, r9.wyzz
mul r7.xyz, r11.xyzz, r10.w
mul r5.x, r1.z, c6.w
mul r11.x, r10.z, c6.w
add r4.xyz, r4.xyzz, r7.xyzz

// Project the blended position and interpolate both sets of UVs.
dph oPos.x@r11, r8.xywz, c0
dph oPos.y@r11, r8.xywz, c1
dph oPos.z@r11, r8.xywz, c2
dph oPos.w@r11, r8.xywz, c3
mul r9, c17.x, v2
mul r5.x, r5.x, r10.x                | rcc r1.x, r12.w
mov r5.w+oD0.w, c5.w
mul r8.x, r11.x, r10.y
mov r8.w, c5.w
add r4.xyz, c5.xyzz, r4.xyzz
mul oPos.xyz@r11, r12.xyzz, c-38.xyzz
mad oT0@r11, c17.y, v7, r9
add oD1@r10, r5.xxxw, r8.xxxw
imov oD0.xyz@r10, r4
mad oPos.xyz@r11, r12.xyzz, r1.x, c-37.xyzz
