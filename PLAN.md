# Recovery log

## Current status

The reviewed Xbox scope is complete. All 5,899 identified game functions
and 109 compiler-generated functions match. The two surveyed ranges have
no unclassified starts. The [project overview](README.md) gives the
verification commands, [source review](docs/HUMANISATION.md) records
the interpretations, and [boundaries](docs/BOUNDARIES.md) lists the
preserved and unreferenced regions. Earlier counts and outstanding work
below describe the project at the time of each entry.

## 2026-12-12 · Xbox build survey

* The supplied game partition has 738 files. Only the root `default.xbe`
  has an XBE or ELF signature. No PDB or MAP is present. Check archive and
  loader evidence when classifying data, including the language-specific
  `OVER*.BIN` files.
* The XBE header identifies `TenchuRFD.exe`, XDK libraries 1.0.5849 and
  18 sections. The embedded CodeView record names a Gamepad PDB. No
  debug definitions have been found. The retail build alone defines a match.
* In `.text`, 0x11000 through 0x3041e3 has 5,902 aligned EBP and 416
  aligned EBX frame starts. The next address is the first .XTLID function
  entry. This is a **provisional** region. Some wrappers and instantiated
  library functions within it will be excluded. Review later code separately,
  particularly the game initializers around 0x33ab00. Exclude named SDK
  sections, CRT, third-party libraries and data assets from game progress.
* A first compiler probe matched the instruction sequences for the drawing
  queue constructor and three-float vector constructor under MSVC 13.10.3077,
  /Od /arch:SSE /Gy. Resolve COFF relocations before crediting any function.
* Next recover and review the first drawing unit and vector routines,
  recording source ownership separately from preserved bytes. Verify the
  complete image on every increment.

## COFF build and drawing state

* 12 drawing queue methods and the generated global constructor call match
  (1,021 text bytes). The initializer at 0x33b230 calls 0x11000 on the
  0x24cf0-byte BSS object at 0x1bab148. Its next neighbor at 0x1bcfe38
  and initializer table slot at 0x434ca0 agree with this extent.
* The 0x90-byte drawing commands, 1,024-entry limit, three 266-entry arrays
  and scratch vertices are confirmed by the submit and flush paths.
  The 0x13170 insertion is stable at equal depth. The 0x13260 decoder
  includes a dead 32-bit shift by 32. Preserve it for this compiler.
  Local identifier spelling affects MSVC /Od stack order. Using the names
  a, b, c, d, fix places the five bytes at -1, -3, -5, -4 and -2.
* Treat the vector constructor and arithmetic used alongside D3DX-style
  math as potential SDK inlines. They served as compiler probes only.
  Exclude these from game counts pending boundary review.
* Next match flush (including its two jump tables), command construction
  and the packet API at 0x2aa430. Then extend boundary auditing and review.

## Drawing dispatch and packets

The first 25 functions, all 14 cursor calls at 0x2aa430 and the color swap
now match and have [source review](docs/HUMANISATION.md). Including the
global initializer the build covers 41 entries, 9,613 code/table bytes,
28 data bytes and 150,888 bytes of checked BSS. The state wrappers beginning
at 0x134f0 are library calls, outside the drawing recovery.

Next trace the overlay producer at 0x2b2190, its state, and the neighboring
screen effects. Audit candidate boundaries beyond frame recognition and
record library exclusions. Keep the match and review counts distinct.

## Screen effects

54 matching entries including one generated initializer. 13,682 bytes of
code and tables, 176 initialized data bytes and 150,908 BSS bytes checked.
The 53 game bodies have source review. The 0x2b17c0 stage switch, gamma
selection, fades and fog all match. Stage constants are numeric until a
level-name mapping is established from callers and resources.

Next follow the results helpers at 0x2b1390 through 0x2b17b5 into scoring,
item limits and inventory. The shared five-byte empty routine at 0x13c50
appears in multiple call contexts. Avoid crediting each use separately.

## Mission results

57 reviewed functions and one generated initializer match. The build
checks 14,734 code/table bytes, 416 data bytes and 151,500 BSS bytes.
The PS2 comparison corroborated the stats layout and exposed an Xbox
penalty. Keep its meaning open until the triggering event is identified.
Isolated checks now support units containing only data or BSS.

Next audit the unclassified text and recover inventory operations starting
at 0x2c0420. Check each recovered function's extent against the next
candidate, allowing for actual alignment bytes and switch tables.

## Text inventory

The two surveyed ranges are [0x11000, 0x3041e4) and [0x33aba0, 0x33b47b).
All 6,405 aligned starts have return sequences or switch tables, except
for the application loop at 0x302130. Its last branch targets 0x30218e.
788 functions have tables. The final byte of .text is padding.

The direct-call audit decodes all surveyed bodies. Of 48,872 direct calls,
2,718 target addresses outside these regions. The remaining calls reach
4,457 distinct candidates, all at the recognized starts. The nine inlines
at 0x134f0 through 0x139a0 forward render and texture state operations or
dispatch them to D3D. They are excluded. Check additional library
boundaries and the intervening .text ranges as recovery proceeds.

## Inventory

76 reviewed game functions and one generated initializer match. The build
checks 19,074 code/table bytes, 736 data bytes and 151,672 BSS bytes.
Continue through the three stage item callbacks at 0x21eb70, 0x21f620,
0x222580 and their default at 0x232440. The area checks and event data
are also used in the stage system. The item HUD starts near 0x2c0ef0.

## Stage area lookup and item actions

88 reviewed game functions and one generated initializer match. The build
checks 20,479 code/table bytes, 808 data bytes and 151,745 BSS bytes.
Map slots, player position and trigger definitions connect the item actions
to stage events. The header describes only the known prefixes of the player
and mission objects. Continue into stage setup and event dispatch. The
0x217860 group updates a table of 26 entries via 0x2121b0 and 0x212490.

## Stage lighting

101 reviewed game functions and one generated initializer match. The
build checks 22,253 code/table bytes, 49,136 data bytes and 156,877 BSS
bytes. The lighting presets alone cover 48,292 bytes. The volume query,
stage-dependent light choice and nearest two lights remain at 0x211e50,
0x211f30 and 0x212520. They call the shared four-component vector math
routines. Continue with these and the lighting group dispatchers.

## Shared vector and angle operations

126 reviewed game functions and one generated initializer match. The
build checks 23,807 code/table bytes, 49,152 data bytes and 156,877 BSS
bytes. The math functions serving the lighting queries are linked.
Keep the three likely math library forwarding entries external.

## Actor lighting

133 reviewed game functions and one generated initializer match. The
build checks 25,304 code/table bytes, 49,164 data bytes and 156,885 BSS
bytes. The callback pointer at 0x19d20f4 connects actor lighting to
eleven distinct implementations. The geometry functions at 0x219600
through 0x2199cc use four-corner patches and a plane height helper
at 0x213660.

## Alternate lighting

157 reviewed game functions and one generated initializer match. The
build checks 31,012 code/table bytes, 56,724 data bytes and 156,885 BSS
bytes. The lighting geometry, 104 patch records, three raised areas,
all 11 alternate lighting callbacks and their vector adapters now match.
Continue with projection at 0x987c0 and 0x99490, then the related matrix
and stage setup routines. Keep API implementations external.

## Matrix operations and projection

186 reviewed game functions and one generated initializer match. The build
checks 34,212 code/table bytes, 56,724 data bytes and 156,949 BSS bytes.
With MSVC 7.1, /Z7 reproduces the EBX frame for aligned locals in the
matrix helpers. Omitting it shortened the identity routine by nine bytes.
The linker ignores the extra COFF debug sections. All earlier functions
still match. Continue with the projected line clipper at 0x97dc0 and
the row operations immediately before it.

## Clipping, matrix inversion and orientation

211 reviewed game functions and two generated entries match. The build
checks 39,695 code/table bytes, 57,028 data bytes and 156,981 BSS bytes.
A compiler-generated array constructor iterator at 0x169c0 matches in
addition to the global initializer. The camera paths at 0x9bda0,
0x9c4f0 and 0x9c980 use the projection, bounds and inversion functions.

## Cameras and viewports

225 reviewed game functions and two generated entries match. The build
checks 45,997 code/table bytes, 57,116 data bytes and 159,801 BSS bytes.
The earlier stage parameters A and B now refer to the margins on camera
2, and the depth maximum is named for its use in projection. Continue
with camera controllers, scene tables and the two paths at 0x99b40
and 0x9b3b0.

## Camera playback and loading

261 reviewed game functions and two generated entries match. The build
checks 53,094 code/table bytes, 57,295 data bytes and 159,909 BSS bytes.
The independently stored HCM and CAM files corroborate both parsers.
Next match camera shake at 0x28df40 through 0x28e80f and collision
handling for the weighted shot selector at 0x99b40.

## 2026-12-13 · Camera shake, collision and tasks

286 reviewed game functions and two generated entries match. The build
checks 58,122 code/table bytes, 57,465 data bytes and 159,929 BSS bytes.
The shared collision and task prefixes now connect actors, cameras and
the scheduler. Trace the resource pool at 0x22560 and continue with shot
selection at 0x99b40.

## Resource memory

295 reviewed game functions and two generated entries match. The build
checks 59,661 code/table bytes, 57,465 data bytes and 17,043,673 BSS bytes.
The large BSS increase is the fixed resource buffer and its bookkeeping.
Follow the file queue at 0x24230, 0x57e50 and 0x5f070 to distinguish
the archive loader from the external platform APIs.

## File queue and resource wrappers

310 reviewed game functions and two generated entries match. The build
checks 63,458 code/table bytes, 57,985 data bytes and 17,047,865 BSS bytes.
A compiler ABI header models Xbox stack checks in the three path builders.
The 0x1f29xx group references the language-dependent OVER archives.
Trace their loader and check what they contain before classifying them.

## Archive compression and disc checks

313 reviewed game functions and two generated entries match. The build
checks 64,215 code/table bytes, 57,985 data bytes and 17,047,865 BSS bytes.
The disc test checks the camera index and the OVER archives. Continue with
resource tasks and the Game Over sprite and file tables.

## Game Over messages and resources

323 reviewed game functions and two generated entries match. The build
checks 66,396 code/table bytes, 61,440 data bytes and 17,047,869 BSS bytes.
The message layouts, archive descriptors, character selector, file task
and sprite setup are linked. Trace the saved inventory and the three
individual Game Over sequences.

## Saved progress and item selection

328 reviewed game functions and two generated entries match. The build
checks 67,111 code/table bytes, 63,350 data bytes and 17,050,913 BSS bytes.
New game data, live and retry progress, item menu links and inventory
persistence now match. Continue with volume and language settings and the
save task callbacks, keeping all platform operations external.

## Settings and game audio

403 reviewed game functions and two generated entries match. The build
checks 73,498 code/table bytes, 69,500 data bytes and 17,050,929 BSS bytes.
The sound bank and music tables connect the 48 slots and the stream to
the .con archives on disc. Verify those directories independently and
recover the container functions around 0x29a30 and 0x29df0. Preserve
the separation between game code and the external audio interfaces.

## Media containers

417 reviewed game functions and two generated entries match. The build
checks 76,281 code/table bytes, 69,500 data bytes and 17,050,929 BSS bytes.
The disc test now covers all six container indexes, 8,466 entries and
six sample transfers. Continue into t.con, the texture lookup and cache,
then return to the load/save tasks and Game Over sequences.

## Texture directories and stack checks

423 reviewed game functions and two generated entries match. The build
checks 78,248 code/table bytes, 69,502 data bytes and 17,050,929 BSS bytes.
The texture prefix lookup, grouped reads and the three resource path
builders match with compiler-generated /GS checks. Removed the last
inline assembly. Continue with the cache at 0x8ca750, the texture table
and the caller at 0x23760.

## Texture cache

434 reviewed game functions and four generated entries match. The build
checks 80,478 code/table bytes, 74,143 data bytes and 17,071,621 BSS bytes.
The loader, cache and 266 slots match. The startup map supports multiple
global objects. Follow slot 264 into the disc and controller warnings at
0x22850 through 0x2371f.

## Controller adapter and warnings

445 reviewed game functions and four generated entries match. The build
checks 85,301 code/table bytes, 74,491 data bytes and 17,071,681 BSS bytes.
The port adapter, warning layouts and expanding frame now match. Follow
the buttons through the polling state machine at 0x250c40 and the repeat
and vibration logic used by the menus.

## Controller polling and repeat

452 reviewed game functions and four generated entries match. The build
checks 89,245 code/table bytes, 74,503 data bytes and 17,072,173 BSS bytes.
Polling now connects to the task and camera controls. Trace the per-frame
update at 0x2515e0 and the 31 input sequences it reads via 0x251fd0.

## Button sequences and dispatch

455 reviewed game functions and four generated entries match. The build
checks 92,482 code/table bytes, 77,515 data bytes and 17,072,435 BSS bytes.
The input table, recognition and dispatch now match. Follow the timer,
debug font, pause menu and skill menu calls out of 0x2515e0.

## Frame timers and game modes

461 reviewed game functions and four generated entries match. The build
checks 92,845 code/table bytes, 77,515 data bytes and 17,072,469 BSS bytes.
Follow both font paths at 0xbf510 and the skill-menu strings at 0x2a4010.

## Font pages and text layout

485 reviewed game functions and four generated entries match. The build
checks 98,458 code/table bytes, 77,955 data bytes and 17,072,483 BSS bytes.
Use the recovered colored text functions for the pause and ability menus.

## Mission skills and ability menu

494 reviewed game functions and four generated entries match. The build
checks 101,356 code/table bytes, 78,391 data bytes and 17,072,519 BSS bytes.
The ability debug menu, stage order, skill masks and earned state match.
Trace the two tasks at 0x2a3ab0 through 0x2a4010 and their use of the
actor-suspension counter at 0xa6030.

## Actor suspension and stage tasks

507 reviewed game functions and four generated entries match. The build
checks 102,740 code/table bytes, 78,404 data bytes and 17,072,537 BSS bytes.
The stage cleanup flag and both task owners match. Follow the player
state checks, stage material maps and camera handoff at 0x295830.

## Actor status and positioning

533 reviewed game functions and four generated entries match. The build
checks 106,059 code/table bytes, 78,792 data bytes and 17,072,554 BSS bytes.
The player and stage status code now leads into the camera controller
at 0x294a10 and the character presets referenced from 0x4d8c54.

## Player camera presets and view boxes

541 reviewed game functions and four generated entries match. The build
checks 109,330 code/table bytes, 85,788 data bytes and 17,072,942 BSS bytes.
The mode changes and reset path match, along with the two-player view
boxes. Continue into the fixed camera regions at 0x293ea0 and 0x4d9228.

## Fixed cameras and region transitions

547 reviewed game functions and four generated entries match. The build
checks 114,052 code/table bytes, 87,416 data bytes and 17,072,944 BSS bytes.
The play camera dispatch and the five stages with region data match.
Continue with camera modes 9, 16 and 17 and their local pose transforms.

## Terrain sampling and camera clearance

