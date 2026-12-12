// Shadow volume. Skin the position and normal with the two weighted joints.
arl a0.x, v3.x
mov r11.z, c4.z
mul r9, v4.x, c[a0.x+0]
mul r10, v4.x, c[a0.x+1]
mul r8, v4.x, c[a0.x+2]
arl a0.x, v3.y
mad r9, v4.y, c[a0.x+0], r9
mad r10, v4.y, c[a0.x+1], r10
mad r8, v4.y, c[a0.x+2], r8
dp3 r2.x, v1.xyzz, r9.xyzz
dp3 r2.y, v1.xyzz, r10.xyzz
dp3 r2.z, v1.xyzz, r8.xyzz
dp4 r9.x, v0, r9

// Extrude along c5.xyz by the positive facing term times the reach in c4.w.
dp3 r9.w, r2.xyzz, -c5.xyzz
dp4 r9.y, v0, r10
sge r10.y, r9.w, c6.x
mul r9.w, r9.w, r10.y
mul r10.yzw, r9.w, c5.yyzx
dp4 r9.z, v0, r8
mul r10.yzw, r10.yyzw, c4.w
add r11.xyw, r9.xyyz, r10.wyyz

// Project the displaced vertex. This pass only needs position.
dph oPos.x@r10, r11.xywz, c0
dph oPos.y@r10, r11.xywz, c1
dph oPos.z@r9, r11.xywz, c2
dph oPos.w@r9, r11.xywz, c3
mul oPos.xyz@r10, r12.xyzz, c-38.xyzz
rcc r11.x, r12.w
mad oPos.xyz@r11, r12.xyzz, r11.x, c-37.xyzz