561 reviewed game functions and four generated entries match. The build
checks 120,300 code/table bytes, 87,488 data bytes and 17,072,948 BSS bytes.
The pitch profiles, orbit transform, grid sampling and surface query now
match. The camera mode handlers share the pose transform at 0x28d660.

## Camera sway, tremor and vertical motion

564 reviewed game functions and four generated entries match. The build
checks 123,326 code/table bytes, 87,492 data bytes and 17,072,948 BSS bytes.
Trace the follow update at 0x292ae0 and special handling at 0x28f580.

## Follow camera and manual turning

565 reviewed game functions and four generated entries match. The build
checks 128,211 code/table bytes, 87,544 data bytes and 17,072,948 BSS bytes.
The 4,885-byte follow update matches. Complete the alternate views,
input and pose setup in the two remaining player camera functions.

## Manual views and Ninja Vision

567 reviewed game functions and four generated entries match. The build
checks 139,272 code/table bytes, 87,640 data bytes and 17,072,948 BSS bytes.
The player camera block matches. Complete shot selection and playback
at 0x99b40 using the HCM banks and the two-character anchor code.

## Weighted camera shots and motion paths

568 reviewed game functions and four generated entries match. The build
checks 144,093 code/table bytes, 87,696 data bytes and 17,072,949 BSS bytes.
The HCM update matches and disc checks exercise 639 weighted references.
Trace the JNT_S scene at 0x2a2e50, its three actor tasks and action table.

## Player camera subjects

577 reviewed game functions and four generated entries match. The build
checks 146,135 code/table bytes, 87,702 data bytes and 17,072,959 BSS bytes.
The player-to-camera interface matches. Follow SSPLY and JNT_S to
identify the scene actors' animation and camera callbacks.

## Player and scene actor lifetimes

595 reviewed game functions and four generated entries match. The build
checks 149,078 code/table bytes, 87,715 data bytes and 17,072,959 BSS bytes.
Recover the four triples of joint stealth kill actions identified in
Rikimaru's, Ayame's and Tesshu's action tables.

## Joint stealth kill choreography

614 reviewed game functions and four generated entries match. The build
checks 156,127 code/table bytes, 87,726 data bytes and 17,072,963 BSS bytes.
The complete 0x2a0db0–0x2a3aab group matches. Replace the host test's
animation stubs with the actor animation update and network state writes.

## Actor animation blending and shared motion

618 reviewed game functions and four generated entries match. The build
checks 157,818 code/table bytes, 87,726 data bytes and 17,073,710 BSS bytes.
Disc tests passed with the recovered stage actor block. Trace joint scene
selection, bank 92 and the old and new model animation loaders.

## Joint kill selection and sight lines

622 reviewed game functions and four generated entries match. The build
checks 160,254 code/table bytes, 90,850 data bytes and 17,073,714 BSS bytes.
Complete the ordinary stealth kill path reached if the partner is
unavailable, then the common frame event dispatcher.

## Stealth attack classification and rewards

635 reviewed game functions and four generated entries match. The build
checks 165,141 code/table bytes, 90,932 data bytes and 17,073,714 BSS bytes.
Recover gauge animation and skill acquisition, shared model channels
and frame events. Actor state names remain provisional outside these uses.

## Stealth gauge awards and fragments

660 reviewed game functions and four generated entries match. The build
checks 173,551 code/table bytes, 91,038 data bytes and 17,073,719 BSS bytes.
The complete award and deduction tasks match. Follow SSDemo through
its full-gauge sequence at 0x19d700 and the SSDmn task at 0x197fd0.

## Skill demonstration and reveal

675 reviewed game functions and four generated entries match. The build
checks 177,665 code/table bytes, 91,085 data bytes and 17,073,735 BSS bytes.
Follow the remaining effects through the two view command buffers,
including the draw callbacks stored in the buffers as pointers.

## Effect drawing and screen capture

732 game functions and four generated entries match after review. There
are 189,606 code/table bytes, 91,117 data bytes and 17,606,788 BSS bytes
verified. Fifteen additional graphics API helpers have been excluded.
Return to SSDmn and follow the remaining effects into the command queue.

## Skill demonstration geometry

752 reviewed functions and four generated entries match. The build
checks 200,762 code/table bytes, 91,221 data bytes and 17,606,788 BSS
bytes. Complete the orbiting symbols and fragments for the reveal.

## Orbiting symbols and reveal fragments

761 reviewed functions and four generated entries match. The build
checks 209,037 code/table bytes, 91,341 data bytes and 17,606,788 BSS
bytes. All SSDmn layers now run in the gauge harness. The disc checks
pass. Follow playFrameEvents into its actor, animation and audio paths.

## Frame scripts, footsteps and model channels

785 reviewed game functions and four generated entries match. The build
checks 215,277 code/table bytes, 94,549 data bytes and 17,606,788 BSS
bytes. Continue into channel resources, voice selection and effects.

## Model resources and channel binding

797 reviewed game functions and four generated entries match. The build
checks 217,643 code/table bytes, 98,347 data bytes and 17,635,900 BSS
bytes. Disc coverage now includes all model names and motion bank
directories. Continue with motion selection and model frame updates.

## Motion banks, pose updates and visibility

839 reviewed game functions and four generated entries match. The build
checks 228,808 code/table bytes, 98,691 data bytes and 17,636,057 BSS
bytes. The host and disc tests cover playback and the motion headers.
Continue into bone evaluation and model-specific adjustments.

## Motion keys and bone evaluation

853 reviewed game functions and four generated entries match. The build
checks 232,725 code/table bytes, 98,699 data bytes, 17,636,225 BSS bytes
and 252 bytes of generated exception code and metadata. Both playback
paths now evaluate bones. Follow the two pose adjustments that depend
on stage collision, then model allocation and actor appearance changes.

## Detached joints and floor collision

861 reviewed game functions and four generated entries match. The build
checks 236,707 code/table bytes, 98,771 data bytes, 17,636,225 BSS bytes
and 252 bytes of exception code and metadata. The motion harness runs
both special pose updates. Follow model allocation, the lifetime of the
joint array and actor appearance changes.

## Model instances and cloth

890 reviewed game functions and fourteen generated entries match.
The build checks 243,934 code/table bytes, 98,795 data bytes, 19,648,289
BSS bytes and 320 bytes of exception code and metadata. Follow the
model and motion file caches, mesh loading and draw submission.

## Model files and caches

914 reviewed game functions and 26 generated entries match. The build
checks 247,022 code/table bytes, 98,886 data bytes, 19,691,861 BSS bytes
and 320 bytes of exception code and metadata. Recover the incremental
mesh reader and compare its geometry and bone layouts to the disc files.

## Model mesh and texture uploads

919 reviewed game functions and 26 generated entries match. The build
checks 252,901 code/table bytes, 99,009 data bytes, 19,694,301 BSS bytes
and 320 bytes of exception code and metadata. All 82 S4 mesh files
and 69 V2 motion banks pass the disc comparisons. Follow model draw
submission, per-view processing and cloth motion.

## Model draw submission

933 reviewed game functions and 26 generated entries match. The build
checks 255,621 code/table bytes, 99,281 data bytes, 19,694,919 BSS bytes
and 320 bytes of exception code and metadata. Follow the per-view draw
loop, queued node types and cloth dynamics.

## Model frame and viewport passes

947 reviewed game functions and 26 generated entries match. The build
checks 260,755 code/table bytes, 99,289 data bytes, 19,695,613 BSS bytes
and 320 bytes of exception code and metadata. Single, split, host and
guest frame order pass the host checks. Follow the two rendering
paths for individual models and their lighting, materials and cloth.

## Legacy joints, stage effects and cloth wind

962 reviewed game functions and 26 generated entries match. The build
checks 265,874 code/table bytes, 101,170 data bytes, 19,695,621 BSS bytes
and 320 bytes of exception code and metadata. Follow per-model draw
selection, lighting, occlusion and the cloth simulation.

## Model lighting, detail and occlusion queries

985 reviewed game functions and 29 generated entries match. The build
checks 271,868 code/table bytes, 101,277 data bytes, 19,696,005 BSS bytes
and 320 bytes of exception code and metadata. The disc comparison now
includes 9,288 test draws. Follow actor mesh passes, the shadow volume,
and attachment simulation.

## Actor mesh and shadow passes

994 reviewed game functions and 29 generated entries match. The build
checks 278,905 code/table bytes, 101,290 data bytes, 19,696,049 BSS bytes
and 320 bytes of exception code and metadata. Follow the attachment
update, cloth solver, two-sided draws and stage rendering.

## Cloth movement, lighting and camouflage

1,011 reviewed game functions and 29 generated entries match. The build
checks 290,028 code/table bytes, 101,302 data bytes, 19,696,049 BSS bytes
and 320 bytes of exception code and metadata. Disc checks cover all
56 cloth grids. Continue with stage draw passes and the remaining
model resource helpers.

## Legacy archive and stage cloth

1,018 reviewed game functions and 33 generated entries match. The build
checks 292,711 code/table bytes, 114,836 data bytes, 19,956,106 BSS bytes
and 320 bytes of exception code and metadata. Continue through the
legacy mesh loader, instance cache, materials and stage geometry.

## Legacy model cache and rendering

1,040 reviewed game functions and 44 generated entries match. The build
checks 297,709 code/table bytes, 114,889 data bytes, 20,656,315 BSS bytes
and 380 bytes of exception code and metadata. The legacy disc comparison
covers all 562 nonempty meshes. Follow the remaining model helpers and
the stage geometry, drawing and deferred passes.

## Stage visibility and motion samples

1,045 reviewed game functions and 44 generated entries match. The build
checks 300,167 code/table bytes, 114,897 data bytes, 20,656,315 BSS bytes
and 380 bytes of exception code and metadata. Trace the stage geometry
archive, its upload phases and the immediate and deferred stage passes.

## Stage geometry and batched uploads

1,054 reviewed game functions and 47 generated entries match. The build
checks 303,664 code/table bytes, 114,955 data bytes, 20,657,010 BSS bytes
and 380 bytes of exception code and metadata. All 161 geometry entries
in g.con pass. Follow the immediate and deferred stage draw callbacks.

## Immediate and deferred stage rendering

1,056 reviewed game functions and 47 generated entries match. The build
checks 308,908 code/table bytes, 114,991 data bytes, 20,657,532 BSS bytes
and 632 bytes of exception code and metadata. Recover the model vertex
shader programs and the game-side shader creation routine.

## Model shader setup

1,057 reviewed game functions and 47 generated entries match. The build
checks 330,760 code/table bytes, 114,991 data bytes, 20,657,532 BSS bytes
and 632 bytes of exception code and metadata. All nine model shaders
assemble from source. Follow the remaining model callers around 0x2373e0
and the actor effects that use them.

## Legacy model ownership and animation pose fitting

1,064 reviewed game functions and 47 generated entries match. The build
checks 334,667 code/table bytes, 115,739 data bytes, 20,657,532 BSS bytes
and 632 bytes of exception code and metadata. Follow the remaining
projected mesh helper at 0x23a340 to its two task callbacks.

## Water grid, ripples and falling drops

1,090 reviewed game functions and 47 generated entries match. The build
checks 346,995 code/table bytes, 115,793 data bytes, 20,657,728 BSS bytes
and 632 bytes of exception code and metadata. Follow the controller
at 0x1f4090 to identify the splash commands and surrounding screen.

## Ayame Game Over scene and cherry blossoms

1,108 reviewed game functions and 47 generated entries match. The build
checks 360,073 code/table bytes, 122,590 data bytes, 20,657,740 BSS bytes
and 632 bytes of exception code and metadata. Follow the confirmation
window and the other two Game Over scenes.

## Pause menu, confirmation windows and checkpoint position

1,122 reviewed game functions and 47 generated entries match. The build
checks 366,866 code/table bytes, 122,964 data bytes, 20,657,792 BSS bytes
and 632 bytes of exception code and metadata. Trace the continue task
and player recovery through the checkpoint caller.

## Continue prompt, player recovery and contact lists

1,151 reviewed game functions and 47 generated entries match. The build
checks 372,651 code/table bytes, 123,005 data bytes, 20,658,004 BSS bytes
and 632 bytes of exception code and metadata. Recover the contact
scheduler and the full interaction pass at 0x1f8dd0.

## Frame contact detection and scheduler

1,157 reviewed game functions and 47 generated entries match. The build
checks 379,373 code/table bytes, 123,013 data bytes, 20,658,524 BSS bytes
and 632 bytes of exception code and metadata. Follow the stage line
test into the shared collision geometry.

## BOH collision archive and triangle geometry

1,179 reviewed game functions and 47 generated entries match. The build
checks 382,853 code/table bytes, 123,276 data bytes, 20,658,579 BSS bytes
and 632 bytes of exception code and metadata. Test the stage queries
against the recovered triangle records and optional tree.

## Stage traces, face selection and radius response

1,201 reviewed game functions and 47 generated entries match. The build
checks 400,114 code/table bytes, 123,276 data bytes, 20,658,631 BSS bytes
and 632 bytes of exception code and metadata. Follow the special group
flags and their task registrations at stage startup.

## Breakable objects, debris and bamboo

1,231 reviewed game functions and 47 generated entries match. The build
checks 415,073 code/table bytes, 125,627 data bytes, 20,676,235 BSS bytes
and 632 bytes of exception code and metadata. Follow the door groups
from 0x213050 into registration and search for the task managing them.

## Sliding doors and keys

1,253 reviewed game functions and 47 generated entries match. The build
checks 427,967 code/table bytes, 130,974 data bytes, 20,676,243 BSS bytes
and 632 bytes of exception code and metadata. Follow the stage setup
and resource callbacks for the models used by props and doors.

## Model requests and scene loader

1,269 reviewed game functions and 47 generated entries match. The build
checks 432,799 code/table bytes, 139,969 data bytes, 20,676,259 BSS bytes
and 632 bytes of exception code and metadata. Recover the individual
scene callbacks and verify per-stage loading, retries and release.

## Stage loaders and hanging props

1,304 reviewed game functions and 49 generated entries match. The build
checks 446,499 code/table bytes, 141,508 data bytes, 20,682,743 BSS bytes
and 632 bytes of exception code and metadata. Seven scene callback
pairs remain, including the common and multiplayer loads.

## Mission and multiplayer resources

1,323 reviewed game functions and 49 generated entries match. The build
checks 460,060 code/table bytes, 144,113 data bytes, 20,683,113 BSS bytes
and 632 bytes of exception code and metadata. Follow EN_SDATA.BIN
through its loader at 0x1d4ea0, route binding and actor creation.

## Enemy archive and route search

1,328 reviewed game functions and 49 generated entries match. The build
checks 461,427 code/table bytes, 145,001 data bytes, 20,683,149 BSS bytes
and 632 bytes of exception code and metadata. Recover built-in actor
placements, script tables and the ENE and EneMst task lifetimes.

## Enemy placement and patrol commands

1,348 reviewed game functions and 49 generated entries match. The build
checks 473,719 code/table bytes, 173,822 data bytes, 20,683,933 BSS bytes
and 632 bytes of exception code and metadata. Recover the ENE updates
and EneMst controller, then follow the patrol perception checks.

## Starting an enemy task

1,362 reviewed game functions and 49 generated entries match. The build
checks 480,190 code/table bytes, 173,854 data bytes, 20,683,937 BSS bytes
and 632 bytes of exception code and metadata. Follow the local and
remote actor update callbacks through the EneMst controller.

## Enemy updates and frame playback

1,390 reviewed game functions and 49 generated entries match. The build
checks 491,398 code/table bytes, 173,898 data bytes, 20,736,829 BSS bytes
and 632 bytes of exception code and metadata. Follow EneMst, its
shared alert state and its target and sight checks.

## Shared alert and defeat controller

1,396 reviewed game functions and 49 generated entries match. The build
checks 495,008 code/table bytes, 174,128 data bytes, 20,737,849 BSS bytes
and 632 bytes of exception code and metadata. Recover the sight,
light and target selection paths called by the local enemy update.

## Enemy sight and target selection

1,406 reviewed game functions and 49 generated entries match. The build
checks 499,415 code/table bytes, 174,144 data bytes, 20,737,869 BSS bytes
and 632 bytes of exception code and metadata. Follow the separate
stage collision tests used by patrol and visibility probes.

## Terrain line and sphere collision

1,409 reviewed game functions and 49 generated entries match. The build
checks 508,771 code/table bytes, 174,144 data bytes, 20,737,869 BSS bytes
and 632 bytes of exception code and metadata. Continue with the stage
area activation tests called from the enemy and stage update paths.

## Stage area activation and floor transitions

1,414 reviewed game functions and 49 generated entries match. The build
checks 512,103 code/table bytes, 174,328 data bytes, 20,737,881 BSS bytes
and 632 bytes of exception code and metadata. Follow the height and
area map resource tables and verify them against the Xbox stages.

## Stage map loading and selection

1,422 reviewed game functions and 49 generated entries match. The build
checks 513,502 code/table bytes, 176,749 data bytes, 20,737,929 BSS bytes
and 632 bytes of exception code and metadata. Follow the stage controller
and the eight slots used for neighboring area resources.

## Area geometry loading and transitions

1,449 reviewed game functions and 51 generated entries match. The build
checks 518,249 code/table bytes, 186,300 data bytes, 22,831,980 BSS bytes
and 632 bytes of exception code and metadata. Continue with stage
relocation, fade and resource lifetime around area transitions.

## Stage introductions and relocation

1,455 reviewed game functions and 51 generated entries match. The build
checks 519,987 code/table bytes, 188,288 data bytes, 22,832,001 BSS bytes
and 632 bytes of exception code and metadata. Follow the stage reset,
update and release paths and per-stage callback setup.

## Stage lifecycle and event state

1,472 reviewed game functions and 51 generated entries match. The build
checks 523,300 code/table bytes, 188,288 data bytes, 23,263,937 BSS bytes
and 632 bytes of exception code and metadata. Trace the event manager's
K2V scene and TCD caption tables, then follow per-stage setup.

## Mission events, scene files and captions

1,514 reviewed game functions and 51 generated entries match. The build
checks 531,415 code/table bytes, 195,985 data bytes, 23,264,073 BSS bytes
and 632 bytes of exception code and metadata. Continue with the scene
playback driver and stage-specific setup.

## Scene playback and sound banks

1,524 reviewed game functions and 51 generated entries match. The build
checks 537,040 code/table bytes, 196,767 data bytes, 23,264,144 BSS bytes
and 632 bytes of exception code and metadata. Follow the cut command
interpreter, choices, camera and light data.

## Flame tasks, event lights and heat shimmer

1,571 reviewed game functions and 51 generated entries match. The build
checks 562,888 code/table bytes, 196,841 data bytes, 23,266,330 BSS bytes
and 632 bytes of exception code and metadata. Trace the stage light
placements and their connection to area changes and stage startup.

## Area light selection and fixed scenes

1,586 reviewed game functions and 51 generated entries match. The build
checks 566,119 code/table bytes, 199,331 data bytes, 23,266,582 BSS bytes
and 632 bytes of exception code and metadata. Continue with the mission
area callbacks and stage-specific startup.

## Mission loaders, fall zones and event gates

1,615 reviewed game functions and 51 generated entries match. The build
checks 571,289 code/table bytes, 199,572 data bytes, 23,266,592 BSS bytes
and 632 bytes of exception code and metadata. Trace the remaining stage
startup callbacks, stage props and per-frame area updates.

## Mission effect startup, fixed flames and moon rendering

1,657 reviewed game functions and 51 generated entries match. The build
checks 578,243 code/table bytes, 211,369 data bytes, 23,266,618 BSS bytes
and 632 bytes of exception code and metadata. Follow the remaining
seven stage starts and scripted effects.

## Multi-step startup and animated scenery

1,683 reviewed game functions and 51 generated entries match. The build
checks 584,043 code/table bytes, 212,113 data bytes, 23,266,682 BSS bytes
and 632 bytes of exception code and metadata. Follow the area updates
from stage startup through room changes, view selection and lighting.

## Extra missions and bonus transitions

1,698 reviewed game functions and 51 generated entries match. The build
checks 589,128 code/table bytes, 212,465 data bytes, 23,266,682 BSS bytes
and 632 bytes of exception code and metadata. Follow stage 0 through 9
area updates, including their transition gates and mesh sorting.

## Mission alignment boxes and garden areas

1,708 reviewed game functions and 51 generated entries match. The build
checks 593,195 code/table bytes, 213,841 data bytes, 23,266,690 BSS bytes
and 632 bytes of exception code and metadata. Trace the late mission
area and event transitions and follow the remaining draw masks.

## Late mission entrances and stage 9 scene swap

1,717 reviewed game functions and 51 generated entries match. The build
checks 596,258 code/table bytes, 214,145 data bytes, 23,266,691 BSS bytes
and 632 bytes of exception code and metadata. Trace the height gates,
transitions and moving scenery on stages 6 and 7.

## Stage 6 and 7 floors, area transitions and triggers

1,727 reviewed game functions and 51 generated entries match. The build
checks 600,188 code/table bytes, 214,601 data bytes, 23,266,691 BSS bytes
and 632 bytes of exception code and metadata. Follow the first four
missions and the relocation of nearby enemies.

## Early mission rooms and pursuing enemies

1,735 reviewed game functions and 51 generated entries match. The build
checks 603,528 code/table bytes, 215,289 data bytes, 23,266,691 BSS bytes
and 632 bytes of exception code and metadata. Trace stage 0 and 3
area callbacks and the thunder effect used by the storm scene.

## Stage 0 mesh and height swaps

1,741 reviewed game functions and 51 generated entries match. The build
checks 605,357 code/table bytes, 215,309 data bytes, 23,266,692 BSS bytes
and 632 bytes of exception code and metadata. Trace stage 3 area
changes and the scene tasks behind the weather effects.

## Stage 3 areas, view regions and binding changes

1,746 reviewed game functions and 51 generated entries match. The build
checks 608,763 code/table bytes, 215,857 data bytes, 23,266,692 BSS bytes
and 632 bytes of exception code and metadata. All mission area update
callbacks now match. Trace the storm mesh switch through the thunder
task and its render packets.

## Thunder and lightning

1,753 reviewed game functions and 51 generated entries match. The build
checks 614,241 code/table bytes, 215,929 data bytes, 23,266,696 BSS bytes
and 632 bytes of exception code and metadata. Follow the Rains task
through its particle updates and draw calls.

## Stage rain and weather regions

1,773 reviewed game functions and 51 generated entries match. The build
checks 627,060 code/table bytes, 216,163 data bytes, 23,266,696 BSS bytes
and 632 bytes of exception code and metadata. Trace the sky dome and
its stage-specific presets.

## Sky domes and landscape selection

1,796 reviewed game functions and 51 generated entries match. The build
checks 637,430 code/table bytes, 219,578 data bytes, 23,327,892 BSS bytes
and 632 bytes of exception code and metadata. Follow the dome buffers
and landscape presets through the render passes and split views.

## Sky and landscape drawing

1,802 reviewed game functions and 51 generated entries match. The build
checks 642,798 code/table bytes, 220,106 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Trace the smaller rains
task attached to enemy models and scenery.

## Rain on models

1,806 reviewed game functions and 51 generated entries match. The build
checks 645,812 code/table bytes, 220,264 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Trace the airborne
effects attached to actors and placed by stage startup.

## Flies, moths, fireflies, bats and mosquitoes

1,829 reviewed game functions and 51 generated entries match. The build
checks 660,026 code/table bytes, 221,044 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Follow the separate
stage 30 FF2_M particle manager and its five phases.

## Stage 30 firefly groups

1,836 reviewed game functions and 51 generated entries match. The build
checks 664,609 code/table bytes, 221,926 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Follow the model-based
breath and bubble effects from the enemy startup calls.

## Breath, water regions and foot splashes

1,847 reviewed game functions and 51 generated entries match. The build
checks 673,196 code/table bytes, 222,320 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Follow the two stage
ripple variants that also consult the water region query.

## Stage ripples and spray

1,867 reviewed game functions and 51 generated entries match. The build
checks 686,476 code/table bytes, 222,393 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Follow the animation
frame dispatcher that selects ripple, spray and model effects.

## Actor voices, frame effects and snow

1,889 reviewed game functions and 51 generated entries match. The build
checks 694,802 code/table bytes, 222,499 data bytes, 23,328,296 BSS bytes
and 632 bytes of exception code and metadata. Follow the ground dust,
colored dust and spark tasks called by frame effects.

## Ground dust, sparks and recorded effects

1,910 reviewed game functions and 51 generated entries match. The build
checks 702,914 code/table bytes, 222,525 data bytes, 23,329,848 BSS bytes
and 632 bytes of exception code and metadata. Follow item visibility,
frame packing and remote playback for the four recording lists.

## Recording and replaying item and effect frames

1,923 reviewed game functions and 51 generated entries match. The build
checks 706,392 code/table bytes, 222,533 data bytes, 23,382,789 BSS bytes
and 632 bytes of exception code and metadata. Recover the game effect
dispatcher fed by the two recorded streams.

## Recorded effect dispatch

1,924 reviewed game functions and 51 generated entries match. The build
checks 709,982 code/table bytes, 222,537 data bytes, 23,383,301 BSS bytes
and 632 bytes of exception code and metadata. Follow the corresponding
task constructors and the effect records they write on the host.

## Burning manager and joint flames

1,939 reviewed game functions and 51 generated entries match. The build
checks 718,022 code/table bytes, 222,609 data bytes, 23,383,305 BSS bytes
and 632 bytes of exception code and metadata. Follow the paper charm
task launched with KWarp and its terrain alignment helpers.

## Falling paper charm and surface alignment

1,947 reviewed game functions and 51 generated entries match. The build
checks 724,127 code/table bytes, 222,635 data bytes, 23,383,305 BSS bytes
and 632 bytes of exception code and metadata. Follow the charge, dash
and paired skill effects in the recorded effect dispatch.

## Skill charge, prayer glyphs and dash

1,969 reviewed game functions and 51 generated entries match. The build
checks 734,501 code/table bytes, 222,719 data bytes, 23,383,305 BSS bytes
and 632 bytes of exception code and metadata. Follow the Wrath of Heaven
task and smoke companion immediately after the skill effects.

## Wrath of Heaven visual effects

1,996 reviewed game functions and 51 generated entries match. The build
checks 754,098 code/table bytes, 222,771 data bytes, 23,383,307 BSS bytes
and 632 bytes of exception code and metadata. Follow the XRay task,
its seven layouts and the overlay triggered by animation events.

## XRay animation overlay

2,013 reviewed game functions and 51 generated entries match. The build
checks 765,490 code/table bytes, 222,996 data bytes, 23,383,315 BSS bytes
and 632 bytes of exception code and metadata. Follow the regional death
effect and its stage-surface queries through the recorded effect path.

## Ground probes and death marks

2,024 reviewed game functions and 51 generated entries match. The build
checks 770,891 code/table bytes, 223,006 data bytes, 23,383,315 BSS bytes
and 632 bytes of exception code and metadata. Continue into the two
joint-driven cut effects and their shared contact marks.

## Cut spray, streams and surface marks

2,042 reviewed game functions and 51 generated entries match. The build
checks 784,693 code/table bytes, 223,218 data bytes, 23,383,319 BSS bytes
and 632 bytes of exception code and metadata. Follow the Bleed effect
through the two event callers and its cut-dependent lifetime.

## Joint bleeding and cut timing

2,052 reviewed game functions and 51 generated entries match. The build
checks 790,678 code/table bytes, 223,232 data bytes, 23,383,319 BSS bytes
and 632 bytes of exception code and metadata. The Aura2 task creates
Bleed on a random joint. Follow this and the related enemy aura tasks.

## Second aura, capture shimmer and colored breath

2,066 reviewed game functions and 51 generated entries match. The build
checks 799,651 code/table bytes, 223,294 data bytes, 23,383,319 BSS bytes
and 632 bytes of exception code and metadata. Follow the primary aura's
two joint particle arrays, secondary layers and three color presets.

## Colored enemy aura and arc lighting

2,082 reviewed game functions and 51 generated entries match. The build
checks 810,394 code/table bytes, 223,299 data bytes, 23,383,319 BSS bytes
and 632 bytes of exception code and metadata. Follow the poem overlay
and its frame event into the remaining cut-specific effects.

## Poem reveal and fade

2,086 reviewed game functions and 51 generated entries match. The build
checks 814,078 code/table bytes, 223,336 data bytes, 23,383,319 BSS bytes
and 632 bytes of exception code and metadata. Next trace the actions
triggered by the per-stage cutscene callbacks.

## Mission cutscene effects

2,098 reviewed game functions and 51 generated entries match. The build
checks 828,566 code/table bytes, 223,944 data bytes, 23,383,323 BSS bytes
and 632 bytes of exception code and metadata. Follow LifeC and Mystic
from the cut callbacks into particle updates and rendering.

## LifeC and Mystic particles

2,115 reviewed game functions and 51 generated entries match. The build
checks 837,548 code/table bytes, 223,961 data bytes, 23,383,323 BSS bytes
and 632 bytes of exception code and metadata. Next follow the two Hya
effects and the six appearances requested from mission cuts.

## Hya sprays and stage 5 appearances

2,136 reviewed game functions and 51 generated entries match. The build
checks 846,452 code/table bytes, 224,100 data bytes, 23,383,323 BSS bytes
and 632 bytes of exception code and metadata. Continue with the GCircle
and TRmir tasks and stage 8 fire burst scatter.

## Ground circle and mirror capture

2,149 reviewed game functions and 51 generated entries match. The build
checks 851,473 code/table bytes, 224,122 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Follow the live and
recorded constructors for the nine explosion layers.

## Live and recorded explosions

2,178 reviewed game functions and 51 generated entries match. The build
checks 870,109 code/table bytes, 224,336 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Continue through the
neighboring effects and the fire bursts used by the stage 8 cut.

## Smoke ball and fuse tracking

2,190 reviewed game functions and 51 generated entries match. The build
checks 877,703 code/table bytes, 224,362 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Follow recorded effects
27 and 28 into the four-color bursts and attached auras.

## SINM bursts, power auras and change clouds

2,217 reviewed game functions and 51 generated entries match. The build
checks 899,553 code/table bytes, 224,447 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Recover the four layers
of effect 29 and reconnect the fire burst path to stage 8.

## Stage 8 fire burst and recorded effect 29

2,230 reviewed game functions and 51 generated entries match. The build
checks 913,804 code/table bytes, 224,480 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Follow the nearby fireA
children back into the model effect controller.

## FireA children and cutscene flash

2,250 reviewed game functions and 51 generated entries match. The build
checks 924,335 code/table bytes, 224,486 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Follow Karyu and its four
layers between the cutscene flash and gauge routines.

## Karyu fire and smoke

2,265 reviewed game functions and 51 generated entries match. The build
checks 937,586 code/table bytes, 224,500 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Close the SSgau display
gap between the matched gauge fragments and skill demonstration.

## Persistent stealth gauge

2,270 reviewed game functions and 51 generated entries match. The build
checks 939,285 code/table bytes, 224,506 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Trace the skull effect
and the other cutscene tasks between the cues and explosion effects.

## Skull aura and capture detail

2,277 reviewed game functions and 51 generated entries match. The build
checks 943,325 code/table bytes, 224,535 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Follow the HeadA layers
and their Sphe2 child through the enemy effect dispatch.

## Head aura and spherical glow

2,290 reviewed game functions and 51 generated entries match. The build
checks 951,992 code/table bytes, 224,547 data bytes, 23,383,339 BSS bytes
and 632 bytes of exception code and metadata. Trace the five-slot MFman
manager and the actor action that emits its joint effect.

## Fire breath and moving contacts

2,305 reviewed game functions and 51 generated entries match. The build
checks 957,674 code/table bytes, 224,559 data bytes, 23,383,343 BSS bytes
and 632 bytes of exception code and metadata. Follow the neighboring
GeroA effect, its moving contact and the two splash layers.

## Gero spray, trails and ground marks

2,328 reviewed game functions and 51 generated entries match. The build
checks 970,422 code/table bytes, 224,794 data bytes, 23,383,347 BSS bytes
and 632 bytes of exception code and metadata. Follow the shared contact
counter to the item scheduler, slot pool and shadow queue.

## World item pool, timers and shadows

2,348 reviewed game functions and 51 generated entries match. The build
checks 976,339 code/table bytes, 224,814 data bytes, 23,383,351 BSS bytes
and 632 bytes of exception code and metadata. Follow active item
callbacks through attachment, model setup, registration and release.

## World item lifetime, enemy attention and visibility

2,378 reviewed functions and 51 generated entries match. The build
checks 980,620 code/table bytes, 224,826 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
the 60 item definitions, spawn callbacks, model and aim selection.

## Item definitions, spawn modes and pinwheel attachments

2,394 reviewed game functions and 51 generated entries match. The
verified totals are 984,352 code/table bytes, 226,046 data bytes,
23,383,595 BSS bytes and 632 bytes of exception code and metadata.
Follow the action arrays through release, aiming, contact and landing.

## Item aiming, surface contacts and terrain sweeps

2,408 reviewed game functions and 51 generated entries match. Verified
totals are 992,732 code/table bytes, 226,050 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue from the
shared held, thrown, dropped and settled actions in the item tables.

## Held items, airborne actions and timed effects

2,437 reviewed functions and 51 generated entries match. The build
checks 1,004,752 code/table bytes, 226,082 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Recover the
remaining category-specific actions and their effect callbacks.

## Item arcs, flash visibility and actor hit attribution

2,448 reviewed functions and 51 generated entries match. The build
checks 1,014,497 code/table bytes, 226,094 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
the remaining item callbacks and actor contact rules.

## Bait, dog whistle and caltrop groups

2,461 reviewed functions and 51 generated entries match. The build
checks 1,024,128 code/table bytes, 226,110 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with the
ground placement traces and shared item collection paths.

## Item placement, collection and contact rules

2,480 reviewed functions and 51 generated entries match. The build
checks 1,030,157 code/table bytes, 226,122 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Recover the
remaining ground actions and the effects they schedule.

## Ground devices and firework effects

2,495 reviewed functions and 51 generated entries match. The build
checks 1,046,977 code/table bytes, 226,199 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Trace the other
users of the shared effect data and the remaining item callbacks.

## Recorded sparks and motion trails

2,501 reviewed functions and 51 generated entries match. The build
checks 1,053,507 code/table bytes, 226,948 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
the item callbacks that sample the motion trails.

## Potion bounces and projectile callbacks

2,528 reviewed functions and 51 generated entries match. The build
checks 1,067,430 code/table bytes, 226,976 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
pinwheels, spread shots and revival items, then the hook actions.

## Pinwheel attachment and revival timing

2,538 reviewed functions and 51 generated entries match. The build
checks 1,072,466 code/table bytes, 226,984 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. The remaining
item table callbacks are spread shots, the hook and the iron spike.

## Eight-part spread shot

2,545 reviewed functions and 51 generated entries match. The build
checks 1,075,155 code/table bytes, 227,000 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
the hook, iron spike and their cable rendering and contact helpers.

## Retrieving hook and iron spike

2,558 reviewed functions and 51 generated entries match. The build
checks 1,081,593 code/table bytes, 227,012 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. All 56 distinct
item table callbacks have matching source. Continue with KUMIHIMO
and the independent grappling hook and targeting tasks.

## Kumihimo, actor drops and damage credit

2,572 reviewed functions and 51 generated entries match. The build
checks 1,087,632 code/table bytes, 227,253 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. The Xbox disc
checks passed again after the item callbacks. Continue with grapple
targeting, travel, attachment and the remaining stage markers.

## Grapple targeting, cable geometry and aiming marker

2,595 reviewed functions and 51 generated entries match. The build
checks 1,095,326 code/table bytes, 227,257 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Fifteen entries
remain between the item manager and the end of the revival routines,
including stage pickups, equipment and independent attack effects.

## Stage pickups, bundle layouts and equipment

2,604 reviewed functions and 51 generated entries match. The build
checks 1,100,329 code/table bytes, 244,915 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Six routines
remain in the item range, covering the contact bodies for Karyu,
Kekkai and a ranged effect.

## Karyu, Kekkai and ranged effect contacts

2,610 reviewed functions and 51 generated entries match. The build
checks 1,103,424 code/table bytes, 244,915 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. All 241 surveyed
entries from 00273250 to 0028d080 are reviewed. Continue with the
Kekkai task and its three render passes.

## Kekkai barrier and central spiral

2,616 reviewed functions and 51 generated entries match. The build
checks 1,119,222 code/table bytes, 244,954 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue with
the actor actions for aiming, casting and recovering the hook.

## Actor aim, hook casts and grapple movement

2,641 reviewed functions and 51 generated entries match. The build
checks 1,129,150 code/table bytes, 245,070 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Follow the
grapple landing path into the actor's ledge tests.

## Ledge selection, terrain edges and clearance

2,652 reviewed functions and 51 generated entries match. The build
checks 1,138,116 code/table bytes, 245,082 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue through
lateral ledge movement, corner traversal and the climb decision.

## Hanging, lateral movement and climbing

2,660 reviewed functions and 51 generated entries match. The build
checks 1,146,732 code/table bytes, 245,170 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Follow action 28
through aerial movement, landing and its attack transitions.

## Falling, landing and Wall Kick

2,675 reviewed functions and 51 generated entries match. The build
checks 1,153,317 code/table bytes, 245,306 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue through
the movement dispatchers and the contacts that set the landing flag.

## Floor following, landing contact and ceiling response

2,683 reviewed functions and 51 generated entries match. The build
checks 1,158,645 code/table bytes, 245,318 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Next follow the
horizontal probes, contact normals and retained motion on both axes.

## Horizontal sweeps and wall contacts

2,694 reviewed functions and 51 generated entries match. The build
checks 1,169,753 code/table bytes, 245,318 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue through
movement accumulation, paired actors and special collision paths.

## Movement carry, cautious steps and paired actors

2,706 reviewed functions and 51 generated entries match. The build
checks 1,183,542 code/table bytes, 245,318 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Next follow wall
attachment and movement through the side and corner probes.

## Wall probing, alignment and attachment

2,716 reviewed functions and 51 generated entries match. The build
checks 1,193,230 code/table bytes, 245,338 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Follow action 63
through sideways movement, camera changes and release.

## Wall actions, camouflage and directional jumps

2,728 reviewed functions and 51 generated entries match. The build
checks 1,203,676 code/table bytes, 246,154 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Follow item use
from the wall and the other player actions to the loadout dispatcher.

## Inventory dispatch and throws from cover

2,740 reviewed functions and 51 generated entries match. The build
checks 1,208,294 code/table bytes, 246,262 data bytes, 23,383,595 BSS
bytes and 632 bytes of exception code and metadata. Continue through
the action 90 handlers, then use the complete callback table in tests.

## Consumables, placed items and health notices

2,758 reviewed functions and 51 generated entries match. The build
checks 1,213,918 code/table bytes, 246,334 data bytes, 23,385,999 BSS
bytes and 632 bytes of exception code and metadata. Follow pending
health notices through the per-screen lists, bars and digits.

## Health bars, damage trails and collected funds

2,764 reviewed functions and 51 generated entries match. The build
checks 1,218,345 code/table bytes, 246,670 data bytes, 23,385,999 BSS
bytes and 632 bytes of exception code and metadata. Continue with
aimed items and the remaining action 90 callbacks.

## Aimed throws, spread shots, darts and fire arrows

2,780 reviewed functions and 51 generated entries match. The build
checks 1,227,701 code/table bytes, 246,902 data bytes, 23,385,999 BSS
bytes and 632 bytes of exception code and metadata. Four distinct
callbacks remain to link the full item dispatch table in host tests.

## Disguises, Karyu and camouflage scrolls

2,787 reviewed functions and 51 generated entries match. The build
checks 1,230,223 code/table bytes, 247,689 data bytes, 23,385,999 BSS
bytes and 632 bytes of exception code and metadata. Follow the revival
item through its placement search and return to the player scheduler.

## Revival, placement searches and the complete item dispatcher

2,798 reviewed functions and 51 generated entries match. The build
checks 1,234,746 code/table bytes, 247,697 data bytes, 23,385,999 BSS
bytes and 632 bytes of exception code and metadata. The Xbox disc
checks pass. Continue with action 84 and its animation and blend tables.

## Actor animation and blend profiles

All 68 animation and 65 blend lists and the four equipment pointer
tables match, adding 119,040 bytes. The build checks 366,737 data
bytes. The count remains 2,798 reviewed and 51 generated functions.

## Equipment attachment tasks

Twelve functions match for model creation, reuse, update, redraw and
retirement, including remote and empty-hand variants. There are 2,810
reviewed and 51 generated functions. The trail and attack routines
called by the task still need recovery.

## Actor command histories

Seven functions match for digital and analogue commands, camera-relative
directions, and selection of actions including Ninja Mind Control.
The totals are 2,817 reviewed and 51 generated functions.

## Equipment changes and timed particles

All ten equipment codes now reach recovered action 84 handlers. The
two bow paths, delayed restoration, health costs and Puppet tasks add
16 functions. There are 2,833 reviewed and 51 generated functions.

## Equipment ribbons and droplets

Fourteen functions match for the spline evaluator, solid and capture
strips, droplets and eTuba sparks. The total is 2,847 reviewed and
51 generated functions.

## Attachment contact bounds and remote draws

Eight more functions match for contact bounds, model transforms and
the remote drawing queue. The totals are 2,855 reviewed and 51 generated
functions.

## Airborne model effects

Nine functions match for ordinary and fire arrows, collision traces,
embedding and removal. There are 2,864 reviewed and 51 generated
functions.

## Stage player and session frames

The player update and redraw tasks now match along with input recording,
playback, session packet sizing, menu signals and update timing. The 36
functions bring the totals to 2,900 reviewed and 51 generated functions.

## Character contact, targeting and grab selection

Twenty more functions match for contact priority and movement, lock-on,
clashes, standing grabs and selection of fallen actors. The totals are
2,920 reviewed and 51 generated functions.

## Dragging and blade clash actions

Eight functions and three frame event lists match for actions 74, 100
and 101, including the TubChk effect lifetime and the return from a
drop. The totals are 2,928 reviewed and 51 generated functions.

## Character grab actions

Thirteen functions and six event lists match for all three playable
characters, including throws, interrupted holds and landing recovery.
The totals are 2,941 reviewed and 51 generated functions.

## Knockdown and recovery

Eight functions and four frame event lists match for knockdown,
get-up targeting, retaliation and the transition to action 24. The
totals are 2,949 reviewed and 51 generated functions.

## Hit reactions and Ukemi

Nineteen functions match for impact presentation, standing and prone
hits and both Ukemi actions. The totals are 2,968 reviewed and 51
generated functions.

## Airborne hit reactions and lost items

Nine functions match for three launches, two landings, motion
alignment, gravity and the dropItm task. The totals are 2,977
reviewed and 51 generated functions.

## Knockback and repeat hits

Twelve functions match for action 75, including four distinct landing
callbacks. The totals are 2,989 reviewed and 51 generated functions.

## Hook pulls and wall impacts

Seven functions and two frame event lists match for actions 79 and
81, including movement, wall alignment and landing. The totals are
2,996 reviewed and 51 generated functions.

## Wire impact clouds

Six functions match for both EFwire and EFwrb and the shared renderer.
The totals are 3,002 reviewed and 51 generated functions.

## Fire arrow hit and attached effects

Nine functions match for action 83, its controller and both particle
layers. The totals are 3,011 reviewed and 51 generated functions.

## Traps, barriers and timed damage

Six functions match for the effect selector and actions 68, 69, 89,
91 and 92. The totals are 3,017 reviewed and 51 generated functions.

## Guard impact, breaks and parries

Seven functions match for guard selection, deflection and four
actions. The totals are 3,024 reviewed and 51 generated functions.

## Item and hazard hit dispatch

Five functions match for special contact dispatch and item resistance.
The totals are 3,029 reviewed and 51 generated functions.

## Model-specific damage reactions

Thirteen functions match for player, enemy and model damage selection,
including short recoil and guard timing. The totals are 3,042 reviewed
and 51 generated functions.

## Actor damage dispatcher

The 4,504-byte checkActorDamage matches with its switch table.
The totals are 3,043 reviewed and 51 generated functions.

## Enemy paired scenes

Four functions and two event lists match for paired scene selection,
temporary actors and player damage. The totals are 3,047 reviewed and
51 generated functions.

## Paired scene roles

Three actions match for the lead, helper and victim. The totals are
3,050 reviewed and 51 generated functions.

## Kagura and wolf scene effects

Five functions match for shot 41 including the mist, glow and
ground mark. The totals are 3,055 reviewed and 51 generated functions.

## Player joint scene overlay

Five functions match for particle motion, split-screen clipping and
the scrolling overlay. The totals are 3,060 reviewed and 51 generated
functions.

## Directional lens flares

Thirteen functions and eleven presets match for shared flare drawing
and the four ending tasks. The totals are 3,073 reviewed and 51
generated functions.

## Stage 26 sun flare

Four functions and the 11 sun layers match. The totals are 3,077
reviewed and 51 generated functions.

## Fixed spheres and cutscene discharge

Fifteen functions match for fixed sphere drawing, cutscene controls,
the eye flare and discharge. The totals are 3,092 reviewed and 51
generated functions.

## Electrical damage and cutscene arcs

Nine functions match including recorded effect 11 and the breath
and cutscene variants. The totals are 3,101 reviewed and 51 generated
functions.

## Cutscene light commands and attachments

Forty functions match for the stage 9 callback, joint lights,
healing, model fade, fuse, wand, AyaSpk and IzaEf. The totals are
3,141 reviewed and 51 generated functions.

## Stage cut commands and particle tasks

The 28-entry callback table and 31 functions match, including
MothF, CDust, DAura, HdMoe and Curse. The totals are 3,172 reviewed
and 51 generated functions.

## Orb trails and enchantment effects

Thirty functions match, covering RBall, both Encha variants and
Enced, including tracked effects 98 through 101. The totals are
3,202 reviewed and 51 generated functions.

## Cutscene explosions, shimmer and debris

Thirty functions and the seven rubble file IDs match. The totals are
3,232 reviewed and 51 generated functions.

## Spotlights and ending effects

Twenty-three functions match, including SpotL, the solid vertex
position setter, PWind, TeEne and TeSho. The totals are 3,255
reviewed and 51 generated functions.

## Stage 3 dust and stage 17 beams

Six functions and 45 site records match. The totals are 3,261
reviewed and 51 generated functions.

## Stage 9 boss effects

Fourteen functions, both red light presets and the two effect
origins match. The totals are 3,275 reviewed and 51 generated
functions.

## Joint playback mist

Two functions and the 3,544-byte overlay record match. The totals
are 3,277 reviewed and 51 generated functions.

## Recorded flash, trails and sparks

Twenty visual effect functions and two distance helpers match.
The totals are 3,299 reviewed and 51 generated functions.

## McGun replay layers

Twenty-two functions match including all five tasks for effect 63.
The totals are 3,321 reviewed and 51 generated functions.

## Oni bands, drops, flames and ribbons

Twenty-three functions and the two-slot aura registry match.
The totals are 3,344 reviewed and 51 generated functions.

## KimTo and Tornado

Seventeen functions match, including the start and stop events
and all four visual layers. The totals are 3,361 reviewed and
51 generated functions.

## BO spray and surface effects

Eighteen functions match for the BObld, BOgbl and BOstm tasks.
The totals are 3,379 reviewed and 51 generated functions.

## Gatotu charge and release

Twenty-eight functions and the two-slot effect registry match.
The totals are 3,407 reviewed and 51 generated functions.

## Flying talismans and the Ofuda sphere

Twenty-one functions match for three flight modes, replay events
83 through 86, the five orbiting sheets and the sphere. The
totals are 3,428 reviewed and 51 generated functions.

## Poison cloud and TeIce

Nineteen functions match, including the shared particle motion
with fire breath and the TeIce fragment renderer. The totals are
3,447 reviewed and 51 generated functions.

## Magic spark and circle

Twenty-eight functions match through the TspkS smoke pass.
The totals are 3,475 reviewed and 51 generated functions.

## Cutscene wave and rising rock

Fifteen functions and the wave chip vertices match. The totals
are 3,490 reviewed and 51 generated functions.

## Guard rings, arm sparks and the attached arm glow

Twenty-three functions match. The totals are 3,513 reviewed
and 51 generated functions.

## Ectoplasm and the Siki trail

Twenty-two functions match. The totals are 3,535 reviewed
and 51 generated functions.

## Death aura, vanish and spout particles

Twenty-six functions and three 16-entry tables match. The totals
are 3,561 reviewed and 51 generated functions.

## Hadou core, halo and arcs

Eleven functions close the gap between DAura and Vanish. The
896 functions from 0x11f740 through the last rain spray renderer
now match. The totals are 3,572 reviewed and 51 generated functions.

## Snowfall shelters, ground mist and stage haze

Twenty functions and the ten snow regions match. The totals
are 3,592 reviewed and 51 generated functions.

## Steam vents, lava spray, smoke and doors

Twenty-four functions and 53 fixed positions match. The totals
are 3,616 reviewed and 51 generated functions.

## Stage 4 drips, glints, water columns and wind

Twenty-two functions, 78 sites, column heights and wind
parameters match. The totals are 3,638 reviewed and 51
generated functions.

## Wind presets, cherry petals and maple leaves

Fourteen functions, both leaf shapes, the cherry texture columns,
six maple regions and ten wind sources match. The totals are
3,652 reviewed and 51 generated functions.

## Portal rings, spotlight, trails and cutscene cues

Sixteen functions match, including all portal calls from the
wind presets and the stage 4 and 26 cutscene controllers. The
totals are 3,668 reviewed and 51 generated functions.

## Waterfall stream, pool rings, mist and foam

Thirty-two functions and the stream source position match.
The totals are 3,700 reviewed and 51 generated functions.

## Water pillar, joint spray and river flash

Thirty-five functions and the three river layers match. The
totals are 3,735 reviewed and 51 generated functions. The
remaining 2,491 entries still need classification or recovery.

## River grids, mist and splash sites

Twenty-eight functions match from 0x2e5950 through 0x2ed3e0.
The totals are 3,763 reviewed and 51 generated functions.
The disc tests passed at 3c79cdb with the known exceptions.

## Stage splash pools, bursts and layer selection

Twenty-two functions match from 0x2eef60 through 0x2f1401.
The totals are 3,785 reviewed and 51 generated functions.

## VC7.1 standard library identification

The compiler probes account for 231 previously unclassified entries
and 20,824 instruction bytes in the audio and media regions. They
cover strings, vectors, maps, deques, adapters, algorithms, allocators
and exception helpers. Adjacent game-specific operations including
0x28190 and 0x2a590 remain in scope. The four shared addresses in
the probe's folded set retain their earlier classifications.

The provisional game count falls from 6,226 to 5,995. The 3,785
reviewed functions cover 1,816,231 of 2,965,670 instruction bytes.
There are 2,210 unclassified entries. No library matches are credited
as recovered game code. The complete comparison checks all tagged
ranges on each run.

## Sound bank languages and music cache

Nine reviewed functions add 5,767 instruction bytes and 164 bytes
of jump tables. The three bank loaders and track opener also match
371 bytes of exception handling code and tables. The survey now has
3,794 reviewed functions and 2,201 unclassified entries.

## Listener tracking and sound mixing

41 reviewed routines add 4,378 instruction bytes. The game estimate
excludes 15 more DirectSound forwarders, the three-vector comparison
and two math wrappers. Compiler probes now check 241 library entries.
3,835 of 5,977 likely game entries are reviewed, covering 1,826,376 of
2,965,138 instruction bytes. The 2,142 remaining entries may include
more library functions.

## PCM sample banks and playback queue

13 functions add 2,137 instruction bytes. The survey counts 3,848
reviewed entries and 2,129 unclassified. The expanded disc check verifies
all 531 preload/stream pairs including 20,348 samples with disk tails.

## Loading and closing sound banks

Five more reviewed functions add 1,886 instruction bytes and one
20-byte switch table. The matching exception machinery adds 298 bytes.
All 531 banks passed the loader test on the supplied Xbox disc. The
survey has 3,853 reviewed and 2,124 unclassified entries.

## Music packet ring and mixer levels

23 functions add 2,993 instruction bytes and the stream destructor
adds 60 verified exception bytes. With one additional SDK forwarder
excluded, the provisional game count is 5,976. There are 3,876 reviewed
functions and 2,100 unclassified entries.

## Mixer allocation and retirement

16 reviewed functions add 3,601 instruction bytes. Two generated
deleting destructors, 88 bytes in total, are counted separately.
With two more SDK forwarders excluded there are 3,892 reviewed and
2,080 unclassified entries. The current game estimate is 5,972.

## Mixer thread and fractional timer

17 reviewed functions bring the total to 3,909. Three more deleting
destructors are tracked as generated code. The device and math
exclusions leave 2,058 unclassified entries and a provisional total
of 5,967 game functions. The build checks the worker's vtables, type
descriptor, throw metadata and both copies of the folded handler's
exception tables.

## Mixer startup and shutdown

The two lifecycle methods add 1,083 instruction bytes. One deleting
destructor and 304 exception bytes are checked separately. With 244
standard-library matches confirmed by the compiler probes, the survey
has 3,911 reviewed and 2,053 unclassified entries.

## Game audio startup

Three more functions contribute 1,371 instruction bytes, 51 constant
bytes and 250 exception bytes. The earliest confirmed exception cleanup
now begins at 0x33a470. There are 3,914 reviewed functions and 2,050
unclassified entries. All 531 banks passed disc verification after the
mixer lifecycle changes.

## Actor sound range and room selection

Five entries add 1,872 instruction bytes and 50 bytes of switch
tables. The room presets, constants and per-player mask also match.
The current estimate is 5,964 game functions, with 3,919 reviewed
and 2,045 unclassified.

## Movie playback and preview textures

Ten more entries add 3,245 instruction bytes and a 16-byte switch
table, including the special pass previously referenced by the draw
queue. Excluding the five XMV methods leaves a provisional 5,959
game functions. The survey has 3,929 reviewed and 2,030 unclassified.

## Shared menu input and controller selection

Four more functions contribute 2,964 instruction bytes and 108 bytes
of state. There are 3,933 reviewed and 2,026 unclassified entries.
The combined packet and per-player adapter now share the packing code.

## Game entry and initialization

The entry, constructor, setup and drawing defaults add 1,617 matched
instruction bytes. The application table and two gamma ramps match
and the empty draw-queue initializer shares an existing address. The
survey now has 3,937 reviewed functions and 2,022 unclassified entries.

## Application frame update

The 3,314-byte update callback matches. The survey has 3,938 reviewed
and 2,021 unclassified entries. Both the startup and frame fixtures
now exercise the game's application table with host platform stubs.

## Frame rendering and second camera playback

Five functions add 2,422 code and table bytes and the 200-view
recording buffer. The survey has 3,943 reviewed functions and 2,016
unclassified entries. With compiler-generated functions included,
4,000 addresses now match. The frame fixture passes with address and
undefined behavior sanitizers.

## Frame effects, pause label and overlay

Six routines add 1,380 bytes of code and share the deferred overlay
state. The survey has 3,949 reviewed and 2,010 unclassified entries.
Screen packet tests also pass under both sanitizers.

## Stage four pause objectives

The task, message selector and three route or move checks add 631
code and table bytes plus 1,017 bytes of text. The survey has 3,954
reviewed and 2,005 unclassified entries.

## Save and load tasks

Eleven routines add 5,605 bytes of code and jump tables. The 24
message and digit layouts add 768 bytes. The host tests pass under
both sanitizers. The survey has 3,965 reviewed and 1,994 unclassified
entries.

## Save file storage

The four storage helpers add 1,887 matching instruction bytes and
the save paths. The survey has 3,969 reviewed functions and 1,990
unclassified entries. Host failure tests pass under both sanitizers.

## Startup, opening sequence and mission loading

Eleven functions add 2,861 bytes of code and jump tables. The mission
record now extends Task and the preload table covers all 31 stages.
Startup, skips, delayed loading and the peer handoff pass host and
sanitizer tests. The survey has 3,980 reviewed functions and 1,979
unclassified entries.

## Title and mission selection flow

Nine functions match 5,035 code and table bytes. The mission startup
test now follows the title, selection, preview and item callbacks
through the next load. The survey has 3,989 reviewed functions and
1,970 unclassified entries.

## Mission endings and staff roll

Nine more functions add 4,130 matching code and jump table bytes.
The credits test runs the complete scroll and the skip path under
both sanitizers. The survey has 3,998 reviewed functions and 1,961
unclassified entries.

## Single-player result choices and progression

The result task constructor and process add 2,267 code and table bytes.
The survey now has 4,000 reviewed functions, 57 compiler-generated
matches and 1,959 unclassified entries. The two screen callbacks
are still separate targets.

## Results archives

The path, group, entry, texture count and label tables add 71,286
verified data bytes. The disc test covers 165 distinct packed entries
across the three RES archives including the alternate master artwork.

## Results grading and progression

Both grading callbacks match, adding 9,458 code and table bytes.
The inventory, unlock, score and resource selection tests pass with
address and undefined behavior sanitizers. The survey has 4,002
reviewed functions, 57 generated matches and 1,957 unclassified
entries. Score presentation and scene animation remain separate.

## Score presentation and return

The three presentation callbacks add 5,315 matching code and table
bytes. The host test runs the complete reveal and timed exit as well
as skip and choice paths under both sanitizers. The survey has 4,005
reviewed functions and 1,954 unclassified entries.

## Reward rows and money

Three callbacks and helpers add 7,213 matching code and table bytes
and 4,856 bytes of artwork indexes and sprite layouts. The expanded
results fixture passes with both sanitizers. The survey has 4,008
reviewed functions and 1,951 unclassified entries.

## Animated result backdrops

The three sprite-based backdrops add 3,751 code and table bytes.
The survey has 4,011 reviewed functions and 1,948 unclassified
entries. The separate 3D scene remains to be checked.

## Monzen scene

The two 3D scene callbacks add 1,530 matching code and table bytes.
Both full and skipped playback pass for the six shipped camera tracks.
The survey has 4,013 reviewed game functions, 57 generated matches
and 1,946 unclassified entries.

## Game Over controller

The Game Over and footprint callbacks add 2,054 matching code and
table bytes. Four more reviewed functions bring the survey to
4,017 game functions, 57 generated matches and 1,942 unclassified
entries. The mission-run test passes with both sanitizers.

## Mission timer and session controls

Seven matched routines add 591 code bytes. The survey has 4,024
reviewed game functions, 57 generated matches and 1,935 unclassified
entries. The timer tests pass with address and undefined-behavior
sanitizers, and the enemy roster tests still pass on disc inputs.

## Active mission controller

All 3,854 bytes of runMission match, completing the mission process
range from 0x2a4a70 through the listener setters before 0x2a9010.
The controller tests pass with address and undefined-behavior
sanitizers. There are 4,025 reviewed functions, 57 generated matches
and 1,934 unclassified entries.

## River and hive sound tasks

Sixteen more functions match across 4,165 code and table bytes.
That brings the survey to 4,041 reviewed game functions, 57
generated matches and 1,918 unclassified entries. Ambient sound
tests pass with both sanitizers.

## Stage sound cues and camera listener

Eight functions match across 3,968 code and table bytes. All
callbacks between the sprite builder and the task scheduler match.
The expanded ambient tests pass with both sanitizers. The survey
counts 4,049 reviewed functions, 57 generated matches and 1,910
unclassified entries.

## Scene smoke and storm wind

The 14 new matches cover 5,118 code bytes, including the storm
entry and the complete smoke renderer. The effects and area
fixtures pass with address and undefined-behavior sanitizers.
The survey has 4,063 reviewed functions, 57 generated matches
and 1,896 unclassified entries.

## Tesshu Game Over scene

The five scene functions and motion bank marker add 3,185 matching
code and table bytes. The three localized archives pass the scene
fixture. There are 4,069 reviewed functions, 57 generated matches
and 1,890 unclassified entries.

## Rikimaru Game Over scene

Six more routines match across 4,525 code and table bytes. All three
character scene controllers are now matched. The camera and prompt
tests pass with both sanitizers. The survey has 4,075 reviewed game
functions, 57 generated matches and 1,884 unclassified entries.

## Rikimaru leaves

The six emitter and particle routines add 5,369 matching code and
table bytes. The effects harness passes under both sanitizers.
There are 4,081 reviewed game functions, 57 generated matches
and 1,878 unclassified entries.

## Title setup and animated layers

Both initializers and twelve animation callbacks match across
7,686 code and table bytes. The title tests pass under both
sanitizers and the full disc test passes. The survey has 4,095
reviewed game functions, 57 generated matches and 1,864 unclassified
entries.

## Japanese title menu

The 4,694-byte title controller and 1,954-byte menu renderer
match. The expanded scheduler tests pass with both sanitizers.
The survey has 4,097 reviewed functions, 57 generated matches and
1,862 unclassified entries.

## Localized title and shared menu flow

The 5,986-byte localized loop matches, including its renderer.
Both versions rebuild exactly with shared menu cases and the
expanded tests pass under both sanitizers. The survey has 4,098
reviewed functions, 57 generated matches and 1,861 unclassified
entries.

## Tutorial selection and movie playback

The five callbacks match across 4,770 code and table bytes.
The tutorial data and labels add 6,499 verified data bytes. The
scheduler tests pass with both sanitizers. The survey has 4,103
reviewed functions, 57 generated matches and 1,856 unclassified
entries.

## Options pages and save choices

Twelve functions match across 12,386 code and table bytes, with
15,758 additional data bytes. The native menu tests pass under
both sanitizers. The survey has 4,115 reviewed functions, 57
generated matches and 1,844 unclassified entries.

## Volume, voice and controller settings

Both callbacks match across 7,120 code and table bytes. Existing
save references still match after accounting for the 24 bytes of
zero-filled storage preceding the file. Native tests pass under both
sanitizers. The survey has 4,117 reviewed functions, 57 generated
matches and 1,842 unclassified entries.

## New abilities and mission records

The last two options callbacks add 7,562 matched bytes. All sixteen
options functions now match. The expanded tests pass under both
sanitizers. The survey has 4,119 reviewed functions, 57 generated
matches and 1,840 unclassified entries.

## Mission narration and scrolling text

Both narration functions match across 2,412 code and table bytes.
The timing, music and sheet tables add 1,412 bytes. The preview tests
pass with both sanitizers. The survey has 4,121 reviewed functions,
57 generated matches and 1,838 unclassified entries.

## Loading routes, spline and hints

Five functions match across 2,578 code and table bytes. The
route data adds 1,872 verified bytes. The native tests pass under
both sanitizers. The survey has 4,126 reviewed functions, 57
generated matches and 1,833 unclassified entries.

## Loading screen animation

One function adds 7,919 verified code and table bytes. Native
scheduler and sanitizer checks pass, as does the Xbox disc suite.
The survey has 4,127 reviewed functions, 57 generated matches
and 1,832 unclassified entries.

## Multiplayer menu setup and panel animation

Seven functions add 1,312 code and table bytes. The build also
verifies 6,428 more data bytes and 24 BSS bytes. Native tests pass
under both sanitizers. The survey has 4,134 reviewed functions,
57 generated matches and 1,825 unclassified entries.

## Multiplayer stage and time selection

One function adds 4,158 code and table bytes and two fields add
eight BSS bytes. The scheduler and local message tests pass under
both sanitizers. The survey has 4,135 reviewed functions, 57
generated matches and 1,824 unclassified entries.

## Cooperative and versus roster controllers

The two roster functions add 13,655 code and table bytes. The
local and session tests pass under both sanitizers. The survey
has 4,137 reviewed functions, 57 generated matches and 1,822
unclassified entries.

## Character portrait flames

Four functions match across 3,273 code bytes. Both menu paths
run with the recovered portrait and wind updates in the native
fixture. Sanitizer checks pass. The survey has 4,141 reviewed
functions, 57 generated matches and 1,818 unclassified entries.

## Multiplayer menu smoke

Five functions match across 1,947 bytes. Native tests pass under
both sanitizers. The survey has 4,146 reviewed functions, 57
generated matches and 1,813 unclassified entries.

## Character portrait heat haze

Four functions match across 3,248 code bytes. The original stage
effects and portrait flames still match with shared sampling and
motion source. Both sanitizer checks pass. The survey has 4,150
reviewed functions, 57 generated matches and 1,809 unclassified
entries.

## Single-player character selection

Eight functions match across 6,542 bytes of code and tables.
The menu harness passes 60 scheduler cases and both sanitizers.
The selector archive checks pass on the supplied Xbox disc.
The survey has 4,158 reviewed functions, 57 generated matches
and 1,801 unclassified entries.

## Character selection scenery and shadows

Nine more functions match across 5,116 bytes. Both sanitizers pass
with the actual scenery, wave and shadow tasks. The survey has
4,167 reviewed functions, 57 generated matches and 1,792
unclassified entries.

## Character selection poses and confirmation

Eight functions match across 4,041 code and table bytes. The full
disc test and the selector's native and sanitizer tests pass.
This covers the full 0x2c56f0 through 0x2ca1a4 selection code,
including the previously recovered portrait haze. The survey has
4,175 reviewed functions, 57 generated matches and 1,784
unclassified entries.

## Light through the item room window

Five functions match across 2,114 bytes, with 960 bytes of beam
coordinates. Native tests and both sanitizers pass. The survey has
4,180 reviewed functions, 57 generated matches and 1,779
unclassified entries.

## Item room loading and camera paths

Four functions match across 3,710 bytes of code and tables.
The inventory and both backup loadouts share their original
648 bytes. Rechecked the existing item, stage and results users.
The survey has 4,184 reviewed functions, 57 generated matches
and 1,775 unclassified entries.

## Item selection and spending

The item controller matches across 7,823 bytes of code and tables
and 144 bytes of data. Native and sanitizer tests pass. The survey
has 4,185 reviewed functions, 57 generated matches and 1,774
unclassified entries.

## Mission selection and map previews

All three functions match across 7,424 code and table bytes.
Recovered 4,060 bytes of map, grade and mission layouts. Native tests
and both sanitizers pass. The survey has 4,188 reviewed functions,
57 generated matches and 1,771 unclassified entries.

## Stage 1 snow tracks and pool steam

Ten functions match across 5,060 bytes. The effects suite passes
with address and undefined behaviour sanitizers. The survey has
4,198 reviewed functions, 57 generated matches and 1,761
unclassified entries.

## Waterfall pool ripples, spray and mist

Twelve functions match across 9,405 instruction bytes, including
both particle renderers. The shared ripple code also matches the
existing stage 26 functions. The survey has 4,210 reviewed functions,
57 generated matches and 1,749 unclassified entries.

## Cascade sources and flowing water

Ten stage 4 and 6 functions match across 9,392 instruction bytes.
The survey has 4,220 reviewed functions, 57 generated matches
and 1,739 unclassified entries.

## Area light glows and camera checks

Three functions match across 2,253 bytes. The group counts and
36 positions account for 582 bytes of data. The survey has 4,223
reviewed functions, 57 generated matches and 1,736 unclassified
entries.

## Puppet control hand effect

Four functions match across 2,422 instruction bytes. The survey
has 4,227 reviewed functions, 57 generated matches and 1,732
unclassified entries.

## Bullet impact smoke, flash and spark trails

Ten functions match across 7,943 instruction bytes. The survey
has 4,237 reviewed functions, 57 generated matches and 1,722
unclassified entries.

## Stage 3 falling screens and transom

Five functions match across 2,289 instruction bytes. The survey
has 4,242 reviewed functions, 57 generated matches and 1,717
unclassified entries.

## Weapon trails hitting water and ground

Eight functions match across 3,929 instruction bytes. The survey
has 4,250 reviewed functions, 57 generated matches and 1,709
unclassified entries.

## Camera-relative ground mist

Four functions match across 3,024 instruction bytes. The survey
has 4,254 reviewed functions, 57 generated matches and 1,705
unclassified entries.

## Seal sites, smoke and orbiting lights

Nine functions match across 5,257 instruction bytes and the five
positions match 80 data bytes. The survey has 4,263 reviewed
functions, 57 generated matches and 1,696 unclassified entries.

## Izu cutscene lightning

Five functions match across 3,066 instruction bytes. The survey
has 4,268 reviewed functions, 57 generated matches and 1,691
unclassified entries.

## Stage 6 campfire

Five functions match across 2,824 instruction bytes. The survey
has 4,273 reviewed functions, 57 generated matches and 1,686
unclassified entries. From 0xe7ca0 through the function preceding
0x1ad320 there are 1,278 reviewed entries and a single excluded
D3DX vector helper.

## Stage window light beams, panes and spotlight placements

Thirty-six functions match across 19,982 instruction bytes, 66
jump table bytes and 12,712 placement bytes. The survey has 4,309
reviewed functions, 57 generated matches and 1,650 unclassified
entries.

## Item impacts, spark trails and falling fragments

Thirteen functions match across 8,205 instruction bytes, along
with four task labels. The survey has 4,322 reviewed functions,
57 generated matches and 1,637 unclassified entries.

## Heavy hit chips, streaks and sphere

Nine functions match across 5,848 instruction bytes with 176
bytes of geometry and speed data. The survey has 4,331 reviewed
functions, 57 generated matches and 1,628 unclassified entries.

## Weapon wave attack and projected ribbon

Seven functions match across 4,099 instruction bytes and 16 jump
table bytes. The survey has 4,338 reviewed functions, 57 generated
matches and 1,621 unclassified entries.

## Joint 11 eye trails and glow layers

Five functions match across 5,415 instruction bytes, 56 jump table
bytes and 160 eye offset bytes. The survey has 4,343 reviewed
functions, 57 generated matches and 1,616 unclassified entries.

## Muramasa blade flames and heat haze

Nine functions match across 6,271 instruction bytes. The survey
has 4,352 reviewed functions, 57 generated matches and 1,607
unclassified entries.

## Guard cancel flash, sparks and expanding waves

Twelve functions match across 6,147 instruction bytes. The survey
has 4,364 reviewed functions, 57 generated matches and 1,595
unclassified entries.

## Player charge motes and capture fans

Eleven functions match across 5,297 instruction bytes. The survey
has 4,375 reviewed functions, 57 generated matches and 1,584
unclassified entries. From 0xd2840 up to 0x1ad320 there are 1,422
reviewed game functions and two excluded D3DX helpers.

## Attack contact, target selection and turning

Nine functions match across 2,008 instruction bytes. The survey
has 4,384 reviewed functions, 57 generated matches and 1,575
unclassified entries.

## Tesshu's charged strike and release timing

One function matches across 1,650 instruction bytes and 32 jump
table bytes with 492 event bytes. The survey has 4,385 reviewed
functions, 57 generated matches and 1,574 unclassified entries.

## Combo recovery and the Upper Straight Combo

Nine functions match across 2,154 instruction bytes and 436
event bytes. The survey has 4,394 reviewed functions, 57
generated matches and 1,565 unclassified entries.

## Mimic Animals, Enrage and Ninja Mind Control

Four functions match across 975 instruction bytes and 300 event
bytes. The survey has 4,398 reviewed functions, 57 generated
matches and 1,561 unclassified entries.

## Floor clearance and landing probes

Three functions match across 1,116 instruction bytes. The
survey has 4,401 reviewed functions, 57 generated matches
and 1,558 unclassified entries.

## Stealth kill playback and early exits

Five functions match across 3,882 instruction bytes and 72
jump table bytes, with 48 bytes of events. The survey has
4,406 reviewed functions, 57 generated matches and 1,553
unclassified entries.

## Stealth approaches and Tesshu’s needle

Seven functions match across 2,917 instruction bytes and 126
table bytes with 672 event bytes and the Hari task name. The
survey has 4,413 reviewed functions, 57 generated matches and
1,546 unclassified entries.

## Aerial and step attacks and all six stealth reactions

Nine functions match across 3,740 instruction bytes and 40 jump
table bytes with 3,732 event bytes. The survey has 4,422 reviewed
functions, 57 generated matches and 1,537 unclassified entries.

## Stage removal and defeated inventory

Four functions match across 1,218 instruction bytes and 16
jump table bytes. The survey has 4,426 reviewed functions,
57 generated matches and 1,533 unclassified entries.

## Lethal hits and the defeat sequence

Three functions match across 4,101 instruction bytes and 134
jump table bytes with 240 event bytes. The survey has 4,429
reviewed functions, 57 generated matches and 1,530 unclassified
entries.

## Enemy bait timing and body alignment

Two functions match across 933 instruction bytes and 91 jump
table bytes with 16 timing bytes. The survey has 4,431 reviewed
functions, 57 generated matches and 1,528 unclassified entries.

## Nearest living actor search

Two functions match across 333 instruction bytes. The survey has
4,433 reviewed functions, 57 generated matches and 1,526
unclassified entries.

## Hive sites, bee flight and swarm attacks

Twenty-three functions match across 8,549 instruction bytes and
59 jump table bytes, plus 48 bytes of site positions and the task
name. The survey has 4,456 reviewed functions, 57 generated matches
and 1,503 unclassified entries.

## Three-hand trap and player escape

Fifteen functions match across 4,501 instruction bytes and 16
jump table bytes, with 32 bytes of trigger data and the HANDS
task name. The survey has 4,471 reviewed functions, 57 generated
matches and 1,488 unclassified entries.

## Hot spring and stage 3 wall hazards

Eight functions match across 1,984 instruction bytes with 272
bytes of strip and fixed positions plus two task names. The
survey has 4,479 reviewed functions, 57 generated matches and
1,480 unclassified entries.

## Gas vent, magma paths and trap cannons

Seven functions match across 3,343 instruction bytes and 395
jump table bytes with 320 bytes of positions, paths and bounds
plus three names. The survey has 4,486 reviewed functions, 57
generated matches and 1,473 unclassified entries.

## Stage 7 trap controller, spikes and blast sites

Twenty-three functions match across 14,848 instruction bytes
and 296 jump table bytes with 784 bytes of row and blast data
plus two task names. The survey has 4,509 reviewed functions,
57 generated matches and 1,450 unclassified entries.

## Player loading, starting positions and stage effects

Two functions match across 4,120 instruction bytes and 143 jump
table bytes with 73 starting vectors, a debug string and 520 BSS
bytes. The survey has 4,511 reviewed functions, 57 generated
matches and 1,448 unclassified entries.

## Player recording and client playback

Four functions match across 3,460 instruction bytes with 8,804
BSS bytes. The survey has 4,515 reviewed functions, 57 generated
matches and 1,444 unclassified entries.

## Session timing, sound and display playback

Eleven functions match across 4,503 instruction bytes. The new
buffers and expanded write cursor storage account for 21,484 more
BSS bytes. The survey has 4,526 reviewed functions, 57 generated
matches and 1,433 unclassified entries.

## World packet assembly and event selection

Seven functions match across 13,133 instruction bytes and a
20-byte jump table. Two startup initializers, two table entries
and 2,516 BSS bytes also match. The survey has 4,533 reviewed
functions, 59 generated matches and 1,426 unclassified entries.

## World packet decoding and missing frames

The three receivers match 12,928 instruction bytes. The survey
has 4,536 reviewed functions, 59 generated matches and 1,423
unclassified entries.

## Session sockets, routing and extra guests

Sixteen functions match across 3,212 instruction bytes and 126
jump table bytes. Seven startup and exit functions, four table
entries and 1,316 BSS bytes also match. The survey has 4,552
reviewed functions, 66 generated matches and 1,407 unclassified
entries.

## Lobby records, joining a game and outgoing voice

Thirty-one functions match across 2,986 instruction bytes and a
44-byte dispatch table. Six startup functions also match. The
survey has 4,583 reviewed functions, 72 generated matches and
1,376 unclassified entries.

## Versus rankings and provisional losses

Seven functions match across 3,734 instruction bytes and 157
dispatch table bytes. Two ranking records and one score record
match 48 bytes of initial data. The survey has 4,590 reviewed
functions, 72 generated matches and 1,369 unclassified entries.

## Voice chat, routing and online presence

Twelve functions match across 1,621 instruction bytes. The callback
table, its startup code and five voice masks also match. Excluding
sixteen platform forwarding inlines brings the survey to 4,602
reviewed functions, 353 library entries, 73 generated matches
and 1,341 unclassified entries.

## Friends, recent players and invitation notices

Thirty-five functions match across 4,072 instruction bytes.
The ten dialog layouts, twenty digit layouts and friend labels
also match. The survey has 4,637 reviewed functions, 73 generated
matches and 1,306 unclassified entries.

## Connection warnings and dashboard requests

Eight functions match across 4,551 instruction bytes and 64
jump table bytes. Another 95 sprite layouts match 3,040 data
bytes. The survey has 4,645 reviewed functions, 73 generated
matches and 1,298 unclassified entries.

## Friend confirmations and player feedback

Twelve functions match across 4,622 instruction bytes. The 81
friend menu layouts match another 2,592 bytes of initial data.
The survey has 4,657 reviewed functions, 73 generated matches and
1,286 unclassified entries.

## Visibility and voice settings

Four menu functions match across 3,251 instruction bytes. The
survey has 4,661 reviewed functions, 73 generated matches and
1,282 unclassified entries.

## Friend and recent-player lists

Four functions match across 6,071 instruction bytes. The survey
has 4,665 reviewed functions, 73 generated matches and 1,278
unclassified entries.

## Friend and recent-player actions

Four functions match across 7,491 instruction bytes and 122 table
bytes. The survey has 4,669 reviewed functions, 73 generated
matches and 1,274 unclassified entries.

## Friends menu and online exit confirmation

Two functions match across 3,248 instruction bytes and 97 table
bytes. The survey has 4,671 reviewed functions, 73 generated
matches and 1,272 unclassified entries.

## Online leaderboard pages

Two functions match across 5,480 instruction bytes and 149 table
bytes. The nine field IDs and 41 lobby layouts also match. The
survey has 4,673 reviewed functions, 73 generated matches and
1,270 unclassified entries.

## Lobby loading and multiplayer transitions

Four functions match across 1,877 instruction bytes and 199 table
bytes. The survey has 4,677 reviewed functions, 73 generated
matches and 1,266 unclassified entries.

## Hosted match properties and session retirement

Twenty-eight functions match across 2,504 instruction bytes and
40 table bytes. Another 43 bytes match for generated initialization
and shutdown. The survey has 4,705 reviewed functions, 75 generated
matches and 1,238 unclassified entries.

## Invitation lookup and public match search

Twenty-eight functions match across 4,047 instruction bytes.
Four generated functions match another 86 bytes. The survey
has 4,733 reviewed functions, 79 generated matches and 1,210
unclassified entries.

## Online lobby controller

One function matches across 40,911 instruction bytes and 448
jump table bytes. The survey has 4,734 reviewed functions,
79 generated matches and 1,209 unclassified entries.

## Player HUD, proximity and damage trail

Eight functions match across 5,307 instruction bytes and 16 table
bytes. The survey has 4,742 reviewed functions, 79 generated
matches and 1,201 unclassified entries.

## Alert symbols and sparks

Eight functions match across 6,902 instruction bytes and 64 table
bytes. The survey has 4,750 reviewed functions, 79 generated
matches and 1,193 unclassified entries.

## Item selection, icons and playback

Fourteen functions match across 13,282 instruction bytes and 28
table bytes. The survey has 4,764 reviewed functions, 79 generated
matches and 1,179 unclassified entries.

## Minimap layout, projection and markers

Fifteen functions match across 19,938 instruction bytes and 309
table bytes. Another 11,708 bytes match for the projection, tile
and objective tables. The survey has 4,779 reviewed functions,
79 generated matches and 1,164 unclassified entries.

## Stage animals and movement routes

Twenty functions match across 5,220 instruction bytes and 332 table
bytes. Models, clips, spawn lists and routes cover 2,024 data bytes.
The survey has 4,799 reviewed functions, 79 generated matches and
1,144 unclassified entries.

## Civilian routes, reactions and movement

Matched both civilian action sets, their decision routines, the
eight-point route and five shared input and targeting functions.
The 36 functions account for 14,652 instruction bytes and 322
jump-table bytes. The survey has 4,835 reviewed functions, 79
generated matches and 1,108 unclassified entries.

## Enemy decisions, guard conversations and action cleanup

The 77 behavior rows, 114 exit entries and 12 conversations add
2,544 bytes of verified data. The 25 matched functions cover 10,636
instruction bytes and 235 jump-table bytes. The survey has 4,860
reviewed functions, 79 generated matches and 1,083 unclassified
entries. The supplied ISO passed the disc tests after the previous
civilian batch, including animation indices and motion banks.

## Enemy investigations, combat choices and retreat

The 28 functions add 11,098 instruction bytes and 111 jump-table
bytes. They cover the six patrol interruptions, forward floor
checks, spotting, item use, tactics and retreat. The survey counts
4,888 reviewed game functions, 79 generated matches and 1,055
unclassified entries.

## Guard and boss searches, pursuit and stance changes

Matched the ten shared guard and boss responses and 13 related
input, pursuit and stance functions. This adds 15,642 instruction
bytes, 857 jump-table bytes and 904 bytes of character timing data.
The survey counts 4,911 reviewed entries, 79 generated matches
and 1,032 unclassified candidates.

## Enemy combat profiles

Matched 70 combat profiles comprising 12,600 bytes of typed
weights, verified against the XBE and exercised across all
63,000 table and roll combinations. There are no new function
matches in this data batch.

## Sentry, ranged and melee combat decisions

The first 22 combat responses compile to 32,443 instruction bytes
and 3,195 jump-table bytes. The host fixture checks 13,200 mode
and attack selections plus phase transitions and exceptions. The
survey counts 4,933 reviewed functions, 79 generated matches and
1,010 unclassified entries.

## Remaining regular enemy combat responses

Matched the other 21 EM combat handlers, adding 29,483 instruction
bytes and 2,927 jump-table bytes. The survey counts 4,954 reviewed
functions, 79 generated matches and 989 unclassified entries. The
guard fixture now checks all 43 profiles. The BS and PL combat
entries still need their attack and movement handlers.

## Boss and duel attack commands

Verified 49 attack commands comprising 3,829 instruction bytes.
The survey counts 5,003 reviewed functions, 79 generated matches
and 940 unclassified entries. The boss combat switches call these
commands with a pointer to the current frame's input.

## Boss and duel combat decisions

Matched 21 boss and duel handlers and a PL01 item helper. They
add 37,178 instruction bytes and 3,376 jump-table bytes. The host
fixture checks 24,300 decisions and multi-frame combat sequences.
All 64 distinct combat handlers in the enemy response table now
match. The survey counts 5,025 reviewed functions, 79 generated
matches and 918 unclassified entries. Individual attacks, animation
callbacks and other actor behavior remain.

## Equipment and direction attack selectors

Matched 50 selectors and three angle checks, adding 5,016 instruction
bytes. The survey counts 5,078 reviewed functions, 79 generated
matches and 865 unclassified entries. The motion targets have names
and addresses. Selector coverage counts only their callers.

## Attack chains and three-hit timing

Recovered the player, non-player and guard attack loops, input
readers and twelve three-hit sequences. The 50 functions add
11,779 instruction bytes and 116 jump-table bytes. Another 408
bytes cover timing and frame events. The survey counts 5,128
reviewed functions, 79 generated matches and 815 unclassified
entries.

## Player combo paths

Recovered 17 player combo functions, including two equipment
variants, with 4,487 instruction bytes, 60 jump-table bytes and
3,730 bytes of windows and animation events. The survey counts
5,145 reviewed functions, 79 generated matches and 798 unclassified
entries.

## Strikes and grappling hook follow-up

Eight strikes and follow-up handlers add 3,889 instruction bytes
and 24 jump-table bytes. Fourteen event lists and two floating
point constants add 1,936 data bytes. The survey counts 5,153
reviewed functions, 79 generated matches and 790 unclassified
entries.

## Wrath of Heaven actions

Rikimaru and Ayame's seven handlers add 6,261 instruction bytes,
112 jump-table bytes and 584 new event bytes. The shared prayer
and charm records have a single owner. The survey counts 5,160
reviewed functions, 79 generated matches and 783 unclassified
entries.

## Match banners and local results

Matched 24 functions covering the intro, round, verdict, time up
and local results. Added 8,112 instruction bytes, 110 jump-table
bytes, 1,295 data bytes and 20 BSS bytes. The survey counts 5,184
reviewed functions, 79 generated matches and 759 unclassified
entries.

## Online match results

The five remaining multiplayer result callbacks add 7,006
instruction bytes and 252 jump-table bytes. They share the
existing lobby number format. The survey counts 5,189 reviewed
functions, 79 generated matches and 754 unclassified entries.

## Player movement and evasion

Matched 16 player movement, idle, evasion and input functions
with 8,765 instruction bytes, 193 jump-table bytes and 736 data
bytes. The survey counts 5,205 reviewed functions, 79 generated
matches and 738 unclassified entries.

## Jumping, wall rebounds and aerial strikes

Matched 19 functions with 8,618 instruction bytes and 268 bytes
of switch tables. Two sets of jump profiles, ten event tracks
and two new float constants add 728 data bytes. The survey counts
5,224 reviewed functions, 79 generated matches and 719
unclassified entries.

## Crouching and directional jumps

Matched nine actions and helpers with 5,353 instruction bytes,
16 switch-table bytes and 272 new data bytes. Corrected the
signature of the previously matched body drag check. The survey
counts 5,233 reviewed functions, 79 generated matches and 710
unclassified entries.

## Crawl passages and guard response

Matched the six remaining functions in the 0x29xxxx range,
including the passage callbacks and guard search. Added 4,865
instruction bytes, 211 jump-table bytes and eight data bytes.
The survey counts 5,239 reviewed functions, 79 generated matches
and 704 unclassified entries.

## Heart animation effect

Matched three task functions with 1,603 instruction bytes, 142
switch-table bytes and 14 new data bytes. The survey counts 5,242
reviewed functions, 79 generated matches and 701 unclassified
entries.

## Feign Death and Cling to Ceiling

Matched two skill handlers and four event tracks, adding 4,217
instruction bytes, 171 jump-table bytes and 548 data bytes.
The survey counts 5,244 reviewed functions, 79 generated matches
and 699 unclassified entries.

## Lamps, gears and stage fixtures

Recovered 28 functions, 5,913 instruction bytes and 1,592 new
data bytes including placements, file IDs, constants and task
names. The survey counts 5,272 reviewed functions, 79 generated
matches and 671 unclassified entries.

## Stage event characters and contact triggers

Matched 17 functions covering BS05, BS10, the stage 3 to 5
figures and the Kiku scene, adding 4,859 instruction bytes and
336 data bytes. The survey counts 5,289 reviewed functions,
79 generated matches and 654 unclassified entries.

## Drop doors and stage 4 wall contacts

Recovered nine functions, 3,753 instruction bytes, 28 switch
bytes and 195 new data bytes. There are 5,298 reviewed game
candidates, 79 generated matches and 645 unclassified entries.

## Stage 5 seals and one-way gates

Matched six functions, 3,996 instruction bytes, 122 table
bytes and 425 data bytes. The count is 5,304 reviewed game
candidates, 79 generated matches and 639 unclassified entries.

## Stage 7 passages, blade cycles and falling ceiling

Recovered 16 functions, 5,527 instruction bytes, 76 table
bytes, 607 data bytes and 16 BSS bytes. The survey counts
5,320 reviewed functions, 79 generated matches and 623
unclassified entries.

## Stage 7 trapdoors, lift and crushing gears

Matched 11 functions, 7,087 instruction bytes, 116 table
bytes, 1,200 data bytes and four BSS bytes. The count is
5,331 reviewed game candidates, 79 generated matches and 612
unclassified entries.

## Charm projectiles and warp aiming

Recovered six functions, 4,006 instruction bytes, 56 table bytes
and 18 data bytes. The count is 5,337 reviewed game candidates,
79 generated matches and 606 unclassified entries.

## BS06 combo, warp and charm attacks

Matched nine functions, 4,552 instruction bytes, 32 table bytes
and 12 data bytes. The survey counts 5,346 reviewed functions,
79 generated matches and 597 unclassified entries.

## BS06 charm counter and contact window

Recovered seven functions, 2,749 instruction bytes, 266 table
bytes and 11 data bytes. The survey counts 5,353 reviewed game
functions, 79 generated matches and 590 unclassified entries.

## BS18 gunshots and held targets

Matched six functions, 1,661 instruction bytes and 20 table
bytes. The survey counts 5,359 reviewed game functions, 79
generated matches and 584 unclassified entries.

## BS18 volleys, grabs and wire throw

Matched 15 functions, 7,488 instruction bytes, 371 table bytes
and 88 data bytes, including the shared enemy grab pair. The
survey counts 5,374 reviewed game candidates, 79 generated
matches and 569 unclassified entries.

## BS08 stance, item placement and combo timing

Recovered ten functions, 4,200 instruction bytes and 289
table bytes. The survey counts 5,384 reviewed game functions,
79 generated matches and 559 unclassified entries.

## BS10 charged strike, slide and bow

Matched seven functions, 3,758 instruction bytes, 40 table bytes
and 168 data bytes. The survey counts 5,391 reviewed functions,
79 generated matches and 552 unclassified entries.

## BS11 attacks, blood pulses and paired actions

Matched 11 functions, 5,786 instruction bytes, 249 table bytes
and five data bytes. The survey counts 5,402 reviewed game
functions, 79 generated matches and 541 unclassified entries.

## Duel decisions, combos and PL20 throw

Recovered 19 functions, 8,012 instruction bytes, 688 table
bytes and 258 data bytes. The survey counts 5,421 reviewed game
functions, 79 generated matches and 522 unclassified entries.

## BS13 and BS19 strikes, throws and Hadou

Recovered 17 functions, 9,854 instruction bytes, 386 table
bytes and 312 data bytes. The survey counts 5,438 reviewed
game functions, 79 generated matches and 505 unclassified entries.

## BS21 attacks and combo decisions for BS21 and BS22

Recovered 10 functions, 11,697 instruction bytes, 860 table
bytes and 96 data bytes. The survey counts 5,448 reviewed
game functions, 79 generated matches and 495 unclassified entries.

## BS22 chains, windup and throw

Matched 23 functions, 6,792 instruction bytes, 219 table bytes
and 922 data bytes. The survey counts 5,471 reviewed game
functions, 79 generated matches and 472 unclassified entries.

## Collision cylinder triangles

Recovered two functions and 465 instruction bytes. The survey
counts 5,473 reviewed game functions, 79 generated matches
and 470 unclassified entries.

## BS00 warp, ice, earth, thunder and grab

Matched 14 functions, 7,801 instruction bytes, 241 table bytes
and 166 data bytes. The survey counts 5,487 reviewed game
functions, 79 generated matches and 456 unclassified entries.

## BS16 and BS17 attacks, paired actions and shared event lists

Recovered 24 functions, 10,572 instruction bytes, 499 table bytes
and 2,237 data bytes. The survey counts 5,511 reviewed game
functions, 79 generated matches and 432 unclassified entries.

## BS01 chain, rush and paired attacks

Matched 21 functions, 8,116 instruction bytes, 564 table bytes
and 2,154 data bytes. The survey counts 5,532 reviewed game
functions, 79 generated matches and 411 unclassified entries.

## BS02 attack routes and input windows

Recovered 18 functions, 5,676 instruction bytes, 248 table bytes
and 1,792 data bytes. The survey counts 5,550 reviewed game
functions, 79 generated matches and 393 unclassified entries.

## BS02 drain, capture and landing

Matched nine functions, 8,209 instruction bytes, 211 table bytes
and 12 new data bytes. The survey counts 5,559 reviewed game
functions, 79 generated matches and 384 unclassified entries.

## BS03 strikes, throw and capture

Matched 11 functions, 4,859 instruction bytes, 308 table bytes
and 1,704 data bytes. The survey counts 5,570 reviewed game
functions, 79 generated matches and 373 unclassified entries.

## BS04 charge, whirlwind, volley and double landing

Matched nine functions, 6,586 instruction bytes, 253 table bytes,
881 data bytes and six BSS bytes. The survey counts 5,579 reviewed
game functions, 79 generated matches and 364 unclassified entries.

## BS05 two-hit chain, rush and capture

Matched ten functions, 4,167 instruction bytes, 267 table bytes
and 1,146 data bytes. The survey counts 5,589 reviewed game
functions, 79 generated matches and 354 unclassified entries.

## BS06 enemy warp and follow-up odds

Matched three functions, 1,067 instruction bytes, 121 table bytes
and 256 data bytes. The survey counts 5,592 reviewed game
functions, 79 generated matches and 351 unclassified entries.

## Boss and exit zone completion checks

Matched 18 functions, 3,622 instruction bytes and 8 new data
bytes. The survey counts 5,610 reviewed game functions, 79
generated matches and 333 unclassified entries.

## Sequential targets and alternate endings

Matched ten functions, 5,370 instruction bytes and 168 switch
table bytes. The survey counts 5,620 reviewed game functions,
79 generated matches and 323 unclassified entries.

## Timed missions and stage 5 reinforcements

Matched six functions, 2,479 instruction bytes, 133 table bytes
and 145 new data bytes. The survey counts 5,626 reviewed game
functions, 79 generated matches and 317 unclassified entries.

## Mission dispatch and extra stage conditions

Matched eight functions, 3,595 instruction bytes, 151 table
bytes and 695 data bytes. The survey counts 5,634 reviewed
game functions, 79 generated matches and 309 unclassified
entries.

## Versus clock and result flow

Matched three functions, 1,685 instruction bytes and 16 new
data bytes. The survey counts 5,637 reviewed game functions,
79 generated matches and 306 unclassified entries.

## Training lessons and special stage completion

Matched five functions, 5,489 instruction bytes, 376 table bytes
and 281 new data bytes. The survey counts 5,642 reviewed game
functions, 79 generated matches and 301 unclassified entries.

## Cooperative objectives and status displays

Matched 14 functions, 7,828 instruction bytes, 40 table bytes
and 6 new data bytes. The survey counts 5,656 reviewed game
functions, 79 generated matches and 287 unclassified entries.

## Cooperative guests and paired rounds

Matched five functions, 3,251 instruction bytes, 314 table
bytes, 40 data bytes and 8 BSS bytes. The survey counts 5,661
reviewed game functions, 79 generated matches and 282 unclassified
entries.

## Standby controls, foot ripples and airborne animation

Matched six functions and 2,031 instruction bytes. The survey
counts 5,667 reviewed game functions, 79 generated matches and
276 unclassified entries.

## Directional running, backward turns and dodges

Matched 13 functions, 3,858 instruction bytes and 68 data bytes.
The survey counts 5,680 reviewed game functions, 79 generated
matches and 263 unclassified entries.

## Guard turns, movement and aimed arrows

Matched six functions, 4,646 instruction bytes, 28 table bytes
and four data bytes. The survey counts 5,686 reviewed game
functions, 79 generated matches and 257 unclassified entries.

## Action 94 and guard blast damage

Matched ten functions, 3,576 instruction bytes, 109 table bytes
and 653 data bytes. The survey counts 5,696 reviewed game
functions, 79 generated matches and 247 unclassified entries.

## Enemy combo decisions and block rates

Matched 17 functions, 4,738 instruction bytes, 296 table bytes
and 72 data bytes. The survey counts 5,713 reviewed game
functions, 79 generated matches and 230 unclassified entries.

## Guard strikes and lunge follow-ups

Matched 20 functions, 5,911 instruction bytes, 116 table bytes
and 18 data bytes. The survey counts 5,733 reviewed game
functions, 79 generated matches and 210 unclassified entries.

## Wall jump, timed charges and EM04 capture

Matched 12 functions, 5,149 instruction bytes, 173 table bytes
and 396 data bytes. The survey counts 5,745 reviewed game
functions, 79 generated matches and 198 unclassified entries.

## EM05 repeating grab and EM06 guard actions

Matched 19 functions, 8,130 instruction bytes, 133 table bytes
and 96 data bytes. The survey counts 5,764 reviewed game
functions, 79 generated matches and 179 unclassified entries.

## EM08 attacks and paired shots

Matched 11 functions, 4,790 instruction bytes, 76 table bytes
and 18 data bytes. The survey counts 5,775 reviewed game
functions, 79 generated matches and 168 unclassified entries.

## EM08 grab, flight and idle

Matched five functions, 3,704 instruction bytes, 61 table bytes
and four data bytes. The survey counts 5,780 reviewed game
functions, 79 generated matches and 163 unclassified entries.

## EM09 capture, cloud and trail

Matched seven functions, 3,921 instruction bytes and 199
table bytes. The survey counts 5,787 reviewed game functions,
79 generated matches and 156 unclassified entries.

## EM10 slide, rush and homing shot

Matched five functions, 3,391 instruction bytes, 48 table bytes
and four data bytes. The survey counts 5,792 reviewed game
functions, 79 generated matches and 151 unclassified entries.

## EM11 melee and aimed shots

Matched six functions, 2,836 instruction bytes, 52 table bytes
and 90 data bytes. The survey counts 5,798 reviewed game
functions, 79 generated matches and 145 unclassified entries.

## EM12 input and movement

Matched ten functions, 3,542 instruction bytes and 56 table
bytes. The survey counts 5,808 reviewed game functions,
79 generated matches and 135 unclassified entries.

## EM12 leap, bait and escape checks

Matched ten functions, 6,082 instruction bytes, 148 table bytes
and 132 data bytes. The survey counts 5,818 reviewed game
functions, 79 generated matches and 125 unclassified entries.

## EM15 lunges and EM22 grip

Matched 12 functions, 7,425 instruction bytes, 445 table bytes
and 468 data bytes. The survey counts 5,830 reviewed game
functions, 79 generated matches and 113 unclassified entries.

## EM23 charged shot and EM25 bursts

Matched eight functions, 4,188 instruction bytes, 88 table bytes
and 60 data bytes. The survey counts 5,838 reviewed game
functions, 79 generated matches and 105 unclassified entries.

## Standing and low pickups and player bait

Matched four functions, 1,404 instruction bytes and 16 table
bytes. The survey counts 5,842 reviewed game functions,
79 generated matches and 101 unclassified entries.

## Cutscene props and joint light

Matched seven functions, 2,322 instruction bytes and 2,868
data bytes. The survey counts 5,849 reviewed game functions,
79 generated matches and 94 unclassified entries.

## Actor playback, speech and camera tracks

Matched eight functions, 4,332 instruction bytes and 24 BSS
bytes. The survey counts 5,857 reviewed game functions,
79 generated matches and 86 unclassified entries.

## Branch selection and scene images

Matched three functions, 2,059 instruction bytes and 44 BSS
bytes. Corrected the base of the scene image records and
rechecked their reset. The survey counts 5,860 reviewed game
functions, 79 generated matches and 83 unclassified entries.

## Scene command interpreter

Matched one function, 4,732 instruction bytes, five string
bytes and 32 BSS bytes. The survey counts 5,861 reviewed game
functions, 79 generated matches and 82 unclassified entries.
Added scene command replay to the disc tests.

## Actor command interpreter

Matched 5,623 instruction bytes, 44 bytes of jump tables and
ten string bytes. The survey counts 5,862 reviewed game
functions, 79 generated matches and 81 unclassified entries.
The disc test now runs both interpreters for every cut.

## Resource pool and file queue lifetimes

Matched four functions, 217 instruction bytes, four generated
routines and two initializer slots. The survey counts 5,866
reviewed game functions, 83 generated matches, 26 pending
startup entries and 77 unclassified entries.

## Lobby and graphics initialization

Matched 18 generated functions, 396 instruction bytes, 72
initializer table bytes and 144 BSS bytes. This leaves 101
generated matches and eight pending startup entries. Game
function counts are unchanged.

## Local mute lists and polling

Matched 13 functions, 1,483 instruction bytes, two generated
routines and their initializer slot. The survey counts 5,879
reviewed game functions and 64 unclassified candidates.

## Voice registration and routing

Matched 20 game functions, 2,227 instruction bytes, two generated
routines and one initializer slot. The frame pump's final forwarding
inline calls XVOICE directly and remains external. The survey counts
5,899 reviewed game functions, 105 generated matches, 43 unclassified
candidates and four pending startup entries.

## Framework calls and font lifetimes

The function survey accounts for 5,899 reviewed game functions,
109 generated contributions and 397 excluded library entries.
The last four generated routines and two startup slots belong to
two font objects. The direct-call check places 2,718 calls to 320
targets outside the two survey regions. The framework boundary
uses call and data evidence, without a matching SDK object set.
Initialized data, BSS gaps and the final source review remain open.

## Actor action and behavior tables

Matched 35,280 bytes across 78 action tables and 63 behavior tables,
including one unreferenced copy. A separate directory walk checks the
referenced sets, table lengths and all 456 distinct callback targets.

## Actor voice variants and frame cues

Matched 11,144 voice bytes and 27,536 frame-event and pointer bytes.
The actor directory tests check the voice extents and walk all 49
event tables to 366 distinct sequence addresses. They verify the
three interior references and the terminal record of each sequence.

## Actor records and directory

Matched 107 records and the 114-entry pointer directory, 11,584 bytes.
All six table references in every record now resolve to source data.

## Shared session and stage state

Matched another 500 bytes of BSS layout. Remaining external game
state labels for the two stage layouts and the Ayame charm list
are interior references to existing contributions.

## Archive page directories and warning image

Matched 9,528 bytes of directory entries and archive paths. Tests
check the load, mission, narration and split page ranges. The embedded
warning DDS now has a separate build rule and asset count.

## Scene geometry and shared names

Matched 4,760 bytes of scene area groups, geometry pointers and
bindings plus 40 BSS bytes. Tests cover directory membership, shared
geometry, trailing area IDs, stage 3 shifts and global name uniqueness.

## Developer menus and memory card art

Matched 5,860 bytes including 102 debug rows, seven page pointers
and counts, six card directories, the icon settings and 39 sprites.
Tests follow both character columns and each archive's extent.

## Alternate skeleton and presentation tables

Matched another 1,756 bytes including a 31-joint pose, jump profiles,
attack windows, mode labels, artwork directories and presets. The
tests check parent chains, duplicate jumps, archive ranges and list
pointers.

## Additional effect and stage data

Matched 3,263 bytes, including warp storage, the ring and glyph edges,
stage and cloth placements, geometry records and the two retained K2V
paths. Tests cover the empty warp groups, UV and ring geometry, and
the layouts and stage 30 model selection.

## Exception table boundaries

Accounted for three more unwind maps with 116 bytes of separately
relocated metadata. The build checks 2,732 exception bytes in total.
All four folded handlers now have tests for the two surviving tables.

## Source and preservation boundaries

The full build now empties all compiled and asset slots before linking.
It generates the alignment, checks the unreferenced BSS extents against
their neighbors, and checks absolute references into gaps. See
[the file and storage breakdown](docs/BOUNDARIES.md) for the inferred
boundaries. Tests reject missing objects and unexpected gap references.

## Offline progress report

Added a disc-free objdiff v2 report using the function extents, review
ranges and link map. The full build independently recomputes the 6,405
extents from the imported file. The report lists 5,899 game functions
in 1,371 translation units, with switch data separate from instructions.

## Alternate scenes and final source pass

The disc check scans 738 file names and headers plus the first decoded
word of each of 8,466 media entries. The only identified executable is
default.xbe. Checked 223 additional scene files and the three alternate
Japanese caption tables. The two relative-delay scenes explain the
shared 0x99 command. Updated field names for both command readers,
the draw queue, Tesshu cleanup and the enemy timer.

## 2026-12-18 · Final verification

The source snapshot at `91f06f8` passed the pinned full build, the 63
Python tests, host fixtures, Ruff, direct-call audit and ISO checks.
The build matched 6,008 functions including generated code, 721,512
bytes of initialized data, 2,732 bytes of exception code and tables,
and 23,480,766 bytes of named BSS. A separate workspace rebuild and
`cmp` agreed with the original file and its SHA-256 in SOURCES.md.

The direct-call audit found 48,872 calls, including 2,718 calls to
320 distinct external targets. The report matched in a checkout without
any game files. Console and live network behavior remain untested.
