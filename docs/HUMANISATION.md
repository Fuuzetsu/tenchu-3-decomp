# Source review

All 5,899 game functions in the Xbox inventory have matching source
and a reviewed entry in [the range index](../config/review.txt).
[The link map](../config/symbols.txt) gives each address, source path
and decorated name. These notes record the source review by Codex.
The original developers' names and types are generally unavailable.
Names reflect the strongest evidence from access patterns, callers,
asset formats and the executable. Where only an offset, initializer
or unused slot is known, the source records that limitation.

The inventory includes 4,495 functions under `stage`. That directory
includes the player, enemies, missions, effects, events, networking
and most gameplay callbacks. Another 1,404 functions cover the
renderer, models, audio, cameras, collision, save system, front end,
math and other shared systems. No inline assembly or raw instruction
substitutes are used to match game functions. The nine NV2A vertex
programs have separate instruction sources. Compiler helpers and
library entries are listed separately in the [coverage breakdown](BOUNDARIES.md).

The notes below follow recovery order. Later entries refine earlier
names and classifications. A byte match establishes what the pinned
compiler emits. It cannot distinguish every equivalent source expression
or recover the intent of unused fields.

## Reading by topic

| Topic | Selected notes |
| --- | --- |
| The frame loop | [Application update](#application-frame-update), [controller polling](#controller-polling-and-repeat), [contact detection](#frame-contact-detection-and-scheduler) |
| Actors | [Records and directory](#actor-records-and-directory), [positioning](#actor-status-and-positioning), [animation blending](#actor-animation-blending-and-shared-motion) |
| Combat | [Enemy profiles](#enemy-combat-profiles), [joint stealth kills](#joint-stealth-kill-choreography) |
| Stages | [Map loading](#stage-map-loading-and-selection), [terrain and camera clearance](#terrain-sampling-and-camera-clearance) |
| Sound and cutscenes | [PCM sample banks](#pcm-sample-banks-and-playback-queue), [speech and camera tracks](#actor-playback-speech-and-camera-tracks), [alternate scenes](#alternate-scenes-and-retained-state) |
| Interface | [2D drawing](#2d-drawing), [title and mission selection](#title-and-mission-selection-flow), [save files](#save-file-storage) |
| Platform interaction | [Online lobby](#online-lobby-controller), [framework and font lifetimes](#framework-calls-and-font-lifetimes) |

## 2D drawing

* The first 25 functions from 0x11000 through 0x134e4 comprise the queue,
  eight vertex submission paths and four deferred overlay methods. The 14
  entries from 0x2aa430 through 0x2aa5d7 pass a cursor through the packet
  API. The channel swap at 0xc2ec0 converts packed RGBA bytes for the Xbox
  vertices. All 40 bodies have been reviewed. The constructor invocation
  at 0x33b230 is compiler-generated from the queue definition.
* An untextured vertex occupies 20 bytes, a textured one 28. Only one
  representation is drawn at a time. The queue compares the first Z at
  byte 8 of either layout. Insertion leaves equal depths in submission order.
  The fan repeats its initial vertex and advances just the second vertex.
  Its 84-byte scratch space has room for three vertices, but only two have
  identified accesses. The repeated coordinate assignments retain the
  actual load and rounding order.
* Width and height are unsigned. The cast before UV division matters for
  the x87 conversions. Sprite coordinates at the far edges subtract one
  texel after the shift. Fan inputs do this only on V. Shaded quads may
  instead divide S and T by Q. The flush restores six stage fields, resets
  depth and shading and switches address mode back to wrap after clamped
  draws. Do not add extra state restoration.
* The two queue words at 0x24010 and 0x24014 are copied to command bytes
  0x80 and 0x84 in some paths. This renderer never uses them in flush.
* The routine at 0x133f0 copies a 48-byte rectangle for the screen fade.
  The one at 0x13470 copies a 64-byte sprite for the pulsing indicator.
  Submitting the indicator selects texture 5. Until then, its pending
  flag suppresses the split-screen divider. Other sprite builders use
  the last four words for texture, width, height and delay. The last
  two words of the rectangle remain unidentified.
* The packet cursor passes through several calls that do no work on
  Xbox. The link map assigns the cursor wrappers and a float bit
  conversion to 0x2aa5d0. The sprite preparation call at 0x13c50
  shares the empty task body with other no-ops. Each address counts once.
* The low byte of the blend word selects a mode. 0x44 gives normal
  alpha blending, 0x48 adds, 0x42 and 0x46 both use reverse subtraction
  and 0xaa temporarily clamps the texture coordinates. With blending
  enabled, zero requests a [movie frame](#movie-playback-and-preview-textures).
* The shift by 32 in the blend decoder is specific to the pinned compiler
  and target. Its result is unused. These sources target the original x86
  behavior and make no portability guarantee.

## Screen effects and stage setup

Reviewed 13 functions at 0x98240, 0x27bb30 and 0x2b17c0 through 0x2b2693.

* The stage selector is used both with the current stage word at 0x18e412c
  and with special presets. It contains 25 distinct branch destinations
  and 251 one-byte selectors. Presets 26 and 151 share the same path.
  The projection depth maximum is copied into the viewport at 0x9c52c
  and 0x9c9a9. The writes at 0x8e3d94 and 0x8e3da4 set the far and
  near margins of camera 2. See Camera setup below.
* The retail file contains 22 direct references to 0x18fc1d8 and seven
  to 0x18fc674. Every one writes a value. The former is set by camera
  initialization, the credits and setEnvironment. The latter appears
  in mission loading, the credits and setEnvironment. No direct read
  establishes the purpose of either setting, so the offset names remain.
* The Xbox fog setup writes zero to all eight color bytes, even when its
  caller supplies a color. Its start and end words use the same return
  instruction sequence as passPacket. The two signatures share one
  implementation in the link map.
* At 0x2b2190, opacity and the independent dimmer are tested as integer
  words. A float comparison changes the negative-zero case. A fade spends
  one final frame at a zero counter before it is considered finished.
  The fade rectangle is deferred, the dimmer is submitted immediately.
* The gamma tables are filled by the loops at 0x5c9e0 and 0x5cab3.
  The dispatcher at 0x212b1b combines the shared and per-player masks
  before applying a changed ramp. The letterbox uses different top and
  bottom bar heights.

## Mission results

Reviewed the four functions at 0x2b1390 through 0x2b17b5, the 60 item
limits, the two player inventories and the two mission statistics records.

* The score display at 0x25191f consumes the result of 0x2b1700. The kill
  paths near 0x206cd4 select the counters at offsets 8, 10 and 12. The
  first detection costs 180, further detections cost 30 and this component
  bottoms out at zero. Only the ScoreBonus input code increments the
  word at offset 0x16. Each use adds 100. The total at 0x2b1700 and both
  results screens now share the same scoring constants and sighting rule.
* The word at offset 0x18 has two roles. After a Continue restores the
  player, 0x2a58f6 increments `continuesUsed`. The score deducts 200 once
  for any positive count, even when that takes the displayed stealth
  subtotal below zero. In split screen 0x2a3583 instead credits both
  players with a joint stealth kill. See [cooperative objectives](#cooperative-objectives-and-status-displays)
  for the two ways that shared kill can earn a reward.
* The score renderer caps the magnitude at four digits and reserves room
  for a sign even for nonnegative values. The single digit routine uses a
  different texture row. Keep the half-texel offsets. The call to
  prepareSprite uses the [shared empty body](#2d-drawing) at 0x13c50.
* Reward lists are spaced 52 bytes apart in the caller near 0x2aba49.
  The search can fall through to a fourteenth entry. The price is used
  in the calculation at 0x2b0603 and the purchase check at 0x2cb322.
  The signed limits at offsets 2 and 3 are tested at 0x2cb2ef and
  0x2b1697 respectively. The reset at 0x2c0420 clears 0x10c bytes per
  inventory including four trailing bytes outside its 66 stock entries.

## Inventory and carried items

Reviewed 19 functions from 0x2c0420 through 0x2c0ee0 and 0x2c3060 through
0x2c3717, the 66 default stock records and 14 starting-item records.

* The 0x38-byte per-player loadout contains a stage callback at offset
  0x14, then four-byte slots. The seven-type limit leaves one spare
  record. The copy in removePlayerItem includes this record, which
  doubles as the pickup timer and status. The separate 0x1e-byte list
  has space for seven slots. Slot zero normally holds the grappling
  hook. The down shortcut starts on the healing potion. Item names in
  [the starting sets](../src/items/starting.cpp) follow the action
  table at 0xb5960.
* At 0xb5d50 the caller combines the action state with persistent
  camouflage or disguise. At 0x2c0660 only the first matching state
  selects an item restriction. Wall cling tests bit 4 in the item
  flags, low stance tests 8, disguise tests 0x10 and ceiling cling
  tests 0x20. Concealment and wall camouflage block use if none of
  those earlier states matched. The default table sets no 0x10 bit.
  The [host test](../tools/tests/item_dispatch.cpp) checks the order
  with shuriken and caltrops.
* Byte 5 of the bag holds a deferred item ID and two control bits.
  After unlocking a door, 0x2c0660 sets 0x40. The HUD at 0x2c1270
  replaces that with 0x80, shrinks the icon and consumes the item
  once the countdown reaches zero. The low six bits retain the ID.
  The next two bytes have an independent role. Actor track command
  0x5d at 0xbacd0 sets a stock reward. Player teardown copies the bag
  back and 0x2c3060 credits one copy when storing it.
* External item codes start at 10000. Stock, rewards and slot records
  use unbased IDs. The reusable flag prevents normal consumption.
  Equipment exchanges replace the selected ID with the old equipment
  and can then remove it. A bow pickup (ID 33) adds three uses.
  The limit of 25 applies to an existing stack after byte conversion.
  New stacks take the input byte directly. The stock helper checks 99
  after storing a 16-bit quantity.
* Two searches initialize an unused local. The discardItem search
  tests only the list size for truth. A missing item in a nonempty
  list can cause out-of-range reads. Preserve the original loop.
  Selection repair in takeItem compares the removed slot with the
  preceding slot, then either invalidates selection or steps back.
* Stage 17 selects the four records at 0x4f2c58. Stages 20 through 25
  use one record from 0x4f2c40. The following five records are contiguous
  and have the same shape, but are not reached by this routine.
  The general preset uses the four records at 0x4f2c30.

## Stage areas and item actions

Reviewed the twelve functions in the stage area ranges, the three boxes
and the pointers to active mission, trigger list and area maps.

* The teardown loop at 0x213169 visits sixteen map pointers. Each map has
  byte offsets to layers. The floor calculation clamps positive Y to zero
  and selects a layer by truncation. The range check includes both far
  edges. A missing map or a point out of range returns signed byte -1.
  The 0x217830 wrapper turns this into area zero. The current area is set
  from this wrapper at 0x21a1a0 and 0x21a4e5.
* Using a door key (ID 49) on stages 2 and 3 requires the correct
  area, an inclusive player box test and a matching locked door. The
  first such door is unlocked. The definition index selects a 0x38-byte
  record. Each door has stride 0x34c. The enclosing task is installed
  at 0x231d1c.
  In stage 3, Tesshu uses area 78 and the other characters use area 93.
  In stage 4, Ayame can use the powder box (ID 50) only in area 49.
  This path goes directly to the item action. The default callback
  returns -1 for ordinary handling.
* StageBox stores X limits in ascending order and Y and Z in descending
  order. The box test returns its second argument inside and one outside.
  The midpoint function preserves subtraction, division and addition in
  that order. Positions are copied in 16-byte units and matrices in
  64-byte units through the game's two wrappers around external memcpy.

## Stage lighting

Reviewed 13 functions in the light and area setup paths, all 35 stage
presets, 124 light ranges with 1,470 distinct entries, 14 ambient colors and
two volume presets. Their disjoint definitions cover 0x4a9640 through
0x4b52e3 continuously. The reset vectors follow them.

* A preset occupies 28 bytes. Its pointers, two counts, three ambient
  components and the special ambient slot for stage 16 are read by
  0x212080. Stages 20 through 25 share arrays with stages 10 through
  15. The volume pointer of stages 0, 16 and 28 is valid despite a zero
  count. Only stage 4 loads a volume in this path.
* A source light is 32 bytes. Position and color are copied as vectors
  and both W components are then replaced. Only the low byte of the
  flags becomes the light type. Area changes load additional groups into
  slots starting at 4, clearing through slot 25. Array boundaries use
  the immediate references and group list pointers. The list entry at
  0x4bbd78 counts 30 lights from 0x4ad650, reaching 0x4ad9f0, which is
  also the beginning of the next group. Two stage 17 groups have 22
  records apiece and counts of 21. The additional records are retained.
* There are 64 live slots. Dynamic allocation starts at 48 and rejects
  only counts greater than 16. The original can write past the array.
  The reset does not initialize every field. The dynamic clear touches
  only the enable words and dynamic count.
* The pinned compiler's selectany attribute gives each named global an
  independent COFF section. Every section is linked and checked, including
  pointer relocations in the stage table. The macro has no code effect.

## Vectors, angles and random numbers

Reviewed the 25 game functions tagged with this heading in the review map.

* The distance routines use X and Z for horizontal distance, or all
  three coordinates for spatial distance. A local float stores the
  squared result at single precision before the x87 return. The fourth
  component is untouched in scaleXYZ and taken from the second input
  in subtractPosition. The full-vector versions operate on W as well.
* The turn helper tests the direction of the signed difference and
  reverses it only for an absolute difference greater than pi. The
  wrap loop includes both endpoints. headingTo wraps the result again.
  The x87 store and reload of the absolute value enforce rounding.
* The integer limit in randomBelow multiplies the runtime random value
  before float conversion. The factor is exactly 1/32768. The underlying
  random generator and mathematical library calls are external. The
  float entry points at 0x29610, 0x98670 and 0x98c70 have the same
  float-to-double forwarding convention and remain outside the recovered
  functions pending runtime boundary review.

## Model lighting queries

Reviewed the seven functions connecting stage activity, actor state and
the model's lighting choice. The renderers at 0x2382e4 and 0x23975c index
ambientColors with the halfword at offset 0x17e. Both stage-selection
branches preserve slot 8. The caller at 0xacde0 computes an unused model
pointer before its two early exits.

The proximity query considers fixed slots 0 through 31 and the dynamic
range starting at 48. It filters at 2.5 times the radius, keeps earlier
slots on ties and still computes a strength for slot zero if both lists
are empty. There is no clamp below zero. Both loops use the same ordered
insertion operations. In the volume query the quadrant count is initialized
before the outer loop and never reset between volumes. Signs are determined
after conversion to integer, while distances use floating point.

## Lighting geometry

Reviewed 24 functions covering all eleven implementations assigned to
0x19d20f4, surface tests and vector operations. The slot at actor offset
0x544 selects the map in the stage 7 callback. Stage 3 can return values
through four. The two final assignments at 0x22dbc2 and 0x22ed92 share
the constant-one implementation.

* The ten tables hold 104 patches of 72 bytes each. Each starts with two
  integer heights followed by four homogeneous points. The rectangular
  test reads X from corners 0 and 1, Z from 0 and 3. The triangle test
  reuses the middle edge for the second triangle. Its return distinguishes
  them. The sloped case computes a plane height and rejects a vertical
  plane. The 0x22d370 loop processes only the first nine of ten records.
  The three stage 3 raised areas have a separate five-float layout.
* The default at 0x21d215 can use area minus one without a guard for area
  zero. In stage 5, the post-incremented patch indices change even when a
  test succeeds. The actor's stage position at offset 0x258 is separate
  from its position at 0x20.
* The four-component math wrappers copy XYZ to temporary API vectors.
  Normalization retains W. The cross product explicitly clears W. The
  D3DX-style constructor, dot product, cross product and normalizer are
  declared externally. The direction of subtraction and the final W
  store matter in the in-place add and subtract operations.

## Matrices and projection

Reviewed 29 functions. Rotation appends the new matrix to the base.
The three-axis helper applies Z, Y then X. The general combine helper
passes its two input matrices to the external multiplier in reverse
order. The view helper adds the eye position to the direction to get
the target point. Scale changes the basis and preserves the fourth row.

* The shared matrix at 0x8c5f20 is written one element at a time. The
  API transform paths use either input W or one, while the scalar
  projection at 0x99490 takes XYZW for the first three rows and sums
  the last row with four factors of one. It returns the undivided float
  W alongside X and Y with four fractional bits and integer Z.
* The bounds path at 0x987c0 assumes input W of one, derives W from
  the point and converts W times its reciprocal to an integer. It
  compares X against the low bound with greater-than and the high bound
  with less-than. Y uses offset 0x10 at both addresses, beyond the
  corresponding four-word bounds. The unused local retains four bytes
  of frame space. Its original type and name are unknown.
* Constructors, vector addition, API transforms, matrix setup and the
  matrix product remain external calls. Multiple default constructors
  have a single address at 0x301f00.

## Projected lines and cylinders

Reviewed four functions. The two sets of three bounds have matching Y
limits and different X windows. Camera initialization selects the widest
pair. No other direct selector call has been identified. The clipper
tries vertical edges first, then horizontal ones. Both intersections
start at endpoint A, including after it has been clipped. The signed
integer divisions truncate. Only X and Y change.

At 0x1f8e2c the caller draws up to sixteen line segments with different
colors at each end. The port passes visible segments to the cursor stub.
The cylinder caller at 0x1f8083 uses a separate triangle path. Each
of its 30 segments spans 12 degrees and emits two triangles with negated
Y coordinates. There are no end caps.

## Matrix inversion

Reviewed the six routines at 0x977e0 through 0x97dbb. The camera setup
calls the first routine with the input before the output. It builds a
4 by 8 augmented matrix, reduces it and copies the right half even if
the recursive determinant is zero. Partial pivoting considers the largest
absolute value below or at the current row and keeps the earlier row on
ties. Column skipping stops at column 2. Both recursion checks compare
the row with 3. A missing pivot is stored as minus one.

## Vector interpolation and orientation

Reviewed 15 functions. Interpolation clamps at both endpoints and
weights all four components. The degree helpers divide by 180 before
multiplying by pi. The radian sine adapter calls the same external sine
as the X coordinate of the cylinder. The tangent approximation uses a
continued fraction with odd denominators from 19 down to 3. Its range
reduction subtracts the quadrant index directly.

The rotation templates at 0x474200, 0x474240 and 0x474280 provide
invariant axis and W coefficients. Each helper sets the other four
coefficients before multiplication. The XYZ path tests the bits of the
Z angle, so negative zero still invokes the third rotation. Both angle
calculators use negative X and Z for yaw. The unit normal uses edges
from the first vertex and clears W. Its array of API vectors causes
MSVC to emit the shared 0x169c0 constructor iterator. This is counted
as generated code. Vector subtraction and normalization in that helper
remain API calls.

## Camera setup

Reviewed 14 functions. The four 0x1b0-byte cameras at 0x8e39d8 end at the
first mission statistics record. The primary pointer initially selects
camera 0. At 0x294de7 the player controller uses camera 2, which explains
the two margin writes in setEnvironment. The secondary camera is slot 3.
The two views have separate eye, direction, up, target, view matrix and
view-projection matrix fields. The identity at 0x18fc198 is set at
0x212c92. Camera and viewport fields without verified uses are left unnamed.

* Three 0xa4-byte viewport records have distinct X centers. The split-screen
  bit selects the left viewport for the first player. The second uses the
  right one. The culling widths are 4000 and 3776. Both use 648 by 452
  for the second clip transform. The projection calculation also performs
  a local matrix product whose output is discarded.
* The depth path uses the primary matrix for both cameras. It projects
  points along the line of sight at the target distance plus and minus
  separate margins. A nonpositive margin disables its calculation.
  Both depth results are clamped to the range 0 through 0xffefff.
* The aim helper moves the reference height from 30000 to 32500 when the
  eye is within 100 units of it. A vertical view uses negative Z for up.
  The basis stores normalized up and forward with W set to one. Its right
  vector is their normalized cross product. Euler extraction treats the
  two singularities separately, then selects the less sensitive divisor
  for the Y angle. The comma expression in LOAD_ANGLE preserves the two
  register-to-register comparisons emitted for negative Y and Z bounds.
* The vector helpers differ in their handling of W. One copies the second
  input W, a scaled offset clears it, the in-place sum adds it and the
  two-pointer normalizer retains it. The square function squares all four
  components. Depth uses just its first three results.

## Camera playback

Reviewed 36 functions. The controller allocated at 0x294d90 is named
PlayCam in the executable. It uses the same storage at 0x284 for mode 49
shots and mode 50 stage events. Event playback takes precedence. On exit
a previous shot is replaced by the follow mode. The modes share a
three-sample displacement history, weighted 50%, 30% and 20% from newest
to oldest. Shot and event paths have distinct filter functions. The
normal camera filter also limits the displacement except in mode 13.

* The 12-step loader visits the event file, shared shots, first player
  and optional second player. Successful reads fall through to readiness
  checks. The file names, positions and lengths were checked against the
  supplied disc's Media/k2/CAMERA directory and BIN/CAM.BIN. Each of the
  15 standalone resources matches its indexed archive range. EVSTG17.CAM
  begins at byte 39968. The stage 17 executable entry is 39967. The
  recovered table preserves this. The 30 stage entries end before a
  zero word whose ownership remains open.
* The four HCM file lengths agree with a 12-byte header followed by
  4-byte sequences, 8-byte phases, 28-byte shots, 24-byte paths and
  16-byte orbits. Each character bank has 23 sequences and the shared
  bank has 32. All phase ranges fit. The eleven EVSTG files contain a
  4-byte header, 4-byte sequences and an aligned array of 80-byte keys.
  All sequence ranges fit those arrays. No asset files enter the build.
* Each key sets a starting eye and target. The three motion branches use
  direct steps, weighted smoothing and proportional movement. They retain
  the original subtraction of the hold period and the unguarded division
  by the motion frame count. The time adjustment uses 5/6 for frame counts
  and 1.2 for rates. The name Timing50Hz describes this inferred timing.
  The skip test uses the release mask computed at 0x251002. A missing
  sequence ID leaves the existing sequence index in place.
* Orbit construction derives yaw, removes it to obtain pitch, translates
  relative to the target and rotates both points about the anchor.
  The heading interpolation wraps both the increment and the result.
  The translation and vector transform API calls remain external.

## Camera shake and collision

Reviewed 14 functions. The 15 presets are grouped by the three ways the
camera moves. The vertical and horizontal effects use integer division
and spend two frames on one side of the center and three on the other.
The upward and downward pushes use separate rise and decay intervals.
All four attenuate between 1000 and 2000 units from the eye. The zoom
pulse changes focal length directly and ignores distance. Reset restores
the appropriate center for each split-screen viewport.

The common 0xa0-byte collision body follows the same task layout on
actors and cameras. A trace returns a 0xf0-byte record with a face at
0x90. The normal helper copies three components and writes integer zero
to W. The camera tests the line from target to eye. Face flag 4 requests
response 2, but a subsequent stage hit always sets response 1. The result
is placed back along the original ray at the hit distance. A clear shot
also checks surface attributes 13 and up with a stage-dependent margin.
Stage 4 uses an area test at a fixed point to select the margin.

## Task scheduling

Reviewed 11 functions. HEADER and FOOTER bound a doubly linked list by
signed priority. Only four characters of a task name are kept. New tasks
precede others at the same priority. The priority pass follows the moved
node's next link. Clearing TaskActive defers unlinking and release until
dispatch visits the task. The dispatch pass selects between two callbacks
using the suspension state and the group byte. Group 128, used by the
camera, continues its normal update during gameplay suspension. Both
sentinels use the same idle callback at 0x1e6e10.

## Resource memory

Reviewed nine methods of the pool used by the task system, camera banks,
collision arrays and file queue. The arguments at 0x5cba4 establish a
16 MiB buffer, 256-byte blocks, an 8192-byte bitmap and 8192 allocation
records. The last record ends at the fog range variable. These arrays
are BSS. Their extent is checked separately from initialized image bytes.
The pool's known members end at 0x18fe6f4. The four bytes before the
queue remain unassigned.

The bitmap is toggled on both allocation and release. A run ending at
capacity fails the search. Allocation failure clears just one byte of
the caller's pointer. A record keeps the address of the supplied handle,
but lookup and release compare the actual buffer address. This allows
allocateTask and unlinkTask to use different local variables. Resize
releases the old allocation even on failure and copies complete blocks
without clearing any extra space. The pool reset frees buffers only when
it owns them. Its delete, copy and fill operations stay external.

## File and resource requests

Reviewed 15 functions. The 0x1020-byte queue occupies the space between
0x18fe6f8 and the stage byte at 0x18ff718. An event wakes a worker thread
for one operation. Polling a completed request advances the queue and
signals the next. The 32 records are 128 bytes each. The path starts at
offset 24. Its declared array occupies the remaining room in the record.

* Both synchronous and threaded transfers retry a short transfer once
  when the unsigned difference reaches 2048. Their write paths set the
  file end at different offsets. The synchronous path uses the start
  offset and the threaded path adds the requested length first. A second
  short threaded transfer sets the error flag but still returns one.
* The resource API tracks eight outstanding requests and pointers to
  one-byte completion flags. It concatenates the media root, k2 and a
  path, then drops the last two characters. This explains the trailing
  `;1` in the camera archive name. Full arrays have no explicit rejection
  path in enqueue or the resource wrappers. Keep that behavior.
* The 512-byte local path at 0x1f25e0, 0x1f26d0 and 0x1f2780 lies below a
  stack cookie at EBP-8 and a slot index at EBP-4.
  With locals named slot and filename, Win32 cl 13.10.3077 places the
  slot above the first stack buffer. Automatic /GS then inserts the
  cookie at the correct position and matches the check and return.
  This supersedes the early inline assembly workaround. The 13.00.9466
  probe also added a pair of XORs absent from the Xbox code.
  Platform and CRT code are external.

## Compressed assets

Reviewed the three functions for initialization, decoding and allocation.
The wrapper at 0x2d1d00 uses a 0x103c-byte frame with the decoder at
EBP-0x1038. The highest initialized word in that structure is at 0x1028.
The final word in the declaration reserves room for possible padding.
Here the compiler's /GS option matches directly, including the stack
probe, cookie load and final check. Both compiler helpers stay external.

The LZSS stream consumes flag words most significant bit first. A set
bit reads a literal. A clear bit reads a pair containing an absolute
12-bit window position and a four-bit length minus two. Position zero
terminates the stream. The write position begins at one, wraps modulo
4096 and advances during overlapping copies. The local stream variables
are grouped in stack order. Initialization records the three streams
separately, even though the decoder rereads their offsets.

The OVER files belong to three Game Over sequences. The names, file
lengths and 16-byte entry records at 0x4a6f90, 0x4a89d0 and 0x4a8c30
describe all bytes of the nine supplied files. The last group rounds
the read size up to a sector. The third sequence uses 540 samples in
three arrays of 16-byte vectors after a 16-byte header. Other entries
include K2Tx, KMDv, TEXx, MTLt and Activision PS2 MDL headers. No
executable content was identified in these archives.

The optional disc test expands all 48 entries with an independent
backwards-distance implementation and the recovered decoder. Their
14,189,136 output bytes agree. This is a host-side functional check.
The Xbox code and table comparisons run separately.

## Game Over messages

Reviewed ten functions and the three character archive indices. The
0x60-byte F_Read task keeps a private ready flag and sets its caller's
completion byte before deactivating itself. The file-buffer allocator
ignores its first argument, which is 64 in the checked calls. Release
clears only the local copy of the pointer.

The three sprite builders establish the W field, texture index and
cached width and height. The tile and region paths offset UVs by half
a texel. Their signed division by two rounds toward zero. The full layout
path uses arithmetic shifts for Y and height. It leaves the second depth
and both W fields untouched.

GOMes is a 500-byte task with seven sprite packets. The first six
share a rising alpha, while the bottom strip retains its own. The
character selector, environment presets 100 through 102, delays of
200, 230 and 400 frames and the riki, aya and tetu filenames agree
on the order Rikimaru, Ayame, Tesshu. The vertical and horizontal sets
are one 2 by 3 by 7 array. A nonzero displacement from the array base
in the second branch reproduces the separate ADDs in place of an LEA.
The horizontal layouts specify texture 19. The draw path still selects
slot 46. The game contains additional language records for absent files.
Only the nine archives on the supplied disc enter the functional test.

## Saved progress

Reviewed five functions. The load path checks a 0x434-byte payload and
a separate platform signature. Reset copies 269 words from the default
record, then 246 words from its progress field at 0x58 to the live state.
The same 0x3d8 bytes are copied into a separate snapshot before missions.
The retry path at 0x2a64f9 restores only the three inventories and their
funds. The money field for character 2 at 0x1ba2c4c starts at 1000 and
is updated by the shop and results paths.

The 32 item/count pairs per character are independent of the 66-entry
stock array. A save needs the active flag, ownership bit and persistence
table entry. Empty saved slots use ID -1. The all-items input at 0x251be6
instead traverses each character's menu and uses the stock limits.
At 0x2cb122 through 0x2cb21f, four signed links change the selection
unless the requested neighbor is negative.

Three arrays of 14 records follow the inventories. The first byte marks
completion and the second is negative for a locked mission. The results
path at 0x2aad17 compares score first and then time for equal scores.
The default time is 359994. The record's byte at 0xc is also tested
when selecting a mission. Its precise meaning and the group of six
trailing records are still open.

## Settings and game audio

Reviewed 75 functions. The menu digit path clamps to 0 through 9 and
selects successive 16-pixel cells at V = 196. The settings path feeds
save byte 6 to the WMA controller and byte 5 to the effects mixer. It
uses 164 units per step with a cap of 16383. Both level wrappers take
two inputs but pass only the left one to the mixer. The initial release
language is English. The language table and the archive names agree on
the six text variants. The system language call is identified by its
English and Japanese return values and its use in the voice selector.
The meaning of modes 6 and 7 and the full effect of regional mode 4
are still open.

The controller occupies 0x284 bytes at the allocation in 0x2bf5e0.
The 48 effect slots start at offset 0x24. The search origin advances
by one even when the next available slot is further away. A request
for an occupied channel stops the previous sound before resolving
the bank. Ordinary stereo playback uses the greater input for level.
Fixed channels use the left input even when the right one is louder.
Both scale the signed difference by 6400 and divide by the peak.
The zero-volume return precedes that division. The three inputs to
0x2bf550 are all zero at the seven observed call sites. Their individual
meanings are uncertain. Reset starts effect 79 at the origin.

The thousands digit of each sound ID selects common, player 1, player 2,
stage or scene. Only stage effects go through the .ext remapping table.
The stage bank lookup has three characters, 31 stages and three variants.
The scene lookup has seven cuts per stage. The three variant tables
select 63 of the 69 stage bank slots. Stages 20 through 25 reuse
indices 10 through 15. All 59 distinct filenames remain reachable. There are also 18
player bank names. The common bank always points to English. The path
and sound interfaces in the headers describe calls only. The precise
backend state flags are provisional.

Track IDs 1 and 63 both select STM10.wma. Polling copies a file, opens
the stream and reports completion on separate calls. The open loop
retries until the stream is present and is followed by a redundant
failure branch. A similar unused comparison remains in playMusic.
The fade path clamps the mixer level at -6400 but checks the cumulative
change for completion. In game mode 10 it also fades scene effects,
converting frames to milliseconds using the 50/60 Hz flag.

## Media containers

Reviewed 14 functions. The 0xd0-byte objects allocated in the audio
controller use the same loader as m.con and i.con. Their base directory
has a 128-byte path, a handle to the index allocation and pointers into
that block. Its first six words are clear. The following words use
the complement of the first word as an XOR mask. Both texture and
general loaders resize the block after the initial 0x81400-byte read.
The general loader also clears the starting entry at offset 0xa4.

The general lookup compares suffixes in either direction, searching
from the first entry. The folded method at 0x301f00 returns the path
at the beginning of the object. The external comparison at 0x30d28d
folds letter case. The model routines use a distinct case-sensitive
comparison at 0x30ddc0. The disc harness checks the alternate case
of a path in every container. The two transfer paths share state
at offset 0xb8. The single-entry path assumes the lookup succeeds.
The extraction path treats a missing file as complete and uses the
complement of the full length even on the last, shorter chunk.

Independent checks on the supplied ISO account for every byte of the
six containers from the directory to the last entry. The texture
container alone includes a 32-bit size pair per entry. Some of these
differ from the DDS dimensions, so the values used by the game stay
separate. The English and Japanese archives contain exactly the mapped
bank files, stage remaps, English2 scene banks, music, ten3fx.bin,
the English Common pair and the Japanese step pair.

The host test runs both index loaders with each 0x81400-byte prefix.
A simulated queue reports each request busy before completion. For the
largest entry of each archive the retained read and chunked extraction
agree with an independent Python decoder. This exercises actual multi-
chunk reads in e.con and s.con without installing anything on a console.

## Texture directories

Reviewed six functions. The index search copies the final path component
and compares it as a prefix of the stored path. Matches are counted by
iterating the directory. Subsequent reads treat them as contiguous. The
group loader passes zero to reserve the whole group or 0x200000 to reuse
a bounded allocation. Polling returns -1 for pending, zero for complete
or the number of entries decoded. The synchronous case uses an unsigned
limit of -1. Each entry resets the XOR mask even when the I/O is shared.

The compiler places the /GS cookie immediately before the first protected
array in these frames. The names length, i, leaf, name and groupPath put
the first three locals at -4, -8 and -12 and the two buffers at -60 and
-192 with the automatic cookie at -16. The same naming effect explains
the earlier resource wrapper discrepancy. All wrappers now use /GS.

## Texture cache

Reviewed 11 functions. The application setup opens t.con on the object at
0x8ca750, initialized by the entry at 0x33b120. The 0x50d4-byte object
holds an index, a load phase and 512 cache records of 40 bytes each. The
constructor clears all records. Each contains a 32-byte basename, a
reference count and a platform texture pointer. A second load increases
the count. Releasing the final reference clears the drawing queue slot,
releases the texture and zeros the record. The free-slot search can
return null, with no following guard in the retain path.

The immediate loader polls to completion while the queued mode registers
one batch at a time. Both form the qualified path for dimension lookup
and use the basename alone to find the drawing ID. The 266 names at
0x454ee8 correspond to the three 266-element arrays in DrawQueue. Empty
names are present in six slots and name lookup defaults to zero. The
error texture at slot 264 has an embedded DDS, separate from t.con.
Platform resource creation and release remain external.

The compiler emits a private initializer, table entry and exit handler
for the cache. The startup entry registers 0x33b410 with atexit. The
two generated functions are counted separately from game code. The
linker now qualifies these symbols with their source paths, since Visual
C++ numbers them independently in each object.

## Controller adapter and warnings

Reviewed 11 functions. The port presents two player slots backed by
four Xbox controller records at stride 0xdc. The packet adapter tests
the eight pressure inputs against zero, inverts both button bytes and
scales the four stick axes to 0 through 255. It writes 20 bytes and
returns 32. A negative port returns the same count without writing.
Motor power comes from byte 1 of the request and is copied to both
channels. Controller data and graphics interfaces remain external.

The 0x434d28 DDS header identifies the embedded 512 by 256 warning
texture. The ten layouts specify the outer frame, one disc message
and two sets of four controller messages. Drawing expands the frame
from the vertical center for ten frames, limits the borders to 16 pixels
each and adds the middle row when the half-height exceeds 16. The
shared frame function is also called from the save screens.

For a two-player warning, each unplugged controller uses a separate
row. The single-player branch tests the handle before checking for
port -2. The original order is preserved. The interrupting condition
at 0x8c6614 also occurs during save prompts. The two network flags
tested at 0x17010 are named provisionally based on their roles in
the synchronized input and sound-event paths.

## Controller polling and repeat

The seven routines initialize input, poll a player, schedule vibration
and handle menu repeat. The standard vibration call reads a setting for
the physical port. The forced call skips that setting. Both language
branches bind A to confirm and B to cancel.

The packet has active-low buttons and four 8-bit axes. Polling keeps
six-frame histories for both physical buttons and an alternate mask
where left-stick directions replace the D-pad. The two speed thresholds
are 40 and 75 on the larger axis displacement. Below the first threshold
the heading is a full turn. The repeat code uses a separate countdown
for each of 16 buttons on each player.

The zero-returning stub at 0x22f120 is used in several roles. The motor
configuration passes its result as the player index, even for the second
pad. The reset path first clears the axes and then centers them at four.
Both details are preserved.

## Button sequences and dispatch

Recovered the reset, recognizer and per-frame input dispatch. The 31
sequences have 179 steps in total. Each step specifies a context, an
edge mask, a held mask and a player selector. The high bit marks the
last step. The recognizer ignores frames without edges but rejects
extra held buttons. Nine slots require all 32 bits on a 16-button pad
and lack a final step. The additional mask at 0x2516fb excludes some
handlers even if the corresponding sequence is present.

Start toggles the pause bit at 0x5eb2d. Some codes inject that button
after changing player state. The scoring display calls missionScore,
reads timer 2 and divides by 60 frames per second regardless of region.
The item code consumers at 0x2caea7 add funds and replenish enabled
items. The loops at 0x2cd839 and 0x251c45 show that a mission stores
three layout ranks. Unlocking changes negative ranks to zero, leaving
earned ranks alone. The character counts here are 13, 12 and 8.

The host test feeds controller packets through initialization, both
direction masks, history expiry, repeat, vibration, pause, split-screen
and multi-button sequences. Console input, warnings, angle math and the
shared stubs are simulated. Names for modes without active sequences,
the save-option bit and the two multiplier effects remain provisional.

## Frame timers and game modes

Six routines join the existing game-mode getter. Two timers advance on
every tick. The third timer, displayed as mission time at 0x251960, stops
on pause and while bit zero at 0x18fe69c is set. The fourth stops only
on pause. The initialization routine leaves the mission timer intact.
The only direct caller supplies three zero arguments for each tick.
The purpose of the unused local 262 and the first tick argument is
uncertain. Modes 12 and 13 resist both change and swap. The direct
setter guards only mode 13. The host test checks the counters, reset
and a round trip through the item screen.

## Font pages and text layout

Reviewed 24 functions and the two 192-entry spacing tables. The debug
font uses 8 by 16 texel cells. Ordinary Latin text uses 16 by 32 cells.
Both Latin paths share the same line break logic. A bar advances the
line by glyph 1's width and backs up by glyph 32's width before drawing
a space. The space then advances by glyph 0's width. The two widths can
differ, so the next line can start to the left of the first one.

The Japanese path reads 16-bit indices until 0xffff. Indices below 190
use 24 by 24 texel cells starting at row 48 of page 17. Later indices
start at the top of page 124. All four glyph routines add 12 to the
page number for texture selection. The fixed-point Latin path resets
page 1 to zero for Japanese. Other pages are left alone. The color
wrappers restore the default color, even if the caller had set a
different one.

The host test captures submitted vertices. It checks both sides of
the Japanese page boundary, the empty-string case, language rejection,
the shifted start of the second Latin line, pixel spacing, color channel
order and fixed-width debug text. The renderer is simulated.

## Mission skills and ability menu

Nine functions connect saved progress to the active player. Each
character has a 16-entry stage list terminated by -1. The reverse lookup
falls back to zero. Stages 29 and 30 have a separate two-column reward
table. Saving uses the bit for each stage to set the earned byte at
offset 12 of its mission record. Both stages 8 and 9 award the same
Wrath of Heaven bit. Stages 16, 17 and 28 skip ordinary skill loading
and saving. Tesshu receives every skill through a separate branch.
The query at 0x295e80 calls the unlock routine for Tesshu but still
returns the local mask initialized to zero.

The pause menu supplies names for the skill bits, including two names
for the opening combo. The displayed spelling of each label is preserved.
A toggles before cursor wrap, and releasing B closes the list. The host
test exercises mission indexing, save/load round trips, a disabled stage,
the eight-row Tesshu list and the health check. Health restoration skips
a player below one hit point. Its guard accepts index 2 even though the
slot at 0x1bab118 is used as a separate task pointer. Callers here pass
only player 0 or 1.

## Actor suspension and stage tasks

The DeadM task tracks sixteen actors and advances the current slot by
one every tick. The test at 0x2a3ab0 is used to select actors for a
model update at 0x1d7e06. The NEGATE task enables the inverted gamma
ramp for one player until its frame count expires or the actor changes
action. Negative durations run indefinitely. Actor suspension is shared
across effects and uses a nesting count. Split-screen bypasses the count.
Both tasks have alternate callbacks for cleanup at stage end.

All thirteen functions match. The NEGATE allocator requests four bytes
at 0x2a3f55, the size of a pointer, despite accesses through offset 0x30.
The pool rounds allocations to whole blocks. Task destruction marks a
task inactive, so its player index can still be read in the cleanup path.

## Actor status and positioning

Reviewed 26 functions. The event guard checks actor flags, action IDs,
a nesting count and health. Both defeat checks query item 10022. Its
revival role is inferred from the branch that keeps a defeated actor
out of the death-camera path. The camera caller passes a full integer
shot number. The camera stores only its low byte.

The model transform starts at offset 0x110 of the actor. Repositioning
translates six points by the same displacement. Rotation around a pivot
preserves the stage height. The five paired start records all have the
same two positions. Each fourth coordinate becomes the model's heading
before the position is normalized to W = 1.

A three-bit index on a face selects one of eight materials. The map
depends on the stage, with 31 pointers to 13 arrays. The surface test
and model-appearance timer share bit 0x20 of the actor's status byte.
The host tests cover this interaction, the 50 Hz duration, heading
boundaries, and the different decrement order of two adjacent timers.
The effect names and several status bits need further consumer evidence.

## Player camera presets and view boxes

The PlayCam task selects camera 2 or 3 and one of three viewports.
The character table at 0x4d8c54 has three entries, each with a mode
table, offsets and poses. All share 51 modes. The third entry uses its
own offsets but points to the first character's pose bank. The adjacent
third set of 62 poses is preserved independently. Its ownership by
Tesshu is inferred from placement. The reset direction comes from
pose 23 and the initial distance from pose 0. Modes 9 and 16 have a
separate reset branch. Mode 48 can leave the current frame intact.

The view test constructs expanding boxes along the normalized camera
direction. Several callers request five boxes over 5000 units. Each
axis uses a strict comparison and the first matching index is one-based.
A negative player number tests both sets even when only one was populated.
The host check exercises the boundary with opposing unit directions and
the offset selection for all three characters. Eight functions match in
this group. The meanings of the two rates in each mode remain tentative.

## Fixed cameras and region transitions

Six functions match. The player update takes the actor's remapped held
and pressed buttons and the player's raw stick packet. Modes 49 and 50
leave the view to the sequence task. Mode 48 converts the camera into
its previous anchor space before resetting the anchor. A temporary
override can keep view type 4 active while skipping its region update.
Leaving it normally reinitializes the held mode with the region heading.

The 31 stage slots reference nine distinct zones and 13 region records.
Stages 0, 16 and 28 share a table. Stage 3 has three views and stage 26
has two rails followed by a fixed view. When regions overlap the first
inclusive XZ match wins. A miss records -1 but leaves the loop index
one past the final entry for the subsequent access. The fourth vector
components encode angles, distance and motion rate. The camera can cut
on entry, reset or a change over 120 degrees. Subject tracking also
changes the height of the caller's vector. Host tests cover that side
effect, the rail endpoint, distance limits, a shared boundary on stage
26, and pose selection across the three character tables.

## Terrain sampling and camera clearance

Fourteen functions and three pitch profiles match. The stage callback
at 0x19d20e4 selects a height map from a mutable copy of the position.
Local X increases across a row and negative Z advances to the next row.
The two height queries reuse W for intermediate extrema, then restore
it to one for the plane projection. A spread of at least 100 returns
the largest Y. The material variant returns 100 for a missing map
and 1 for out-of-bounds cells. It writes a material only after a
successful interpolation with a result other than 1. The caller at
0x263aa0 can still use the untouched byte. The conversion to float
also reads the unused Y and W of a partially initialized grid index.
Host tests use a synthetic cell with distinct third and fourth corners,
a nonzero origin and spreads of 99 and 100.

The terrain pitch probe samples 110 units behind the subject, with a
minimum horizontal clearance of 80. Two profiles also trace vertically
and keep the smaller Y. Profile 1 bypasses that trace. Independent
orbit angles can change the view direction and set the target distance
to 200. The follow camera grows its collision radius by a tenth of
the remaining distance each frame but can shrink to zero at once.
The collision result's unnamed fields still describe storage only.

## Camera sway, tremor and vertical motion

The three mode handlers share storage at 0x264. Mode 9 adds a signed
lateral offset and its magnitude to pose 57. Only changes in X, Z or
heading advance its oscillator. The comparison comes after each step,
so it reaches both -21 and +21. Mode 16 raises the displacement to 20
over 360 frames after the configured delay. Repeated random directions
advance cyclically. Returning from mode 42 can resume that counter.
Mode 17 spends up to 51 frames on the clipped pose and ends when the
subject's Y stops changing. These names describe the observed movement.
The motion rate at offset 8 of each mode feeds both history filters.

## Follow camera and manual turning

The follow update at 0x292ae0 matches through both jump tables. Online
clients and views already handled by the special camera exit early. The
right trigger seeks the subject's heading. Turning the right stick restores
the heading from the start of the frame and increments a signed counter.
The nine input levels give three rates per side and three neutral values.
The 50 Hz correction affects both the counter limit and the angular step.
In modes 1 and 2 the near-side multiplier at 50 Hz is the literal 0.036f.
Computing 0.03f times 1.2f rounds one unit higher in single precision.

The first collision pass can blend towards pose 23 using the available
horizontal distance. The last line trace can move just the displayed eye
while retaining the filtered eye in the controller. Mode 2 waits through
four consecutive hits. The host test uses scripted collision results
and unrotated views to isolate that delay, the turn limits at both rates,
the online guard and the sway and tremor counters.

## Manual views and Ninja Vision

The look handler and mode pose selector complete the contiguous player
camera code from the sequence callback at 0x28d080 to the view box test
at 0x2955f0. A short White-button press recenters the view in modes 0,
1, 2 and 6. Holding it for more than eight frames at 60 Hz or six at
50 Hz enters manual view. Modes 21–35 also check the left trigger. The
camera can pivot the target, orbit the eye or skip the final line test.
Modes 26 and 31 have asymmetric pan limits and share a terrain check.

The Ninja Vision bit enables right-stick zoom. The lower bound reads
the second focal length and the upper bound is 3000. Sensitivity
falls to one fifth. The follow tests now run the real handler and
cover entry with the controls locked and unlocked, skill activation,
zoom limits and the delay after release at both rates. Player field
0x4dc is cleared on exit. Its broader use remains under investigation.

## Weighted camera shots and motion paths

The 4,821-byte HCM update selects the player's bank for IDs below 23
and the shared bank for later IDs. Weights are added into a signed
short. Actual phase totals range from 70 to 400. Zero-weight records
are skipped. A blocked candidate can be rejected at the start or end
of its path. A failed search sets shot 255 and switches to the mutable
fallback at 0x4db354. The explicit collision override uses 0x4db370.
The byte at 0x8e11ea, set by JNT_S and a related scene, suppresses
collision checks independently. The four path modes use direct steps,
scaled deltas, filtered deltas or repeated approach to the endpoint.
The orbit record has distance and degree changes over a duration.

The disc harness visits every nonzero-weight reference in each declared
phase at both rates. It covers 639 references across 649 stored shots.
Nine have zero weight, two shared shots are outside declared ranges
and shared shot 220 occurs twice. The shared sequences with zero-based
indices 7 and 29 end on nonzero times. The update tests the phase
count only for an empty sequence, so playback reaching those times
advances into the following records. The test verifies this transition
in isolation. It does not establish whether the scene runs that long.
The elapsed and phase clocks stop together at 32000.

## Player camera subjects

The PLCAM task retains the player as owner while it borrows another
actor's position. It snapshots the borrowed actor's action in a short
and returns to the owner on a change. Mode -1 forces a refresh. The
mode for this tick is chosen before checking White and the first stick
axis. Those inputs can already reset the subject's mode when the
dispatch switch is reached. The field at actor offset 0x38e selects a
view type. Stage setting 2 forces type 4, otherwise materials 13 and
above override the stage choice with type 3. Shots 8 and 9 use a single
body for both anchors. Shot 13 uses the two models' positions and the
bodies' headings. The other shots track two bodies.

## Player and scene actor lifetimes

PLAYER, SSPLY and FAKE all allocate 0x7d8 bytes. The normal player
factory assumes allocation succeeds. Removal returns equipment to
stock on its first tick, then releases the model and uses the player
index again after task destruction to clear the slot. SSPLY makes a
stand-in using the same character and collision dimensions. It runs
animations 173 through 176. It counts four completions of 174 before
advancing. Its model and task are released on the same tick after a
delay. FAKE instead releases the attachment, model and task on three
successive ticks. The loaders fall through all the way to the active
bit test when a model is immediately available. The first two
halfwords of a motion record select the animation offset and bank.

## Joint stealth kill choreography

All three playable characters point to the same four triples of
callbacks at action slots 2, 9, 94 and 97. Their animations begin at
9, 12, 20 and 110. The two attackers start independent shots, while
the victim dispatches the frame events. Player one's animation table
is used only when that player leads. Both other participants borrow
the lead's animation bank. The victim's original pointer is assigned
twice in succession. The second write restores the real victim.

JNT_S holds the mission timer through the destruction of the three
FAKE actors, even when allocation fails partway through. It draws a
grey quad during setup and the final delay. With SplitScreen clear,
both players receive stealth kill credit. With it set, both instead
receive joint stealth kill credit. This shares storage with the solo
Continue count. The host test calls missionScore directly in both modes
to verify that alias, alongside local and remote skips and partial
allocation cleanup.
The Xbox normally remaps eight buttons through the physical port's
saved bindings. The second pad bypasses this step during online play.

## Actor animation blending and shared motion

An animation record has three halfwords. The first selects a motion
within the bank named by the second. The third selects the model used
to play it. The joint scenes all use bank 92, with player models 2, 6
and 9 and victim model 32. A requested blend time of zero becomes one
frame. After blending, either reaching the optional frame cutoff or
the model's own completion flag ends playback.

The host writes a six-byte change record. For shared motion the source
is player 0, player 1 or a stage actor identified by an additional
byte. During joint playback this becomes the leader index. The stage
actor array is limited to 128 entries by both creation paths. A single
0x2dc-byte clear at 0x1d5c60 includes its count and the joint scene
flag read by the camera. Remaining fields in the block are provisional.
The host test uses the recovered actor logic with controlled model
callbacks, including a cutoff before natural completion.

## Joint kill selection and sight lines

The partner must be in action 0, 5, 12 or 16 on stages 20 through 25.
A vertical separation of 200 is too large, while the squared distance
limit of 160000 is inclusive. The visibility test temporarily replaces
the actor's collision origin and restores it even on early exit. The
selection code places the scene 10000 units below the lead. It returns
success once it has called the factory even if the task allocation
failed. The sign of the approach relative to the back of the victim
distinguishes two scenes per ordered pair. Zero follows the positive
branch. The host test visits all twelve distinct lists of frame events
and checks ordering and end markers. There are 247 scheduled events,
including simultaneous sounds, voice selections, model channel changes
and effects. FrameBreakApart is a provisional name based on the region
check and the per-joint motion applied by 0x237110.

## Stealth attack classification and rewards

The ground test admits range 175 and excludes vertical gaps at or above
60. A gap of 10 or more switches to the alternate visibility test. At
smaller gaps, a 60-degree arc either side of the back gives action 38,
with side and front choices outside it. The aerial path temporarily
moves the attacker outside the sum of the body radii, probes 15 units
down, and restores the position on return. The squared delta helper is
a second copy of the vector operation also present at 0x9d560.

The six pairs of action IDs come from two adjacent tables indexed from
one. The victim's old health is saved and the current health word is
cleared before testing for a joint kill. A solo attack creates ST_BL.
The rear attack awards six gauge points, the other five award four.
The health reward is restricted to attachment IDs 4 and 6 and capped
at 100. The host test checks the six outcomes, a rejected target at
range 176, the alert cutoff, actor pairing and cleanup with a fixed
random draw. Left and right are sign conventions for relative yaw.

## Stealth gauge awards and fragments

SSget counts four points per symbol, up to nine symbols. Early symbols
last ten ticks each. The last uses two seconds at the active frame rate.
An award that crosses no boundary holds for 60 ticks. SSpls updates
the score immediately but increments the displayed count every seven
ticks. SSmns drains one point every five ticks, spawning a new group
of thirty fragments when another symbol breaks. The first eight glyphs
use texture 9 and the final glyph uses texture 2. The ten vertices of
the radial burst form eight triangles. Only the caller at 0x196548
uses the packet fan opener, passing an initial point that the Xbox
queue ignores.

The host harness exercises the matching resource pool, task scheduler,
draw queue and paused actors at both rates. It checks the fan center,
two blend modes, three simultaneous groups of fragments, capped and
partial awards, excluded stages and the full-gauge skill trigger.
The pinned compiler retains the
blend decoder's unused shift. Other compilers use the low byte directly
to reproduce x86 shift-count masking without an invalid C++ shift.

## Skill demonstration and reveal

The SSDemo task places the stand-in 100,000 units below the player,
selects environment 201 and starts shot 9. The timer stops at 795
ticks in 60 Hz mode or 665 at 50 Hz. Start first advances to that
point and then dismisses the display. SSDmn samples the timer until
the final 15 ticks, when it runs independently. This lets SSDemo
restore the stage and remove the stand-in before SSDmn sets the skill
bit. EndStage also awards the skill. The effect task always uses
player zero. It creates two rings with opposite spin, saving only the
second pointer. Both the flash and the textured backdrop use SSDfl.

The host gauge test drives the real sequence, effects controller,
flash and backdrop. It verifies the pause at the reveal, both paths
through Start, audio cues, stage exit, restoration of mission mode,
camera and clear-event state, and preservation of existing skills.
It substitutes platform calls, the stand-in actor and the 3D layers.
The stage-clear callback and enable flag are named from their use
by CLREVT and the demo. Most fields of that task remain unknown.

## Effect drawing and screen capture

The second rendering path records a length in words, function pointer
and float depth before each command. The 0x40000-byte stride for words
and 0x1000-byte stride for offsets give two independent views. Single
player borrows the second view's storage. The reject test uses unsigned
thresholds for both capacities and permits a ten percent horizontal and
vertical margin. The dispatcher uses a snapshot of the command counts.
It saves fifteen state values, leaving the last source and destination
blend factors in place.

Thirty draw callbacks cover solid, textured and screen-capture geometry.
The world transform starts at word 5 or 6, depending on the texture
index. The transformed quad list also includes a texture matrix. A
variable-size command ends in a count. Fans and strips subtract two
vertices, the trail subtracts one and the quad lists take a primitive
count directly. The trail builder alternates two UVs every 20 units.
It preserves the original division by the truncated segment count,
even when a very short input would make that count zero. The separate
billboard renderer faces the camera using an inverse view matrix.
The viewport and texture conventions come from the game callers.

The capture history blends a 1280 by 480 source into a 640 by 480
target and draws that result back to the display. The requested
source extents can change. The capture is suppressed during the
skill demonstration. The other overlay flags have provisional names.
The renderer passes graphics calls to the original device interfaces.
The API wrappers at 0x16000 and 0x163a0 through 0x16540, the vector
constructor at 0x16570 and the identity helper at 0x165c0 are excluded.
They handle device forwarding, resource conversions or API math only.

The effects test uses a non-PIE executable to let the host exercise
the original 32-bit callback words. It checks the graphics calls of
all thirty dispatch paths, empty batches, the two queue partitions,
clipping, a complete trail and screen flash, state restoration,
both history passes and failure cleanup at all six acquisitions.
The host graphics device and matrix API are test doubles.

## Skill demonstration geometry

SSDen expands the floor disc from radius 50 to 162 in fourteen steps.
The two rings use the same SSDfl task name as the overlays. Each emits
66 points in alternating pairs, with a transparent rim displaced by
a traveling sine wave. SSDpl updates 20 inner and 44 outer panels.
The draw loops visit even indices 0 through 18 and 20 through 42.
The outer loop uses 44 as an absolute index limit. A panel survives if
any of its four corners passes the view test. SSDsm updates fifty
smoke particles but submits only every third one. The random delay
is assigned again on each attempt. The particle activates on zero.

SSDlm flashes the nine symbols in sync with the voice cue. The pulse
period is 20 or 17 frames depending on refresh rate. Foreground and
background use separate blend modes. The host gauge test records the
actual queue at each tick, including 22 panels, two closed ring strips,
17 smoke quads on a forced zero draw, and both light passes for the
153 ticks of the 50 Hz sequence. The test uses a fixed camera and a
simple projection. The final two groups of tasks are covered below.

## Orbiting symbols and reveal fragments

SSDmj moves nine symbols around the stand-in. Each pass draws the
previous four corners first, then recomputes the current corners for
the next tick. The low-opacity trails average their corners for depth.
Each symbol stops moving for one flash period when its turn arrives.
The two 9-entry UV tables, all five routines and both drawing passes
match. The D3DX-style vector division operator remains external.

SSDfr is a 0x77bc-byte task. Both scheduler callbacks run the update.
The 600 pieces spawn 100 units along the view direction, with random
offsets, acceleration, tile cycling and a chance of triple velocity.
After the reveal the two drawing loops submit indices 0 through 149
and 450 through 599. Their trailers always specify 150 quads per
batch, regardless of how many pieces pass the lifetime test. This
explains why a host test with zero initial lifetime produces two
23-word commands and a test with all pieces active produces two
3,623-word commands. The tests inspect those commands without asking
a graphics device to read missing vertices. Both paths check the
eighteen symbol passes and final cleanup using all original demo tasks.

## Frame scripts, footsteps and model channels

The dispatcher at 0x1dad90 keeps a separate cursor per actor. It
consumes all events on the current and previous frame and stops on
any other frame. Blending or entering with the sentinel at the cursor
resets it. Each callback word is a 32-bit Xbox address. The second
form gets a writable pointer to the parameter word in the script.
The host test checks both call signatures in a low-address executable.

The damage event stores base damage and impact. Enabling the attack
applies player, mission and status multipliers in that order, changes
the collision and model masks and issues a serial number. The guard
names are provisional. The duration comes from actor type offset 0x64,
is shifted left by three like attack impact, and the contact path at
0x2072ab subtracts impact from that counter. The other window has a
separate mask and uses the shape and damage fields on the collision body.

The footstep banks have the same 31 references into 13 groups as the
material table. Pairs at offsets 0, 2 and 4 alternate feet. The third
pair and single sounds can also record a noise on eligible surfaces.
The ring holds four positions with squared ranges and four or five
ticks of lifetime. Selection 0x2001 replaces even model 54's override
with a random choice. The test covers both branches of 0x2002 and
checks local versus host sound routing.

The channel lookup at 0x2cf0b0 names Eyes, Mouth, RHand and LHand.
Thirteen eye and eight mouth scripts use 12-byte commands. A jump
reuses the delay word as an absolute command index. The timer and delay
compares use the values before decrement. An exact weight of one does
not report overflow. The event test drives all 47 opcodes, including
all six cut directions and the 247 events in the joint scenes. It
checks the recovered attack, channel, healing and surface logic with
stand-ins for audio, effects and device calls.

## Model resources and channel binding

The 107 model slots hold a shared model, an animation bank and slot
flags. The reset at 0x235640 writes sentinel indices with four, two,
nine and seven entries per group. The purpose of the remaining index
groups is open. The swap at 0x2384e0 copies 17 bytes of each 0x110-byte
slot and then restores each animation bank and two flag bits. This
particular byte count crosses into the first index on 32-bit Xbox.
The host tests leave that operation to the byte check.

Each row of the file table at 0x458018 holds up to four names. The third
field may name an alternate motion bank or a texture selector. The
disc check finds every one of the 149 distinct file paths. The two
additional entries in m.con are NPC0901 and NPC0902 variants of NPC09.v2.
The check reads the index of each of the 69 motion banks, validates all
1,499 KMTv headers and confirms that the 36 records for the joint actions
cover the whole MULTI.v2 bank once.

Model groups have a 0xae8-byte stride. The material option applies to
every matching material in every group. A channel binds against the
first material of a group, matching by case-sensitive name, variant
and available keys. The instance blend changes only for the first group
containing both poses. The host test uses the recovered block pool,
separate resource and instance records, and two view detail settings.
Setting display bit 0x8000 bypasses the detail check in applyModelChannel.

## Motion banks, pose updates and visibility

The bank selector subtracts two to convert an offset-table index to
a zero-based motion number. The header lookup adds the selected byte
offset to the bank pointer. The disc check calls the recovered C++
selector and header reader on 69 banks and compares every returned
frame count to the independent Python reader. The high-level guard
at 0x23b6a0 accepts one past the last valid index. The tests supply
valid table entries or take an earlier exit, leaving the retail
comparison intact.

The controller uses two frames per unit of model time. It scales
speed by 1.2 at 50 Hz, optionally multiplies it by a descending
table index, then steps the pose. Blending retains the last speed.
After a held motion ends, subsequent steps can return early without
updating the origin. A looping motion reports the end once and wraps.
The external-bank code has a redundant remainder by one.

The bone map pairs root, EX-00 through EX-06 and 00-jnt through 22-jnt
with the first model's bone names. Repeated matches take the last
index. Skeleton poses use 33 output slots. Slots 31 and 32 copy joints
10 and 11. Five matrix elements change sign to convert the Y axis.
The world-space bounds exclude joint zero. Attached objects take
their origin from the transform, while a free actor normally uses
joint one. The two matrix operators and three vector operations are
external graphics library inlines and excluded from game progress.

The view test projects all eight corners. A box spanning the whole
viewport survives even if every individual corner falls outside.
Near the camera the code keeps non-flat boxes. The motion clock
still advances when the bounds test skips bone evaluation. The host
test uses fixed bone samples and simple matrix and device stand-ins
to check visibility, attachment axes, both frame rates, joint slots,
bounds, pause at the last frame and blend timing. Pose evaluation and
the two special adjustments remain separate work.

## Motion keys and bone evaluation

Each KMTv header is followed by 31 offsets relative to the bank.
The first two bytes of a track specify whether the position and
rotation have multiple samples. A constant component takes a single
eight-byte key. An animated component has half the frame count rounded
up. Positions use 32 units per model unit and the quaternion components
use 30,000 units per one. The external format interleaves 30 keys per
sample with a different quaternion scale of 4,096 and sign changes.

Both evaluators replace the fixed samples in the host test. Synthetic
bones exercise parenting, the matrix palette, interpolation, root
translation and an external motion. Identity rotations keep the device
stand-ins simple. For the supplied disc an independent reader walks
all 46,469 tracks to the end of each clip and compares their positions,
rotation offsets and sample counts to the recovered routines. Across
1,495,996 keys every position round-trips and every rotation's squared
length differs from one by less than 0.001. The only trailing bytes
are the final sector padding of each bank.

The model code uses four function-local static math objects per
evaluator. With exception handling enabled the compiler emits a guard
word, four cleanup actions and a handler per routine. The COFF reader
resolves references to interior labels across sections and checks the
linker-only SafeSEH record indices. The generated handlers and their
unwind metadata match 252 bytes separately from source functions. The
two D3DX interpolation and identity routines remain external.

## Detached joints and floor collision

The animation event at 0x237110 selects joint 11 except for the
model 54 path, which launches the 23 joints named 00-jnt through
22-jnt. Model 35 skips the effect. Regional mode 1 suppresses draws
below 40 out of 100 and higher modes suppress the single joint path.
The mission cut request keeps the flags already in its shared record.
The effect consumes a signed 16-bit flag word.

The two pose adjustments probe a wall along the velocity and a floor
below the source. The floor query distinguishes a successful trace
with no hits from a failed trace. Only the latter consults terrain.
The first landing bounces and the next stops movement. Model 54 also
stops indices 9 and 11 without advancing them, offsets the floor by
ten and requests dust only for every fourth index. The shared probe
is expanded in both functions to preserve the two original stack frames.

A stopped joint still updates its palette and pose. Inverse world
translation brings the position back into the mesh. The Y sign flips
convert it to game coordinates for the joint matrix. The host playback
test follows the launch event with deterministic random numbers and
stage traces and checks both the palette and the resulting world pose.

## Model instances and cloth

The new actor loader at 0x238c20 checks resource state before opening
a mesh and an optional motion file. Its first-part loop breaks on the
first iteration. It obtains a 34-pose block from the zeroing allocator,
then clears a single pose and records 31 named joints. An appearance
change instead uses the address of the slot array for bounds, reuses
the pose block and mesh instance, and replaces the attachment copies
and material channels. The model ID switch in the reset path follows
the assignment of 0x800. An empty conditional just before the bounds
copy reproduces register allocation in this compiler. The two discarded
resource checks resolve to the same constant-return code as a lighting
hook. Their original names are unknown.

The 0x1e4e20-byte pool has 80 model slots, 20 skeletons of 35 bones,
20 sets of five mesh groups and 80 independent attachments. The layout
follows from the allocator strides and the constructor calls. The
second matrix in each bone description supplies the bind position.
Release clears only the first element of a skeleton or group set.
A model borrows geometry but gets a separate copy of every attachment.
The pool constructor and destructor share their cleanup code. The
linker retains separate unwind tables with distinct self-pointers.
Member-only constructors, array helpers, empty destructors, startup
routines and the scalar deleting destructor are counted as generated.

The two active cloths have the same type as the copied attachments.
The host test checks all 634 directed links of a 10 by 12 grid, their
length ordering and symmetry, both pins, and owner replacement. It
also exhausts all four pools and checks channel and joint ownership
through load, appearance change and release. The model file operations
are separate from the instance logic and can be tested in isolation.

## Model files and caches

Three five-slot virtual method tables agree with the base cache and its
two specializations. Model opening initializes the renderer once, then
uses one cache for mesh files and one for motions. Each has 100 slots.
The independent load and insertion states let reads or mesh binding
resume on a later call. The linked list is searched using a case-blind
prefix of the requested length. None of the 151 complete names in
m.con collide under that rule.

Binding a mesh releases its input bytes after success. Mesh reuse
copies parts from the original model. A motion keeps the buffer and
shares its address with each consumer. Release compares the first
group's primary graphics resource for meshes and the animation pointer
for motion banks. Closing a model forces the matching count to zero.
The two cleared locals in the release routine are unused in this build.
The host test exercises pending reads, both cache hits, a prefix alias,
normal and forced release, and list removal at the head and tail.
Shader setup, mesh parsing and media I/O are test doubles in this test.

The cache initialization tables and the shared exception handlers
exercise the same folding checks. Each named copy has its own source
obligation. The release of a per-group graphics buffer uses the member
form of the platform call. Both forms resolve to the same excluded
Xbox entry point. No platform implementation is linked from source.

## Model mesh and texture uploads

The S4 reader at 0x44e60 keeps the current group, file offset and
partially filled buffers across calls. There are four incomplete
passes per group and one final pass for the skeleton, attachments
and DDS data. A single 52-byte source vertex becomes 32 bytes of
position, normal and UV data plus a separate 20-byte stream with
four register indices and three weights. The conversion to a 16-bit
register preserves the original arithmetic even for unused slots.

The material mask expands packed key buffers into sparse indices.
The loader copies 30 records, including unused slots. Names and
texture stems occupy different fields. The final pass resolves up
to three texture paths per material. The 0x110-byte file bone and
0xe0-byte runtime bone have two matrices at the same offsets and
share their default constructor. All 2,542 bone records agree with
the joint names and with the first-child and next-sibling links
derived independently from the parent indices. Two stage-four
root records name t_1 and t_2 as their parent. All other roots
name WORLD. The retail name mapper still walks 103 contiguous
records on the first load, beyond a single 35-bone pool slot.

The independent reader in tools/check_mesh.py preflights the data
before invoking the C++ harness. Buffer uploads, material choices,
skeletons, attachments and textures agree for all 82 meshes. The
harness uses host memory for API resources and checks the pending
phases, lock ordering and final offset. The synthetic example
exercises two holes in the key mask and case-insensitive texture
lookup. Buffer allocation and lock inlines are excluded as SDK code.

## Model draw submission

The list at 0x1ba3664 starts at key zero. Follow previous to visit
ascending keys and next to go back. Each of eight layers has a type
5 marker with the layer in the top nibble. The other eight markers
all start at key 10. Type 2 enters just before the following layer.
The 0x8000 bit prevents a second insertion, but the counters still
include repeat submissions. An empty test in insertModelMarker
preserves VC7.1's register selection without emitting instructions.

Both submission paths return projected depth in units of 256. The
actual sort keys use four times a priority for actor models and four
times the ID for older models. The 104 halfwords at 0x4c1be8 span the
space to jointAxes. The final three zeros may include padding. ID
94 always takes the older path with mode 0x1002. Static bounds use
the stored transform and animated bounds use the position offset.
The model test checks both results, frozen projections, fade and skip
rules, per-view flags, list order and duplicate suppression. The
viewport and other direct D3D forwarding inlines stay outside game
code.

## Model frame and viewport passes

The frame at 0x235b80 starts by snapshotting effect counts. It chooses
one full-width viewport, two half-width viewports or the full-width
camera of the local network player. The session test here reads only
the connected flag. The earlier onlineSessionActive also requires
onlineEnabled. The host uses the first camera. The guest draws queued
remote effects before the deferred stage pass.

The switch consumes the low byte of each node type. Type 1 is a legacy
model, 11 draws stage geometry and cloth, and 13 draws an actor. Types
2, 3 and 14 only change view state. The type 5 marker has a separate
empty branch in the jump table, reproduced with an empty test. The
original does not initialize the four highlight color arguments when
running. Its callee reads only the phase, which advances by four and
wraps from above 280 to -20. The pause path sets all four to 180.

The first actor triggers one full-screen stencil pass and stencil
clear. Each actor then uses the view flags from submission. The loop
removes queue bits, relinks the markers and dispatches effects using
the counts captured at the start. The host test records draw order
for all four player roles with simulated graphics calls. The first
split viewport consumes all ten deferred slots, including unloaded
meshes, leaving none for the second. Both effect lists still run.
The packet cursor and high-water mark calculations are present even
though no packet writes have been observed here.

## Legacy joints, stage effects and cloth wind

The legacy pose constructor at 0x23ad20 initializes one identity
pose for the shared mesh. For larger skeletons it resolves 16-bit
parent indices to pointers and copies joints 10 and 11 to the extra
slots 31 and 32, linking 32 to 31. The vector used for velocity in
detached poses starts here as a second copy of the joint offset.

The WepMst task allocates 32 records of 0x27c bytes. Each begins
with the collision body shared by actors, which explains the call
to assignActorSerial. The embedded model owns its pose and borrows
the mesh at 0x7c101c. All 36 presets select resource 94. The
initial scan includes the last two unusually small offsets 55 and
56 before the -1 terminator. Entries 23 and 26 use a separate
callback. Other entries create a fireA task, whose delayed children
track the position by reference or take snapshots.

The same task has eight gusts at offset 0x4fb0. Only its primary
update grows their radii and multiplies strength by 0.9. Sampling
uses a strict radius check and multiplies the outward unit vector
by 50 times the strength. Stage wind is added before X and Z are
negated. The wind task clamps Y to a nonnegative range and uses
symmetric horizontal limits. Tests cover phase changes, scheduler
dispatch, pool limits, the radius boundary, delayed fire children,
and the two-step release of all 32 model handles. The child renderers
and moving object callbacks are outside this check.

## Model lighting, detail and occlusion queries

The actor renderer at 0x2396e0 blends ambient light, updates channels,
and evaluates the bounds in Xbox coordinates. The host records a
separate result for a box padded by 200. The local check extends the
upper Y bound by 20 and is skipped on stage 26. Wind accumulates on
attachments before the pause check. Draw flags choose additive or
half-alpha blending and enable the material named Option.

The 0xac-byte light records for legacy and actor meshes use distinct
globals and the same generated constructor. Both paths divide the
alpha channel by 127. A model fade can override it on actors. The
legacy path switches the sign of the Y components of its world
transform. An empty base check preserves VC7.1 register selection
after the squared distance calculation.

Non-player meshes submit a colorless box for a visibility query.
The retail code polls the result into a local that is never used.
The sample threshold applies to a different variable initialized to
100. The frame test checks that an outstanding query prevents a new
one, a completed zero result still allows drawing, and the model
and viewport flags take precedence. The test stubs the GPU results.

Detail 0 is the closest variant. Thresholds at depths 1000, 1800
and 2500 request levels 1, 2 and 3. Selection stops at the first
group with any acceptable variant. Of 251 groups on disc, 197 have
level 0 only, 29 have 0, 2 and 3, 24 have 0 and 3, and one has all
four. The mesh verifier independently predicts the selected levels
and 9,288 indexed draw calls, including texture binding, culling,
primitive type and ranges. The synthetic triangle tests the list
path and sparse animation keys. All enabled disc materials use strips.

## Actor mesh and shadow passes

The model uploads a transposed world-view-projection matrix at slot 0
and three rows per palette transform. The eye uses the inverse world
transform. The three nearest lights use a second inverse that also
accounts for the root position. Y flips on the way from game lights to
render space. Local light attenuates with the square of the remaining
radius fraction. Five percent of the excess over each ambient channel
is subtracted, clamped at zero. Modes 2, 3 and 5 handle the third light
separately at 80% color with a radius of one million.

Alpha, additive blending and an explicit depth pass all request a
colorless pass before shaded drawing. Split keys bind streams 0 and 2
and put the two weights in slot 17. Camouflage samples the captured
frame with clamp addressing and restores wrap. Only detail zero casts
a volume shadow and the minimum depth is 100. The shadow vector sums
area and dynamic lights, with a fixed vertical contribution of -0.75.
The first hidden material is enabled temporarily for the two opposing
stencil passes. The original tests its hidden flag again after leaving
the inner search loop, even on exhaustion.

Joint debug lines follow parents past non-joint bones. The fallback
endpoint is bone zero. Tests record the parent and three five-unit
axis lines, constants, streams, blend and stencil states. Guest cloth
selection uses clip numbers two above the motion index. The tests
exercise frames 53 and 54 for clips 40 through 68 across eleven banks,
and verify that hosts and offline play keep their existing selection.
The device tests record API arguments and use synthetic transforms.

## Cloth movement, lighting and camouflage

Each free point stores velocity. A pin uses the same three floats for
its rest position. The next three floats hold a normal. On disc all
56 attachments have eight rows, three to five columns and a pinned
top row. The disc check confirms all 1,768 initial values, the 221 pins,
triangle indices and 8,044 directed links against their rest lengths.
The visited byte is initially 0xff, so the first tension pass stops
early. Integration clears it for the following tick.

The model updates attachments relative to the palette, subtracts
motion before damping and tests the floor one unit above the supplied
height. A stretched edge applies half the excess to each free endpoint.
Ordinary grid constraints pull points back toward pins in their own
column. The two camouflage grids use every pin and apply the correction
to velocity. The retail grid normal code tests the signed remainder of
i minus one. At the first vertex this can use the preceding 24 bytes as
a neighbor. The host tests use a triangle for the full step, exercise
both grid constraints separately and hold the camouflage simulation
paused while testing the projected coordinates.

For garment rendering only the first two lights contribute to the
diffuse sum. The second draw reverses the normals and culling, then
restores the normals. Camouflage anchors the shared grids to bones
7 and 13, calls the regular model draw and samples a rectangle of the
captured frame. Its two opposite corners are clamped after projection.
Local split screen halves the width and adds a horizontal offset for
the second view. A connected session takes the full-width path.

## Legacy archive and stage cloth

The 543 legacy file slots select 505 distinct paths in i.con. Eighteen
slots hold an empty string. Seven files with the .nu suffix use the
same 0x3224-byte record as model attachments. Each file appends one
position, a 32-byte texture stem and a length-prefixed DDS image.
Only the first grid receives the texture name. The name marks the
grid responsible for releasing the shared texture. Each call reads
one file and returns zero. The next call after the sentinel returns
one. The stage 6 list loads two files into adjacent groups of eight.

The disc comparison exercises every distinct stage cloth list from a
fresh pool, checks each texture release once, and validates 28 grids,
128 pins and 4,088 rest lengths. Two grids have 96 directed links
between coincident points. The update samples wind in game coordinates
at the first vertex and adds one unit to the render translation in Z.
It tests a box with 200-unit half extents before physics. Drawing
repeats the box test and uses the legacy model lights.

The immediate archive reader shares the size-based XOR mask with the
queued reader. The keep flag chooses the retained pointer or a scratch
buffer that the reader frees before reuse. Both modes agree with the
queued and chunked extraction paths on the largest entry of every
archive. File I/O is simulated in memory for these checks.

## Legacy model cache and rendering

The three global arrays contain 72 item, 36 equipment and 90 stage
instances. Item drawing switches to equipment at ID 71. The previously
isolated mesh used in WepMst is equipment slot 23. A separate array
of 100 temporary instances uses one-based slot numbers. Its lazy
construction includes a guard, unwind code, registration of a cleanup
function and a second explicit clear. The tests exhaust these slots
and recycle a released one.

LegacyCache uses the mesh cache protocol with its own five overrides.
Its extra storage extends the base array by 200 entries, giving a
0xfd50-byte global. Opening sets the search limit to 200. A cache hit
copies 0x854 bytes, restores the original slot and clears ownership.
Closing the buffer owner sets the reference count to one before the
common release path decrements it. A file query compares pointers
against the 543 slots and stops at the first identical pointer.

Legacy model files do not carry a stride tag. The disc verifier tries
both interpretations and requires a unique fit for every nonempty
file, including those outside the path table. It checks the byte extent,
references, triangle ranges, both buffer uploads, retained colors, all
material fields and texture lookups. The 445 meshes with vertex colors
use 24-byte vertices and 56-byte material records. The 117 meshes with
normals use 32-byte vertices and 120-byte records. Their loader resets
diffuse and ambient RGB, leaving the alpha values intact. The texture
lookup tests the address of an inline name even for an empty string.

One unused file, ST04\\1wa.msh, contains only zeros. The other 562
supply 729 materials. One has no draw and 19 use the weap01 texture,
which adds the detail image at slot 265 when highlighting is active.
The host replays 1,456 material draws across both highlight settings
and checks shader selection and the constant at slot 17 separately.

## Stage visibility and motion samples

The stage box check accepts everything on stage 26 or in game mode 6.
It projects all eight corners, divides X and Y by the absolute W and
rejects boxes entirely behind the view. Its far limit is 5,000 on stage
30, 8,000 on stage 6 and 12,000 elsewhere. The host tests the three
limits and the next unit beyond each, both bypasses and the difference
from actor culling near the camera.

The motion position helper subtracts two from the clip number, samples
joint 1 at half the frame index and flips Y. The actor wrapper returns
one even when the helper leaves the output untouched. On disc, both
frames of every stored key on this track agree with the decoded bank
and a frame beyond the clip length leaves the output unchanged.
The parent attachment uses the translation of the bind matrix. The
rotation override composes X, Y and Z before packing the adjustment.

## Stage geometry and batched uploads

StageMesh opens a texture group first, then reads numbered BGM files
from g.con. The first supplies the animated texture name and the last
group number, inclusive. Each poll copies up to 8,192 vertices, followed
by separate calls for indices, parts and textures. The upload offset,
phases, archive handle and path are shared. The reader assumes the same
name during a pending operation. Its missing-file path clears only a
local copy of the output parameter. The loader releases the source after
each upload and closes the texture group before releasing the buffers.

Group starts are spaced 300 entries apart in each of three flat arrays.
The last group of ST06/st06_a09_a10 has 425 entries, fitting in the
remaining space. Of the 9,372 parts, 1,434 have no indices. The others
are triangle strips. The part's texture field can point at an earlier
slot or be negative. Upload still looks up each part's name in order.
The array address test is redundant. For parts
named 0kusa_anim, zsusuki or yajirusi, the lookup uses the animated
name. With NONE in the header that branch would leave the filename
untouched. None of the 28 substitutions uses NONE.

The independent disc reader validates every strip against its vertex
range, all bounding boxes and the capacity of each group. A second
reader runs the recovered open, poll, upload and close code with delayed
completions and simulated graphics resources. It compares every buffer,
part and requested texture name, all 509 batch sizes through the lock
counts and buffer extents, the poll count and release order for all 121
meshes in 161 files.

## Immediate and deferred stage rendering

The two passes share strip submission and render state changes. Each
owns its own scroll matrices. A visible z-prefixed part in stages 1
through 4, either grass animation or most water materials queue the
entire remainder of the mesh. The queue includes both the group and
the part. The immediate pass counts the first deferred part as visible
and returns at the end of the outer loop. Keep the grass updates after
the immediate loop exit. Sharing that code also reproduces the original
compiler's register choices for later materials.

The first deferred part can inherit a texture from an earlier group.
ST03/st03_a00 group one starts with a negative slot. The special case
uses group zero's part 209, which maps to wall texture 206. Other
negative indices leave the previous binding alone. The exception for
st01sea with starting part 12 breaks just the current group. Water
usually draws two layers with independent vertical scrolls. Both grass
clocks advance horizontally by one quarter every ten draws. The game's
vertical update compares the new horizontal offset to zero without
wrapping it first.

A fully visible view produces 7,957 draws and 53 deferred sections on
disc. The reference compares strip ranges, texture slots, alpha, blend,
depth writes, culling, transform flags and UV offsets. Separate probes
exercise the wall override, grass clocks through frame 21, single-view
suppression and a second split-screen view with every box rejected.

## Model shader setup

Model::initShaders builds nine programs and four vertex declarations on
the stack. The original compiler stores each word separately. The game
tests only actorShader on entry, returns 1 on success and returns E_FAIL
at the first unsuccessful creation. A failure after the second shader
leaves the guard set. The host checks the handle sequence, input strides,
program sizes and termination, each failure point and the retry behavior.

The 529 instruction slots in model/shaders are recovered as scheduled
vertex operations. They preserve parallel execution, mask choices,
relative palette addressing and the original compiler's register fields.
The assembler consumes only the text sources. The COFF comparison checks
all program words inside the shader creation function. The build counts
that function once. Device calls and stack probing remain external.

The vertex tests evaluate the assembled words on finite inputs. Two
weighted joints move the character. The pose program substitutes the
fourth offset if any of the X, Y or W offsets is at least 27 and below
30. The key blend instead interpolates position, normal and UVs between
two streams and uses the first joint. The standard actor lights include
three diffuse and two specular contributions. The legacy program omits
the third light. The highlight variant restores it and scrolls a second
texture. Other probes cover packed colors, distant ambient shading,
shadow extrusion in both directions and the captured screen UV offset.
These tests model arithmetic and data flow. Hardware rounding, exceptional
values and rasterized output remain untested.

## Legacy model ownership and animation pose fitting

The old model constructors build one root joint. An item id selects a
filename before borrowing a temporary instance and opening it. This
path owns the instance even if open fails. The two shared variants store
an existing mesh and differ in the highlight flag. The tested cleanup
releases the joint allocation for all variants and closes only an owned
mesh. The separate attachment matrix reset duplicates the motion helper
at a second call target with different relative displacements.

Two additional entry points start motion at a byte offset. The external
one stops at unsigned -1 and passes the original pointer to the mesh.
The caller at 0xbb277 supplies a clip directly with offset zero. The
base-relative path stops at zero and refreshes bounds on that exit.
An empty pointer comparison in the former retains the observed register
allocation. Its original expression is unknown.

The animation helper at 0x23af60 fits the pose without changing the
actor's model id. It copies a donor skeleton if available and otherwise
uses the current one. For PL00 and EM00 it substitutes two tables of
31 offsets. It rebuilds bone positions, compares the lesser Y of joints
2 and 3 in the two poses and shifts the live bones and palette by the
difference. Stored joint matrices take the opposite sign. The shared
sprite workspace is used as an array of poses for clearing validity
flags. Both poses assume the two reference joints exist. Tests cover
equal ids, missing and present donor groups, both offset tables and
invalidation across 33 saved poses. The earlier animation test double
now records the requested id without changing the actor's id.

## Water grid, ripples and falling drops

WATER takes three scheduler ticks to install the normal and alternate
callbacks. Both draw paths share the 236-call delay. Only the normal
callback advances the surface. The first ready ripple clears old
heights, then all ready ripples add radial profiles from the same
256-sample wave table. A splash with explicit amplitude inherits the
delay in its slot. The zero amplitude path rolls fresh parameters.
Each profile uses the shared sprite workspace for 400 floats. The
131 by 131 distance table initializes only rows and columns 0 to 129.

The 65 by 65 grid supplies 1,024 triangle fans shared between normal
accumulation and drawing. The last-fan condition tests for row and
column 64 even though both loops stop at 63. The Xbox draw path saves
a view-projection matrix per packet bank, transforms ten vertices per
fan and sends the entire surface through view zero. The fields around
the two matrices are unknown. Tests check all 95,232 words for each
of two flat surfaces, including the clipped texture edges and a change
of projection. The queue extends past the first view's word storage.

The controller flag 0x10000 creates a one-shot drop at water level.
Both endpoints have zero Y so horizontal velocity divides by zero.
The next step immediately requests the ripple without drawing the
drop. For drops starting above the surface, the tail is twenty
shrinking quads. Tests exercise both paths, the alternate callback,
overlapping ripples, decay, radius limits and both pool capacities.

## Ayame Game Over scene and cherry blossoms

The over2 controller loads the two texture groups and light set 32.
The game starts accepting input as early as the fade from black.
Start chooses result 2. Cancel opens the confirmation window and
confirming it selects result 1. Returning from that window goes directly
to the choice step. The scene leaves three ticks after signalling the
water, message and camera. That interval lets all five flower tasks
release their legacy sakura models. The source matrix passed to WATER
is local to the setup callback. The water task retains the pointer
but draws from the current view without dereferencing it.

The camera releases the blossoms on its third tick. The lead blossom
spirals through two crossings before signalling the camera cut. The
others follow paths 5, 7, 8 and 9. Ten key arrays contain 394 records.
The path reader starts at key one, interpolates toward each destination
for its stated duration and switches to floating when Y exceeds -20.
The adjacent count table agrees with the record boundaries. Playback
does not consult the counts. The column and row test at wave submission
discards landings outside the surface. Each blossom queues one wave
at the landing position and six delayed waves that track its drift.

Contact checks use X and Z separately and ignore Y. The stored contact
uses a one-based flower slot. The lower index can emit an extra splash
at the midpoint. The contact calculation uses a degree heading directly
in sine and cosine and discards both possible deflections when choosing
a new direction. The three-float copy back from the normalization API
folds with the opposite conversion. FLOWER_COMPONENT preserves a
floating-point move in the vector assignments including self copies.

The scheduler test with fixed random inputs checks all five landing
times, the rejected first landing, camera transition, the first active
ripple, a forced contact, the two possible return values and complete
task cleanup. It substitutes the window acknowledgements, audio,
resource loading, message and model drawing. Surface drawing uses
the recovered effect queue.

## Pause menu, confirmation windows and checkpoint position

The three-option pause menu starts on resume and skips the middle row
on stage 17. Stage 26 disables the menu. Stage 28 substitutes the
second label, marker position and confirmation text. Resume injects
Start and clears the stored confirm input. The other two choices wait
for the confirmation window to close before setting player request
bits 0x101 or 0x201. The tests exercise all three rows through the
input handler, scheduler and sprite queue.

Pause and exit prompts share a window count. The constructors and
update routines differ only in their call targets and relocations.
Each constructs nine 16-pixel tiles. Corners expand by 32 pixels per
tick and the other tiles stretch to fit the gaps. The first and
last acknowledgements signal different points in the same task.
Both variants still draw the frame on the tick that marks it inactive.
In mode 12 the early destroy skips both the acknowledgement and the
count decrement. The type switches have only one path in this build.

The Ayame test now uses the real exit prompt, including alternate
button sequences, the eight updates to reach full width and all nine
tiles plus the caption. The pause tests drive both question layouts
on the alternate task pass. The checkpoint test delays capture across
a control lock and five blocked actor states. It then checks the layer,
position, heading, model origin, two position histories and camera
reset on restore. Split screen skips capture requests and restores.

## Continue prompt, player recovery and contact lists

Continue holds the mission timer, starts a 30-frame dim and waits
for phase frame six on actions 23 and 24. The prompt adds 16 alpha
units per tick and saturates to 255 at 240. Confirm returns 1. Cancel
returns 2 after polling the music state. The playing and idle paths
differ in fade and close order. Both return paths release the lower
three control bits. The mission callback handles bit 3 separately.

Recovery records the old health before restoring 100, reattaches the
player, clears action and effect state, zeroes the actual and displayed
stealth gauges and restores the checkpoint and camera. Tests check
both music paths, input precedence, the timer and control bits and
the reset including the player collision slot. Animation playback,
camera calls, music and the fade clock are test doubles.

Player bodies have two direct slots. Both other lists grow in blocks
of sixteen and shift later bodies down on removal. Secondary bodies
are ordered on insertion, actors at the start of a collision pass.
Small lists receive one forward pass. Larger lists use a heap with
children at twice the root index and the next index. The tests check
the partially ordered three-body case and both lists with 48 bodies.

The cylinder test compares squared XZ distance with the sum of
individually squared radii. The sphere test instead uses the sum of
radii and expands the vertical interval. The endpoint test ignores
segment radius. Its debug path supplies a fifth, unused argument to
drawCylinder. A successful list query leaves its cursor on the hit.
The compound test handles four component pointers for category 10008.
The tests also cover self exclusion, suppressed player contact and
one-way contact flags.

## Frame contact detection and scheduler

EHtTMan requests four bytes at priority -32760. The allocator hands
out a full block, which also holds the task header. Demo flag 1 skips
the task. Control bit 8 allows sorting and clearing but suppresses
detection. The clear operation touches only the incoming and outgoing
pointers of the players and the main list. Contact type survives.

Player segments test the other player, then the stage, then actors.
Stage contact requires a nonzero face count. The secondary list runs
only if the segment is still free and keeps the last successful hit.
Actors check outgoing and incoming shapes in separate loops. A type 1
source blocks replacement. Category 10010 is an exception to the
usual exclusion of targets in the 10000 to 19999 range.

The recovery harness runs the scheduler through both player slots,
the three active shapes, passive overlaps, category and flag filters,
secondary list ordering and the sixteen-line debug limit. The stage
trace double checks the start, segment length and displacement. The
fourth component of the displacement comes from the start position.

## BOH collision archive and triangle geometry

The stage index selects an offset and byte count in STG/BOH.BIN. The
loader allocates once, retries the request, waits for the completion
byte and then adds the base to the group offsets. Each 80-byte group
header precedes its triangles. Their first vertex carries flag bits
in W. The output face contains both the stored normal and a new unit
normal computed with the AC cross AB order. These two point in
opposite directions for all 59,132 nondegenerate disc triangles.
The other eleven have zero area and are counted before normalization.

All 31 slots use the flat lookup. Slots 19 and 27 repeat slot 0,
and 20 to 25 repeat 10 to 15. A constructed three-node tree checks
the optional relocation path with both leaf and branch children.
The loader has a 32-entry stack. The query stores sixteen pairs of
bounds in the scratch packet buffer. The group visited mask is bit
24, although the field is only eight bits wide. Clearing preserves
all eight bits, which the test checks. Bounds include equality.
The triangle test projects the three edge cross products onto the
normal and compares each strictly against the supplied threshold.

## Stage traces, face selection and radius response

BOH uses B.w for the plane constant and C.w for the squared length
of the stored normal. The line origin is shifted by one normal. The
projection routine writes both points to shared globals and the
group search reads them on the next accepted face, with a final
read at the end. The broad triangle threshold is -800 and the strict
one is -1. The unoptimized code reserves an extra local word in the
projection routine and zeros an unused local in saveIntersections.

The four searches share the bounds stack and mask test. The nearest
line search omits the face index when copying its winner. The
first-hit path stops at a hit in a leaf but keeps the last successful
group in a flat list. The collection path caps the list of projected
normal hits separately and adds one to its return count if the list
is nonempty. Its right leaf always uses the broad threshold. A zero
flag word stops advancement of the triangle pointer on the dual,
collection and radius paths. Radius tests displace both the position
and the query bounds after each successful projection.

Host cases exercise these distinctions and the truncated visited
bit with the same group present in four leaves. Disc tests isolate
each nondegenerate face and aim from four units behind its centroid.
The calculated line and normal hits must be within 0.05 of the center.
The code explicitly accepts alignment one float step above 1. Two
host dot products round two steps above 1, so the test requires both
rejections and retries those faces at a slight angle. This is a host
arithmetic observation, without a claim about console rounding.

## Breakable objects, debris and bamboo

BOH group flags 0x80 and 0x40 dispatch independently to the prop and
door handlers. The low byte of the index selects the model variant.
The ordinary prop uses the type for durability, three quarters of the
X extent for radius and max Y for its base. The model instead takes
the origin including the yaw in W. The zero-return handlers for
stages 0, 16, 28 and 30 share an address. Stage 6 returns one at the
same address as a lighting predicate. Both folds are checked.

A hit clears the source even during the 30-frame cooldown. A surviving
prop shakes and starts 30 dust points and 20 chips. The shake resets
all angles on exit. The chip task requests destruction even in phase
zero, so the scheduler unlinks it before its next update. The dust
renderer transforms a default-constructed vector for depth and culling.
Its coordinates are unspecified. The host test intercepts draw requests
at the boundary of these renderers.

Barrel and jar file names and the repeated mesh IDs identify the
pieces. A single 16-slot pool serves the stage. On a break the loop
reads a count and advances the pointer. On activation the piece lookup
uses the original pointer, including that count as offset zero's
value. The host scheduler confirms the first of two simultaneous
breaks takes ten slots and the other takes six. It checks the delay,
floor bounce, wall response, expiry and release callbacks.

The ST01 take meshes supply three forms and three falling pieces per
variety. Disc tests load all 30 collision groups for ten plants. A hit
300 units above the group's origin removes the entire stalk, while
301 leaves the shortened form. A subsequent cut reads the source
category from the full form even when the active body is shorter.
The function sets a delay of 30 without counting it down here. Tests
explicitly clear it for the second cut and check all three falling
piece modes through the fade and slot return.

## Sliding doors and keys

The Door task owns 48 entries and supplies two pointers to the same
manager. Item 49 uses the second pointer. This identified the earlier
area trigger records as doors and their active bytes as locks. Both
paths now use the same structures. The tables for stage 0 and 16 have
separate file lists and definitions but share the five approach zones.
The constructor selects stage 16's table for stage 18 too. Registration
accepts stage 28 directly, while the group dispatcher omits it. The
disc harness checks all 31 slots including 19, 27 and 28 which contain
door groups skipped by that dispatcher.

A closed door checks the model yaw quadrant, the player's side of the
zone and a 100-unit height allowance. Player state bit 8 uses the two
edge strips and the opposite facing. Once moving, the door uses the
whole zone. Both movement routines calculate an unused squared distance.
Types 2 to 5 stack two panels by starting the second movement halfway
through the first. Types 0 and 1 part at the middle, while 6 to 9 have
one panel. The opposite displacement uses a separate single-precision
load before negation. Rendering the second panel depends on visibility
of the first. Door sounds take the collision origin with W set to one,
and positional sound negates X for the audio engine.

Tests cover the ten types and both timing modes. The first delay
restores collision and sets surface bit 4 on each face. The second
clears the bit. Only then do the panels move shut. The disc checks
exercise 49 registrations per pass over the seven supported slots,
with additional layout trials on stages 2 and 3. Key use tests check
the player box, character restriction, reset and the single playback
of effect 3129. The lock task keeps its played flag after a reset.
Rendering and audio submissions are intercepted on the host.

## Model requests and scene loader

The ScRead task at 0x2b79f0 uses a pair of 23-entry callback tables.
Callbacks advance phases on successive scheduler passes and signal
completion through a byte pointer. The startup path polls four texture
groups and opens 71 items and 36 equipment models, one per frame. The
two independent path tables agree with the corresponding slices of the
543-slot legacy table. Their last indices remain at 70 and 35. Startup
release shares its constant return at 0x22eb40.

The model request tables use pairs of unsigned shorts. A sentinel has
both words set to 0xffff. The merger compares the supplied heads, ANDs
flags for equal slots and overwrites the 23rd output with the sentinel
when full. The first list poll calls a release scan at 0x2be230 with an
unconditional early return. VC7.1 keeps the loop after the jump. The
empty check in the source preserves the register order of that dead
code and emits no test or memory access.

The location tables supply sizes to decide whether mesh and motion
loading run. Actual file access uses names. An override selects the
mesh and texture folders, while the motion still uses the destination
slot. One separate entry point ignores its source argument. Both mesh
and motion reads can pause with a shared model pointer retained. The
animation-only fallback in mesh setup casts the stored animations
pointer to a model pointer. Its usefulness is uncertain. Slot 2 also
consults saved progress and inventory code 10021. Split-screen omits
some substitutions. An active online session prevents the alternate
motion selection even when the language setting selects it.

Host tests delay reads, check the 116 startup polls, merge cap,
1,066 requests across the 31 by 3 table and all 96 combinations of
layout, split-screen, online session, item, progress bit and language
in the character substitution tests. The I/O boundary is simulated.

## Stage loaders and hanging props

Fourteen pairs of scene callbacks cover stages 0 through 9, 17, 26,
29 and 30. Stages 16 and 28 go through stage 0 with a separate
Rikimaru texture group. Map object release uses a full path in the
0, 2 and 26 handlers even though load uses the basename. The first
two layout branches in 8 and 9 select between two groups according
to saved flags 0 and 2 respectively. For a third layout, 1 and 8
skip character textures, while 7 and 9 stay in phase 1. No claim
that those combinations are normally reachable. Stages 5 and 7
have an empty ready check to reproduce VC7.1 register choices. It
does not generate a memory read. The phase changes retain separate
frames even when there is no I/O between two polls.

Stage 1 builds three bamboo models per frame for ten frames. Stage 30
opens three meshes in order, then shares them across 22 ANDO tasks.
Placements 8 and 12 coincide. The paper doll uses placement 7 and
the wind chimes start at 14. Only the last one has a 180 degree
amplitude. The other 21 use 45 degrees. The second angle also
advances but has no effect on the yaw. The alternate task callback
still advances model animation but leaves the swing unchanged. The
same two-step release handles locked-door models. The moon is a
3200-unit billboard with a one-texel inset on a 256-unit UV grid.

Host tests simulate delayed reads for these 16 stage IDs, check
group release, both saved branches and all model lifetimes. The
task scheduler runs active, inactive, alternate and teardown passes
on the decorations and moon, with draw calls intercepted. All
signed-byte area codes are tested for the view change at 46 and 60.

## Mission and multiplayer resources

All 23 entries in each ScRead table now have source. The common load
at 0x2b7c70 reads the pause message bank, loads three shared groups
and selects the loading screen. It uses stage 8 text in stage 9.
The two extra stages have their own offset table. Seven language
indices are supported in both tables. Stages without a message get
the two bytes ff fe at the start of the buffer. The remaining bytes
are untouched. Common release leaves model slots 84 through 90
available. The additional stage 18 list skips slot 87 for Ayame.
Character selection passes 0x100 to the model loader and uses the
saved costume bit for Rikimaru. The preview screen computes a
language index but always asks for the English-suffixed groups.

Stages 10 through 15 and 20 through 25 share a bank of six texture
groups. Both player lists are merged before the stage list is added.
The latter range also requests joint_stealth.con, except in the
dedicated stage 21 path. This is the only direct reference to the
group name. The matching release callback leaves it loaded. There
is no corresponding request or release of multi_moji_E.con online.
The six cooperative loading screens map to stages 23, 24, 25, 22,
20 and 21 in file order. Common release selects this branch only
with the split-screen bit set.

Stage 21 preloads two pairs. The B-Read task evicts the pair two
positions earlier. It retains slot 3 when slot 2 has a model and
the saved costume bit is clear. The sixth pair holds two zeroes,
both treated as slot 0. A request past that pair completes at once.
Stage 9 uses E-Read to replace a layout-specific group mid-stage.
An adjacent vector helper at 0x2b7980 accumulates scaled XYZ and
copies W from the source.

The host scheduler tests all callbacks, the two replacement tasks,
39 preview combinations and 360 multiplayer loads with delayed
reads. The disc test checks all 141 requested texture group names
against t.con and compares 252 complete 256-byte message windows
with AL0000.BIN and PAUSE_X.BIN. The final partial sectors are
zero-padded for both readers in this test. The enemy stage bank is
simulated here, as are graphics submissions and media reads.

## Enemy archive and route search

The reader at 0x1d4ea0 selects a bank by character, enemy layout and
stage. The EN_SDATA.BIN tables contain 90 ordinary and 18 extra slots.
Only Tesshu stages 1, 7, 8 and 9 lack layouts, across all three
variants. The size rounds to a sector while the offset keeps its
16-byte alignment. A read may return zero before accepting a request
and can stay pending after acceptance.

A four-byte header counts actors and scripts. Each script carries a
count and 48 twenty-byte command slots. Each four-byte binding record
names up to two scripts. The 64-byte placements begin at the next
16-byte boundary. Binding replaces an old pointer in each placement
with a new pair of command pointers, even for an empty binding. The
host test uses the following zero word for the high half of a native
pointer. Release clears the first four bank fields, leaving the last
placement pointer stale. Callers must use the buffer as the live test.

The nearest point search at 0x1e8930 uses XZ distance and a strict
comparison. A tie keeps the earlier command. The search uses flag 2
to stop. Three records reach that flag before the stored count. For
Rikimaru layout 2 stage 30, script 0 says 49 but stops at 43. Ayame
layout 2 stage 30 script 10 says 28 and stops at 24. Tesshu layout 1
stage 2 script 8 says 12 and stops at 5. The check does not assume
that every other consumer uses the same stopping condition.

The disc test walks all 96 contiguous blocks independently and
compares 2,470 actor and model pairs, 1,996 bindings and the nearest
command in all 1,991 scripts with the recovered code. The counted
prefixes have 23,028 commands. Host tests exercise delayed reads,
the missing layouts, release, distance ties and optional hit output.

## Enemy placement and patrol commands

The selector at 0x1d52c0 uses the disc bank for stages 0 through 9,
29 and 30. The executable holds another 142 placements, including two
stage 26 layouts and eight entries with no known stage. Stage 16 has
12 placements, 11 initial tasks and an extra route in the script table.
Stage 23 joins two routes in one placement. The 79 routes occupy 941
command slots. A destination can lack the nearest-point flag.

The counts at 0x49c890 select the initial ENE tasks. All 96 banks agree
with their placement counts except Rikimaru stage 2, which starts 14
of 30 slots in each variant. Event spawns enter phase one directly.
They accept fewer stages and item types than initial setup. A zero ID
discards the new task and decrements the active count before any
increment. Removing a ready actor clears its visible slots immediately
but destruction takes two task updates. The roster length stays put.

An active area grants ten extra draws after the area goes inactive.
The next call detaches the actor and runs its exit callback once.
Reentry restores collision or adds a fallen actor back to the search
list. Falling out of a full list can leave a duplicate at slot 63.
Reset only clears the count.

The interpreter at 0x1e6e20 starts a command through 0x1e81c0 and
produces an input mask. Command 38 restarts at a zero-based index.
Commands 19 and 22 mutate a counter in the command itself. A patrol
reaches its target strictly inside 40 units. Turns snap within three
degrees. Blocked movement can request a jump or trigger six seconds
of recovery. Object and fallen actor searches alternate at intervals
of 32 frames, staggered by actor index.

The host checks initialize all embedded commands and 23,091 commands
through the disc bindings, counting shared scripts once per binding.
They cover startup counts, later spawns, suspension, area transitions,
removal, all 100 random outcomes for the two money drops and command
9, movement, interrupted patrols and recovery at both frame rates.
The actor update, model, perception and sound callbacks are test doubles.

## Starting an enemy task

The five phases at 0x1d65c0 can take as few as two updates. A valid
placement needs a nonzero ID and the bit for the current difficulty.
Phase one retries model availability and allocation independently.
Phase two resets state and starts both animation channels. It clears
collected funds before phase four assigns player index 2. The funds
helper also updates the player totals when the old index is 0 or 1.
Items 56 and 57 feed this counter at 0xb5e00. Collected funds have a
cap of 1,000 and are separate from funds carried for drops.

On the next update, phase three advances straight into phase four.
The code samples joint one at animation zero with the model transform
cleared, then restores position and rotation. Collision uses the
placement position and the radius, height and category in the type
record. The model starts in animation 12 except for model 71 and
categories 9000 through 9200. Model 71 starts alert. Models 69 and
70 cycle three texture sets by actor index. Stage and model determine
the effects requested at 0x1d6240. Stages 2 and 9 install separate
area layer selectors. The common wrapper preserves the previous layer
if the stage has no callback.

The placement at the roster index can select a waiting task. Stages
10 through 28 except 18 assume the index is valid. Other stages check
the loaded bank count first. Normal actors choose local callbacks on
the host and remote callbacks on the client. The test uses the three
difficulty passes to exercise offline, client and host choices. It
checks every initial slot in all 96 disc layouts and counts 2,392,
2,400 and 2,411 accepted placements respectively. Type records, model
loading, network status, collision registration and individual effect
creators are supplied by the test. Separate checks cover load retries,
shutdown, effects, texture sets and both area layer boundaries.

## Enemy updates and frame playback

The local update at 0x1d77b0 measures both player distances, copies
the first to the second outside split screen, then refreshes lights
and area registration. It prioritizes a stage response, damage, an
effect and item contact in that order. The first recognized queued
action bit wins. A behavior call can alter the action that runs
between the pre-action and post-action callbacks in the same frame.
The input override uses controller two. The 1,000-unit contact check
and the 3,500-unit movement check differ in whether an alert actor
can bypass the distance test.

Stage callbacks can move an actor before selecting its response.
Falling saves Y and detaches the actor. A drop strictly greater than
800 units clears health, updates the display and disables the actor
in its area. For a non-player actor, change flag 4 suppresses the
roster adjustment. Four appearances keep their original collision
dimensions and follow joint ten. Other poses can change height and
radius from world bounds. The copy at 0x204d6f touches XYZ only.

The enemy noise check starts at slot zero and returns after the
first active source in horizontal range. It sets a route restart
even for the special command 14 interruption. A repeat noise in
alert state 2 gets a randomized delay scaled by 50/60 in PAL timing.
Target selection and sight are staggered over 16 frames. Head
tracking limits yaw to 50 degrees on each side and pitch to -30
through 25. The PAL turn factor is the single-precision product of
0.1 and 1.2, one step above the nearest float to 0.12.

The game stores 12 histories of 200 frames at 0x58ff30. Each frame
uses 22 bytes including the six-byte animation change. The recording
loop trusts the stage count. The joint playback path records just
the paired target. An absent attachment leaves the old word intact.
A present attachment with no model clears it. Playback at 0x19110
writes all three components to body X in succession while filling
the model coordinates normally. The remote update later copies the
evaluated position back into the body. The draw callback submits a
visible attachment only when model submission succeeds.

The host tests cover all 2,400 slots with synthetic inputs, the joint
path, shared clips, visibility, fall thresholds, attachment clearing,
local action ordering, noise and body dimensions. Model evaluation,
terrain movement, damage, sight, network transport and individual
effect tasks remain outside these tests.

## Shared alert and defeat controller

EneMst runs at priority 9000, before the individual ENE tasks. Its
player event word marks unavailable or defeated sides in the low two
bits and latches the response in bit two. Outside split screen it
always marks the second side. The special response can substitute
a pending actor and choose a voice by model or by character for model
20. Camera shot 23 begins with animation 11 and holds its last frame.
The delay counts the first frame of the transition to animation zero.
The request fires after the old count reaches 75 or 90. The response
routine returns zero even on completion.

Every update sets light 30 at the primary camera, expires the four
noise slots and decreases eight cooldowns. The controller maintains
two player alerts and a third local slot for non-player targets.
Only the player slots determine the global level. Stage 24 shares
all alert changes. On other stages level 2 spreads to both sides in
split screen, except for sides already at 8. The client copies the
second player's recorded distance and alert after calculating the
global level. The five-byte records use a separate playback index
from the enemy transforms.

The host checks the two contact ranges, nearest distances, per-side
and shared alerts, all 200 alert slots, the extra frame at noise
timer zero, revival, duplicate defeat suppression and both delay
lengths. Sound, light and shot requests are observed at their call
boundaries. The helper at 0x13c50 used after revival is a shared
empty function. Its source-level name remains provisional.

## Enemy sight and target selection

The body doubles as the eye during a trace. The save slot is shared,
and both failed and successful tests put the original position back.
Actor sight starts at 90% of the height from the stage position, with
an extra offset for four character IDs. Object and point tests start
at joints 9 and 11. The point test retries 150 units higher. A fade
alpha of 128 skips the whole actor check, including the distance write.

Prior sight or full alert supplies both angle bits. Range still uses a
strict comparison. The light flag on either participant scales range
twice by 0.3 and yaw once. An active preset's XZ radius also resets the
behavior phase independently of the three-dimensional light check.
All three sight bits must pass before either collision test runs.
A nonzero group trace with no contacts leaves the full bit value 7.
The forward probe distinguishes stage and triangle hits as 1 and 2.

On ordinary split-screen stages the search alternates players every
32 frames, staggered by actor index. Stage 24 adds the first stage
actor and compares its squared horizontal distance directly to 600.
The separate nearest-enemy scan includes its radius and keeps the
last equal match. Model 71 searches 900 units instead of 800.

Host checks cover range, angle bypass, light, fade, target selection,
restored positions and a triangle blocking both object and actor
sight while clearing the higher point probe. They use the recovered
group collision code and a stand-in for the separate stage line test.

## Terrain line and sphere collision

Two line queries step along the unit direction at 20-unit intervals,
including one extra step of length in the budget. Both return 1 for a
front face inside the original segment and 2 for a missing or invalid
cell. In the latter case they write the current sample and the negative
direction. The sample can lie past the endpoint. Each face test expands
the cell by 20 in X and Z but keeps the diagonal side test.

The ordinary query splits between B and C. The variant at 0x215120
keeps this split only when A or D is below both B and C in world space
(positive Y points down). Its B-C branch projects onto the second
triangle once with the previous distance before computing the new
one. The redundant call and the unused fourth components of corner
vectors follow the executable. Only XYZ participate in the tests.

The sphere query checks repeated cells and columns, adjusts the
center and bounds together, and uses the A-B-C plane even when
the fourth corner is off that plane. At 10 units behind the plane it
stops resolving penetration. The host checks both diagonals, both
faces, the reverse ray, a map edge, offsets, repeated samples and
in-place sphere resolution. Patrol and sight tests now use the same
recovered terrain queries with an adjustable synthetic height map.

## Stage area activation and floor transitions

The common test takes an optional writable layer. Stage 7 looks up
the current area before switching maps at stairways 4, 7 and 16.
Fixed positions instead use height and two ground-floor passage
boxes. Stage 6 splits a corner off area 9 at a height of 3700.

The low-X half of stage 3 falls through to stage 4 on an ordinary
mask miss. This allows the map-1 test within 3000 horizontal units.
Suspended gameplay allows only areas 21 and 25 on that side. The
far half always returns from the map-3 path. Stage 1's all-bits mask
accepts only a missing area. Several other stages assume valid map
IDs for shifts or table indices. Stage 30 uses six overlapping
coordinate tests, including distinct X boundaries at 5690 and 5700.

The patrol tests now use real area lookups, stage activation and
actor lighting. They exercise all stage branches with synthetic maps,
the ten-frame enemy removal grace period, both stage 7 passage boxes,
the stage 3 fallthrough and all 36 pairs around the stage 30 ring.

## Stage map loading and selection

The 12-step loader selects a block set by stage and layout. Split
screen forces layout zero. Stage 0 layout two changes the fourth
height block. On the other layouts the fourth allocation is larger
than its initial read. Stages 19 and 27 have no maps. Stages 29 and
30 step through their area counts without submitting reads. Both
callers of allocateResource pass a sixth argument of zero, ignored
by the callee. The request and completion steps remain separate.

The stage callback picks a height map for each collision query.
Stage 0 uses the area ID except at exactly Y = 1, when a separate
pointer controls the result. Stage 1 uses area, X and Z together.
Stage 30 still selects slots one and two outside its central region
even though the loader supplies only slot zero.

All 31 distinct referenced THIT blocks contain 64-byte headers,
float heights and byte materials using the same vertex stride.
The 55 area maps use 48-byte headers with up to four offsets and
16-byte aligned layer planes. The loader tests use real pool
allocations and delayed reads with one retry per request. Disc mode
checks the requests against the executable's tables and passes every
cell center through the recovered routines, checking 3,923,016
terrain cells and 1,152,295 area cells across 75 layers. Counts
exclude duplicate references and any blocks outside the load tables.

## Area geometry loading and transitions

Two permanent sentinel links enclose up to 14 requests. An identical
request stays in place. Replacing the request for a mesh slot moves
it to the back. Display bit 0x400000 holds the queue. Reads have a
separate 16-entry pool with a shared completion byte. The area loader
polls one at a time and requests only the first 256 bytes of each
SMP block. Entry zero supplies a count. Subsequent eight-byte records
assign draw slots, mesh IDs and modes. Several slots can refer to the
same opened mesh. The high bit in each loaded ID means ready. Mode 2
passes one as the last argument of initStageDraw. All six callers
pass the third argument, which the executable ignores.

The initial loader starts at step 200. Flag 0x10 skips a slot.
The empty test of stageSlotIndex accounts for the register choice
after the flag copy and emits no branch. Only stage 4 enters the
extra-block loop, which issues no read. Transitions dim the screen
for an unloaded destination and restore it once ready. The per-stage
callbacks invalidate secondary draw slots when their base mesh changes.

The host checks full and held queues, replacement order, retries,
delayed completion, shared meshes, checkpoint requests and both fades.
Mesh open and close are simulated here. The disc test checks 159
initial and 94 dynamic requests against 107 mesh names and 161
draw bindings in 107 distinct SMP blocks. The mesh archive tests
separately exercise upload and drawing.

The test runs all three layouts for 28 stage slots. Slot 16 has a
layout but no mesh-name table. Slot 28 references that layout with
its own names. Slots 19 and 27 have neither. Stages 29 and 30 skip
SMP reads and use synthetic ready bindings in the host test. Stage
9 permits index 6 even though its geometry table contains only six
entries. Its map-zero request path subtracts one and the map has
no value 7. The test leaves empty descriptors and index 6 untouched.

## Stage introductions and relocation

The three intro steps choose fade and input state, prepare music and
start playback. The two music calls can require more than one poll.
Stages 0 to 9 and 29 to 30 have three layout records each. Stage 26
uses a second record for any nonzero layout. The remaining stages
use one record apiece. A disabled fade sets the control lock.

Geometry replacement drains the area queue, clears all eight mesh
IDs and polls the existing binding loader. Height replacement instead
reuses the selected buffer. The four stage 0 changes all target slot
three, with the last two pointing at the same block. They account
for a further 58,080 cells outside the startup tables, bringing
terrain checks to 3,981,096 cells across 32 THIT blocks. The 45
geometry replacements bring coverage to 114 distinct SMP headers
and 171 bindings. Stage 7 loads its second replacement into slot
zero but routes it to draw slots 3 and 6.

A destination's W holds heading. Relocation wraps it, restores W to
one and synchronizes current, previous, model and body positions.
The optional camera reset uses player zero. Stage 0 compares the
complete event word, with a fallback destination for other values.
The host checks the intro tables, music retries, all eight stage 0
arrivals at both frame rates, camera arguments, and control and
timer release only after the fade completes.

## Stage lifecycle and event state

The stage driver polls maps and camera data on separate ticks before
dispatching scene step 200. Slots 16 and 28 share the stage 0 callback.
Slots 19 and 27 take the default success path. View boxes are cleared
on every scene poll, even when there is no callback. Each update takes
the supplied actor's stage position if the mission has a player, or
camera 2's eye otherwise. The active flag guards the indirect call.

Release first disables updates. An in-flight area read holds the next
poll even when that poll finishes the read. Scripted stages also wait
for the event manager's K2V and TCD buffers, with the original stage
28 exception. Area maps are released in increasing order, then all
eight meshes and the allocated height maps in decreasing order. The
host exercises these waits, checks the release order and dispatches
all 31 slots against delayed test callbacks.

The stage 9 phase used by actor checks is the shared event index. The
event manager uses three progress bytes to choose branches. German
and Spanish voice settings use English scene data. Setting 6 also
forces the text to English. The 24 image text lines retain their data
on reset. The music controller distinguishes stopping with a fade,
switching tracks and closing immediately. A queued request takes over
only when the active action clears. The duplicate step reset in the
stage music restore routine occurs in the executable. Host tests cover
the seven language settings, both kinds of music stream and retries.

## Mission events, scene files and captions

The EMng task chooses one of three 31-entry schedules. Rikimaru and
Ayame have separate A and B lists for stages 8 and 9. A route byte of
one selects A. The text selector tests for a nonzero byte instead.
The death check consults the default schedule even on the B route.
Each file has a flag word, an eight-byte name and six sector-rounded
sizes. The manager allocates the maximum for the active language once,
then overwrites the capacity variable with the selected size. Later
scenes skip the caption read. On cancellation it still finishes both
reads before freeing the buffers and removing the task.

The 34 trigger callbacks return zero, a request for a black fade, or
an immediate start. A blocked player defers a request until the
eligibility check succeeds again. Mode 5 also runs these scenes, so
the shared name is now InCutscene. Stage 2 checks six actor slots
beginning at eight, negating flags before masking with one. Tests
exercise that ordering, the exact stage 6 height test, a door approach,
the stage 0 delay at both rates, the fixed 480-tick stage 3 timer,
stage 5's area transition and the three event start paths.

The host drives scene loads with rejected requests, delayed completion
and cancellation. The disc check visits 356 EVDv headers and 3,768
cuts, and 219 TCDt blocks with 559 groups and 7,317 string offsets.
The language sweep includes combinations beyond this release's
startup defaults. Its exceptions are kept separate from valid reads.

* Stage 16 for Ayame and Tesshu declares five files but points to
  Rikimaru's four RSE3 pointers. The next word is the flags field of
  RS17D1. Tests check the counts and sharing without indexing past
  the array. Stage 28 uses the same four clips with no trigger.
* French and Italian RS4D2 files exist even though their sizes are
  zero in the table. The 28 other zero-size requests in those two
  languages, for AS8D4 and bonus stages, have no file.
* The Japanese caption banks contain only one sector in total. Of
  32 nonempty table entries, 31 reference 29 distinct ranges beyond
  those files. No out-of-range data is used in the disc check.

## Scene playback and sound banks

The scene driver waits for area reads, stops stage ambience and clears
health displays, light lists and 24 channel flags. It selects a scene
bank by branch, stage, layout and clip index. The return table has
ten main rows and five extra rows. A value of -1 selects bank zero.
Finishing the second Rikimaru scene in stage 4 swaps two model slots,
restores health and clears a status flag. The stage exit path instead
stops channels 1 through 24 and waits for music and event cleanup.

K2V cut records hold an offset relative to byte 32 and a frame count.
The first 64 bytes of each cut contain 16 relative track offsets.
The caller narrows the duration to a signed short. All 3,768 cuts
fit, spanning 2 to 3,000 frames. Track zero drives scene commands.
The 50 Hz path takes an extra frame every fifth tick. During a choice
the time stands still and the caption positions and font size change.
Start is latched until release and may skip to the branch cut before
the last cut. The direct skip sets the global cut for command execution
and leaves the manager's cut in place.

The disc test checks 60,288 track pointers and exercises skipping in
all 356 scenes, including 16 with branching enabled. The host also
checks both clocks on two synthetic cuts, an empty track, the stage
4 return, controls and ambience. The test supplies the command,
camera, lighting, choice and drawing boundaries. Decoding a directory
does not establish the contents of an individual track.

## Flame tasks, event lights and heat shimmer

The scene light stream starts with a 24-bit count. Each command has
a type, a light index, a high byte enabling a preset write, then seven
floats for position, color and radius. Type 1 fills the second flame
list and type 2 places candles. The visual lists advance even for a
disabled preset write. The event player only reaches this reader with
flag 4 set. It assumes the lists have room.

Candle and torch tasks allocate four layers per source. Lanterns use
a glow and 16 orbiting particles. The alternate callbacks repeat draws
without stepping motion. A torch may still scale the current light
color on each draw. The torch core samples a captured image at four
jittered corners. Split-screen uses the appropriate half of that image
unless an online session selects a full-width sample. The candle core
overwrites the animated UVs before emitting two quads at different
heights and opacities.

Contact uses one body for the reserved capacity, even when fewer points
were counted. A capacity of 32 skips body creation. The body advances
before copying a point, waits on a negative initial count and clears
its shape on zero. The host exercises these cases with the scheduler,
allocator, body registry, light table and effect queue. It checks 61
packets per viewport at a fixed random input, including the wind and
pause paths, and tests capture coordinates and clamping independently.
The graphics device and online state are simulated.

## Area light selection and fixed scenes

Each area lists up to four groups, with an explicit count and sometimes
nonempty spare entries. The 101 group records and 161 sets include the
separate stage 16 record pointing back to stage 0. The two stage 5
groups that share a light now use one 45-element array. The second
pointer starts at element 29. The two stage 17 counts remain 21.

The selector considers every source at most 400 units away in XZ and
distant ones in player zero's view boxes. Only a strictly closer light
can displace the farthest of 21 entries. The first 21 are retained in
encounter order until a replacement. The model shadow code reads this
same count even when a stage 4 group mask suppresses a preset during
application. Flags choose between the two flame lists and candles.
Flag 0x400 omits contact for the second list. Rejected placements do
not prevent a light from taking its slot.

The two scene dispatchers handle load and startup separately. Stage 12
loads 15 torch positions and six candles, then rewrites light slots
10 through 24 on each draw update. Each torch's Y is its light's Y
plus 20. Stage 13 registers a moon with a different size, position and
tint from stage 30. Stages 20 through 25 repeat stages 10 through 15.

Host checks sort the distances independently for all 161 sets, exercise
the boundary, tie, mask and capacity rules, and run the fixed scenes
with a two-step stand-in for area loading and a captured draw callback.
The other stage-start callbacks are checked at dispatch only.

## Mission loaders, fall zones and event gates

Step 200 assigns stage callbacks and mesh names once before waiting on
the initial areas. The assignments differ even when the maps coincide.
For example, stages 1, 6, 8 and 9 leave the previous actor response and
zone callbacks in place. Stage 5 uses map 0 or 2 by layout and always
selects the same draw-mask table for layouts 0 through 2. Stage 9
passes the second area slot's binding pointer to the event system on
layout zero.

The fall checks use strict Y thresholds. Stage 2 requires layer two,
stage 6 queries map one and stage 7 finds the floor for each point.
The host drives the installed callbacks with single-cell maps at all
42 heights and just below each boundary. It tests 17 loader slots
across three layouts, delaying the initial area read by one tick.

The stage 4 gate and key and stage 30 paired doors have an unusual
registration sequence. Both second-task branches write the alternate
callback and group to the first task again. This can dereference a
null first task if only the second allocation succeeds. In stage 4
this puts the key callback on the door during suspension. Event two
changes the door heading and retires the key draw after the current
frame. The task tests cover both draw paths and the deferred model
release with graphics and model loading replaced by host callbacks.

## Mission effect startup, fixed flames and moon rendering

The 14 cut-effect constructors capture the event, cut and frame at
priority zero. Stages 2 and 29 share a callback which only updates
this snapshot and reads the layout while a scene is active. The other
callbacks have separate entry points. Stages 8 and 9 start these
tasks even when layout 2 skips the event manager.

The 48 fixed batches include 727 positions on ten stages. A task
retains a pointer to one of 13 counts, so a hidden batch does not
lose its particle state. Stage 5 clears all counts and selects from
339 positions using the active area mask. Stage 6 supplies a special
contact point, preserved when that batch becomes hidden. Stage 29
compares the area value for equality with zero and one. Stage 30
enables all three batches.

Stages 3 and 13 use the half extent of the stored size on the moon
billboard. Stages 29 and 30 use the full value. Stage 3 hides the moon
past the X threshold and during suspension. Its opening cut uses
a fixed large moon in place of the usual camera offset.

The projected moon for stages 2 and 6 checks the area mask before
initialization. It submits on a nonzero projectOutside result. The
projection writes an integer to the fourth word, which the caller
then reads as a float. With the synthetic view the integer is 1 and
the two submitted corners coincide. This is a packet-level result.
It does not establish visibility on a console.

The host tests run eight stage starts across three layouts, all fixed
batch registrations, every single bit of the stage 5 mask, the shared
cut callback, and moon rendering up to the packet or billboard call.
The other cut actions and unrelated scene props are simulated here.

## Multi-step startup and animated scenery

Slots 0, 16 and 28 share a six-tick startup. Slot 16 creates a girl
and the two bell tower pieces. The event index hides the tower from
event 1 and the girl from event 3. Slots 0 and 28 both create the
splash, but only 0 starts its cut task. Slot 0 skips ambience on
layout zero. Stage 1 uses four ticks. Stages 4 and 5 take six each.

The two stage 4 trees and three stage 5 trees carry a model at 0x28
in tasks of different sizes. Rain receives the model address on
stage 4. The stage 5 bird counts down only once the swing has come
within one angular step of its target. Stage 3's event door has two
panels, using legacy models 312 and 311. Later events suppress the
door. Its release spans two ticks.

The five BgClt tables supply masks for up to 16 background entries
per task. Stage 6 has two descriptors. The four Xbox work hooks are
folded stubs. The tests supply blocks and a nonzero count to exercise
the loop since no direct assignment to the count has been identified.

The scheduler tests now cover all 31 slots, including the two empty
slots. The new cases run nine slots on all three layouts and check
startup timing, tree and bird updates, event gating, background masks
and teardown. Model I/O, drawing and some effect factories and cut
callbacks still use stand-ins.

## Extra missions and bonus transitions

Stages 16 and 28 test the player against the inclusive tower bounds
while the light search uses the callback's focus. Stage 17 reads two
area maps. The first tests the entrance and player facing. The second
selects a draw mask and a view, then collapses six rooms to two light
sets. Stage 18 submits the first node even without a mesh pointer.

Stage 26 selects separate scenery for the opening and later events.
The secondary mesh disappears at cut 9 only on layout zero. Layout
one records the mission timer for the player's slot before fading
out. It sets bit 1 in progress byte 3 and requests player action 2
once the fade completes. The timer write identifies the first word of
each 28-byte results record.

The bonus maps use ordered tests with strict limits. Stage 29 region
61 falls entirely inside the earlier region 47. The X split for lights
and flames is independent of those tests. Six entrances choose one of
two meshes and one of six arrivals. The code preserves the lower four
event bits. At 60 Hz the outward fade lasts 30 frames and the return
29. At 50 Hz both take 25. Stage 30 always uses the third light set.

The empty tests after the stage 17 transition check and in the stage
30 replacement path reproduce MSVC's register order. Neither emits a
branch, so the exact original conditions are uncertain. Stage 29 has
space for an unused draw index. Stage 30 still initializes two locals
that have no later reads.

The host cases use single-cell maps and run the real player eligibility,
box, time, transition and relocation code. They check both rates, all six
arrivals, a delayed load, cut changes, room masks, selected light groups
and camera state. Fade timing, geometry I/O, camera reset and renderer
submissions are observed at their call boundaries.

## Mission alignment boxes and garden areas

The eight box callbacks select 52 boxes. They return zero for an
unhandled area, one for a bypass or an outside player, and a direction
from 2 through 5 for an inside player. The callback writes one centred
coordinate before the inside test. Stage 1 aliases area 27 to 15.
Stage 3 looks up the player's map again, switching at X = 10500.
Layout 2 disables four stage 3 checks and one stage 6 check.

Stage 4 uses separate masks for activity and mesh submission. Its
normal pass considers only the first four slots. Mission flag 2
selects slots 2 and 7 instead. Stage 5 records the entered area for
one frame. Its room and area maps follow the player while its transition
map follows the focus. The fixed flames consume the previous activity
mask. The update publishes the new mask after the flame counts.

The host checks cover both corners of all boxes, an outside player,
bypass values, disabled checks, all 16 stage 4 rooms and 18 stage 5
rooms on three layouts. They check draw modes, flame timing, event
overrides and delayed replacement. Streaming requests are intercepted
at the queue interface here.

## Late mission entrances and stage 9 scene swap

The entrance in area 40 uses facing 3 on stage 8 and facing 2 on
stage 9. Stage 8 copies only XYZ, preserving the fourth component.
Stage 9 resets the camera and selects the third sky variation. The
blue light in room 9 uses the same position as the St09StageBoss
task. Player layer 1 selects the alternate room map.

The swap path replaces the area callback, marks actors for removal,
waits five ticks, and then requests the second set of model resources.
The callback waits for a completion byte before setting event bit
0x100. Pausing freezes the state machine. Once it reaches step 8 the
event scenery can draw while paused.

The two removal lists differ at character 71 versus 72. Both scan
31 actor slots using the stage 9 count for the first layout and
difficulty. Layout 2 has no event manager or identified removal list.
The shared counter previously named for stage 7 also tracks the
start of this swap.

The host cases check both entrances, all 22 light sets, the conditional
area 6 request, the five layout 1 event masks, the two removal lists
including slots 30 and 31, and paused and delayed swaps. These tests
supply the ready byte. The resource tests drive the loader separately.
The sky and boss effect calls are intercepted.

## Stage 6 and 7 floors, area transitions and triggers

Stage 6 remaps three area codes within inclusive height bands and
rejects entrance 40 outside its own band. The four entrance directions
are 1, 2, 3 and 0. Only a mission flag word exactly equal to 2 blocks
the direction test. The first two entrances load one mesh, the other
two load four. The return fade uses 30 frames.

On stage 7 the lighting query can change the player's layer. Its room
comes from the previous layer while the streaming map is selected
from the new one in the same frame. Layout zero skips the transition
test for code 100 and skips the request for code 25. Slots 4 and 5
draw before 0 through 3. The last lantern batch has 13 placements,
but the visibility update activates only seven of them.

The height triggers compare the player's Y exactly. One activation
sets the effect bit and latches it. Moving off the height allows a
second activation. Codes 75 and 86 share one latch, 76 and 85 another.
The stage's transition test always returns zero. The tests supply
the two replacement indices directly to exercise their arrivals.

Tests cover all 43 room selections, the three layer changes, both
ends of every height band, the six exact height codes, the event
draw variants, and the six arrivals. Stages 6, 7 and 8 share the
same position-copy sequence preserving the fourth component.

## Early mission rooms and pursuing enemies

Stage 1 uses map 2 at the player to select a room. The position
supplied by the caller controls streaming. In room 5 an inclusive
box removes slot 4 from the draw mask. The update also advances
the breakable bamboo before selecting the light set.

Stage 2 selects maps 0 and 1 on layer 1 or maps 2 and 3 otherwise.
Change zero switches to the storm callback. It picks slot 1 or 2
from the thunder flash state before drawing the common slot. Its
lighting path uses the first group unconditionally. Rooms 0 and 10
have an empty set with a 255 sentinel, so the storm test uses room
12, the room indicated by the event mask.

Changes 1 and 2 index the two player arrivals after subtracting one.
Tracing change zero showed that the following vector begins a separate
nine-vector enemy table. The player table boundary has been corrected.
Stages 1 and 2 sample the first two positions from each group of three
for nearby enemies in alert state 8. Skipped actors do not consume a
group. The heading comes from W, then the position W is set to one.

Host tests cover all 47 normal room masks, both render layers, the
room 5 override, both random choices, skipped actors, the storm
transition and both player arrivals. The bamboo tick, flash state,
random result, sky selection and hardware light load are supplied
at their interfaces.

## Stage 0 mesh and height swaps

Eight area codes select four mesh changes and eight arrivals. Two
codes require player state bit 0x20000000. Four check facing. Changing
the mesh clears the alternate height pointer until slot 3 finishes
loading. The 50 Hz fade takes 25 frames in both directions. Layout
2 event 4 installs a separate callback that replaces the first mesh
and signals the Rains task to stop.

The first two meshes each take 19 fixed lights. The second list
overlaps the tower group's first 15 entries. One 41-element array
covers both ranges, allowing both host and Xbox code to use the
original addresses without crossing an array boundary.

Host tests drive all eight changes through mesh and height delays,
check the alternate pointer and arrival vectors, and exercise both
fixed lists and the tower group. They also test the extra draw slot
on opening cuts and the separate layout 2 replacement. The loader
and asynchronous read completions are supplied by the harness.

## Stage 3 areas, view regions and binding changes

The stage uses separate map pairs on either side of X = 10500.
Two character-specific events remap area 82 to 51. The camera shares
three raised regions with actor lighting. In room 24 the first region
sets the height threshold for all three. Missing the horizontal bounds
above that threshold leaves the previous camera zone intact.

Ten exits switch between three replacement lists. On the first
replacement tick the stage invalidates all eight area numbers and
copies 256 bytes of bindings from each preceding slot in ascending
order. That propagates slot zero through the entire run. The second
phase uses the height-change flag to begin mesh replacement. Only
arrivals 0, 1, 4 and 5 reset the camera. Arrival 1 also returns the
player to action and animation zero.

The host tests check all ten exits and the full contents of the
affected and unaffected binding buffers. They also cover 28 rooms,
the nine event masks, suspension, the height limits and the persistent
zone after a horizontal miss. Action and animation requests are
observed at their interfaces.

## Thunder and lightning

The THUNDER task samples the ground at its source, picks separate X
and Z radii and builds a 40-point strike on alternate updates. The
intensity walks between 0 and 29. Stage 2 reads values below two
as a signal to change meshes. Only value one can start a sound. The
300-tick delay starts before either of the camera and event checks
can hide the bolt.

The renderer projects 39 line segments into the first view and
clips each endpoint against the overscan bounds. The flash height
depends on the inverse view matrix. The glow uses four different
points and a different texture region for stage 2. Its depth comes
from the fourth projected vertex even though it computes a center.

Host tests drive both scheduler callbacks, check the two stereo
modes, clipping, texture coordinates, all segment positions and
colors, both limits of the intensity walk and both removal paths.
Terrain height, the sound device, matrix operations and the backdrop
callback use test doubles.

## Stage rain and weather regions

The Rains task places its center 200 units along the camera's
eye-to-target direction. It maintains 32 two-point streaks, 16 mist
sprites and five spinning brown particles, interpreted here as leaves.
Every update also samples the terrain for 16 rings and 24 sprays.
The alternate callback redraws these two groups with frame zero.

The region selector covers stages 0 and 5. Only the stage 0 selector
feeds this task. It reduces the last four groups to a third or half
in some regions and hides them completely in two regions on layout 1.
Streaks are exempt. A sheltered spray ends the remaining batch, while
the equivalent ring check skips one point. The tail position overwrites
an earlier Y adjustment. The leaf opacity calculation clamps to 64
for finite, nonnegative distances and adds 55.

The host test uses a flat terrain query and a camera looking along Z.
It checks 93 packets in the open, 32 on a restricted layout, both
shelter behaviors, region edges, the response to wind, recycling after
a camera shift, cutscene suppression and both stop paths. The matrix
stand-ins only exercise zero leaf rotation. The five drawing paths
submit to the real effect queue without invoking device callbacks.

## Sky domes and landscape selection

SkyDome reads a signed preset index from three layouts of 31 stages
with four variants each. SkyDome2 takes an explicit preset. Both share
one task. A selection also sets the landscape index. A negative sky
entry suppresses updates but leaves the previous ready flag intact.
The landscape task can end on either scheduler pass. Sky visibility
returns a constant mask when queried, subject to suspension and four
stage 4 camera circles. The bounds argument of the mask function is
unused and its storage extent remains open.

The ordinary dome starts with eight cells on each axis. The outer
border has one quad per cell, the next border has four and the center
has 16. Positions are deduplicated by exact XYZ comparison and expanded
in perimeter order for 364 quads. The packed color channels are
interpolated independently with integer division. The other dome has
nine rings of 20 vertices and a pole. It closes the last band with a
separate triangle list. The cap uses the original inner color after
the bands have accumulated truncated channel deltas.

The host test checks the generated coordinates and UVs against
independent double-precision interpolation for all grid presets,
including the conversion to draw order. It checks all band edges,
the wrap seam and the pole for the ring presets. It exercises all
39 presets, 69 populated sky slots and 41 populated landscape slots
among the 372 combinations, plus scroll wrap, layout fallback, the
visibility boundary and scheduler cleanup. The unused alternate
builder is a folded empty function.

## Sky and landscape drawing

The model frame calls drawSky with viewport zero, one or two. A
landscape draws first, then the dome, 32 stars for flagged presets
and the moon billboard. The dome follows the eye and can mirror its
second layer, use a separate height and draw twice with different
texture offsets. The first matching blend flag wins, leaving the
combined-flag fallback unreachable. The caller restores six texture
stage states and re-enables depth at the end.

The landscape wraps a screen-space strip by the camera yaw and shifts
its horizon by pitch. It uses the first texture in the selected pair
even when computing a cell within the strip. Presets 30, 31 and 35
choose texture 234. Local split views have a half-width of 160 for
the dome. Connected views use 320. The star positions are camera
relative, with the fourth coordinate supplying half the sprite size.

Host tests intercept device submissions in all three viewports,
cover all presets, both connectivity states and the texture changes
in later sky variants. They verify draw order, projection restoration,
culling, geometry and texture selection, including side and tilted
landscape views. Device calls, the session check and the moon
submission are observed at their interfaces. The separate model
frame test also uses the shared drawSky entry point.

## Rain on models

The lower-case rains task attaches to a model. Its count is the
requested amount minus three, with a fallback of two for nonpositive
results. It skips split screen and requires the model to have been
submitted on this frame. Each update chooses between 15 of the 16
stored joint pairs, picks a point on the bone and moves it up by as
much as 20 units. Stage 4 uses the fifth texture tile. Other stages
randomize among four entries with two distinct patterns and revert
to the first on a redraw.

A rejected center advances the loop counter but leaves the drop
pointer in place. The redraw test puts a rejected point before two
visible points to check that only the first two packets reach the
queue. It uses the recovered joint lookup and interpolation on
synthetic world matrices. The stage startup tests check both
27-drop tree allocations, their source models and cleanup. The
standalone task test covers the five-drop request, visibility,
stage restrictions, the small-count fallback and both stop paths.

## Flies, moths, fireflies, bats and mosquitoes

A Fly task follows joint 20 in steps of five and alternates two
frames. Its constructor returns the task pointer, though the enemy
effect caller discards it. Moths, bats, mosquitoes and fireflies
have fixed centers. Their shared motion update uses the unsigned
byte result of positionIsActive. An active player state bit within
120 units of the elevated test point starts a 110-tick scatter.
The extra radius grows for ten ticks, then contracts. Bats and
mosquitoes apply the distance cutoff a second time to the orbit.

The moth and bat draw paths change the wing pose every three ticks,
perturb each corner independently per view and use different UVs.
Mosquitoes draw as single points. The firefly alpha wraps in eight
bits over 11 frames. Each placement group also creates one larger
glow with a different UV orientation.

Tests count 18 moths, 22 bats, nine mosquitoes and three fireflies
per group at the four stage 4 sites and the two sites shared by
stages 12 and 22. They exercise both views, the full scatter cycle,
a moving joint, the 2,000-unit boundary and scheduler cleanup. The
host supplies active-area answers and deterministic random samples.

## Stage 30 firefly groups

The fourth coordinate of each of the 31 sites selects a color.
FF2_M saves that value, restores w to one and seeds zero to nine
slots. A group adds at most one firefly per tick at a probability
of 0.025 while below ten active slots. The free slot search relies
on that count. A child marked for removal still occupies its slot
until the next update.

Two draws of the initial radius have different uses. The first
sets the starting offset and selects stationary motion below
100 units. The second sets the orbit radius. The two moving phases
share a body which scales the orbit to the site, including the
bias terms in the random increments. Both variants draw brightness
30 before assigning 90. The alternate pass can see the new value
on the same tick. Drawing always uses view zero.

With five children per site the host test inspects 155 quads from
eight negative, nine zero and fourteen positive color sites. A
controlled pair checks the 100-unit boundary, a 230-tick scatter
counter, brightness through removal, slot reuse and the full pool.

## Breath, water regions and foot splashes

Breath emits six particles from a transformed offset on joint 11.
The allocation starts with a zero interval. On the first tick the
task seeds the slots and immediately resets their phases, so it
seeds them again on the following tick. The interval reloads to
120. Wind displaces the growing particles after the damped velocity
step. Health above zero and submission on the current render frame
gate drawing. The bubble task checks submission and at least one
unit of health before advancing its 20-tick timer.

The water query returns -1, 0 or 1. Its optional height can remain
untouched even on a positive result for stages 0 and 16. In that
case the bubble caller can read an uninitialized local. The source
retains both behaviors. Tests use a sentinel at the query boundary
and only exercise the caller where the query writes the height.
Stage 28 has the same boxes but returns -1 on the corresponding
paths. Stage 4 has two additional terrain-relative bounds.

FootWaterSplash uses joint 8 as the height reference. The signed
distance selects joint 8 alone, joints 28 and 23 or joints 29 and
24. A directional offset advances before drawing. The two-ring task
lives 40 ticks, the single ring 60. Their alpha ramps use truncated
integer division. Tests cover 23 water sites, the three joint
choices, every visible tick in both views, redraws without motion,
model submission, health, wind and a full breath interval.

## Stage ripples and spray

The hamon task expands a diamond by four units per tick after
initializing it at radius 16. Its first 30 draws crossfade two
texture tiles with a third subtractive layer. On the last ten ticks
the same additive call runs twice. The hamo2 variant starts at 60
and expands by five, drawing on the initial tick too. It continues
to submit after its alpha reaches zero. The shared renderer tests
all four points, accepts any one and sorts by the depth of the
last. The kosiH task requests a wide ring from joint 10 every 50
ticks.

Three sibuki tasks share a four-slot layout. A negative region
allows spray even where it suppresses ripples. Standing sheets
alternate their axes and contract as tiles change. The other two
face the camera. The larger spray sets the caller's w to one.
Fine spray takes the surface height only on stage 5, where both
moving variants draw with a red tint. All three retire when the
first slot expires, even with time remaining in the other slots.

Tests run both ring lifetimes in split screen, check per-layer
packets and clipping with zero or one visible corner, and follow
the joint source. They exercise both spread settings, negative
regions, stage 5 tint and the difference in final draw counts
between the standing and moving variants.

## Actor voices, frame effects and snow

An actor type holds a pointer to four sound IDs per voice group.
Groups zero through seven share eight cooldowns across the stage.
The enemy master decrements them. Groups 0 and 1 use a weighted
choice for character IDs 46–53 and 108–110 unless the target
category is 4. Groups 3 and 20 select a pair by target category.
A missing table returns before touching the timer, while a silent
entry (65535) is checked after selection. The 9000–9200 actor
categories use global playback except on the session host.

The frame dispatcher covers nine operations. The six preset rows
supply joint numbers. Rotation and duration are inferred from the
values and layout. Only the joint field is read here. Directed
effects normalize the vector from the target to the joint. Model
IDs 43, 44 and 54 suppress the preset sound. The step variants
gate their work on squared distance strictly below 1300 squared.
The spray functions take an integer spread argument and store a
short. Passing the frame parameter zero-extends it at the call.

Material 11 occurs on stage 1. Snow is an interpretation of the
material and tasks. The two sprays reuse the water layout, cycle
four tiles and also start six drifting dust particles. The dust
task moves to group 17 on its first update. It doubles the shared
wind displacement. The separate material event scatters three
requests in a square and returns immediately in split screen.

Host tests run the nine operations with the real water, surface,
snow, joint, model sound and cut request code. They check the
voice thresholds and timer behavior using a synthetic sound bank,
capture audio and cut calls, and verify both snow task lifetimes,
wind, layer colors and UVs. Ground dust and spark requests are
observed at their call boundaries.

## Ground dust, sparks and recorded effects

The two ground dust factories both skip water. GDust has a stage
allowlist. GDst2 rejects split screen and stage 1. Each task starts
ten particles at size 38, updates the tile every ten ticks and
continues submitting even with zero alpha. Colored dust rotates
30 particles independently, with a short window for reseeding near
the start of its 120-tick lifetime. Its split-screen branch passes
one to the packet stub but still loops over a single view.

HtSpk emits eight line segments. Odd slots accelerate downwards.
The tail subtracts velocity from the old head before the head moves
forward. The average head position sets the depth and rejection
test even after individual lines expire. A visible task with zero
active lines still queues a packet ending in a zero count.

Online hosts record spark type 11 as an eight-byte effect. The
coordinates truncate towards zero to signed shorts. Recorded items
and effects have four independent 32-slot staging lists. Empty item
slots use model 65535 and effects use type 255. Only a mode of one
selects a full 16-byte effect. The shorter copy takes the first
three values. Both silently stop adding when full.

Tests now exercise all the dust and spark paths through actor
frame effects. They check the first and last packets, a zero-line
draw, split-screen routing and the recording lists including full
capacity, reset, short and long field copies and signed positions.

## Recording and replaying item and effect frames

A host tests the origin of a legacy model against view 1. Six file
indices are position only. An explicit set is skipped. The default
adds a scaled signed quaternion after flipping the rotation's Y
axis. X and the negated Y have 0.5 added before truncation. Z has
0.5 subtracted. The path lookup compares pointers and can return
-1, which becomes 65535 in the recorder.

Each of 200 frames has an eight-byte header followed by 256 bytes
shared by four streams. Rotated items and long effects use 16-byte
offset units. Plain items and short effects use eight. No combined
capacity check appears in the packer. The tests fill exactly the
available space. Playback reconstructs transforms and expands short
effects into the first eight bytes of a long record. Consumers of
a short effect must use only those fields. Playback still constructs
the matrix and quaternion locals on its effects-only pass.

Player IDs occupy slots 0 and 1. The model lookup searches the first
12 enemy slots. Actor lookup clamps an out-of-range index to count
minus one. It assumes a nonempty roster and valid player pointers.
The direction packer normalizes in place through the external math
API, inferred to take a four-component vector. The ID mask has 32
bits. Timers and ID allocation are independent.

The host test checks all frame slots with a known quarter turn, a
plain item, seven long and fifteen short effects. It observes draw
and effect calls, verifies packed signed components, tests all 14
actor IDs and exhausts the effect ID mask. Graphics calls and effect
dispatch are test doubles in this check.

## Recorded effect dispatch

The byte selector accepts 56 values. Actor effects locate the model
by ID, sometimes passing its live rotation, health or action by
reference. Two read joints 15 and 10 directly. The remaining cases
include world positions, normalized cut directions, a pair of RGB
triples, two endpoints and duration changes. Task names are inferred
from creation strings, argument use and packet writers. Abbreviated
names such as SINM remain provisional.

The 32 shared positions outlive the dispatch stack. A start packet
sets its timer to 300 and publishes its ID before task creation. A
move changes just the position. Stop clears the timer. Types 87 and
88 index the timer with the first signed word. Type 97 passes two
models to ArmSp and falls through to type 98, using the first actor
ID as an enchant slot. Only the charge case checks for a player ID.
Other slot indices are assumed valid.

The host test runs all 256 selectors, checks each resulting callback
and argument, and checks the entire timer and position banks. It uses
real actor and joint lookup and observes task requests at the callee
boundary. It verifies both calls and the order for type 97.

## Burning manager and joint flames

The Bmana task holds ten burning slots. A duplicate request resets
the life to 120 without changing phase or restoring the dark tint.
Online hosts record each request before looking for a slot. The
manager frees slots at life one. It assumes allocation succeeds and
does not check whether a task exited early due to render flag 0x400.

Burning and KWarp use separate copies of the same eleven joints.
Models 41, 55, 56 and 57 use joint 11 alone. Every five ticks the
game samples the joints again. Six particles share each previous
position. Only the first eligible particle incorporates the joint's
displacement. The others see the updated position. Burning restores
the model color over its last twelve ticks. KWarp lasts twenty ticks,
requests a paper charm at joint 9 and checks the model submission
frame before drawing. It retains alpha below eight and still issues
quads for transparent particles.

The scheduler test uses both views and the real light and effect
queues. It checks all 66 packets per view by count, samples the
vertex colors and texture coordinates, exhausts the manager and
reuses an expired slot. The companion charm call is observed at its
boundary.

## Falling paper charm and surface alignment

HudaE samples a random velocity, facing and turn rate for a paper
charm six units wide and eighteen units long. Its thirty-tick timer
starts counting down only after landing. The landing tick places the
center three units above the floor and then still adds the velocity.
The smoke bank has sixteen dark and sixteen additive particles.
Particle lifetimes vary independently. A spent slot can restart
only while more than twenty ticks remain.

The floor helper first traces to Y zero and returns the intersection
height and optional stored face normal. On a miss it reads the
height map and always requests a triangle, even when no normal is
requested. The corner transform clears the center W in place before
rotating the offset and adding the center back.

The joint flame test now creates the real charm with KWarp. It uses
synthetic collision hits and a flat fallback triangle, checks the
two normal paths, the final movement on contact, the resulting
split-screen packets and all four smoke palettes. The real task
scheduler drives the fade and cleanup.

## Skill charge, prayer glyphs and dash

The RFS and AFS names follow the strings in this section. The
charge gathers ten sparks toward joint 4. It submits even outside
the view. Both prayer variants launch a sequence of nine symbols
on frames 31 through 95 in steps of eight. Each slot first switches
phase and then samples its joint on the following tick. RFS uses
joint 6 and twice the AFS brightness. AFS uses joint 4. Both use
the stealth gauge glyph coordinates and the texture change on the
ninth symbol. The shared UV tables now live in draw/gauge_uv.cpp.

The two parent tasks have the same allocation size. AFS follows two
joints and monitors the action, but the RFS callback is empty. Its
owner must release it. The five-byte empty body also serves other
callbacks at 0x13c50. Only one definition counts toward progress.
The other names for this address describe the use at each call.

The dash uses joint 11 as the reference for ten fading strips.
It launches a dust task on initialization and every active tick,
including the last. Each task saves the two foot positions before
its delay, then emits two particles per foot. Stage 1 uses additive
grey dust. The other stages use a darker alpha-blended texture.

The host test checks the four host packet IDs, both glyph schedules
and all UV selections in split screen. It runs the entire charge and
dash, checks the wind and blend changes and explicitly releases the
empty RFS parent. The separate selector test observes the replay
requests at the entry to these constructors.

## Wrath of Heaven visual effects

WoHvn snapshots the model position. Both recorded modes use the
same color and duration. Split screen permits two concurrent casts
and rejects another request before it reaches the host recorder.
The main task adds a light for fifty ticks and the smoke task runs
for sixty. The initial twenty ticks include a ground glow and two
lightning systems. The controller decrements life before choosing
which layers to run.

The ten short arcs each have ten samples and the four rising bolts
each have twelve. Each path has a strip pass followed by a billboard
pass relative to its average position. Only the rising bolts check
the phase and lifetime before submission. The glow updates three
points toward the eye and scales three sizes but the drawn quad
uses the original center and radius. Six sparks move and five draw.
Four tilted planes expand and the renderer takes the first two.

WOHsm uses the loop screen for the view and height scale, then
uses the last global effect view for queue selection. The test runs
the real scheduler for a complete cast in split screen. It verifies
that both smoke batches follow that global, the alternating blend
callbacks, every lightning batch length and quad count, the layer
cutoffs, host records and the two-cast limit. Both random generators
use deterministic test values. Graphics API calls use host stand-ins.

## XRay animation overlay

FrameXRay creates one group-three task outside split screen. Type zero
lasts 60 ticks, types one and two last 20 and the others last 30. The
task suspends gameplay and sets bit zero in the timer flags. Expiry, a
stage exit and releasing the mapped B button all clear the same bit
and resume gameplay. The first draw comes after the first decrement.

The background and mask keep their initial rectangles. The two moving
layers rotate around offsets in atlas space, with their own timers
and shared durations. Type zero pulses the first layer every thirty
ticks. Types one and two change the vertical framing, type one also
reverses the first two draws. Type four mirrors the second layer in U.
Types four and five change background tiles with 14 ticks left. Type
three skips the entire mask and type five uses only its four borders.

The scheduler test runs all seven lifetimes and both early exits. It
checks atlas coordinates and submission order, pulsing, movement and
the viewport edges through the draw queue. The retail solid border
does not write the packet flags. The host harness zeroes automatic
storage and makes no claim about the console's blend or shade settings
for those four quads. The last short in each layer is written but no
reader occurs in these functions.

## Ground probes and death marks

The three ground queries write their answer even when the caller is
more than five units from the sampled height. A hit on the short
collision trace returns success directly with the face's stored
normal. The clearance probe instead returns ten on contact and
otherwise returns the terrain height.

Death scatters five diamonds, aligns their corners to the surface,
expands them over thirty ticks and fades over the last hundred ticks
of a 2,600-tick lifetime. Layout two in stage zero can keep the input
height. An empty height test in this branch reproduces VC7.1 register
selection. Each draw clips four vertices and sorts on the last one's
transformed depth. Three marks use ordinary blending and two use
subtraction. Regional modes three and four both suppress this task.
An online host records effect one before the split-screen gate.

The host test drives a complete lifetime, inactive position, stage
two and nine exclusions, two-view redraw and early teardown. It uses
a fixed height and face to check the collision and fallback paths.

## Cut spray, streams and surface marks

Actors and animation events can start kiriti and kiri2 together. Both
use the joint transform, a normalized direction and randomized particle
timers. The forty free drops and five attached strips have different
launch speeds, spread, growth and fading. A host packs the direction
in place before either task takes a copy. The event declaration now
reflects that write. Only drop zero tests for marks. On a wall hit
it takes the computed face normal, while the short ground probe uses
the stored one. The ground branch copies X, Z and W back to themselves.

The kabeti task increments a five-bit slot index before adding each
mark. Each slot has six quads and a 2,500-tick lifetime. The wall
axis calculation reads overlapping triples of floats beginning with
the old first corner. On the ground, stages zero, five and 28 subtract
two from the center height once per quad. The common draw code keeps
the last corner's transformed Z for sorting.

The frame-event tests now examine both real tasks, including the
suppression of three model IDs. Controlled contact results separate
the two normal fields. The split-screen test checks the packed
direction, both particle batches, wall-axis indexing, mark reuse,
all 192 submissions per view, fade and stage teardown.

## Joint bleeding and cut timing

Bleed carries three strips with one end fixed to the emitter and ten
independent drops. The origin can follow a joint or an external
position. A preset uses joint 11 with a fixed direction and offset.
The three low flag bits select one simulation step every four ticks.
Bit two also checks for a new cut. Bits zero and two reduce velocity
and strip width. The task lasts fifty simulation steps and submits
geometry only when the model's submitted frame matches the renderer.

The split-screen test verifies the two cameras give different strip
edges, ordinary strip blending and additive drops, the two atlas
rows and the lifetime of each layer. It also covers a missed draw,
the external origin, the slowed cadence, cut cancellation and model
removal. Local wrappers for the platform vector operations run on
the host.

## Second aura, capture shimmer and colored breath

Aura2 keeps fourteen current and previous joint positions. Every joint
has eight particles. Only the first eight joints refract the captured
frame. The draw gate admits a current model with at least one point of
health, or a model whose first detail byte is zero. Its capture math
shares the torch's projection and clamping with a fixed first view.
Random timers launch a Bleed task and a BigSt smoke task. BigSt keeps
a pointer into the parent position array. The original code does not
track that pointer when the parent dies.

FBrth uses the same billboard queue with a separate atlas row,
per-particle rotation and the caller's color. A zeroed cycle counter
resets the first batch immediately. After that the sixty-tick counter
runs down before each restart. Joint 11 supplies the position and
the transform of the local offset. Model 18 has a special draw gate
through cut six when mission bit zero is set.

Tests follow both child tasks, move a joint in wind, check 64 capture
quads, verify the packed colors and track breath through initialization,
delayed launch, visibility, tile changes and fade. The task constructors
return their allocated records. The earlier enemy call sites ignore them.

## Colored enemy aura and arc lighting

The purple, green and blue presets start the same two tasks with
different RGB values. The main task updates two eight-particle layers
at each of fourteen joints. The glow adds two units of alpha per tick,
the mist six. Each then falls with its remaining timer. Joint motion
stops contributing at fifteen ticks remaining. Both layers continue
to drift with the wind. Aura2 uses the same movement for heat shimmer.

The first detail byte affects eligibility, then each view makes its
own choice of eight, four or two particles per layer. Each active arc
emits seven line segments and seven billboards. The final endpoint is
transparent. Each of three bursts sends one line list even after its
last segment has expired. The point light uses the low byte for red
and divides by 25. It can be added even when the health check prevents
the geometry from being drawn.

The tests track light state, line counts, arc expiry, joint following,
alpha limits and the model 18 event exception. A full first view and
a reduced second view receive 249 and 81 initial submissions. All three
preset pairs are checked against the task queue.

## Poem reveal and fade

The frame event creates a task named "poem" with a separate redraw
callback. It waits twenty frames including its first update. Each new
column takes 24 frames and reveals a fifth of texture 252. Five narrow
strips use consecutive positions of the moving edge with increasing
alpha. The opaque part extends to the right edge of the original image.
After frame 200 the body fades. As soon as alpha falls below 150 the
image also grows leftwards and downwards, keeping its upper right corner
fixed. The task draws the last transparent frame before removing itself.

The host test follows all 320 updates, checking strip order, coverage,
texture coordinates and alpha. It also redraws partway through a reveal
without advancing time and interrupts a second task at stage end.

## Mission cutscene effects

Each of the twelve callbacks acts on its saved event, cut and frame,
then samples the current time even when the mission playback bit is
clear. Stage 0 starts the same five death effects 158 frames earlier in
Japanese. Stage 4 assumes the portal exists in the opening and restores
visibility from the previous event number outside playback. Stage 6 sets
the hide flag on the first model 18. Stage 7 schedules bursts at cut 2
and six LifeC tasks seven cuts later. Only the last LifeC handle survives
for later mode changes. Stage 30 retains that handle even at teardown.

The first stage 9 layout selects the ending with progress byte zero.
Both branches use the same seven positions, offset by one cut. The
final Mystic position also differs. The other layout reads byte two.
Stage 16 calls a return-zero routine twice at frame ten and once at
thirty. Its body folds with several unrelated routines. The name given
here describes the call site, as the intended visual effect is unknown.

The cut tests sample the callbacks through the real scheduler, recording
requests at the effect boundary. They cover all six language settings,
the two waterfall initializations, portal visibility, burst extents,
the last-handle rule, the four ending branches and stage cleanup. The
individual particle systems are separate from these timing checks.

## LifeC and Mystic particles

Both cut effects allocate the same two layers. Forty sparks wait
until the startup timer reaches thirty. LifeC emits twenty smoke
particles from the first update. Mystic resets the smoke phases but
never runs that layer. Steady mode holds the timer at twenty. During
shutdown the timer counts through zero and the task leaves on the
following update. A newly emitted spark can call randomBelow(0) on
that last tick. The game scales the random sample by the limit.

The spark motion shares a phase machine. Mystic has larger particles,
stronger wind and a different palette. Stage 6 halves LifeC's initial
speed and size. Only the smoke uses inverse source alpha. All three
renderers submit to view zero. The first two build their corners
through the same six-argument textured vertex setter. The vector
conversion is an external platform interface.

Tests follow both variants and the stage 6 exception through startup,
redraw, steady mode and timed removal. They check wind displacement,
particle sizes, blend callbacks, atlas coordinates, alternating tints
and the loss of smoke in steady mode. Clearing the playback bit removes
both tasks immediately.

## Hya sprays and stage 5 appearances

The two Hya tasks accept either nonzero blood mode. HyaBl gives
thirty particles a shared launch direction with individual jitter and
waits for a separate random release per particle. It lasts ninety
updates while playback is active. HyaB2 lays out ten horizontal marks
once. It survives loss of the playback bit and stops at a cut change.

Stage 5 starts six copies of "appear" with fixed world coordinates.
Each copy combines a flickering ground sprite, a ring and twenty
inward spirals. The ring emits 33 pairs of vertices for 16 height
samples. It makes two complete turns. The base vertices carry alpha,
the upper edge is transparent. The ground sprite retains both the
translation and the local height involving the original Y coordinate.
The cloud only submits particles with nonzero phase and alpha.

Tests follow delayed launch, gravity, texture changes, lifetime and
regional suppression for the Hya pair. For all six appearances they
check the two circuits of the ring, the slot positions, initial alpha,
the 30-frame ramp and the transition from twelve to 132 draws. Both
timeout and an earlier cut change retire all tasks.

## Ground circle and mirror capture

GCircle is restricted to layout one. In stage 7 it waits for event
three before either update or redraw. It builds sixteen separate wall
quads from a rim sampled with a half-speed timer. Each quad is culled
using the average of its four vertices. Stage 8's separate scatter
helper requests three fire bursts, jittering a fresh copy of the
position on every iteration.

TRmir keeps two particles per height for thirty levels of the model.
Motion continues between model submissions. Rendering requires a
submission in the current frame and uses sixty square samples of the
first view. The capture arithmetic is shared with the torch and Aura2
paths. The companion skull aura follows the supplied model but reads
player zero's health. The three-way cut action also copies a position
into persistent storage for a delayed explosion or starts a joint spray.

Tests check rim continuity and the countdown, hold the stage 7 gate,
move a model between submissions, and verify the mirror capture
corners, UV orientation, companion binding and hidden-model removal.
The delayed task and companion are recorded at their call boundaries.

## Live and recorded explosions

The xplCre task samples a borrowed position across four updates. The
wave, flare and reflection start together, then the sparks, then the
ground embers and two groups of streaks, finally both smoke layers.
Recorded effect 20 starts all nine groups together at the unpacked
point. The two paths share allocation, priority and redraw rules.

Only the head of a particle array is linked to the scheduler. The last
element controls removal even while earlier elements with zero life
still pass the drawing threshold. Spark slots 30 through 59 are copies
of the first thirty. Once active, each copy gets half the source
velocity and takes an extra step with it. The offset routine keeps
its unused calculation and parameters. The later line group iterates
over both screens but retains the previous global view selection.

The host test follows the live batches with a moving position, checks
the short recording and stage shutdown, then runs a complete 225-tick
replay with fixed random values. It checks the light pulse, floor
scaling, spark pairs, paused redraws, texture packets and the two
different split-screen line paths. The last unlinked task disappears
on the next scheduler pass.

## Smoke ball and fuse tracking

Both effects receive a model and a borrowed point. Live item callers
pass the model at offset 0xc0 and can pass its position at 0x130.
The stop test reads the same render flag at model offset 0xd4 as
other model effects. The recording host assigns an ID for the start,
position and stop packets (21 through 23 for douka, 24 through 26 for
SBall). Playback supplies a null model and the address of a recorded
position. The allocation failure branches retain the original null
writes. The scheduler itself assumes allocation succeeds.

SBall updates forty particles, submitting even slots only, and starts
a separate shadow with the same initial lifetime. When a replay timer
expires, the shadow keeps sampling the point until its own timer ends.
A fuse holds its countdown at fifty while emitting. Each spark keeps
four positions and draws a line between the oldest and newest samples.
Stopping cuts the light immediately and starts the countdown.

Tests cover both smoke timings, the shadow and particle packets,
staggered spark starts in both views, owner dismissal, slot release
and replay timeouts. The tests use deterministic random and floor
samples and exercise the real task list, ID pool and effect queue.

## SINM bursts, power auras and change clouds

The four efSINM colors drive both the upward light and the child
specks. The violet wrapper changes the blue task after it has recorded
effect 27. Red records 28 with the model and duration. Reusing a red
aura skips the usual seventy-tick delay and resets its life. Gold leaves
an existing link alone and only decrements its delay. TAura reads an
external short and can resume after the timer becomes positive again.

Each aura follows six joints, four particles apiece. The first drawing
pass finds their average and batches the visible quads. The glow pass
keeps the inner index at four, so it selects the following joint's
first slot. The final sample falls on the first velocity and the low
byte of the first remaining counter. The source addresses these through
the backing bytes of the adjacent arrays. The game selects the eye
for the requested screen and offsets the glow thirty units toward it.
The four-vector scale helper follows the D3DX interface and stays
external.

The ef_utu cloud ignores the requested duration. Thirty particles
expand in a ring, with fifty ticks of expansion and ten more ticks
before removal. The decrement precedes the sound test, which also fires
at zero. The constructor returns the task even though callers discard it.

Host tests cover the four colors, sixteen child groups per burst,
red and gold link reuse, external timing, joint motion, redraw gates,
both camera positions and the final glow reads. The four requested
cloud durations all give the same five sound ticks. The fixtures pass
with address and undefined-behavior sanitizers.

## Stage 8 fire burst and recorded effect 29

Every call records one short point on the host and starts four tasks.
The stage 8 scatter therefore creates twelve tasks and sends three
records. The two fires live for 60 and 80 ticks, smoke for 160 and
sparks for 240. The delayed fire decrements before drawing, so its
first packet can precede the initialization of its positions. Smoke
decrements afterward. Both start moving on the eleventh update.

The first fire sends ten quads with individual clipping and another ten
as an additive group with one center test. The delayed fire only sends
the first ten. Smoke and sparks each submit fifteen of thirty particles.
Smoke uses diamonds. The streaks stretch both ends of the last step by
a factor of eight and keep the leading depth for all four vertices.
The streak calculation only initializes XYZ before the vector scale.
The host fixture zeroes automatic storage for the unspecified W and
seeds the empty plume positions before the first update.

The split-screen test runs the actual stage 8 scatter through removal,
checking per-view command counts, blend callbacks, first and last
alpha values, delays, position recording, smoke geometry counts and
the separate stage-end path. Address and undefined-behavior checks
also pass.

## FireA children and cutscene flash

The model fire controller binds two persistent six-sprite groups to a
borrowed point and copies that point for a flash and a smoke trail.
The two persistent groups check area activity before both motion and
drawing. Stop requests propagate to those groups alone. The flame
callback retains four local light components without submitting them.
The task record is called FireSprites to distinguish it from the
unrelated candle particle type.

FAsm2 tests life before the phase-zero initializer can set it to sixty.
BlockPool clears the allocation and fireA only sets phase and positions.
The scheduler test confirms immediate retirement on that path. A
separate seeded task exercises the twenty-quad trail through expiry.
The other checks cover the six-step flash, inactive frames, redraws,
both views, source motion, particle renewal and parent stop propagation.

The cutscene flash takes a duration supplement of 220, 70 or 0 ticks
from the stage 5, 8 and 9 callbacks. Its world sprite expands for
fifteen steps and disappears for the last ten ticks. A white screen
quad covers all phases. The host test checks every sprite size and
screen alpha through the recovered additive blend and draw queues.

## Karyu fire and smoke

Effect 30 starts a single 110-tick task with eight equally spaced
origins. Speed and angular step decay independently. Radius can pass
400 on the last step, at which point both radius and angle stop
advancing. Each origin has 24 fire and 16 smoke slots. Smoke seeds
half of each group around the moving origin and half at the center.
Its first eight slots become active below 90 remaining ticks and the
rest below 75. Both particle types add the current wind velocity.

Each fire group has two separately centered batches with different
blend functions. Smoke rotates its corners and uses a different
texture row and alpha rule for each half. Its center test includes
dormant slots. The central rotating ring and expanding flash use
different textures, heights and cutoffs.

The two-view fixture follows every tick, including the two smoke
thresholds, the fixed radius, wind drift, recording, area gating and
redraws. It also moves only dormant slots behind the camera to check
group rejection. The fixture passes with address and undefined-behavior
sanitizers.

## Persistent stealth gauge

SSgau uses the selected player's displayed score. This allows the
award animation to catch up to the earned score. Each four points
fills one of nine overlapping symbols. Every missing quarter in a
partial symbol trims six screen pixels and eight texture rows from
the top. Even empty symbols submit a transparent foreground quad.
Only full symbols pulse. Their highlight travels from the bottom
right corner to the opposite corner in six ticks. The countdown
wraps from zero to 119 and stays fixed during alternate draws.

The host test covers the stage, layout and split-screen gates for
all 31 stage numbers and checks the draw queue through a full cycle
at each of 37 scores. It also covers fade, mission and suspension
gates, alternate draws and shutdown. The tests pass with address
and undefined-behavior sanitizers.

## Skull aura and capture detail

Model 44 and the TRmir cutscene use skAura. The mirror binds the
cutscene model and the first player's health independently. Each of
11 joints supplies four capture diamonds. The first update samples
the pose and seeds the array without drawing. Later updates replace
lifetimes below 16 with 16 through 31 before moving the particles.
The joint displacement path accepts lifetimes 49 through 238. Neither
seed path reaches it, and sampling copies the current center to the
previous center before stepping.

A zero detail byte on the first view bypasses both the health and
frame tests. Each viewport chooses four, two or one particles per
joint. The projection, texture jitter and clipping code is shared
with mirrors, torches and Aura2. Tests run the mirror with its real
child, check three respawn cycles, verify the two view counts and
inspect the captured quad. Address and undefined-behavior checks pass.

## Head aura and spherical glow

Models 41, 55, 56 and 57 bind HeadA to joint 11. The two eight-sprite
layers share motion with the body aura, with different vertical bias
and a 20-tick threshold for following the joint. Their constructor
zeros fourteen phase words per layer. That reaches into the next
layer and eight bytes past the 0x304 task size. The pool rounds the
allocation to 0x400. An overlay describes these stores and the
constructor then assigns the Sphe2 child pointer. Per-view detail
controls the two counts, but both passes project and enqueue in the
first view.

Sphe2 samples its source before the parent's update at equal priority.
The central square uses four corner checks plus its center. Each of
three smaller slices moves another quarter radius toward the current
camera and checks its own center. The 3,000-unit distance check uses
the camera target and only gates single-screen play.

The two-view fixture checks both sets of packets, their colors, sizes,
depths and order, the lagged joint position, visibility and distance
boundaries, the parent fade and the child stop flag. The fixture passes
under address and undefined-behavior sanitizers.

## Fire breath and moving contacts

MFman holds five independent streams of sixty particles. Joint 10
supplies the origin. The first thirty particles are additive and the
remaining two groups of fifteen use separate smoke rows. Split-screen
repeats the first view. Stopping a stream sets its life to forty,
which prevents respawns. The manager releases the slot on the update
after life reaches zero.

Action 71 starts the stream on frame 41 at 60 Hz or 34 at 50 Hz.
While the actor turns, it emits FIRE7 collision bodies at intervals
of 16 or 13 ticks. Each one advances 10 or 12 units and gains four
units of radius per tick. It checks distance before moving, so a body
that has already covered 200 units moves once more. Unregistration
precedes task removal. The shared initializer sets the owner, shape,
damage, dimensions and flags for these and other attack bodies.

The return animation reads the normal or alternate blend duration
from a pair of shorts indexed by action. Releasing the anchors restores
the stage position except for category 5100, which applies the joint
displacement to the stored horizontal coordinates.

The host test drives the scheduler, models animation completion at
both rates, checks every live collision body and exercises cancellation,
stage shutdown, both blend paths, all five slots and the first free
slot after a fade. It passes under address and undefined-behavior
sanitizers.

## Gero spray, trails and ground marks

Action 23 turns toward its target during animation 118. After the end
flag it counts 120 ticks, checking the animation frame modulo 16 for
emission. The return path restores horizontal coordinates and leaves
vertical position alone for ordinary actors. Each spray has twenty
drops and five trails. Joint 11 seeds their positions and joint 10
orients their velocity. The trail renderer stretches between the head
and one sample 10 to 19 steps back. Its rejection test uses the origin.
All three spray passes and the mist pass submit to the first view.

The moving contact runs before the drops and follows the first one.
A shared item counter increments for each contact and enables the
shape every fourth call. Two ticks before the spray expires, the body
unregisters and switches to a two-step retirement callback. Only the
first drop traces the ground. Wall contact computes clearance without
leaving a mark. Ground contact starts a group of six marks and rerolls
the loop bound as it emits mist. Only five marks expand and decrement
their delays. The sixth starts with four coincident corners and only
draws for an initial delay of 60. The rotated texture coordinates
match those used by the blood renderer in a separate data range.

Tests run the full action with controlled animation frames, follow
four contacts for 64 updates, check their retirement and exercise
both collision results, split-screen redraws, the sixth mark, delayed
mist and the full ground fade. Address and undefined-behavior checks
pass.

## World item pool, timers and shadows

The Items task owns 64 records of 0x2e8 bytes. It pops a free list,
inserts at the head and steps the active list from oldest to newest.
At 60 records it marks an eligible old item for retirement and clears
the parent's matching part pointers for item 8. The request can still
fail at 64. A separate 16-entry ring revokes the previous occupant's
membership flag as each slot wraps. Remote clients select a shutdown
callback for updates. The common setup assigns the normal draw callback
even after the remote path has set its alternate.

Eight sound delays and the timed effect count down on local updates.
The two alert channels latch their sound choice until the stage alert
level leaves 2. The contact index starts each tick at the frame byte.

I-sdw queues up to 24 pointers. The projection path tries a 300-unit
body trace before falling back to terrain and assumes a successful
trace supplies a face. On both axes the third vertex can replace the
maximum with a smaller coordinate. The draw pass adds the sum of both
rises to the left corners and subtracts it from the right ones. It
clears the queue after all views. The stored scale is unused here.

Host tests exhaust and recycle the pool in all three network modes,
remove entries during callbacks, cross the ring boundary and verify
sound cooldowns and contact phases. They also check triangle selection,
slope and distance cutoffs, both projection sources, and the vertices
of all 24 shadows in each view. Address and undefined-behavior checks
pass.

## World item lifetime, enemy attention and visibility

Active items run an action and a post-action before the layer and fall
tests. An end signal, retirement, a previous fall or model Y of at least
200 starts shutdown immediately. The first step stops drawing and
clears category-specific references. The next releases the model if
needed and returns the slot. Actor and item registrations share the
collision body prefix. Model cleanup filters 23 categories, while the
code filter can retire any item. Dropping the bait samples its joint
before detaching it from the parent.

Enemies can query a list of up to 30 objects. Registration returns -1
even on success. Removal scans the full array and can leave a duplicate
tail after shifting. The notice flag survives deregistration while all
other item bits are cleared, including the model release exemption.
The nearest visible object must be within 800 units and strictly less
than 150 units away vertically. The 80-degree facing test compares
the two headings without wrapping their difference.

Split screen uses the first camera for height and the nearer one in
XZ. Failing the height gate alone leaves the cull flag unchanged. Keys
retry even after culling and brighten for one draw every 150 or 180
calls depending on the selected rate.

The host tests exercise the full list, line-of-sight rejection, the
height and range limits, removal across all 60 codes, joint placement,
collision registration, ring and compound cleanup and staged task
shutdown. They also test both cameras and two flash cycles per rate.
The item suite passes address and undefined-behavior checks.

## Item definitions, spawn modes and pinwheel attachments

The 60 records at 004d4308 index 42 distinct callback arrays. Two
codes (28 and 31) use the same short pair. Other arrays include
separate contact actions. Some have identical contents at different
addresses. The references identify 56 distinct callback destinations.

As a cross-check, the supplied Wrath of Heaven ELF has a 58-entry
table at file offset 003176b0. All 58 leading words and all pairwise
relationships between action array pointers agree with Xbox. The
Xbox table continues with items 58 and 59. The first field looks like
a retained offset. Its destination is unconfirmed. Startup changes
item 5 to the value used by item 23 on the alternate region path.
Xbox model selection here indexes the legacy model array directly.

Mode 3 starts at the owner's camera, modes 5 and 7 drop from joint 9,
and mode 10 selects the released action without reading an owner.
Other modes normally start held. The zero-mode revival uses model 66
and inherits the owner's rotation. The rice color advances before
selection and wraps every hundred calls. The pinwheel allocates a
second slot for its blade. Its timer holds during acceleration and
the drawing action follows the handle through release and reattachment.

Host tests check action and model selection for 60 codes in 12 modes.
They use stand-ins for pending item actions. The tests also exercise
the complete color cycle and the blade's spin, position, attachment,
cull and shutdown paths. Address and undefined-behavior checks pass.

## Item aiming, surface contacts and terrain sweeps

Manual throws aim at a point 2,000 units along the owner's camera ray.
The pinwheel uses the locked view and samples terrain for 1,000 units
from the camera target. A body trace can replace the sample with an
earlier intersection. This probe restores the item's position. In
contrast, movement subtracts 10 from the body's Y and writes the new
position separately. Its flag mask attempts to clear bits 17 and 18
through a short pointer, which preserves both bits.

The full motion path collects up to 16 nearby triangles, combines the
largest push along each signed axis and sweeps the item radius against
steep height map edges. The final floor probe allows a gradient of 1.72.
The edge routine also includes equality on its steep side. The X pass
reports a perpendicular corner as a wall. The Z pass marks the same
case as a floor. An output normal is only written when requested by a
contact. The short step probe can instead return the unchanged point
on a terrain hit.

Host tests use controlled hits and height cells to check camera
ownership, clipping, restore behavior, the slope threshold, both signs
on both axes, perpendicular corners, simultaneous contacts, an
untouched output normal, a full hit list and special face flags. The
motion suite passes address and undefined-behavior checks.

## Held items, airborne actions and timed effects

Held items remember the owner's action and attach to a joint chosen
by model and category. The next actor action can drop or retire the
item. A reservation temporarily blocks recycling while an actor uses
an item. On release the first XZ sweep includes the distance from the
owner's model to the item. Later sweeps use just horizontal velocity.
The two contact callbacks in each full action table handle obstacles
and floors, with category overrides on the drop path.

A settled pickup checks certain floors every 21 eligible updates.
Only one check is allowed each manager tick. Losing support switches
to mode 9 and clears the active flag. The airborne callback still
uses the original owner during initialization.

The smoke effect starts on tick 14 or 17, but both rate paths add 16
ticks to the five-second contact window. The grenade timer starts at
360 for 50 Hz and 300 for 60 Hz. Expiry checks the old counter before
decrementing. The pinwheel trigger compares the entire flags word to
the reservation value, ignores blocked owners and inactive areas, and
consumes just the right stick press when successful.

The scheduler fixture drives the callbacks with controlled movement
results. It checks the first and subsequent sweeps, attachment and
release across models, competing floor probes, contact priority,
repeat deflection, both timer rates and synchronization of sound,
gusts, camera shake and recorded noise. The fixture passes address
and undefined-behavior checks.

## Item arcs, flash visibility and actor hit attribution

Smoke and flash share the release arc and three rebound steps. They
temporarily use radius 10 for movement even after the smoke contact
has expanded to radius 100. Grenades take four rebound steps. The
mode 0 call to itemRebound falls through into the drop cases and
overwrites the result with 1.0. A grenade losing its supporting floor
can restart the throw without creating another fuse.

The fourth flash landing starts a white fade if the current fade has
finished. The enemy pass runs either way. It skips waiting, dead,
inactive and protected actors. Range and vertical separation are
strict tests. Below 300 units it waives only the facing test. Visible
targets enter action 68 through the common hit selector. Alert bit 8
preserves the alert state and behavior timer through that transition.

The camera target slot doubles as the original hit source. Attack
credit can instead point at an item owner, attachment owner, fire
pulse or spray emitter, or be empty. The hook takes its direction
from the owner but saves the hook body itself. An offline player hit
by another player skips the attacker health display. Online play
permits the same display for a player attacker.

The fixture checks 72 release paths at 50 and 60 Hz, all seven hit
priorities and thirteen actor slots around the visibility boundaries.
Address and undefined-behavior checks pass. The math runtime remains
external, including the single-argument arctangent.

## Bait, dog whistle and caltrop groups

Bait uses the same deflection and rebound helpers as grenades. The
landing code always takes the branch that reduces the bounce limit
from six to four and the base speed from four to two. The item stays
on the AI notice list through the bounces. The separate wall handler
takes the inverse cosine of the contact dot product.

The whistle requests actor type 10 with enemy ID 63. Its type record
at 0x4c6ca0 selects appearance 71. This identifies the timer and
active flag used in the enemy master, removal and transformation
paths. A dog already present delays the request until the whistle
settles or the dog leaves. An attempted summon consumes the whistle
and starts the change effect even if the roster was full. Only a
successful request starts the 40-second timer. An unused whistle
becomes a pickup after a single bounce.

The caltrop group uses a protected item slot and allocates one piece
every other update. Online sessions skip part zero. After release
each piece moves independently, bounces twice, then reports that it
has settled. The group registers a single cylinder centered in XZ
with half the diagonal as radius. Losing a piece schedules a bounds
refresh. Losing all pieces after registration releases the group.
An allocation failure still counts toward the expected number, so
the group can wait in phase 9 until stage teardown.

The scheduler tests run all four part indices in six release modes,
online and offline groups through removal, a full pool, successful
and failed summons, early landings and both rate paths for bait.
The tests pass address and undefined-behavior checks.

## Item placement, collection and contact rules

Placement starts 100 units above the owner and checks horizontal
clearance 20 units past the intended position. A downward sweep can
land on a collision face or a higher terrain surface. The map helper
selects the corner plane from the height differences and clamps the
projection to the four corner heights. Its steep flag and normal are
separate outputs. On missing cells it returns 1.0 and leaves the
normal alone.

The shared callbacks separate failed placement, waiting for refund
and activating the ground handler. The trap refund tests an integer
against 14.4 at 50 Hz, so that branch never succeeds. At 60 Hz the
old counter must equal 12. Colored rice skips the draw while placing
and starts a normal pickup after success.

The active contact path reserves the item for the actor animation.
A second actor cannot claim a reserved item. Equipment, bait and
money use distinct rules. The last four bytes of the bag double as
pickup timer and status. The alternative bundle search is present
but bypassed by a constant condition. The first code can still
change from 5 to 6 for character 2 outside split screen. Collection
checks addItem against -1 even though a full stack or bag returns
zero. A listed pickup can therefore leave the bag unchanged.

The item fixture tests terrain interpolation, steep corner selection,
face flags, height limits, all five placement codes, refund timing,
the 114 character indices, all 60 item codes for the alert response,
two-player contention, bundle counts and the money cap. It passes
address and undefined-behavior checks.

## Ground devices and firework effects

The mine and trap both drop back into flight on losing their support.
The mine checks the contact source. The trap waits for the triggered
bit and then replaces its model with mesh 62 attached to joint 24 of
the victim. Action 89 keeps it in place. The broken egg uses mesh 63
at the saved impact position. The powder box waits for animation 157
to end before its fuse begins to shrink.

A firework waits three seconds, launches the FireW2 trail and checks
each 40-unit step for a ceiling. Obstruction changes the travelling
body into a stationary explosion. A clear ascent passes 3000 units on
step 76 and starts two FireW tasks. Each clamps the requested count
to 100. The streak renderer builds two strips and a diamond. It
submits the vertical strip twice and never submits the diamond.

Only the first view advances time. The burst restarts its particle
cursor for each view. The trail keeps the cursor, which can advance
past the allocation on the second view. Rejecting smoke also skips
the cursor increment. The trail takes its light color from locals
written only while its duration is nonzero. The burst uses the last
active spark's color, even if no spark wrote it this frame.

The host fixtures use extra storage to check the split trail cursor
and zero-initialize automatic storage to avoid depending on stack
residue. They check both launch outcomes, contact and fade timing at
both rates, model replacements, task releases, smoke delays, lights
and individual queue words. Address and undefined-behavior checks
pass for these fixtures. The extra storage and initialization apply
only to the tests.

## Recorded sparks and motion trails

The G-effe task uses the same 0x110-byte task and 48-byte spark
layout as the fireworks. It clamps the count to 20, delays each
spark independently and records long event 9 on the host. The writer
packs red above green and blue above alpha. The playback reader
consumes bytes in address order, reversing each of these pairs. At
the ends of the blend the renderer copies the opposite color from
the limiting value of the interior formula. The first endpoint omits
alpha. The optional animated quad uses nine UV rectangles. The base
quad reads its coordinates and texture from the first of four
0xa0-byte textured packets. This also identifies the array passed
to the two firework renderers, where the parameter goes unused.

Each item tracking slot owns a strip with eight pairs of transformed
endpoints. Frame zero advances without submitting any vertices.
Subsequent draws write the current pair and submit the last eight in
reverse time order. A pause stops the counter but still refreshes
the current pair. Both views share the history.

Tests check the recorded words and playback byte order, delayed
activation, the separate overlay flag, color boundaries, task
cleanup and the two-view vertex streams through twelve frames and
a pause. The effect and item fixtures pass address and undefined-
behavior checks.

## Potion bounces and projectile callbacks

Potions and antidotes share the same release and landing actions.
The first three floor contacts start new bounces. Both horizontal
components use the sine of the same heading. On settling, consumed
items blink for the remainder of their 40-frame timer. The others
become ordinary pickups and continue checking their support.

The four related projectile routines share their arc calculation,
ring allocation and first sweep from the owner's model. Needles
and darts skip the drift calculation during the upward arc. The
other two enter it immediately. The dart applies its travel scale
once, the others twice. The original leaves W unwritten in the
first step and allows division by a zero vertical component. The
host fixture initializes stack storage for the former and uses
ordinary IEEE floating-point behavior for the latter.

Shuriken and needles flash once on deflection. Their floor actions
switch to ordinary pickup rendering and remove the motion trail.
The magazine moves to the notice list, which registers its body
again after ordinary registration is removed. The dart stops on
the first stage trace hit. The bamboo gun counts travel only after
the first sweep and ignores the return code from the movement
solver.

The item tests cover all five releases, both frame rates, camera
lock, enemy targets, power scaling, contact changes, model and trail
selection, the vertical step limit and retirement. Both normal and
sanitized runs pass.

## Pinwheel attachment and revival timing

A pinwheel ignores its owner and checks eligible actors from joint 8
onward. The first joint at the smallest squared distance below one
million wins. The local offset retains 70 percent through 20 units
and 35 percent beyond. The attachment removes the joint translation
before inverting its orientation and stores the resulting pose in
the first item joint. Following the parent updates the item's body
position even when the model is culled. The matrix helper copies to
and from an API matrix and delegates inversion to the platform.

The special-wall bounce computes angles from an unwritten local
direction. The matching build preserves this read. The host item
fixture uses zero-initialized automatic storage and checks the
displacement, gravity and callback transitions independently.

The revival action starts at the owner's position and waits a
quarter of the frame rate, rounded down, after starting the change
effect. A post-action counts down the 75 or 90 contact frames.
Expiry removes the body while a triggered fade below or equal to
ten also retires the item. The bounce retains vertical motion on
ceiling contact. Normal and sanitized tests cover both frame rates,
the joint search and tie, moving and retiring parents, ordinary
and special walls, ceiling and floor contact and both timers.

## Eight-part spread shot

Action 90 supplies an item category at actor offset 0x550. For codes
23 and 27 a temporary controller allocates one held item per update
until it has eight. Changing action or ending the stage stops the
controller. When triggered, it releases all eight at 15-degree
intervals with a small random adjustment on either side. The
controller assumes each child allocation succeeds.

The children alternate between moving freely and tracing the segment
from their last saved position. Even and odd slots start on opposite
steps. After 30 degrees of accumulated turn the game stops updating
the accumulator but continues turning. The shot stores its trail
index one short earlier than the single projectiles.

The initial speed calculation calls itemPower with the item pointer.
That helper tests a byte at actor offset 0x392, beyond the 0x2e8-byte
item. In a contiguous Xbox pool this is the byte at offset 0xaa in
the next slot, inside its owner pointer. The test overlays a full
actor with the item so both status values can be tried in bounds.
It also checks the creation and release order, cancellation, angle
spacing, camera pitch, alternating traces, one-shot impact light and
retirement. Normal and sanitized runs pass.

## Retrieving hook and iron spike

All 56 distinct handlers in the item definitions now have matching
source. Codes 1 and 2 share a launch and return path. Mode 6 uses
the owner's facing, with a small downward component for code 2 on
category 3. Other modes trace along the camera direction. The 50 Hz
path increases speed and then multiplies displacement by 1.2 again.

Only code 2 can retrieve an active, unreserved item within a squared
distance of 1,728. A failed inventory check stops that search. The
selected item follows the hook, drops back into mode 5 on cancellation
or enters the owner's inventory when the hook is consumed.

Retraction aims at joint 17 while retaining the anchor height. The
largest signed coordinate difference determines the divisor for the
frame count, with no guard for zero. The ordinary draw walks back
along the cable on each view. The alternate redraw starts two sine
waves from zero and submits only to view 0. Both outgoing draws and
the alternate return draw record the first and last points as long
effect 34 on the host.

The item fixture checks both codes at both rates, obstacle contact,
registration, strip lengths, texture coordinates, endpoint recording,
reservation, cancellation and delivery. It passes normally and with
address and undefined-behavior sanitizers.

## Kumihimo, actor drops and damage credit

The KUMIHIMO task is a cord with 16 points at 20-unit intervals.
Action 33 uses a fixed anchor computed from joint 24. Its line starts
at joint 7, follows that joint until release at frame 278, then loses
one point per update. The victim's cord starts at joint 10 and extends
vertically. Frame 280 applies 20 base damage. Frame 380 releases the
vertical line, which holds its length for another 16 updates including
the last update that destroys it. Both use integer alpha steps and
submit a single strip to each active view.

The interruption path switches to shared animation 199 and continues
through the ordinary event block once. The following update plays a
separate empty event list. The drop helper waits for landing and the
end of the animation. Landing adjusts model height by the difference
between the saved landing point and the current stage position.
Normal recovery sets up the three knockdown animations and selects
player or enemy recovery. Zero health selects action 24.

Damage for categories 3000 through 5099 only snapshots the old health.
Other categories scale damage by difficulty and a random factor.
The source lookup reads the model slot at offset 0x178 before classifying
the source. The slot is shared by world items and actors, but extends
beyond several smaller contact records. The fixture exercises a small
attack body at alert level 8, which skips the read.

The direct contact, the actor receiving credit and the actor eligible
for healing can differ. The health reward checks the original source
against the two player pointers. The credited player receives an
innocent, stealth or regular kill. Only the regular branch clears
the victim's funds. A player with automatic revival enabled recovers
maximum health after the score update.

The combat fixture runs the two cord tasks through the scheduler,
checks both render queues and exercises interrupted, fatal and
surviving reactions, the two timing rates and all three difficulties.
It checks the event lists selected at the playback boundary. The
independent event tests cover playback itself. The fixture also
checks the two players' counters, health display, cloth reset, gauge
amounts, blocked hits and healing.

## Grapple targeting, cable geometry and aiming marker

The grapple uses item 0. It tests the camera ray and the launch
segment separately. Both use the distance from joint 9 for the
range test. A terrain crossing backs up one cell only if both
horizontal step components are nonzero. A stage face can override
the terrain result. Flag 8 disallows attachment, and the secondary
contact must be strictly within 30 units.

The item position follows a straight line. The visible hook adds
a lateral offset and sag, both driven by decreasing step sizes.
The launch sets mode 2. Reaching the target height stops travel,
plays the impact effect and starts reducing the curvature. After
attachment the line starts at the moving hand. A change of owner
action cancels the item and resets the model pitch.

The three strips have different endpoints. The curved strip snaps
its last vertex to the model. The taut strip writes the last point
before replacing it with the model coordinates, so it can overshoot.
The loose strip increments the count only once outside the loop.
It also passes a local cursor without initializing it. The callee
ignores that argument. The host item tests use zero-initialized
stack storage for this path.

The HUD marker uses texture 2 and two brightness levels. On the
host, visibility and target validity share the animation change
record's actor index byte. The local display uses the full screen,
one half of a split screen or the connected player's view.

The fixtures cover terrain and face precedence, secondary contacts,
exact range boundaries, all three strips, endpoint recording, hold
and release, a failed launch and all four marker display modes.
Normal and sanitized item tests pass.

## Stage pickups, bundle layouts and equipment

The two directories each have 127 slots. The first 31 cover all
stages, including stages without pickups. Eight more combinations
of character and enemy layouts each have entries for stages 0 to 9,
29 and 30. The fixed lists reference 569 placements. The bundles
have 366 active records. Slot 97 retains a pointer to one additional
record with a count of zero.

Only the host starts the placement task in an online session. Each
update processes one placement, with fixed items first. Bundle codes
35, 36, 38, 39 and 45 check player one's stock and carried counts.
Code 53 chooses one of five entries and adds zero or one to the
quantity. The early and late choice tables split at stage 28, one
stage earlier than the placement layout split. The split-screen
path always uses the first choice table. The tables have no range
checks for unsupported combinations.

A separate task scans carried codes 1 through 59 in ascending order,
saves up to seven stacks, resets the bag size to one and releases
one bundle per update at fixed coordinates. These bundles retain
the flag tested by the pickup and attachment handlers. Equipment
pickups instead follow joint 1 of the parent model. Losing the
reservation restores contact, while retiring a reserved pickup hides
the model.

The item fixture exercises all 279 stage and layout combinations
three times with empty, stocked and carried inventories. Stages 10
through 27 use split-screen choice lookup in this test. It verifies
the selected lists, positions, quantity, suppressed spawns, all 60
setup codes, child blades, funds, loadout order and equipment lifetime.
The normal and sanitized runs pass.

## Karyu, Kekkai and ranged effect contacts

These contacts occupy item slots and use the space normally reserved
for model state. Karyu rotates one collision body through the eight
points of the expanding ring. At radius 200 the original damage is
still in force. Beyond 200 it halves, and beyond 350 the contact
receives a new serial immediately and then every 20 updates.

The Kekkai contact lasts 20 seconds at either rate. It requests a
shape every fourth update, unregisters after the timer turns negative
and keeps the slot through the delayed release. The visual task is
requested even when the item allocation fails.

The separate ranged effect uses code 54 and a local collision flag
word. The original passes that word without initialization. The host
motion substitute checks the movement and supplies the contact result
without reading it. A collision schedules retirement on the next
update. The fixture checks both timing rates, camera override, the
transition after 1,000 units of travel, the recorded noise call and
the effect, sound and body registration boundaries. Karyu and Kekkai
are simulated at the effect boundary to test exact threshold values.

## Kekkai barrier and central spiral

The named task contracts the floor disc for 41 updates and expands
it for another six. Its two angles then turn in opposite directions.
Each fourth frame emits two points on opposite sides of the ring.
They lose height and intensity on the emission frame itself. At full
occupancy the oldest pair goes dark one frame before its slots are
reused. Expiry sets the stop flag, the next update clears TaskActive
and the scheduler unlinks the task on the following tick.

The seven floor quads use a fifth clip test at their centers. Ring
strips and the two halves of each spiral segment use corner tests
only. The lower half reuses the middle edge with reversed texture
orientation and is skipped when the upper half is fully clipped.
The active view's horizontal distance controls the extra billboards
below 1,500 and culls the entire effect beyond 4,000. Both split
screen iterations read the same eye and submit to queue zero.

The power effect fixture checks 180 frames, including the two radius
thresholds, point reuse, opacity and scale limits, command counts,
sample vertices, colors and texture slots. It compares both passes
word for word on a split screen redraw and tests stage exit with
an unlimited duration. The matrix API is simulated on the host.

## Actor aim, hook casts and grapple movement

The actor waits on a postincremented timer after the ready animation.
This takes 21 updates for the grapple and four for the iron spike and
retrieving hook. The grapple tests the vertical component of a unit
sight vector against a six degree angle using atan2 with a fixed
second argument of one. It tests again from the hand height when
frame 18 arrives and launches even if that second trace fails. The
launch point leaves W unwritten. The item fixture initializes unused
stack storage to zero and checks only XYZ here.

The iron spike releases on frame 16. The retrieving hook consults
animation 102 even though the cast itself plays animation 104. It
releases on frame 13 for model 6 and 14 otherwise. The two items'
input paths share the event list and recovery checks. On success
the queued attacks at indices 58 and 59 take priority at frame 20.
Their implementations vary by character and equipment, so the names
retain the table indices. The tests exercise the skill, equipment and
fallback action gates and check cancellation refunds in the real bag.

A grapple attachment hands both actor and item to action 62. The
approach shortens the horizontal target by 30 and advances in steps of
20. Stage 4 skips the extra forward offset. A blocked turn of more
than 30 degrees forces the timeout. The item harness checks early
release after ten pull frames, ceiling correction, landing exactly at
the 50 unit limit, pitch recovery, a miss and both ledge outcomes.
It supplies synthetic joint and stage contacts and substitutes the
ledge decision, frame event playback, sound and motion bank calls.

The float overloads and conversion wrappers for the standard math
functions remain external. Eight such entries are classified as
library code. The game's two heading helpers retain their special
zero Z choices, including a negative quarter turn for a zero vector.

## Ledge selection, terrain edges and clearance

The strict BOH query prefers a line contact and can use up to 16
contacts projected along face normals. A filtered line hit with no
usable alternative ends the search. Flag 2 requests a wall trace
below the lip. Other faces use the approach line and the four sides
of the triangle's XZ bounds. The order is minimum Z, maximum Z,
minimum X, maximum X. Once a side is in range, failure to intersect
that side ends the bounds test. The vertical coordinate comes from
interpolation or the vertex at the selected extreme.

The fallback skips stage 2 and compares signed movement components
to choose the first axis. It checks for a rise over 200, checks the
adjacent cell with a 20 unit threshold, then compares landing height
and material. The three component position copy folds with the math
conversion routines at 00277d10. Both paths check clearance from
joint 10 to a point offset by 60 percent of the actor type's radius
and trace 230 units upward there. The common handoff to action 26
clears the wall field even after a successful wall check.

The ledge fixture uses the game height map reader, triangle traces,
surface lookup and action selection with synthetic stage geometry.
It covers all four directions on the terrain grid and on a platform,
a rejected face, an overshoot with a usable normal, a blocked approach,
a wall under the lip and the 25 unit narrow face boundary. It also
checks the three degree turn cap, stage exception and height correction
for type 95. The actor's hand comes from a joint position substitute.

## Hanging, lateral movement and climbing

Actions 26 and 27 share addresses across the player action tables.
The grab turns over six increments and snaps to the target when the
accumulated angle reaches it. Players wait until a counter initialized
to 22 becomes negative to climb or drop. They can move sideways during
that delay. Releasing the direction enables up and down immediately.
The input test for climbing takes priority even when clearance fails.

Sliding checks nearby faces, applies the extreme corrections on each
axis, then casts for the new edge. Stage 5 adds five units to both
the rise and the downward reach. The forward offset is halved on
small faces. Two contacts across a wall set the target heading.
The original can reuse an earlier angle for a projected contact
whose normal Y is at least 0.6. With no earlier contact the local
can be uninitialized. Host tests zero automatic storage and avoid
depending on a value for that path.

A missing edge requests a height map check. Failure to maintain
the grip selects action 27, which also runs action 28 through the
character table. The fixture substitutes that fall callback, motion
bank, frame event playback, sounds and two joint positions. It runs
the game's real animation selection and action transitions for both
slide directions, narrow and normal probes, the stage 5 exception,
a forbidden edge, the delay before dropping, the half-motion terrain
step and the late trigger exit after 91 percent of the climb.

## Falling, landing and Wall Kick

The player and enemy versions of action 28 share a fall controller.
The immediate path adds acceleration, limits upward speed to 45
(35 at 50 Hz) and applies the 6/5 timing scale after the limit.
The delayed path checks ceiling clearance at joint 1 for ten frames
before doing the same work. The camera probe uses a 300-unit reach.

Action 27 calls the same controller without changing the action number.
The controller stores its initial height over the two 16-bit release
counters. For a height of 60 the next tick reads phase 0 and time
0x4270, clears flag 0x80 and writes both halves of the height back.
The integrated fixture checks this separately from the isolated
release callback test. A different float bit pattern can change the
release branch.

A descent over 180 selects the second pair of effects using the model
height. The 600-unit hard landing threshold uses the contact height.
Left Trigger bypasses that landing and can select action 16 during
normal recovery, except on model 43. A hard player landing vibrates
the controller. Above difficulty 1 it also records noise.

An airborne attack tries stealth, Wall Kick and finally action 54.
Stages 10 through 15 check the opposing player first. Otherwise the
search takes the first eligible actor in list order. The pitch is
compared to the sines of 30 and 80 degrees. If clamped, the direction
is reconstructed from the angles. The attack mask changes for model 6.
Landing starts a slide whose speed decays by 6 percent each frame,
with dust every third tick. Recovery begins after 13 ticks at 60 Hz
and 11 at 50 Hz.

The host fixture checks the two timing modes, triangle clearance,
contact thresholds, both actor callbacks, targeting bounds, player
priority, all pitch paths, attack masks and the slide through return
to idle. Joint positions, motion bank, stealth dispatch result, frame
events, sound, noise, vibration and camera shake are supplied or
observed at their interfaces.

## Floor following, landing contact and ceiling response

Vertical movement uses the state flags to distinguish ground following,
ledge movement and free flight. Category 3400 records a hover height for
the enemy motion controller. During animation 60 the climb check samples
joints 1 and 25 and limits upward correction to two units per tick.

Grounded actors keep the larger rise when both a stage face and the
terrain supply support. The terrain sample still overwrites the stored
landing point. Slow horizontal motion limits the rise or drop to 10.8
units at 60 Hz and 12.96 at 50 Hz. Landing from a fall compares the two
signed deltas in the other direction. The fresh face supplies the hit
point and surface while flag 0x20000000 depends on the stored contact.
A steep cell adds lateral movement for the next tick. If there is also
horizontal travel, this can consume the downward movement and return
success with the landing bit still clear.

Ceiling cling requires action 62, the skill, Left Trigger and an alert
level other than 8. The short trace requires face bit 0x80000 and rejects
0x100000. A failed attempt can still reach a ledge with the grapple.
The fallback begins a fall and adjusts the actor and model positions
from the ceiling, then checks for penetration of the terrain.

The host fixture exercises triangle and terrain precedence, both slope
cases, speed and timing thresholds, loss of support, hover height, climb
adjustment and ceiling flags. It observes the unpair request and supplies
the three joint positions used by these probes.

## Horizontal sweeps and wall contacts

The height map sweep runs at 30 units of horizontal travel or more.
It tests the axis with the larger displacement first, choosing Z for
ties. Each probe walks one cell at a time including the destination.
A steep cell can block travel on either side. The returned boundary
is adjusted by the actor radius. Even short movements run a second
scan over the cells around the destination. On each axis it keeps
the extreme pushes. Opposing pushes are averaged and set a flag
that the caller strips from the result.

The triangle probes use the line intersection and up to 16 normal
projections. A stationary grounded actor still probes forward. The
airborne handler uses a second, lower probe that includes walkable
surfaces. Only the upper probe classifies a ceiling by normal Y
above 0.7. It records the contact height and can inhibit Wall Kick.
Lower projected contacts contribute to the accumulated normal twice.
A short actor can encounter the same ceiling in both probes and set
both the wall and ceiling bits.

The synthetic tests cover all four step directions, the travel
threshold, a narrow slot, missing map cells, stationary and moving
wall contact, the climb origin, two actor heights under the same
ceiling, and a landing where one line and one projected contact
contribute a total Y normal of -3.

## Movement carry, cautious steps and paired actors

The terrain update tries paired motion, applies the single-actor path
if needed, then checks vertical motion. The single-actor path applies
the raw displacement first and derives X and Z from the previous stage
position. It adjusts both stage and lighting positions by the difference
between requested and accepted movement. Large corrections in the
opposite direction carry over, with a 5-unit step (6 at 50 Hz) or an
8-unit step after an air contact (9.6 at 50 Hz). Same-direction motion
can take the entire retained value.

Player action 12 checks footing ten units beyond the destination.
Ceiling movement checks 50 units ahead and samples the final height
again. Both can cancel just one component. The wall-following calls
are forwarding functions. Their target routines are a separate group.

Pairing expires on either action mismatch or over 60 units of model
height difference. The first sweep uses half the larger horizontal
model extent as the actor radius. The second uses the midpoint and
both radii plus the actor separation. Opposing corrections can restore
the partner's original X and Z, zero both cameras and unpair the actors.
Otherwise the second shift is limited to three units per axis for both
participants. The moving actor retains its recalculated radius while
the partner recovers the original value. The midpoint calculation
leaves W unspecified. The fixture avoids relying on it.

The host tests link the original pairing routines, split out of the
stealth unit. They cover both timings, carry in either direction,
attachment 5, cautious movement, overhead support loss on one axis,
the height and action checks, pair shifts and a narrow slot forcing
separation. The earlier ground fixture also checks that unpairing
clears both links. Wall following is outside these cases.

## Wall probing, alignment and attachment

Wall entry is restricted to players and fails at alert level 8. It
replaces the heading argument with the current yaw or the stick heading.
The stick takes over above speed 1, extending the reach from 1.2 to 1.6
times the body radius. The optional angle check rejects a difference
under 80 degrees from the reversed face normal. The terrain search
skips axes pointing the same way as the tested displacement in this mode.
Each terrain probe advances half a cell and visits a tile when either
truncated coordinate changes.

The first test is 170 units above the character's feet. The two lateral
probes use 86 percent of the type radius on either side at a height of 60.
Terrain contacts need support above them. Triangle flag 0x100000 blocks
attachment. A difference over 48 degrees between the normals rejects the
pair. The line through the two contacts gives the tangent. The actor
moves one type radius away from its midpoint and enters action 63.

While moving sideways the leading shoulder still needs support. A missing
trailing face gets a substitute point on the current wall. A turn over
60 degrees stops the movement. A further probe looks for the end of the
wall and counts misses up to 100. The step clipping helper temporarily
uses the body for wall and ground queries and restores position and
movement before returning the corrected displacement.

On selected stages a box query can take priority. After entry, alignment
requires four qualifying updates at 60 Hz or three at 50 Hz. A wrong
angle pauses the count. Leaving the box resets the phase. The game writes
the heading to the target vector before clearing it and keeping only
the sideways correction. The fixture checks the stage 0 area 15 centre
at X=3205, all three entry animations, the alert and angle restrictions,
triangle and height map attachment, lateral travel, loss of support and
a clipped step. The two collision projections require a nonzero flag
on every preceding triangle in the test group.

## Wall actions, camouflage and directional jumps

All three player tables use the same handler at action 63. The first
12 updates after selection turn the player into place. The next one
snaps to the wall heading, leaves the timer at -1 and enables the
wall collision path. Releasing the trigger runs that timer back up
and restores the entry heading. Each of the three view profiles
specifies two directions, a camera for each end, and the animations
and side codes for using an item. The last profile reverses the two
directions. The inlined slide code uses the profile order throughout.
The two event lists reverse the order of the foot effects at frames
38 and 57. Three missing probes can change the camera before the edge
actually stops movement.

The stage zone callback takes priority over ordinary sliding. It sets
the high bit in the stage effect flags after blending and waits for it
to clear before reversing the wall heading. The player can also push
against the wall for 21 qualifying updates to enter action 16.

Mimic Animals and Wall Camouflage both preserve the current animation
and wall state. The call plays after frame 32. Camouflage enables cloth
after frame 53 for Ayame or 78 otherwise, then sets the hidden state
after frame 115. Both exits clear that state after frame 6 and remove
the cloth after frame 8 for Ayame or 10 otherwise. Pressing the left
stick again adds a folding animation. Releasing the trigger skips it.

Actions 64 through 67 set up four camera-relative directions and event
lists. The shared handler chooses a speed and decay from the animation
model. It scales movement in the air, checks for an attack from frame
32 and distinguishes a completed landing from motion ending in the
air. The attack test tries stealth first. The first eligible downed
actor within reach decides the facing check, even when the next actor
would have been a better target.

The host fixture runs the wall controls from collision through action
selection, with camera calls, sound and item dispatch observed at their
interfaces. It checks both slide directions, edge and passage changes,
the trigger release, both camouflage exits with real cloth registration,
the animal call, all four jump callbacks, the two attack branches,
landing, falling, and the effect of actor list order.

## Inventory dispatch and throws from cover

Item use checks a signed counter before it touches the loadout. The
sixth successful action is allowed. The item manager resets the count
after updating the pool. A status bit can add a restriction to the
state passed to the inventory routine. The actor records the result
as a 16-bit code even on failure. Ordinary use switches to action 90
and immediately calls the new action pointer. Equipment changes go to
84 and call the equipment handler directly. Code 10044 plays an alert
without reporting a successful action.

Action 90 assembles 60 callbacks locally. Some slots are empty, and
two pairs share callbacks. All 34 distinct handlers match.
The name for slot 51 remains provisional. Cover and item use share the action workspace.
The first 64 bytes stay available for the wall pose during the throw.
The item fields distinguish the frame that shows the held object from
the frame that releases it. The game tests both thresholds in the same
update, so a large frame step can show and release the item at once.

The grenade assigns model 9 a release frame of 40 and immediately
overwrites it with 39. Preserve that second assignment. The other
throws keep their model-specific timings. The caltrop case releases a
group and only advances if allocation succeeded. The wall paths
restore the saved action, phase and animation. The ceiling path returns
to action 22. The inventory fixture runs the dispatcher and observes
the equipment handoff. It exercises the use cap,
failed selection, an exchange, six items on three animation models,
wall and ceiling throws and the caltrop group.

## Consumables, placed items and health notices

Food and potions share animation 53. An egg restores 50 health and
a rice ball restores 30. Food disappears at the recovery frame.
Potions take effect once at frame 63 or 82 and release at 111 or 133.
Healing adds 10,000 before capping to maximum health. The antidote
clears the actor effect and player status. The red and gold effects
receive 15 seconds at the active frame rate. Item 58 reduces health
to one. Healing past one clears its status and sets the linked gold
aura's life to zero. Following the task pointer corrected the type
of a field previously interpreted as a pointer to another actor.

The five animation 157 callbacks unhide the placed item at frame 32.
The coloured rice path tests the frame even on entry. The charm
uses animation 218 and creates a barrier contact at frame 102 or 110.

The health queue has ten entries. When full it rejects even an update
for an existing actor. Otherwise the actor index selects the entry
to replace. Requests for different screens combine into one shared
entry. Two separate ten-entry lists hold the screen state. The event
setup clears the pending count and only the first screen count.

An online host records requests for screen 1 in a 200-frame buffer.
Each nine-byte frame holds a count, four actor selectors and four
flag bytes. Playback resolves players from the two high bits or an
enemy from the low nibble and skips absent actors. Recording preserves
only whether the flags were nonzero, so playback can lose bit 5.
The item tests exercise both limits, cross-screen merging, playback
at frame 199, both potion timings, status expiry, food, placements and
the two charm event lists. Effect creation is observed at its interface.

## Health bars, damage trails and collected funds

Each screen takes up to five requests, newest first. It fills empty
slots from the previous frame, skipping expired and refreshed entries.
Both screens consume the same queue. The second update clears it in
split screen. Local split screen uses two columns, while a connected
session uses the five-column layout with no horizontal offset.

The renderer draws a black backing, the last damaged extent, the current
fill, a frame and the health digits. The first four updates draw the
loss in black. Its white flash then fades by 12 per update. The previous
health starts falling by one after 30 updates. Healing immediately resets
the trail. Redraw retains the delay, flash and lifetime. A hidden overlay
still selects the visible list, then skips aging and drawing.

The money task initializes from player one's funds. It adds at most
five per unpaused update and applies decreases immediately, even when
hidden. Both counters omit leading zeroes. The host test captures sprite
packets for three digit styles, split-screen and connected placement,
the damage sequence, expiry, pause, amount changes and HUD shutdown.

## Aimed throws, spread shots, darts and fire arrows

Four items share a seven-row table of animation pairs, item IDs and
sounds. The blowpipe, spread shot and bamboo gun retain rows but use
dedicated handlers. A short tap can release without entering aim. A
sustained hold opens mode 37, 38 or 39. X or left trigger refunds the
selected item during preparation. Model 9 releases the spread group
at frame 16 and the single throw at 15.

The blowpipe spawns a separate dart and consumes the held item on
release. A standing fire arrow instead takes effect preset 25 from
joint 9. It aims 1,000 units down the camera ray, at a target's joint
20 or along a four-degree pitch. The bamboo gun creates the shot at
frame 2 using the actor's X and Z and joint 4's Y, then flashes at 8.

The low stance uses mode 41 and the same three timed waits for all six
aimed items. The projectile spawns in mode 3 on release. The fire arrow
uses joint 1 with a 2,000-unit range. Recovery resumes action 8 at
phase 13. Tests exercise both refresh rates, release and cancellation,
the three model timings, a separate dart, the two arrow rays, both
spread groups and the gun sequence. The fixture supplies the effect
allocator and joint positions and observes frame event requests.

## Disguises, Karyu and camouflage scrolls

Items 20 and 29 share the disguise handler. The animation's model ID
chooses a sound sequence, while the actor's original appearance chooses
one of three tables. Each table has four candidates per stage for 31
stages. Stage 2 splits the default table in half according to whether
the event index is 2. The disguise lasts 20 seconds. At zero the actor
timer starts a change effect, then restores the original appearance on
the next update. Item 17 sets the camouflage drawing flag for 15 seconds.
Item 15 triggers Karyu and shakes the camera at frame 102 or 110.

The T-FADE task immediately submits a full flash and returns a null
handle. Its first update converts each duration above one frame from
60 to 50 Hz when needed. The hold and fade phases fall through on their
last frame. Integer alpha steps leave a small remainder until the task
ends. Redraw preserves alpha and remaining time.

The item fixture uses the real scheduler allocation, task callbacks,
actor timers and contact creation, intercepting screen draws, camera
shake and appearance changes. It checks all three animation profiles,
the stage 2 branches, expiry, both timing modes and a zero-length flash.

## Revival, placement searches and the complete item dispatcher

All three main player tables point action 78 to the same function as
item callback 22. The ordinary selection path rejects that code. The
revival check accepts only players without combat bit 28, takes one
item from the loadout and sets action 78. The player switches to a
temporary update and redraw pair. The charm's consumed flag starts
the three-second delay. The phase test uses the old timer value and
waits for it to be negative.

A valid attacker supplies the center and heading for six probes. The
center keeps the player's Y coordinate. Self damage, item damage and
restricted characters use a ring of eight probes around the player,
starting at a random eighth turn. Both searches test a 200-unit offset
and wait through their remaining attempts after finding space. The
ring counts the successful attempt immediately. Both fall back to the
original position when all attempts fail.

The placement test checks the floor, opposing wall corrections, a
strict height difference below 120, a terrain wall and two diagonal
paths. The Xbox reads a local correction count on a missed contact
query without first assigning it. All four correction limits are zero
in that case. The host build initializes the count to zero. Several
early failures leave the scratch collision position displaced.

Reappearance restores 100 health, collision registration, attachment
highlighting and the normal update pair. The item fixture checks all
60 entry codes, the separate revival path, contact timing, both searches,
opposing triangles, blocked paths, fallback and the final handoff.
The stage query results, draw boundary and normal player callbacks
are supplied by the fixture. The equipment handler has its own entry
point and is observed at the action 84 handoff.

## Actor animation and blend profiles

The actor directory contains 113 populated type slots followed by a
null pointer. These select 59 distinct base animation lists and 60
base blend lists. Equipment adds nine animation lists and five blend
lists. The three leads select their alternates directly. Four pointer
tables handle types 86 through 105, with empty rows for 88, 89 and 97.
Sharing an animation list does not imply sharing a blend list.

An animation list holds 240 triples. Each triple selects an index in a
motion bank and a model for fitting the pose. The symbols use the .v2
filenames. The 10 pointers following each lead's base animation list
belong to the behavior table. The comments beside each source table
give the type slots that refer to it. A blend list pairs 80 normal and
alternate durations. Of 5,200 pairs, 61 are unequal, all 16 and 32.

The disc check resolves 16,014 of 16,320 animation records to .v2 clips.
The remaining 306 records are preserved. Bank 86 accounts for 274
references at indices 25, 48 and 66. Bank 32 has 31 at 27 and 43.
The last is animation 207 of type 84, selecting index 20 in bank 7.
The checker compares all six combinations and their frequencies. This
is a directory check and does not establish reachability during play.

## Equipment attachment tasks

The Weapon task has two allocation sizes. Empty hands (0 and 3) and the
parents for 14 and 24 stop after the previous endpoint pair. Other
models have eight pairs of trail samples, effect storage and an area
cache. The child is in slot 1. Initial creation of an off-hand copy of
6, 7, 20 or 28 turns X and Y by half a revolution. Reusing an existing
model instead turns Z. Reuse passes through phases 100 and 101, while
replacing an empty hand or paired parent starts a new task.

Phase zero also attempts the first bind. Phase one binds again. The
main model tests the parent's requested frame, while redraw and the
paired parent test the submitted frame. A successful redraw refreshes
the current sample without advancing the ring. The visible contact
effect on update uses the oldest sample after advancing the cursor.
Hidden models and empty hands take their midpoint from the source
body. Remote updates skip drawing and attack segment updates but
still bind to the parent and advance the trail using the current
projection.

The host fixture runs creation, replacement, shutdown and alternate
frames through the task pool. It records model, attack and effect
calls and checks the two reflection paths, frame gates, area culling,
ring wrap, midpoint selection and local versus remote dispatch.

## Actor command histories

Digital input keeps the low eight held bits for 64 frames and starts
matching at the newest byte. The caller passes player 1 in the enemy
loop, but the matcher receives player 0. The stick ring holds 60
headings. The scan decrements the slot before reading and only stick
speed 2 supplies a heading. Other speeds store a full turn as neutral.
Two full turns are skipped and three mark the end of a sequence.

Both paths try up to eight sequences in one of four groups and stop at
the first null. Nonmatching frames count against the budget. The base
stick profile therefore cannot reach its populated slot 10. The
alternate set adds turns relative to the first sampled heading and
sequences prefixed by -1 that require the right trigger. The latter
measure the bearing from camera to actor facing, taking the absolute
value before subtracting the requested angle. The view's own yaw
supplies the bearing when the horizontal eye and target coincide.

Tests cover the two ring boundaries, group priority, exact time budget,
the inactive slot, control locks and the direction change for a queued
attack. Action 58 is selected in the helper and then a second time in
the caller. Three adjacent digital sequences and one heading sequence
have no pointer in the recovered groups.

## Equipment changes and timed particles

Action 84 handles ten item codes. Codes 32 and 47 switch to alternate
profiles with models 17 and 21. The return motion depends on the
outgoing model. Types 86, 99 and 101 also reset their stick history on
the 32 and 34 paths. The 34 path expects Rikimaru or a type with a valid
equipment table index. The code has no bounds check. Codes 35 and 38
subtract 20 health down to a minimum of one. While equipped, models 4
and 6 drain one point per second starting at two or more health.
Action 90 using item 3 suppresses the drain.

The standing bow creates a WepChg task and temporarily binds model 18.
Leaving action 84 restores the model selected by the bag at that time.
Frame 30 of animation 133 sets the arrow target. Before that frame the
same case falls through to the animation end check. The low bow shares
the fire arrow motion but uses preset 23, refunds code 10033 and skips
held item retirement. The inventory flags reject code 33 in low stance.
Tests enter that branch through the action selector directly.

Code 39 asks for a timed effect. Seven appearances ignore it. The timer
includes two extra seconds, while the delay is supplied in 60 Hz frames.
Pmana tracks ten Puppet tasks by model pointer. A repeat refreshes the
life count without rebinding the original timer. Each task emits eight
particles around joint 11, stops replenishing them during its final 30
ticks and caps life at 30 on defeat. The replay packet carries the
initial duration and model ID. Direct replay creation omits the linked
timer and draws a different color.

Item tests drive the selector, animations and delayed restoration with
the model replacement and status requests observed at their call sites.
The stage effect test exercises the real pool, timer refresh, full pool,
expiry, recording and split-screen particle submissions.

## Equipment ribbons and droplets

The first trail sample fills all eight positions. Each update retains
one more position until seven preceding samples are available. Each
pair of edges yields seven spans of eight cubic B-spline steps. The
renderer repeats the end control points and emits alternating tip and
inner vertices. The solid strip fades to zero on the inner edge. The
capture strip narrows toward the oldest sample and uses the preceding
texture coordinate on each edge. Split-screen selects a half-width
region per view. Online mode overrides the half and divisor.

The 20 droplets are part of the larger attachment allocation. Timer zero
of the first drop ends the whole batch. Redraw submits the current
diamonds without moving them. The separate eTuba task places 50 lines
one tenth of the way along the last sample. Ten accelerate downwards,
the rest slow down and extend the tail by twice the velocity. The first
tail's brightness drives a dynamic light.

Host tests check the 112 vertices per strip, clamped boundary values,
colors and capture coordinates, the two-view and online variants,
droplet expiry and the line groups, light and stop flag.

## Attachment contact bounds and remote draws

A contact segment spans the component-wise bounds of both the current
and previous endpoint pairs. The reset flag copies the current pair
over the previous one. A paired child can leave the flag for the
parent. Attachments use the most recent trail entry, an extended pair
of joints, or the corners of the actor's body. Mode 8 alternates joint
pairs according to frame parity. Models 34 and 35 also support selecting
a single binding by mask. Damage defaults to five when nonpositive.

The remote queue uses joints 4, 5 and 7. Its matrix conversion changes
the same signs as the legacy mesh drawing path. Entry 95 draws 89 on
joint 5, while entry 89 uses joint 4. Some models draw a second copy
with a half turn about Y or about both X and Y. Entries 85 and 105
instead use the following model ID for their second draw.

Tests drive all eight joint pairs, body fallback, history reset,
paired binding selection and the two frame parities. They also check
the queued draws, null entries, special rotations and the 32-entry
limit through the joint and matrix functions.

## Airborne model effects

The two ordinary presets wait on a parent joint for a release flag.
One flag clears the aimed shot bit. Both leave four moving frames before
collision registration. Fire arrows start on a joint or at the owner's
position. A hit on an actor starts the burst immediately, while a hit on
the stage backs up one step and starts the burst on the next tick.

The trace spans two and a half velocity steps at the tip of the model.
A terrain-side check follows a missed line trace. The Y cutoff can return
with the collision position still at the start of the trace. The other
paths restore the current tip. The nearest joint search starts at joint
eight with a strict squared-distance limit of one million. The game stores
an embedded arrow relative to that joint, then rebuilds its transform on
each frame. Its sequence number lets the fifth embedding shorten the
first one's lifetime, even across different targets.

Tests cover the two release flags, both burst timings, stage and terrain
sounds, the Y cutoff, a moving joint, hiding and retiring the parent,
both routes to fading, and cleanup in the collision registry. The shared
alternate draw callback uses the common prefix of both effect types.

## Stage player and session frames

The regular player task consumes pad state, applies the per-port White
button toggle and arbitrates damage, items and joint actions before the
three action callbacks. Types 104 and 105 also have an exit callback.
Across a camera region change, the stick keeps the old camera basis until
movement stops or the angle changes by more than 45 degrees. The neutral
heading uses the model yaw. Stage 22 takes a small amount of health each
tick while preserving a floor of one, with separate 50 and 60 Hz rates.
The first player updates the stage. Both check for a switch to the event
task before saving the checkpoint.

The game exchanges four packed 28-byte pad frames at a time. The client
records actor slot one with the heading and repeat buttons from pad zero.
Missing batches hold the last buttons and repeat state, clear presses
and speed, and center the stick axes. The late-packet branch calculates
an old position and discards it. It overwrites the current write position
without advancing the cursor. The reader skips extra frames when the
distance to the writer exceeds eight or sixty. Catching the writer at
index zero leaves the reader at zero.

The session packet header can be inspected after three bytes. Payloads
start at offset four. The count at the start of type seven is followed by
22-byte records. The menu accumulates action bits across five frames and
sends the final choice immediately. Link and heartbeat checks use half a
second. The record timer has a separate single-precision 0.1 constant.

Host tests drive the player callbacks with real remapping, camera heading
and vector routines, all stage indices, timing variants and both player
slots. The session fixture captures outbound packets locally, passes their
payloads to the receiving handlers, and checks queue thresholds on both
sides of the ring boundary. It also checks the menu signals, heartbeat
and timeout with synthetic clocks. The transport and platform services
are outside these tests.

## Character contact, targeting and grab selection

Contact priority gives two points for contact class two and one for a
player slot. A tie yields. Both paths damp horizontal movement, but the
yielding branch uses the original previous position even after computing
an offset. Its two branches around strength two have identical arithmetic.
Player contact queries check the other player first in split screen.

Holding the right trigger can select an actor in alert state eight. The
nearest front target wins over either side, then the rear. The sector
boundaries are 60 and 120 degrees. Initial sector distances are 600
units squared with a strict comparison. The other player can override
this on stages 10 through 15, inclusive of 600. A held target can stay
through 900. Turning uses the body yaw for the difference and adds the
clamped result to the model yaw.

The first player can enter the paired clash on action 74. Standing grabs
pair actions 76 and 77, with the callback and animation table of the actor
performing the grab. Some models disallow reversals. The timer at 0x582
blocks grabs and the one at 0x584 blocks damage. Running grabs can require
full stick speed and alignment within 20 degrees.

Body dragging uses actions 100 and 101. The original distance threshold
never shrinks during the scan. The last eligible actor gets dragged,
while the last candidate visited can receive the camera references even
if rejected. Tests reproduce this with three bodies. They also check
both contact priorities, turning and lock distances, clash probability,
reversed grabs, split-screen selection and the floor slope cutoff.

## Dragging and blade clash actions

Action 100 starts with the lift, then switches between holding still
and moving. Three interruption branches test a constant zero in the
Xbox build. Releasing B or the left trigger, or reaching a surface with
normal Y below 0.99, starts the release animation. At frame 33 the
player lets go. Action 101 tracks joint six at the holder's height and
turns joint twenty as the stick moves. Landing restores the previous
action and registers the body again, with special phases for actions
23 and 24.

In action 74, slot zero runs the timer and the other participant
follows its outcome. Both count new X presses. The leader gets 100
or 120 input ticks depending on the frame rate. A margin of two or
less gives a 50 percent chance. Each additional group of three presses
changes it by ten points, capped at 90 and floored at 10. Animation 182
is the win and 183 the loss. A recent X input from the winning actor
can branch to action 60 after the character's follow-up frame.

Tests run both actors through the drag and landing with the pairing,
drop and animation routines. They check the angle limit and change of
direction, both clash timers, both sides of each probability boundary,
the TubChk task, interruption and the follow-up on either side.

## Character grab actions

The attacking character supplies both actions 76 and 77 and the motion
bank for the held actor. Rikimaru turns up to five degrees per update
to face the initial stick heading before carrying the target. Releasing
B starts the throw. The pair separates on frame 33. The thrown actor
can deal five damage on contact, then takes ten on landing. Motion 197
uses the landing point and its first local offset to align the model.
If the hold times out, the target goes through a separate hit reaction.

Ayame deals ten damage at frame 54 and breaks the pair at frame 56.
At 50 Hz she passes an already shortened duration to setKnockdownTime,
which scales it again. The player and enemy delays become 41 and 83
ticks respectively. Tesshu's damage and flags depend on the held
actor's Enrage timer. His event list issues the release at frame 104.

The contact fixture runs both callbacks from grab selection through
the throw, timeout or hit. It checks the paired animations, steering,
landing, camera cues, both sets of recovery times and both variants of
Tesshu's hit. The damage and knockdown calls are observed separately.

## Knockdown and recovery

The landing callbacks enter playerKnockdown or enemyKnockdown with
phaseFrame zero. A nonnegative knockdownTime overrides the current
delay once, then the countdown starts on that same update. A living
actor needs both an expired timer and an ended animation to get up.
The sound list depends on the offset in the motion bank. Actors with
no health left switch to action 24 and one of two shots.

On the last 30 percent of the get-up motion, holding the right trigger
lets the player turn toward a target. In versus stages the other
player takes priority. The general search stores every result of the
closer-target test, including null when a later eligible actor is
farther away. X can start action 60 past frame 80 for animation 42 or
116 for other animations. Normal completion restores damage and grab
grace. Enemy recovery clears the stage flame hit count before testing
it against three, so that branch never grants damage grace.

The contact tests now run the grab landings through the first recovery
update. They also cover clip selection, the countdown, both attack
thresholds, target order, turning and grace at both rates, enemy alert
and hover restoration, and defeat voices and camera exceptions.

## Hit reactions and Ukemi

Action 71 selects a flinch by impact height, direction and damage
flags. Categories 3000 through 5099 use a smaller set unless flag
0x800 is present. The two strengths select different animations but
both use the same initial slide speed. The prone hit in action 72
advances directly into the corresponding knockdown recovery.

Both reactions use the same sound, effect, slow motion, health display,
vibration and shot routines. The last argument of applyTimedEffect is
now typed as an actor pointer. A hit with flag 0x100 passes the last
attacker here. The item path supplies null. Players clear the source
and enemies keep it. Stage flame bodies have category 12000. Contact
increments flameHits and a null source clears it.

Action 103 requires a recent left trigger press and can interrupt a
flinch through frame 16. Action 104 tests the held trigger and chooses
a roll from the knockdown orientation. Both require the Ukemi skill,
an available action and positive health. All three characters have
separate event lists for the sidestep and each roll.

Tests combine hit recording, animation changes and recovery. They
cover all 16 sound categories, source and target effects, high and
low hits from the front, hits from behind, camera selection, prone
recovery on either side, frame 16 versus 17, and the nine Ukemi lists.

## Airborne hit reactions and lost items

Actions 73, 85 and 88 share vertical acceleration and horizontal
decay. The first two skip their opening animation when the victim
is already airborne. Normal hits allow a recovery roll on landing.
A spinning hit waits for the launch animation to end, then aligns
motion 161 to a point four units inside its first horizontal offset.
The downward hit starts at a fixed offset with no horizontal travel.

The retail roll check reads activeSkills before testing the actor's
action table. For enemy slot 2 this falls beyond the two-element
array at 0x18e4144 and reads textLanguage at 0x18e4148. The host
fixture exercises that landing with player indices only.

A player who misses the roll can lose carried items. An initial draw
of 0 through 10 out of 320 starts selection, except for character 100.
The first one to three eligible codes fill the available slots. Later
candidates challenge one randomly chosen slot and must beat its score.
Codes 10003 and 10009 through 10011 draw from twice the usual range.
The dropItm task takes each item just before spawning it. If the item
has already gone, the task ends. Caltrops release as a group. Other
items leave in a random direction.

The tests run all eight combinations of direction, strength and
initial airborne state, plus a spin, downward launch and recovery roll.
Scripted draws check the probability boundary, exclusions, replacement
and ties, task allocation failure, inventory changes, delays and stage
shutdown. The inventory routines run directly in the fixture.

## Knockback and repeat hits

Action 75 installs one of two callbacks and runs it immediately. With
bits 0 and 2 set, the actor flies forward or backward with horizontal
speed decaying by a factor of 0.91. Actors already airborne skip the
first animation. The launch leads to a 30 tick recovery for players
and 60 for enemies before conversion to the console rate.

The other path selects an initial horizontal speed from the squared
distance minus the squared sum of both radii. It truncates the facing
angle to whole radians. Front and rear hits start on animations 187
and 188. A repeat starts directly on 184, shifts the model up by 34,
and varies the initial lift with the hit count. Vertical movement uses
the square of elapsed time. During repeat hits the game delays clearing
the event flag and treats exactly zero vertical movement as descending.

Tests exercise both directions and ranges, both heavy trajectories,
all three landing sequences for rising hits and repeat counts one
through four. They check the post-increment timing at 50 Hz and
continue to the first recovery update.

## Hook pulls and wall impacts

Action 79 uses the owner of item 10002 to calculate the pull direction
and distance. The initial vertical speed divides the height difference
by 0.82 times the console rate. The horizontal component always uses
0.82 times 60. A grounded actor plays motion 70 before the flight. On
contact, phase one goes directly into the landing motion, bypassing the
item loss call. The victim gets zero knockdown ticks as a player and
20 before conversion as an enemy.

Action 81 starts a tumble. A wall normal within 45 degrees of the
appropriate facing direction changes the animation, triggers the wire
effect and anchors the actor when the root crosses zero on the local
Z axis. The sign depends on whether the hit came from the front or
behind. A ground landing instead goes through motion 214. It waits
for another ground contact if still airborne at the end of the motion.

The contact tests check the hook velocities at both rates with identical
positions, both starting phases, the excluded 45 degree boundary, both
signs of the wall anchor check, the camera and particle calls and the
full recovery sequence with and without wall contact.

## Wire impact clouds

The wall impact creates EFwire and EFwrb. Each task has 20 particles
and a 50 update lifetime. EFwrb scatters from the point of contact
at once. EFwire waits until the timer is below 40, then projects
a wider layer onto the contact plane. The layers use different
lifetimes and particle replacement cutoffs.

The renderer centers the batch on the average position of all 20
slots. Only live particles contribute textured quads. The replay
record is type 5 with a model index and three packed coordinates.
Playback takes the direction from the model.

The host test runs both tasks through expiration in split screen.
It checks the replay record, alternate draw without advancement,
the first and twelfth updates, texture coordinates, vertex alpha,
empty packets, and early shutdown when the model goes away.

## Fire arrow hit and attached effects

Action 83 picks the hit animation and joint from the attack direction
and height. The initial flinch holds for eight ticks at 50 Hz or ten
at 60 Hz, followed by animation 215. The effect runs independently
for three seconds. On its second update backB creates two groups of
ten particles at joint 9. Later updates take an offset from joint 9
or 8 according to the requested side. The flames shrink while the
smoke spreads. FAfire and FAsmk share their task names with the
earlier fire effect but have their own callbacks and particle layout.

The original stop path assumes both children already exist, including
when the model vanishes. The host test exercises this path after setup,
normal expiry, both offsets, timing modes and split-screen redraw. It
checks particle life, size, atlas coordinates and the distinct colors
and blend modes. The action fixture checks all three initial animations,
voice, delay, visibility and recovery.

## Traps, barriers and timed damage

Action 89 attaches the hit to joint 24, matching the closed trap model.
The six-second counter loses one tick for a player at rest, five on a
button press, or two for an enemy. The voice interval counts frames
independently. Action 68 can repeat on late contact with damage bit 5
or category 10059. Action 92 waits for the signed counter at offset
0xc4 of the contact to become negative. This agrees with the Kekkai
timer layout. The active Kekkai dispatch uses 68, and a direct caller
of 92 has yet to be identified.

The effect selector picks action 91 for effect bit 1 and 69 otherwise.
Both apply five points. Only 91 supplies the stored effect source.
On the airborne path of 69, the retail function reads its animation
blend from the local at frame offset -8. The only assignment is on the
ground path. The source preserves this uninitialized read and the host
fixture avoids that path.

Tests cover all three trap escape rates, both timing modes, the 80%
repeat threshold, barrier expiry and launch, the drag exception to
the effect mask, both delay intervals, health indicators, recovery
and fatal transitions.

## Guard impact, breaks and parries

The two guard checks return a reaction to the damage dispatcher.
Both debit impact time on a frontal block, refill the guard meter
when it breaks, and honor a forced break. A player can parry during
the Button B window with Block enabled. Enemy behavior 7 can set
the button before the check. Attachments 22 and 24 exclude the enemy
from this path.

Action 29 moves once at entry and twice per subsequent update before
applying the speed multiplier. Models 12 and 21 emit a magic guard
at a rotated offset. Action 82 reduces the speed by two units per
tick regardless of the reaction timer. Action 86 covers the parry,
while 87 is the ordinary recoil for a grounded attacker. The airborne
and model-specific exceptions reuse existing hit reactions.

Host fixtures check frontal and rear attacks, the random threshold,
meter use and recovery, both timing modes, deflection choices,
animation and channel changes, recoil distance and the effect offset.

## Item and hazard hit dispatch

The first contact switch distinguishes actor attacks, normal damage,
a special reaction already selected, and a rejected contact. The
contact body can be an actor, world item, attachment, breath pulse,
Gero spray or stage hazard. Each branch reads its own source layout.
The stage blast sets a trigger before checking the target's state.
The trap claims its victim before applying the character resistance
rule. Both writes can persist on a rejected hit.

Four helpers handle resistance, blast knockback and the damage
multiplier for categories 9000 through 9999. The host fixture runs
the dispatcher with the real blast falloff, guard and item lifetime
helpers. A damage stub isolates action selection from scoring and
difficulty. Tests exercise every explicit category, hook return,
paired spike actions, owners, projectile cleanup, lethal and resisted
traps, blast distance, the flame hit limit and contact feedback.

## Model-specific damage reactions

The selector visits the player check first. The remaining cases
use model slots, named here for the mesh stems in the file table.
Several slots share the same checks. The return values name the
actions or side effects chosen by the caller. NPC07 returns the
ordinary flinch value directly.

BS03 can call the damage routine twice. After the first hit, a
surviving guard with remaining time and damage below 40 takes a
second application. The common enemy handler applies the same
guard test before its first damage call. The host fixture checks
the resulting health with a fixed subtraction stub, the recoil
callback and its removal, and the boundary at 40 damage. BS11
and EM15 separately count the fourth hit during a reaction.

The player handler adjusts damage when status bit 0 is set, with
different multipliers for attack types. Against appearance 27 on
stage 5 the paired attack only proceeds inside an open rectangle.
The fixture checks each edge and its adjacent interior point,
the sight test, lethal threshold, prone hits, and the dispatch
of all exceptional model slots.

## Actor damage dispatcher

The top-level check filters contacts by action, grace time, contact
type and attacker serial. It handles stage 9 deflections, special item
responses, equipment modifiers and guard reactions before selecting
model-specific damage. The result can start an action, install another
actor's paired animation callbacks, or only display health and effects.
A handled action returns 2. The defeat case stores bit 8 of the attack
flags in an eight-bit field, so the stored value is always zero.

The contact fixture runs the recovered selectors together. It exercises
new and repeated serials, the fourth flinch, all three equipment
modifiers, defeat truncation, guard breaks, parries, stage 9, paired
actions, puppet suppression, breath and trap hits. Fixed damage and
effect recorders isolate dispatch from scoring and rendering.

## Enemy paired scenes

An enemy can start another JNT_S sequence from the damage dispatcher.
The manager uses EFAKE tasks, borrows the lead's actions 12 through
14 and waits for all three requests. EM15 uses the pending defeat
source as its helper and shot 41. BS05 plays both attacker roles and
uses shot 43. On release, the original target enters the spinning hit
action. The paired attack delay and puppet state are fields of the
same stage actor block as the joint scene flag.

The scene sets the active flag even before checking for a valid
helper. Only stages 0, 4, 18 and 30 initialize the staging position.
The source preserves both details. The fixture exercises those four
stages, absent and defeated partners, failure at each stand-in
allocation, completion requests, lock release and camera reset.

The two frame lists contain 44 sounds and 12 damage callbacks. The
fixture calls each embedded function pointer and checks the 60 and
20 total damage to player zero with an unprotected target and a
fixed subtraction stub. The actor actions themselves are separate
from this test of the controller and event tables.

## Paired scene roles

Types 41 and 70 share actions 12, 13 and 14. The lead starts the
camera and plays animation 164. The helper and victim share the
lead's animation table for 165 and 166. The victim also processes
the event track. Each actor signals its own animation end.

The scene test runs the role callbacks and delays the victim's
completion to check that the manager waits for every request.
Only the lead opens a shot. Shot 41 selects the effect named
EffectEnemyJointStealthKaguraWolf1 in the executable.

## Kagura and wolf scene effects

Shot 41 starts a task with 56 mist sprites. The initial lives are
staggered over 90 frames. A sprite reaching zero stays in the mesh
for one frame before the task places it again. The glow fixes its
center below victim joint 8 on frame 181. Two crossed layers rotate
at different speeds as the center pulses. The independent ground
mark stops on frame 460 at 50 Hz and frame 552 at 60 Hz.

The scheduler test checks the sprite batch, pulse limits, rotating
layers, mark cutoff and removal when the scene ends. It intercepts
the directional effect and checks the 120-frame rise in strength.

## Player joint scene overlay

EffectJointStealthPlayer updates 100 particles. Each view draws only
the first 50 between a black background and scrolling texture 244.
Split-screen rejects a particle only when all four corners lie on
the other side of the seam. Online mode draws at full width in both
queues, with the same half-texture UV ranges as split-screen.

The scheduler fixture follows particle 99 through fade-out, moves
particles 0 and 49 across the seam, and checks both queues including
alpha, texture coordinates and scroll saturation. Running alternate
draws leaves the frame counter unchanged.

## Directional lens flares

The renderer places a light 500 units from each eye and follows
the line toward a point 100 units ahead of that camera. Eleven
patterns select 97 layers, four UV rectangles and two blend modes.
A world position is converted to angles with the primary eye even
when drawing for the secondary eye. The scene fixture now runs the
actual flare renderer, including all 12 layers of the Kagura pattern.
It also checks all presets from two translated cameras and tests
saturation and subtractive layers.

Ending00a and Ending00b share a callback, hiding the light from
frames 4 through 19. The two Ending01 variants span multiple cuts.
Ending01a calculates a ten-frame fade beginning at frame 340 and
still passes 1.0. Ending01b passes the fade beginning at frame 330.
The scheduler test verifies these distinct outputs and checks task
removal on cut, event and scene-loading transitions.

## Stage 26 sun flare

St26LensFlare checks a 700-unit ray toward the light. A trace
result suppresses the flare only if the contact count is nonzero.
The narrow pitch and yaw window gates the 11 layers. Their alpha
drops with horizontal distance from the center. Split-screen takes
the second camera into account but uses view zero's matrix and
queue for both passes.

Tests check the ray length and origin at both cameras, the contact
count gate, the change in intensity at a 0.2 radian offset, the
shared queue and the scene and stage exit conditions.

## Fixed spheres and cutscene discharge

Sphere copies its center on creation. Sphe2 follows a vector, so
the two tasks have different field offsets. They share the view
and draw code for the base and three progressively smaller slices.
The cutscene sphere starts at a different point on Stage 6. A
pulse cycles its opacity, and PwCoc drops it by 20 before adding
70 over time and removing 50 at the cut boundary.

Disch changes the sphere color and emits four arcs of eight points.
The distance doubles at each point, then the completed distance is
used to set widths. Seven quads per arc carry the fade from 160
down to 20. EyeFl adds a three-layer flare whose strength can
overshoot one and settle just above zero.

The scheduler tests follow both sphere variants, a full pulse cycle,
the wind task's cut transition, all 300 discharge frames, and the
first, peak and residual eye flare opacities.

## Electrical damage and cutscene arcs

SPdmg drives three arcs with ten points each. Its second parameter
scales radius, line width and light size. The first joint sample
comes from joint 20. Each arc chooses a new joint after sampling
the current one, so the displacement starts on the following tick.
The renderer takes the centroid of the nine segment starts and
queues a separate light at all ten points.

The host test follows the 57 commands per view, joint change, life
and repeat timers. It checks recorded effect 11, breath-hit color,
and the two cutscene wrappers ending their children on a cut change.

## Cutscene light commands and attachments

The stage 9 callback selects 14 commands. Five track the named
Jewel and Bell lights. BellF grows from 5 to 305, then stops its
child. Early cancellation drops the controller without setting
the stop flag. The test verifies that flag and ends the stage
before any stale pointer is dereferenced. The healing variants
follow eight joints and update opacity from the remaining time.
An increment on multiples of three takes precedence over the
final fade. The model fade saturates at 255. CutFz supplies a live
joint offset to a fuse. Its 400 counter is initialized and checked
but never decremented by this callback.

TWand samples the second trail endpoint with a wrapped index.
Its particles compute the center, then use the origin for clipping.
The radius reaches 202 on frame 48. AyaSpk instead reads the
previous trail slot without masking the index. Index zero would
read before the array. The host tests exercise a valid index for
AyaSpk and the wrap for TWand and IzaEf. AyaSpk aims ten arcs
toward the attachment and ten toward joint 9. Its timer only
runs if the countdown flag is set. IzaEf trims both ends of the
trail and runs three arcs around a random point on the remainder.

The command fixture exercises all 14 branches, including the
two SPdmg variants, and the out-of-range case. It checks real
child tasks, fades, endpoint geometry, queue lengths, split-screen
commands, cut changes and shutdown. The two spark renderers share
the eight-point batch code, with separate matching compiled bodies.

## Stage cut commands and particle tasks

The 28 entries at 0x4789d0 select callbacks by stage. Slots 2 and
7 share the joint cut handler. Stages 5 and 9 reuse the previously
matched particle and light callbacks. The new command tests reach
all ten populated slots through the table. They check joint cuts,
wind, three water sprays, the extra ripple, bleed flags, portal
visibility and the effect arguments passed by stages 4, 6 and 17.

MothF follows the selected joint until the cut changes. CDust places
60 particles around a point 200 units ahead of the camera. Each
new particle samples the surface before its random height offset.
The distance fade can be overridden by a quarter of the remaining
life, including while opacity is still rising. DAura follows joint
9 and steps 32 slots, drawing only the first 16. Its initial setup
does not write alpha. HdMoe draws all 30 slots even at zero life.
Curse samples the preceding equipment trail pair without wrapping.
A zero index would read before the array, so the fixture uses index
one. It checks the midpoint, tile animation and 60-frame fade limit.
The tests also exercise alternate draws, wind drift, range culling,
cut changes, stage shutdown and scene cancellation.

## Orb trails and enchantment effects

The two RBall modes always follow joint 20, although they store
the requested joint. Four trails shift 18 samples each. The first
six segment starts wrap their alpha through a byte. The point
pass uses all 18 samples to place each batch. The optional Sphe2
follows the center and reaches alpha 189 before settling at 180.
Its final 29 steps leave alpha at 35 until the cut changes.

Encha has a joint-driven form with a 60-frame ramp and a tracked
point form with a 30-frame ramp. Both drive two glows, 40 sprites
and ten arcs. A steady effect stays at the maximum radius until
given a fade command. The split-screen loop sends both arc passes
to view zero. With the glows culled, the test sees 60 submissions
to the first view and 40 to the second. Enced takes a snapshot
instead of following the source. Its rotating flash ends before
the dust. The renderer checks the addresses of the phase and life
arrays, so even expired slots can submit transparent quads.

The command tests now run the orb, enchantment and burst in the
scheduler. They verify both trail batches, the animation boundaries,
the split-screen counts, stage 6 cancellation and the child stop
flags. The tracked path tests effects 98 through 101, a full ID
pool, position updates and client timeout using local fixtures.
The original failed-allocation write through a null task remains
in the tracked constructor and is excluded from runtime tests.

## Cutscene explosions, shimmer and debris

cExpl lives for the script argument plus 90 ticks. With more
than 90 ticks remaining after decrement, it adds an orange light
except in stage 7. The four layers use different restart thresholds.
Haze falls through after decrementing the initial five, so its
particles are created on both of the first two ticks. Smoke counts
down from ten before entering its setup state. Only fire and shadows
check the projected center. Smoke uses a three-component coordinate
transform. The first ten fire particles use inverse source alpha and
the last ten are additive. Shadows use a four-tile subtractive pass.

shimm samples the screen 30 units in front of the camera, with
unclamped capture coordinates. RDust uses the supplied vertical
extent for spawning. Its two modes differ in launch velocity and
acceleration. The rubble sequence uses files 441 through 447 from
stage 9, layout 1. Each model falls until it reaches or crosses
Y = -1000, without clamping the last step. On exit, phase 100 hides
the model and leaves its dust active for one tick. Phase 101 releases
the model.

The tests check light suppression and duration, blend changes,
particle lifetimes and sizes, negative capture U at the left edge,
both RDust modes with wind, all seven model IDs, overshoot and
two-stage cleanup. The shared effect fixture supplies the model
and graphics interfaces and runs the recovered scheduler.

## Spotlights and ending effects

SpotL uses a six-sided cone, ten rings and a twenty-point spiral.
It samples each face at the corners and the center before deciding
whether to submit it. Depth comes from the center. The rings can
drift and wrap along the light axis. The spiral rotates around that
axis. Stage 26 suppresses the normal pass from cut 1 of event 1 and
suppresses the alternate pass for the entire running scene. Both
passes use the same activity and distance tests.

The tests check the two stage 6 placements, packet colors, the
3000-unit range, ring wrap, stage 26 gating and rings which cross the
screen with all four corners outside. TeEne accelerates the spotlight
after frame 150 of cut 4. TeSho sets up a tracked Encha, waits and
moves 18 times before starting its fade. The child retains a pointer
into the parent. The test ends the stage before another read of the
released position. PWind emits 16 diamonds in front of the camera.
The first frame outside radius 240 still submits the old position.
The test covers all three tints, both tile sizes and cut cancellation.

## Stage 3 dust and stage 17 beams

Dust03 allocates two sets of four puffs and four points. Inactive
sites freeze both timers. The emission intervals are 61 and 11
active calls. Puffs peak at alpha 90. Points jump from alpha 19
to 60 and retain it. The point list uses a textured format and
stride but emits solid vertices. It reuses the previous transform
for its depth and leaves W untouched. Before the first transformed
puff those values can be undefined. The host fixture schedules a
puff on the first active frame and checks depth reuse.

Stage 17 alternates the brightness of two sets of lamps on a
61-tick cycle. Each of the 25 lamps has its own area test. The
first of 18 rotating beams controls area visibility for the entire
group. Each beam has four tapered faces, clipped at the four
corners and sorted using the last corner. Tests include both
rotation directions, the alternate draw pass, all 97 submissions,
inactive areas and releasing the block allocations on shutdown.

## Stage 9 boss effects

St09StageBoss places a red light and three floor layers at
(1500, -1035, -940). The two spinning layers share the Kekkai
corner and center visibility tests. Three counters staggered by
40 frames wrap after 120. The flare uses the larger camera angle
error and disappears at 45 degrees. Every third active update
tries to add a mist particle ahead of the camera. All 20 slots
advance toward the flare, but only the first ten draw.

MAYUSPARK starts 200 units behind the flare on Z. Its four trails
move before event 2 unlocks drawing. Each live trail emits twelve
sprites and eleven more at half the point differences, followed
by eleven connecting quads. A zero life drops the sprites one
frame before resetting the trail.

Every seventh update checks the player and the clear event actor
against a strict 500-unit horizontal radius. The surface height
and joint 8 select a single expanding mark or a pair at joints
29 and 24 or 28 and 23. These tasks continue aging during scenes.
Both split-screen submissions use view zero. Scheduler tests
cover these timing differences, angle gating, lighting, spark
batches, the mist limit, both actor paths and stage teardown.

## Joint playback mist

The frame loop branches on jointPlayback. When set, it updates a
fixed PlayerJointEffect in view one. Otherwise it clears the entire
record. This path advances 50 slots, draws all 50 and spans the
whole display even when offline. The separate player task advances
100 and clips its first 50 against each half in local play. Both
versions share the motion, fades, textured layers and 640-step
scroll. Host checks cover the unused upper slots, reset size,
view selection and the scroll clamp.

## Recorded flash, trails and sparks

Replay 80 identifies a model and a direction. Joint 5 supplies
the visual origin, with a separate offset for model 22. A vector
shorter than 0.00001 selects the direction from the joint to the
origin. The five tasks start together. GunSp draws ten anchored
lines, GunFire switches blend after five sprites and GunTF shrinks
five diamonds. GunTS starts six ticks later and advances its
shared origin once per live particle. GunSmk starts ten ticks
later and sorts the batch by the mean of all ten positions,
including inactive ones.

The trail stop flag caps the two trail timers at 10 and 25.
Ordinary smoke holds alpha for timer 60. The overlapping tests
in the trail always allow positive alpha to decay. Replay 81
schedules five flashes at frames 62, 73, 84, 95 and 114 in 50 Hz
mode or 75, 88, 101, 114 and 137 in 60 Hz mode. Tests run both
sequences through teardown, check split-screen packets, model
selection, trail cutoffs and joint-to-effect coordinates. The
nearby math pair computes XYZ length and absolute Y distance
with the original square root operations.

## McGun replay layers

Effect 63 packs two vectors in a long record. The caller's option
does not enter the record. The main task advances by the supplied
vector and starts ten line segments two ticks apart. Each segment
gets one fifth of that vector plus its own drift. Four independent
tasks share the normalized direction. MGspk draws ten lines,
MGfir expands four diamonds and MGsmk and MGgas recycle puffs as
their task timers count down. Gas updates eight slots and draws
six. The two puff layers use different blends.

The joint test now drives all five tasks, checking the packed
coordinates, each screen's first 18 submissions, both hidden gas
slots, delayed activation, segment motion, fading, host selection
and expiry through frame 122.

## Oni bands, drops, flames and ribbons

Model 17 starts ten snake bands spaced along joint 14, a falling
drop from joint 15, twenty flames and ten capture quads. Their
shared gate first requires a submission this frame. It then
accepts stage 8 layout 1 unconditionally and rejects stage 9
layout 1. Elsewhere it rejects health below one. Invisibility
freezes simulation. Removal and stage exit still end the tasks.
The drop takes half the change in joint position. Its delay starts
counting down at the first splash, which creates one oniB2 mist.

Models 16 and 17 also use oniKK. Two slots track eight samples
each of joints 30/28 and 25/23. The animation command selects the
two sides independently. New endpoints are read before history
shifts, so the first two samples agree. Each strip alternates
edges through seven cubic spline spans with six subdivisions.
Projection reuses the preceding U and V for each edge. The alpha
expression multiplies the span number by the local vertex index.
Host tests cover the stage exceptions, drops and wind, the 41
initial draws per view, split and online capture coordinates,
84-vertex strips, slot limits and task removal.

## KimTo and Tornado

Replay 87 stores the actor in the option byte and the allocated
timer index in the first word. Replay 88 releases that index.
A remote expiry sets the shared stop flag and finishes the current
update. Four Tornado children read the flag and exit before their
parent is unlinked. The extra decrement at the end of their
update is normally unreachable with the flag set. The failed
parent allocation still writes 255 through the null result.

Each child draws twelve strips of 44 vertices from two edges of
a rising spiral. These use the current projected UV. The two
joint strips use six samples per edge and reuse the preceding
UV, giving 60 vertices each. The ground ring waits 30 updates,
captures the model position once, then grows and fades in place.
The second dust view passes packet selector 2. Tests exercise
both screens, the 70 initial draws per view, radius and alpha,
host ID allocation and exhaustion, explicit stop, client timeout
and shutdown.

## BO spray and surface effects

Actor animation 122 can start BObld every sixteen frames. Each
task samples joint 10 and takes a tenth of the displacement from
joint 20 as its launch direction. Thirty drops and five trailing
strips use independent start times. The seven smaller drops use
the lower atlas row. The strips join the newest sample to one
of the preceding ten to nineteen positions.

Only drop zero checks for contact. A wall hit emits both BOgbl
and BOstm and leaves the check enabled. A floor hit latches the
contact and moves the drop three units above the floor before
adding its velocity. The marks become drawable a tick before
their corners are assigned. The wall drift is recorded but never
applied. Steam accelerates upward with the stage wind added
separately. All four layers submit texture 2 to view zero.

Tests exercise the full 130 ticks, alternate draws, color and
texture coordinates, movement history, both contact paths, wind,
model removal and deferred task cleanup.

## Gatotu charge and release

Gatotu stores two active effects. Slot 2 aliases slot 0 on
success, release and cancellation. Creation still writes through
the unadjusted slot on allocation failure. The charge child reads
the parent's phase by pointer and takes both endpoints from the
most recent attachment trail sample, wrapping index zero to seven.

After 120 charge ticks the next update starts a full release. An
early release skips the beam. Cancellation sets phase 2 without
spawning a release. The charge glow, inward spirals and release
flash all advance on their initial tick. The smoke has a faster
first 35 ticks, then uses a fifth of its initial launch speed.
The flash follows the attachment for ten updates before expanding
at its last position. At 15, 10 and 5 remaining the release
starts both layers of the wire cloud.

The three-point fan samples the screen with a five-pixel offset.
Local split views select opposite halves, while an online session
uses the full capture for each. Host tests check these coordinates,
the initial packets, wind, complete charge and fade, early release,
duplicate release, cancellation, and task lifetimes.

## Flying talismans and the Ofuda sphere

Ohuda uses a live position pointer. Once the delay expires a
displacement longer than one unit overrides the launch direction.
The life field starts at 190 and only changes when phase 3 sets
it to zero. Mode 1 holds the center sheet upright for 40 ticks.
Five sheets move outward and then spiral back to the center.
Each of the six sheets has its own 32 smoke sprites. Only the
center smoke adds the flight direction to its velocity.

Mode 0 takes two signals. The first freezes the position, plays
sound 0xd5b and requests HudaB. The next closes the sphere and
starts the falling sheet. The other modes go directly to HudaE.
The sphere draws its three slices before recomputing their centers
toward each camera, so view one sees view zero's new centers.
All four arcs draw nine segments and ten glows even during their
random delays. The age decreases twice as fast as it increased.

Replay 83 carries the start position, direction and mode. The host
sends updates as 85, signals as 84 and releases the ID with 86.
A client advances once on timeout and resets the timer to 300.
The failed allocation path writes ID 255 through the null task.
Tests cover all modes, the 199 commands per view for the ring,
the order of both camera passes, replay, arc widths and opacity,
sphere collapse and the separate fade on landing.

## Poison cloud and TeIce

Poizon starts at joint 10 with sixty rotating particles and
records the requested duration in word three of replay 91.
It shares the fire breath update loop but uses a 60-tick tail,
a spread of three and four units of growth per update. Both
views get their own queue. All three atlas rows use additive
blending, including the two with identical colors.

TeIce initializes legacy model 67 and follows its live source.
A break leaves four more model draws, while thirty mist sprites
and sixteen chips finish their timers. The chip layer still rolls
a tile even though its renderer uses fixed coordinates. TICru
scatters twenty spinning triangles. The first vertex has half
the alpha of the others. Phase 100 runs one more particle update,
then phase 101 releases the model. The allocation failure path
retains the write of ID 255 through the null pointer.

The sender records 92, 93 and 94 for creation, movement and
shattering. The receiver in playRecordedEffect only updates
positions for 92 and 93 and has no case for 94. A client task
that does exist sees an expired timer before copying its current
source, so the fragments use the preceding position. Tests check
that order, host recording, opacity, both views, deferred model
release and the independent task lifetimes.

## Magic spark and circle

The actor entry sends host event 95. The cutscene entry takes
a position and explicitly clears visibility. Both start Spark,
Magic and TspkS at the same point. A nearby wrapper delegates
to KWarp, whose own recording path emits event 89.

The dynamic light tests the 20-tick timer before the decrement.
The core, sphere, ten rays and four upward bolts test it after
the decrement. The six embers use independent timers. Each
ray has ten samples and each bolt has twelve. The line strips
expand along X, and the glow quads are centered on the mean
sample position. Each group draws half its arcs additively and
the remainder subtractively. Rays continue drawing during the
random delay between launches. Spent bolts stop immediately.

Two ground circles turn at different speeds. Their last corner
sets the packet depth even when another corner is the only one
in view. Thirty smoke sprites can outlive the parent by ten ticks.
Tests check the first 71 packets per view, the light cutoff and
delayed rays, alternate drawing, both constructors, host events,
stage shutdown and normal retirement.

## Cutscene wave and rising rock

Wave casts 64 columns around its origin. Each upper endpoint
rises while the base stays put, and each quad doubles the vertical
distance from its midpoint. Thirty-two chips use a common triangle
with a separate random offset on every component of every corner.
Even an alternate draw consumes nine random values per active
chip per view. The two layers stop replacing expired particles at
50 and 40 ticks remaining, respectively.

Rock uses the same motion with forty columns, a smaller radius,
slower lift and a visibility check absent from Wave. Replay 96
carries the center. Model 68 starts 200 units below it, waits,
rises in ten steps and pauses before sinking five units per tick.
The rise moves the model even on the frame its timer reads zero.
Tests count the model draws and cleanup, compare an off-screen
second view with the primary one, and check redraw sampling,
color and particle replacement.

## Guard rings, arm sparks and the attached arm glow

MGard spins two squares at different speeds about a fixed center.
Each update uses the model's current heading. The task retains a
floating radius while replay 90 records a signed short. The test
checks 40.75 locally and 40 in the event, updates the heading and
checks the transparent last frame in both views.

ArmSp moves from joint 17 to 18 and on to 6. Resetting the step
counter skips one draw between the two spans. All twenty arcs
consume random samples from the start. The second ten head toward
joint 20 of the target and only appear once the second span ends.
The task records both actors for event 97. Playback still falls
through into the existing enchantment path.

McArm takes its center from a random point between joints 18
and 19. The three loops share their motion and rendering with
Iza's trail at twice the radius. The eight separate streaks
continue moving when low health suppresses drawing. Tests cover
the first 640 random samples for ArmSp, the one-frame gap, the
transition from twenty to forty draw packets per view, paused
redraws, McArm's health check and termination with its model.

## Ectoplasm and the Siki trail

Ectop tracks a position by reference. Its orbit follows that
position, while the mist drifts with the wind. A held fade signal
sets life to 40 each tick before decrement. It holds at 39 until
released. The glow expands as it fades and reaches zero alpha with
20 ticks left. In split-screen both glow submissions go to the
first view, with three fresh random components each. The other
two layers draw 24 particles each in both views.

SikiA anchors an eight-segment trail to a joint and copies its
goal at creation. Each push accelerates the current segment
once per point it moves. The extension stops at 50 steps and
the points hold until retraction. The base continues to track the
joint. Each segment supports six distortion sprites. Rendering
samples the captured frame even after their timers reach zero,
using fixed alpha in place of the individually updated values.

Tests check the two view queues, wind, fade timing, the trail's
first eight accelerations, its full extension and retraction,
and capture coordinates in local and online layouts. Both copies
of the solid strip use the first view, like the Ectop glow.

## Death aura, vanish and spout particles

The DAura used on model 44 samples sixteen joints once. Vanish
uses the same joint order and a longer set of durations, with a
single joint for models 41, 55, 56 and 57. Both choose particle
counts using the distance to the first sampled joint. The death
beam rises from the second joint, which also starts a mode 3
ofuda effect. The cutscene aura uses the same task label but
tracks a live joint.

A Vanish ember group occupies 172 bytes. Its update handles
four embers. Close views draw up to eight, reading the four
velocities as extra positions and the phases as timers. The
overlaid fields keep those reads inside the original group.
A test moves the extra positions in front of the camera and
checks all four additional submissions, including opacity
from the low and high bytes of the first timer. Far views still
submit just one ember and two smoke particles.

Spout uses the rising column geometry from the cutscene wave.
It uses an identity matrix translated to each midpoint and
alternates two colors. Replay 31 writes the six color bytes
in pairs across three shorts. Tests check those shorts, both
colors, halved alpha, the 85-unit dark variant and the joint
flash that starts two steps beyond a sampled joint.

## Hadou core, halo and arcs

The source position drives Hadou until release. The host assigns
an effect ID, sends replay 60 on creation, sends 61 while tracking
the source and frees the ID on event 62. Playback watches the
corresponding timer. Release freezes the last copied position and
starts a 30-tick fade. The failed allocation path attempts to write
255 through a null pointer in the original. That store remains in
the matching code and is excluded from the normal-path host tests.

The halo and core each use four quads, moving the front three
toward the active camera. The two sizes pulse ten ticks apart.
Four randomized arcs follow the center even between bursts.
On the last visible tick the lines outlive their point sprites.
Tests cover the three recording events, a playback timeout,
both camera directions, the transition to pulsing, delayed arcs,
paused frames and expiration.

## Snowfall shelters, ground mist and stage haze

Snows samples a point 400 units ahead of the camera. A horizontal
rectangle suspends the 120 flakes and 70 ground points while the
20 mist sprites keep moving. Independently, ten boxes control
visibility at draw time. The first matching box wins and returns
one of five nonzero region codes. The lower bounds are inclusive.
The upper bounds are exclusive.

Wind moves the mist and ground points eight times as far as the
flakes. Both ground layers add the terrain query's return value
to the height written through its pointer. The point list uses
the camera transform alone. High brightness wraps at eight bits
in the point color, including the flash at seven and eight ticks.

Haze follows a point 200 units ahead. Its 32 particles fade
outside a radius of 240. It honors both the stage 9 ground-mark
exception and mission bit 2. Tests cover region overlap, the
rectangle, wind, packed point counts, the flash, the two draw
gates, drift beyond the radius and stage end.

## Steam vents, lava spray, smoke and doors

The stage 7 timers each pick a single site after a 50-tick
delay. The next delay is random even if the site lies outside
the strict 2000-unit camera radius. The sixteen channels blow
wide steam upward. The seventeen pipes emit narrower puffs
downward. Both clouds drift with the wind and stop replacing
spent particles in the last 60 ticks. The ten lava vents share
that cutoff and split their spray between two blend modes.

The background smoke freezes below target Y -1250. At eye Z
-2700 the second origin takes over, but the renderer still
draws all eligible slots. Above that threshold only the last
two of each four draw. Smoke and the ten horizontal door
decals use view zero even in split screen. Doors draw their
additive layer first, then a shifted subtractive layer. Any
visible corner admits the whole quad. Depth comes from the
fourth corner regardless of its visibility.

Tests exercise the vent radius, drift, replacement cutoff,
tile changes, split views, both camera thresholds, area
activity, the two passes, partial clipping and stage end.

## Stage 4 drips, glints, water columns and wind

The ten sizuk drops borrow the player's consecutive current
and previous positions. They start 800 units up. Drawing only
checks delay and Z, so the drops become visible before they
accelerate. A ground hit can leave a wide ripple. Both a ripple
and the drop itself require Z greater than -16000. The airborne
cutoff compares Y to the previous X plus 200.

Glisten samples the floor 400 units ahead of the eye, with a
random horizontal offset. Only material 2 shows the result.
The 30 fixed crystals share the same three-phase flash. The
rotated rays reuse the transformed core point, which can give
them a different sorting depth. Area activity and a 3000-unit
eye radius gate both motion and drawing. The boundary counts.

Each of 45 water columns stores 14 falling drops and six
splashes. Its distance test uses the camera target and excludes
the boundary at 3000. Redrawing uses the previous activity
flags. The three wind sources scatter across their velocity
and move 16 particles each, changing texture after slot 11.

Tests cover delayed visibility, the odd vertical cutoff,
ripple creation, material and area checks, both radii, pulse
timing, depth reuse, falling and splash lifetimes, the wind
coordinates, texture switch and cleanup.

## Wind presets, cherry petals and maple leaves

The wind dispatcher sets the horizontal and vertical limits and
the reroll period. It starts extra tasks on stages 3, 4, 6 and 7.
Only layout zero adds the two portals on stages 4 and 17.

Cherry measures horizontal distance before moving. The airborne
opacity formula clamps to 64 over the ordinary distance range,
then adds 55. A petal at that exact value makes a ripple on
contact with the pond. It rests at Y -1020 and fades by one per
tick. Leaving either permitted volume can force a new position.
The extra 500-unit cutoff applies only in the positive X direction.

Maple moves a leaf immediately after placing it. The six closed
boxes control drawing. A separate 700-unit radius controls fading.
The other stage 6 effect, WWind, shares the stage 4 wind motion.
All ten sources move off screen. Drawing tests the first particle
in each group for area activity, then draws the active slots.

Tests exercise both layouts, the wind settings and portal calls,
the pond edges, single ripple, maple boxes, immediate motion, color
pairs, fade and recycling, offscreen wind and the redraw path.

## Portal rings, spotlight, trails and cutscene cues

The shared portal keeps three centers in orbit. Each carries
nine hexagons. Their initial scales are thirds from zero to
eight thirds. A tick subtracts at most one after incrementing
a scale, so the outer group can remain oversized for a frame.
The renderer submits six triangles per ring in reverse ring
order. The fastest three use jittered and clamped capture
coordinates. The other two groups exchange the red and blue
channels and sample separate regions of texture 2.

Four independent trails each have 18 points. Only the interior
widths change after a trail is seeded. The line fade wraps in
eight bits. The glow pass replaces the reference point with
each projected quad center before positioning the next quad.
Hidden portals keep moving, disable the spotlight by clearing its
color and still check the stage 17 sound trigger every 11 ticks.

The beam extends by one percent of its full vector per tick.
Three color cues run for 40, 40 and 60 ticks. Only the first
continues writing its final color. Release pulls the centers
together by half a unit each tick and zeros the radius on exit.
Stage 26 also retires the main portal when the scene ends.

Tests cover duplicate creation, the two stage layouts, the 162
triangles, capture limits, all eight trail batches, sound timing,
visibility, the three colors, beam, release, changing cuts and
spotlight shutdown.

## Waterfall stream, pool rings, mist and foam

Stage 26 builds a 136-row path. The first ten samples form the
approach. Subsequent samples integrate three steps each, adding
0.2 to vertical speed and 6.6 to Z each step. The half-width
grows by two per row. Four quads span each pair of rows. Two
scrolling layers alternate vertex order to join the wave heights.
The spray follows one hundredth of a row per tick.

At the pool, 200 mist, 600 haze and 100 foam slots update. Each
draw pass visits only the first half. Cut 2 drops the mist and
odd haze slots. From cut 9, height and depth limits apply and
both fog layers skip odd slots. The right edge of each foam
tile uses the top V as the base for U. The large reserved spans
in the particle structures have no accesses in these routines.

The four pairs of ring and ripple tasks share the pool area.
Rings wait for cut 5. The diamond ripples move earlier but
remain hidden. Their three slots advance one shared frame
counter. Ordinary pool rings expand at half the rate. On
stage 4 they check bit 1 up to and including X 6000, then
bit 12. Other stages use the regular area query.

The scheduler fixture checks row count, widening, winding,
both texture offsets, 1080 surface packets, spray lifetimes,
distance and area thresholds, cut filters and the two-step
shutdown. The pool task suppresses foam on the first end
signal and clears the shared pointer on the second. The
stream releases both arrays. Tests count allocations before
and after the run.

## Water pillar, joint spray and river flash

The waterfall spray updates 100 slots, draws at most 50 and
skips odd slots during cut 2. The pillar launches 32 vertical
jets and 32 drifting puffs. Each jet stretches between the
launch point and its moving tip. When their timers reach zero,
jets can restart above 50 ticks remaining and puffs at 60 or
more. Three expanding rings have their own 100 tick task and
stop restarting below 40. Their corner layout is shared with
the pool rings.

The cutscene spray follows joints 23 and 28. Its lifetime
field stays at 150 until something else changes it. The body
spray chooses joints 8 through 29, updates 32 slots and draws
20. It can continue through four more cuts. Outside scenes,
the foot emitter waits four ticks between ground checks and
two after a miss. A hit creates a rising splash and a surface
ring at Y -70. Both draw tests use the splash lifetime. The
first transform reads an uninitialised point and the second
uses the previous result. The host test exercises movement
and expiry without relying on that point for visibility.

The three river flash layers share the lens flare tiles.
In cut 2 the pulse peaks on draw 130. The draw callback also
runs during suspension. Split screen advances twice and sends
both sets to view zero. Scheduler tests cover this timing,
alpha saturation, both spray limits, tile selection, joint
positions, respawn thresholds and the independent lifetimes.

## River grids, mist and splash sites

Stage 26 starts a 22 by 8 river, a four row edge and a single
strip of six quads. A scene cue creates a separate 18 by 18
pool for one cut. The builders reserve four vertices per cell
but share the points between neighbours. Odd rows shift left,
and the edge and lip offset odd columns in Z. The main grid
fades at its last row. The texture numbers stored on the cells
are 328 while the draw commands bind texture 236.

All four surfaces convert the integer UVs and swap red and
blue as they emit each quad. A cell survives if at least one
corner passes the view test. The lip scrolls once. The other
three grids scroll twice at a two to one speed ratio. The
first command reads a depth before its first transform. The
next uses the previous pass's final corner. The host fixture
zeroes automatic storage and makes no assumption about the
first depth on Xbox.

The eight fixed sites each run separate 20 tick drop and ring
pools. The draw loop tests the drop lifetime for both. Spray
at the river lip produces one drifting foam particle per tick
and one mist particle every seven ticks. Scene playback hides
these tasks without stopping their timers. The cut pool is
still visible until the cut changes.

Tests exercise the stage creator and check all eight sites,
the 361, 207, 45 and 14 grid points, staggered rows, texture
wrap, fades, layers, clipping, scene suppression, split screen
and end of stage cleanup.

## Stage splash pools, bursts and layer selection

Stages 0, 1, 3 and 4 share 12 presets and 76 splash sites.
Stage 0 starts five separately allocated groups. Each group
queries its first site's area before moving and again before
drawing. A site with direction zero stays still. Other sites use
one of eight compass directions. Spawning moves a new ripple
and decrements its timer immediately. Alpha rises for the first
eight ticks in steps calculated by integer division. Both
split-screen passes of these ripples use the first view.

Stage 4 gates the larger pool and its bursts on the camera
rectangle. Edges are excluded. Three groups of eight drops
select one position per group from 12 choices. The surface
timer starts at -1 and becomes 120 on contact. The renderer
emits both layers at the same depth. It sets Z to zero only
before the loops, so the next vertical face can inherit Z from
the previous horizontal face. This pass uses distinct views.

The two following routines select a preset and clear two
float offsets and two bytes. Stage startup reads the signed
index map and the Tesshu scene explicitly selects 28. No Xbox
reader for the nearby colors and rates has been identified.
The names of the table fields and the association of the three
extra color pairs with indices 28 through 30 remain tentative.

The scheduler tests check the five area queries, inactive
groups, spawn timing, alpha, view selection, corner reuse,
camera boundaries, automatic and explicit preset selection,
and release of every pool. The stage startup tests now use
the recovered splash tasks.

## Sound bank languages and music cache

Reviewed nine functions. Voice settings 0 and 2 and the default case
select Japan. Settings 1, 3, 4 and 5 use English. Setting 6 selects
English2 only for scenes. The Japanese bank and stage map requests
share the music archive. The other requests use the voice archive.
The individual switches retain separate branches for identical paths.
Scene selection checks each index independently. Player selection
stops both banks before checking which one to open. IDs 98 and 99
share PlayKyonin, and 95 and 103 share PlayDog. An unrecognized ID
above 2 falls back to Rikimaru. Negative character IDs are unchecked.

Track entries compare only the numeric ID. A hit moves the entry to
the back and skips extraction, except that the sixth request deletes
the file and starts the count over at one. A miss with ten entries
discards the oldest file first. The file operations ignore deletion
errors. IDs 1 and 63 can occupy different entries for the same path.

Host checks cover the settings and fallback paths, stage map lifetime,
last-slot cleanup, player remapping, cache keys, eviction, the sixth
request, delayed extraction, stream retries and directory enumeration.
All file operations in these tests use in-memory substitutes. String
and vector mechanics are external library calls in the Xbox build.

## Listener tracking and sound mixing

Reviewed 41 functions. The listener mirrors the collision body's X
coordinate and uses the model's yaw plus half a turn for its forward
direction. A position change updates the scene and the device. Repeated
directions still reach both. Mode 2 and the distance-only paths put the
listener at the origin facing positive X with negative Y up.

In distance-only mode the effect uses the absolute difference of the
two radii measured from the world origin. Two opposite positions at
equal radius give zero. Mode 2 takes the smaller difference and requires
both players. Without the required actor the game still starts the
sound but skips the position call. The 300, 1000 and 1 parameters are
interpreted as minimum distance, maximum distance and rolloff. The
precise names of the device calls and the twelve environment words
remain provisional.

The three volume controls are clamped individually to [-6400, 0].
After conversion to fractions the product takes a factor of 0.3 for
stereo or 1 for positional sound. The zero case sends -6400. Nonzero
gain uses 2000 times the common logarithm with a lower bound of -10000.
The pan routine attenuates the center twice as quickly as either side.
Routing adds output 10 only in spatial mode. Stop requests leave a
running fade alone. The callback can enter the same critical section
three times when it starts a 200 ms fade.

Host tests record the two listener updates, dirty flags, room changes,
positions for one and two players, the missing-player branch, mix
channels, gain, pan limits and nested lock balance. Device calls are
substituted. The retail kernel ordinals 291, 277 and 294 identify the
three critical section imports. Fifteen short stack forwarders target
DSOUND directly, and the vector comparison is an inline three-float
inequality. These remain external. The VC7.1 probes also verify all ten
tagged math wrappers including both log10 overloads.

## PCM sample banks and playback queue

Reviewed 13 functions. Each .mlp holds a count, 36 bytes per header,
then the start of each sample. Each .mls holds the remaining audio in
the same order, padded to 512 bytes per tail. The 531 file pairs contain
20,742 mono PCM entries, 16 bits per sample. The decoded lengths total
1,012,961,770 bytes, of which 102,526,546 are resident. Only 394 entries
fit entirely in memory. The directory tests verify every header, offset,
format, length and split against the disc. The small header accessor at
0x41a20 shares a body with other first-field getters and a library method.
The call at 0x30096e uses it for the sample format.

A read starting in memory ends at the split even if there is room in
the destination. Subsequent disk reads advance by the requested chunk.
Submission clamps to both the PCM length and the completed byte count.
The queue drains in issue order and stalls if the oldest completion is
zero. Only the last non-looping packet signals a discontinuity. The
completion routine ignores its error argument. A read error requests
a stop but leaves the same slot available for another attempt.

The stream stays alive for two grace periods. One counts updates and
the other counts inactive status checks. A fade completion can return
on either device error with the lock still held. The host tests exercise
unaligned requests, short copies, failed and reordered reads, playback
lengths, loop reset, the fade midpoint and both grace periods. They
supply the stream interface and emulate completions without touching
disk. Names for the two timed device operations are provisional.

## Loading and closing sound banks

Reviewed five functions. Opening a bank first tries to close any
previous contents. A reference from the mixer stops that bank's
effects and returns a failure code. The open loop updates the mixer
and tries again. Once free, the loader probes the .mls cache file.
A missing file starts extraction. A hit skips directly to the .mlp
read. Other probe failures display the disc error.

Each phase takes a separate poll, even after a successful read. Opening
the stream uses asynchronous, unbuffered reads. After building the
sample vector, the next call reports ready. The sample lookup clears
the output pointer before checking the unsigned index. Closing frees
the sample objects, stream handle and preload block. It does not reset
the count or the header pointer. The root path helper and disk sector
API names are inferred from the backslash search and alignment test.

The host exercises replacement while busy, both cache paths, retries,
bad handles and invalid indices. The disc check feeds each real .mlp
into the recovered loader and checks every sample's in-memory bytes,
offset of its first streamed read if any and decoded length. It
compares the number of samples and total length per bank against the
independent parser. Disk completions are simulated.

## Music packet ring and mixer levels

Reviewed 23 functions. The WMA stream has eight 8192-byte slots.
Each update services the decoder, checks readiness and fills free
slots in ascending order. The device format takes the channel count
and rate from the decoder, with 16 bits per sample. The ready bit
can arrive after the play request. Creation pauses the output only
when playback has not started.

A short decode rewinds a looping source and fills the remainder of
the same packet. For a non-looping source, the game marks the packet
as final but still submits 8192 bytes, leaving any unwritten tail
untouched. Both interfaces receive the discontinuity. The completion
callback stops and rewinds playback and sets the stop flag. A separate
flag read by finished() is set on decoder creation failure. The mixer
combines the master and category values as a product divided by 6400
plus both inputs. The pitch setter stores its argument even before
output creation. Pitch and the timed device calls are inferred names.

Tests use a synthetic short decoder and a device recording submissions.
They cover open failure, late readiness, packet reuse, a partial final
packet, loop stitching, completion, pending packets, pause and resume,
and release of both interfaces. The forwarding call at 0x2ff880 enters
DSOUND and is excluded. The platform decoder implementation stays
outside the project.

## Mixer allocation and retirement

Reviewed 16 functions. Each effect claims a free index and uses the
corresponding 16 KiB slice as two 8192-byte packets. Both constructors
clear the read slots and install grace counters of ten and five ticks.
The scene constructor requests stream flag 16. The other constructor
uses flag zero and enables stereo gain and pan. Neither constructor
enables spatial routing initially.

The active and retiring effect maps both retain the bank. The mixer
stops a bank's active effects before the loader can close it. Retiring
an effect transfers its map entry and leaves its storage reserved.
An automatic effect may also finish directly on the active list. Both
loops advance before erasing the prior entry. The retiring music loop
uses the original iterator increment after erasure. A failed music open
deletes the new object. Exhaustion of effect storage leaves the output
argument alone. The mixer flushes pending changes before servicing the
device and again after processing its lists.

The fixture checks slot reuse, the two constructors, stop during
iteration, automatic and requested retirement, category volumes and
error paths. It supplies container behavior and device operations and
controls release eligibility. The two deleting destructors are counted
as generated code. Two more device forwarders enter DSOUND directly.

## Mixer thread and fractional timer

The service starts a worker whose timer defaults to 60 Hz. The mixer
requests 30 Hz. Each tick adds the integral part of the interval and
carries whole milliseconds out of the accumulated fraction. More than
ten intervals of lag reset the deadline. The sample counter reports
the measured frequency over successive one-second windows.

The worker checks for shutdown with the service locked, then releases
the lock before calling the virtual service routine. Destruction sets
the quit flag and waits for the thread before closing its handle. The
throw on creation failure retains the ayachi namespace and exception
name from the executable's type descriptor. The linker folded two
cleanup handlers while leaving their separate exception tables in
place. Both copies are verified with their own relocations.

The host fixture advances a simulated clock through rollover, fractional
ticks and a stall. It exercises priority changes, sleep, shutdown and
the typed exception. The device forwarder and compiler's modff wrapper
are excluded from game progress.

## Mixer startup and shutdown

The controller supplies the path to ten3fx.bin. The mixer starts the
service at 30 Hz, creates the sound device and downloads the image with
indices 3 and 4. Either failure sets a flag and returns before allocating
the 62 slots or raising the thread priority. The spatial device calls
have descriptive names. The specific parameter receiving 2.0 is still
uncertain.

The storage allocation is 62 pairs of 8 KiB packets. Shutdown deletes
that storage first, then the active and retiring effects, both sets of
music streams and finally the device. The test supplies a device and
worker, forces both early returns, checks all slot numbers and leaves
one object on each list for shutdown. The two container destructors
were reproduced by constructing automatic map and queue objects in the
compiler probe.

## Game audio startup

The controller owns two archive readers, the device mixer and a scene.
It assigns the media root twice, opens s.con and e.con and polls the
first archive until extraction of ten3fx.bin completes. After creating
the scene it resets all 48 channel slots and allocates the common, stage,
scene and two player banks. The distance conversion defaults to 0.01.
The last device call defers the change until the mixer runs.

Only construction is guarded by the global pointer. Each call to the
startup routine reapplies both saved volumes, loads the common bank and
starts sound 79 at the origin with looping enabled. The host test stalls
the extraction twice, checks the initial slots and environment, then
swaps the volume settings and re-enters startup. The device and archive
operations are test doubles.

## Actor sound range and room selection

The three listener presets store room and high-frequency levels, decay,
reflection and reverb settings, diffusion, density and reference frequency.
Stage zero has three open boxes with lower height limits. Stage one has
one box. Stages 4, 10 and 12 always select the default reverb and stage
13 tests height alone. The game updates the room for each present player
in sequence, then picks the closer player for the sound, favoring the
first on ties. With two players the last room applied can therefore
belong to the farther player.

Playback records the original ID even with no listeners. Categories up
to four shift IDs 1001 through 1999 by 1000 when the source differs
from player one. Both reverb branches make the same call. The heading
and level arguments survive in the caller but are unused by that call.
Modes 0, 1 and 3 center sounds nearer than 180 and discard those beyond
1500. The other path checks X equality alone. The host tests cover the
box faces and height limits, player selection, both range thresholds,
ID endpoints and conversion between the game and device X axes.

The listener mode and timer frequency getters share an instruction
sequence. The build checks each member against the same address.

## Movie playback and preview textures

The six story paths use one-based IDs. The map table has 31 slots,
including 19 empty strings, and the three tutorial rows repeat NAGE
and differ in capitalization for Camera. These references resolve
to 42 distinct XMV files on this disc. The path for from.xmv has no
file here.

The direct path is used for silent, repeating previews. It returns
inside the audio loop if a stream is present. The story player takes
three calls to start, allocates two packets from the header's capacity
and enables every audio stream with the music volume on both channels.
Completion of a pending read rotates the buffers. An incomplete read
returns an empty packet. Closing can return early on a wait or file
error, leaving the buffers and textures allocated.

A tick adds 20 or 16.7 milliseconds. A skipped decode takes the same
retry path as a decoder with no output. Producing a frame increments
the counter and flips the target. The first queued frame therefore
has a previous image to present. The full-screen flag is set by
the story player and cleared by the tutorial and map preview players.
A full-screen movie also suppresses the history capture after startup.

At 0x5fd70 the game queues a rectangle with a zero blend word at
0x04ffffff for full-screen playback or 0x00ffffff for a preview.
The queue sorts the rectangle by depth. During flush, 0x5fdd0 draws
its own vertices from the current movie bounds and samples a YUY2
texture with pixel coordinates. It restores six render states and
four texture states. The YUV enable index reflects the removed
multisample-type slot in this XDK.

The [movie test](../tools/tests/movie.cpp) queues both depths in reverse
order, checks the resulting list and flushes it through the game renderer.
It also covers retry and completion, both regions, errors, audio
levels and restoration of render state. The disc check exercises
37 direct and five streamed opens with the real headers. The decoder,
device and operating system calls are simulated. Five forwarding
methods enter the XMV section and are excluded.

## Shared menu input and controller selection

The title and menu code can count two connected pads or require
both assigned ports. Selection scans all four connected ports and
keeps the last one with pressure on A. An empty scan leaves the
previous selection intact.

The shared packet includes unassigned ports. The game ORs buttons,
adds axes outside the inclusive dead zone of ±7864 and narrows the
totals to signed shorts without saturation. This path and the
per-player adapter use the same active-low packet layout. Six samples
of button and stick edges feed separate histories. Button repeat uses
a shared countdown, while the menu mask uses sixteen timers with a
longer initial delay.

The input fixture checks two simultaneous presses, disconnection,
history expiration, repeats and cancellation or overflow of summed
axes. An X value of 20000 reaches speed two before the quantized
stick generates Right. At 22000 both tests pass.

## Game entry and initialization

The entry called at 0x306d18 constructs the game application on the
stack. Its four-slot virtual table contains the game's setup, update
and render callbacks and an inherited empty result. The base gamepad
buffer, device and presentation settings are declared at the offsets
used by this subclass. The framework supplies creation and the run
loop. A failed creation skips the loop.

Setup builds two 256-entry RGB ramps. The normal ramp has gain 1.3
and clips at 255. Only the first 95 entries of the inverted ramp
can be nonzero. The two initial filter names and the roles of the
unused drawing defaults are provisional. The material and light
scratch buffers describe the storage used at these calls. The
application opens the texture and stage archives, initializes the
subsystems, creates the PAUSE and Procs tasks, resets movie playback
and starts resource reads.

The host test covers creation failure and success, presentation flags,
controller and motor defaults, reset order, graphics state and the
pause task in the real scheduler. It uses the recovered block pool.
The platform framework, archive operations and most other subsystem
calls are simulated. The game update and render callbacks are still
external references in this group.

## Application frame update

The game polls resource reads and clears recorded effects before
looking for a second local pad. In local split-screen it builds two
320-wide views. In a connected session the host builds the first
640-wide view and both peers build the second. Single-player uses
viewport zero and also installs the projection directly on the device.
The offsets 1888, 2048 and 2208 center the coordinate system for the
left half, full screen and right half respectively.

Story movie IDs start at one. Beginning playback replaces the gamma
ramp with an identity ramp, sets the capture size and selects 25 or
30 Hz. Start and A request a stop before advancing the decoder.
Completion restores the normal ramp and capture size. Controller
feedback skips negative assignments, disconnected pads and pending
requests. Online play sends feedback only to the first local pad.

The application fixture checks all four camera paths, joining the
second local controller, changed and unchanged motor values, completion
of a pending request and the story movie transition. The final
zero-argument call shares the constant-success stub also used by
startup resource release. Its original name is unknown.

## Frame rendering and second camera playback

The host records the second camera in a ring of 200 views. Tasks
see the initial eye and target. After drawing and advancing timers
the game saves the final pair and focal length alongside the player
and enemy records. The guest reads a separate frame index and resets
the viewport center to (2208, 2048) at each pass. The last word of
the record is still unidentified.

A stalled menu session returns before drawing. A stalled game session
skips polling and keeps the last task pause mask. Local split-screen
combines the Start presses but remembers which pad opened the menu.
A message box prevents closing it. The reset chord requires Start,
Black and both triggers on one pad for a timer difference above 30.
The optional pause sound call folds to a false return, so retail
uses channel zero. The roles of the write-only render bank, a second
pause mask and some zero-initialized override flags remain tentative.

The host fixture exercises these paths with the real timer, mode,
controller and camera code. It checks both samples, held inputs, a
joint playback change, and the order from model submission through
history, queue flush and presentation. Session and device calls are
simulated.

## Frame effects, pause label and overlay

The screen ramp bits feed the existing gamma selector. The history
blend uses 128 minus one quarter of the stored amount. Local split
views get a two-pixel divider unless an overlay is pending. The check
reads the same flag that submitting the deferred sprite clears.

The pause label uses slot 14 and appears for the second half of each
32-frame cycle. A missing required controller increases the dimmer
factor from 0.30 to 0.54. The separate 184 by 57 indicator uses slot
5 through the deferred overlay. Menu and game pulses keep independent
angles. The game fades the last strength by a factor of 0.8 until it
drops to one or less. The style argument is passed through but unused.
The host test checks packet coordinates, colors, texture selection,
blink timing, controller loss and suppression of the divider.

## Stage four pause objectives

The alternate task checks the two marker bytes independently. Either
the first byte being FF or the second being FE suppresses the message.
Stage 28, split-screen and the first skill menu also suppress it. The
later check for the skill menu still appears before the normal color
write even though the earlier return normally prevents this path.

On stage four, layout one switches at event index two to a local set
of eight rows. Four are blank. The five Latin variants preserve the
single-byte accents and original spacing. Japanese uses 60 glyph and
terminator words. Invalid languages fall back to English. The other
route uses the same event threshold when choosing between player
move tables, with an override in the progress flags.

The screen fixture checks both sides of the threshold, each language
and the fallback, row counts, both markers and the suppressions.

## Save and load tasks

Startup distinguishes an absent save (20) from a failed read (10).
Success copies just the progress region into the live state and
displays a 60-frame notice. An account notice can precede the load
warning. Acknowledging an unreadable save calls the platform delete
operation before the separate prompt to create a replacement. The
warning uses the default save for that operation.

Manual saves take a snapshot of progress when the task is created.
An existing slot leads to the overwrite question. New files need
three blocks. When storage is low the game uses the signed block
result plus two to select a digit. With no primary pad the startup
warning uses shared input. Manual load and save each show two timed
messages on success. The update that starts the timer also consumes
one tick. Several message names and unused state fields are inferred
from their callers.

The save fixture uses the recovered dialog timing, sprite builder and
24 layouts. It tests both controller paths, both kinds of startup
failure, replacement, cancellation, overwrite, write failure, a
dashboard request and success timers. Storage, account services,
dashboard and deletion are simulated in memory.

## Save file storage

The game opens the Player&Option folder and appends the saved game
filename. It queries available space in 16 KiB units, returning the
negated count if fewer than the requested number of blocks are
available. The writer reserves a header, writes the 1,076-byte save,
truncates at the end of the payload and seeks back to fill the
header. Both directions delegate signature operations to the platform.

The storage fixture uses an in-memory file and opaque test token.
It checks successful transfers, short transfers, API failures,
mismatched headers and the block-count boundary. The game preserves
the previous voice setting after a successful read. An unexpected
file size returns before closing the handle. Both transfer functions
report success if the initial directory operation fails. The separate
existence check returns false in that case.

## Startup, opening sequence and mission loading

The 96-byte Procs task owns the mission, its two player references,
the current process phase and the flags shared with scene loading.
The initial callback starts scene zero. When the scene reports ready
the next callback enters mode 14 and starts automatic loading. Once
that task ends, startup restores the default music and effects levels,
swaps back to the preceding game mode and applies regional effects.

Opening playback requests movie IDs 1, 4 and 6. Skipping the first
or second bypasses the remaining movies. All paths draw the rating
texture for 240 frames before releasing ESRB.con and entering the
title process. The test exercises completion and both skips.

Mission loading checks a 31 by 3 sound table, falling back to column
zero for higher layouts. Common textures allow the loading screen
to start before all common data is ready. Stage data, collision and
player creation follow in order. The loading screen must acknowledge
completion before lighting and the stage scene start. A connected
session also waits for signal 2 or the session override. The fixture
uses simulated completion flags to test each wait and both handoffs.
The exact purpose of some title fields and the override is tentative.

## Title and mission selection flow

The title process clears the pad assignments and waits for music to
stop before movie 2. The title task selects its callback by release
language. Both sides of the five-cycle check still request a 30-second
timeout. The callbacks that actually draw and navigate the menu are
separate from this process.

Selecting a character loads scene 18. Without the second bit of
progress flag byte one, the first layout enters stage 26 directly.
The ordinary path runs the mission list, preview and item screen.
The preview loads scene 19 for stages 0 through 8, 17, 29 and 30.
It releases that scene even on the skip path. The item screen skips
stages 16, 17, 26 and 28. The title shortcut saves the first loadout
before changing modes. Only the first entry of the backup region is
copied here.

The host fixture supplies menu choices and tests both language
callbacks, opening replay, the stage 26 shortcut, scene release,
item confirmation, both players' sound banks and an interrupted
session returning to the lobby.

## Mission endings and staff roll

The ending selector sends Tesshu on stage 0 and Ayame on stage 9
to the credits. Stage 17 plays ending movie 3. Slots 19 and 27 have
no branch here, consistent with their absent map and mesh tables.
Other combinations go to single or split-screen results. The latter
uses result flags to choose a replay, character selection, title or
session menu. The save helper skips stage 28 and locked modes. The
scene release helper takes the stage number but obtains the resource
index independently.

The staff task constructs 17 quads of 512 by 480, spaced one screen
apart below the visible area. It moves each page by the total height
divided by 13,950 each update. Track 32 plays during the roll. At the
normal time limit the task closes the music, waits another 480 frames
and starts a 300-frame fade. Skipping while music is playing starts
a shorter 180-frame fade. The texture load names staff_E.con and the
release names staff.con. This difference is present in the executable.

The host test checks every stage and player layout combination, all
17 texture slots, both fade durations, a local replay, an interrupted
online session and the save prompt. Audio, rendering and menu services
are simulated.

## Single-player result choices and progression

Stage 26 returns straight to the mission list. Other stages open
the results task after the music transition. Stage 28 uses its own
callback and forces the title path regardless of the menu selection.
For other stages the process remembers whether to advance, retry at
the item screen or return to the title. It waits for the optional
save prompt before continuing.

Campaign progression uses a twelve-mission limit, reduced to eight
for Tesshu. Stage 17 always ends the sequence. Moving forward picks
the highest unlocked enemy layout at or below the current one. When
all three ranks are negative it opens the first layout by writing
rank zero. The fixture uses the recovered stage order and supplies
menu choices. It checks the tutorial route, next mission, locked
layouts, save wait, retry and final mission.

## Results archive indexes and artwork

Each RES file has one group per character and stage, followed by two
special scenes for ranks five and one. The stage index has eleven
slots, with the last reserved for stage 17. A missing group has all
bits set in both sector fields and in each corresponding entry's
offset and sizes. Normal scenes share six localized pages, eight
background tiles and five portrait pages. Ayame has alternate
backgrounds for stages 5 and 7. Tesshu shares the alternate stage 5.

The release 6 row for the top rank takes pages 7 and 8 from the
end of each English master group. Checking these entries accounts
for the extra sectors after page 11. The disc test checks 1,752
entries against the three shipped archives. It compares the game's
decoder with an independent decoder once for each distinct packed
payload. The executable also has German, Spanish and Italian indexes.
Only the executable comparison covers those three.

## Mission grades, unlocks and item rewards

The two results callbacks cap the displayed time at 359,994 ticks
and use the same score components and rank thresholds. A higher rank
replaces the best rank for just the chosen enemy layout. The best
score and fastest tied time belong to the mission as a whole.

The ordinary campaign opens the next layout and mission, checks
consecutive pairs of clears for extra missions, then checks campaign
and rank requirements for individual unlock bits. Each rank has eight
reward counts. The item flag set by addStock records acquisition even
when the quantity falls to zero. New items and refills go in separate
columns. The first master award has its own field and bypasses the
ordinary bonus list.

Tesshu's carry scan visits five rows of three item IDs. The regular
pool has three rows of five. The last two reads in each column reach
into the special and master tables. The two views in PrizeTable keep
both layouts in the same source object. The test checks the overlap
with items 41 and 20, as well as a regular master item and an item
that does not match.

Stage 28 records results but skips unlocks and stock rewards. Midrange
ranks read group zero and then use the original stage number for the
entry pointer. This crosses the eleven-row inner array. The host path
resolves the same physical row using the outer dimensions. The Xbox
texture hooks at these calls are folded stubs. The host fixture checks
the addresses passed to them, the real reward and save logic, rank
boundaries, tied scores and the separate wait for the Monzen scene.

## Score reveal, reward sequencing and verdict

The score script holds two inclusive ranges, one for labels and
one for numeric fields. It spends 360 ticks revealing the score,
waits for the configured confirm button and takes another 110 ticks
to clear the screen. Either face button A or B can skip the timed
parts. The test captures the seven UV positions for 99 minutes,
59 seconds and nine tenths from the real digit routines.

After the score, Rikimaru and Ayame present the populated item
columns and Tesshu presents money. Stage 28 uses a full-screen
verdict. The final input tests are independent, so cancel overrides
Start and Start overrides confirm. The parent receives the selection
after the fade completes. Host checks cover normal playback, skips,
reward child creation and completion signals, all three outcomes and
texture group release. The fixture supplies the child completion
signals in isolation from the item and money animation callbacks.

## Reward rows and Tesshu payout

The item rows use the same 60-entry icon atlas as the item menu.
A row appends an icon, optional tens digit and units digit for each
stack. The master row has a separate pair of caption strips. The
result test runs the real row callbacks through completion, checks
digits for 8 and 12 units and checks dismissal by the parent choice.

Tesshu gets twice the nonnegative score, the listed price for each
eligible carried item, collected funds and a time bonus. The bonus
changes at 21, 23, 26, 29 and 30 minutes of 60 Hz ticks. The skip
path recomputes the full item subtotal from zero. The existing balance
is added and capped at 99,999,999 only once the parent posts a choice.
Tests compare the full animation with skips at the start and during
the refund, on both sides of each threshold. They also check negative
scores, missing items and the eight-digit display limit.

## Rank-dependent result backdrops

The middle three ranks use one callback. Ten background tiles slide
from the left and six portrait tiles enter from the right. The last
step aligns both layers and starts a white fade. Master rank scrolls
the texture coordinates of a shaded quad under the final sprite.
Tesshu's lowest rank uses two moving layers and widens the crop of
a third as they fade.

Some legacy page-selection calls use texture IDs as high as 179 with
a base shared with the nineteen result slots. The Xbox stub ignores
the value. ResultTask exposes the underlying area through the end of
the sprite array so the host can also model the read. Tests use the
real sprite builder and fixed-point conversion. They verify normal
playback, skip, the final blend, scrolling and task destruction.

## Monzen scene and camera tracks

The lowest result rank uses a separate Monzenbarai scene for
Rikimaru and Ayame. The actor carries the left and right door
models on joints 5 and 7. The result task waits for the mesh to
open, the doors to attach and the sky to start. The first camera
step starts the actor animation without submitting the stage node.

The camera member has a 16-byte header followed by 240 eye vectors
and 240 targets. The skip handler writes the final pose directly.
The disc test plays all six character and language copies through
the recovered callback, checks every eye and target and checks
the skip constants against the final samples. A synthetic track
in the host test also catches swapping the two streams. The scene
fixture models the delayed mesh open, attachments, draw requests
and release order without invoking the Xbox graphics APIs.

## Game Over teardown and retry

The Game Over controller holds for 90, then fades for 90. Both
checks use a post-decrement, so transition occurs on tick 91 of
each wait. Split-screen teardown removes the second player before
loading the character-specific scene. By the time the inventory
check runs, the split-screen flag has already been cleared. The two
lower difficulty settings copy the retry items. The fixture covers
both menu choices, a pending save, a delayed release, all three
music IDs and the special stage 28 title return.

All three retail calls pass zero to stopEnemies. The original
function does not use the argument. Its corrected declaration
allows the calls to match without changing the body.

The FotMAN task maintains a 64-entry position and timestamp ring.
It refreshes the newest timestamp and moves entries whose age
exceeds 300 session ticks to Y = 10000. No other direct writers
of the count or head have been found. The test seeds three slots
across the wrap to check the strict cutoff and newest entry.

## Mission timer and session controls

The two short arguments carried from createMission to TIman are
idle and total limits in seconds. Both are zero in the retail
startup call. Both comparisons use saved minus current, negate
only zero and then compare as unsigned. A forward tick can expire
a nonzero limit immediately. The host test covers that case, a
second controller cancelling inactivity, mode 12, and the countdown
cutoffs at 60 and 10 seconds. The active limit sets bit 7 in the
flags also read by stage logic at 0xa3946.

The mission controller writes the listener index and the distance
switch separately. Its two session getters likewise refer to
different words. One requests the exit and the other determines
whether to re-enter the lobby. The sole call to initEnemies pushes
the current stage, even though the recovered body ignores it.

## Active mission controller

runMission connects the loading and results tasks. Player activation
can defer setup. The online host listens to player zero, a connected
guest listens to player one, and local or disconnected split play
selects distance-only audio. Both players leave through the same
release sequence, but session exit falls through to closeMusic in
the same tick. The split-start byte and the zeroed word next to
modelBufferIndex have no other direct uses identified.

Difficulty zero offers Continue only for a plain defeat. Accepting
increments the Continue count after the fade. Declining marks the next
tick to bypass the prompt. The restart action restores one Loadout,
as saved by the title controller. Changing items can restore the
full progress snapshot instead. Stage 28 has a separate title route.

The mission_play fixture runs all 31 stage indices, checks deferred
activation, fades, music and stage release, and follows both session
exit destinations. It uses the recovered process resets, modes, audio
setters and progress storage with stand-ins for the subordinate tasks.

## River and hive sound tasks

Sixteen task slots hold the stage ambience. Stopping the manager
clears the registry immediately and lets each callback destroy its
own task on the next tick. In the recovered river data, the high
channel bit marks additional segments that share a channel. The last
hive in a group owns its channel. The legacy level and reset calls
share a return-one stub at 0x22eb40. The channel argument passed to
playFixedEffect is a word, narrowed to a byte by the wrapper.

The 19 river spans and three hive locations reproduce 644 data
bytes. The river task first orders each pair of coordinates
independently and then projects onto that segment. This can change
the slope of a diagonal. Playback starts on a fixed channel, then
repeats at the nearest position. Hives check area visibility and
reuse the point playback helper. The listener and
source vectors are shared with the actor sound routines.

The ambient test fills and reuses the registry, checks channel
ownership, and follows distance, cutscene and repeat transitions.
Mocks record audio requests without invoking platform audio.

## Stage sound cues and camera listener

The stage 3 task starts camera event 1, suspends gameplay and uses
listener mode 3. The scene drives the listener from the controller
eye and normalized view direction with X reflected. Its first cue
uses the camera position, while a repeat after 440 ticks uses the
player. The fade hands the same task to a proximity callback. Its
level fields are unsigned shorts, with underflow explicitly clamped
to zero. The hit flag can force that fade.

Three stage 4 waterfall tasks share a callback. It replays every
100 session ticks and tests the outer radius every 16 updates.
The stage 17 trigger chooses between two sounds within 250 units
when alert is at most one. The ambient fixture drives all three
sequences, including listener handoff, the fade, task retirement
and the alert rejection path.

## Scene smoke and storm wind

The uppercase WIND task used by the player storm and Rikimaru's
Game Over scene is separate from the lower-case wind used by stage
effects. It gradually steers a velocity toward a new random target.
Only storm mode selects a region. Its seven indices read five-float
records from 0x4b5fc0. The fifth is also the tower camera region.
The last two overlap padding and the first two stage boxes. A union
keeps the views together and checks every byte, including the gap.

SMOKE wraps 32 particles around the anchor and tests all four
billboard corners. It uses the depth of the fourth corner for the
queued quad. The alternate pass submits just 24 particles without
stepping them. The scene uses a folded callback that always allows
drawing. The region callback uses a fixed vertical interval from
-700 to -200 despite the separate height pair copied into the task.

The effects fixture checks all seven indices and an excluded edge,
target changes, wrapping, expiry, single-corner visibility, both
draw counts and shutdown through the scheduler. The area tests
exercise the same boxes through the collision view.

## Tesshu Game Over scene

The OVER2 archive holds a count followed by three arrays of 540
vectors. The scene consumes the camera eye and target. The feather
task reads the third array and attaches a legacy model to joint 5
of model 80. Five other instances of model 80 draw the crows.
Their track numbers are indices into a motion bank with two header
words. The bank marker sets the high bit and leaves offsets relative.
The directional light continues to brighten for 600 ticks.

The disc harness feeds the shipped Japanese, English and French
archives to the recovered loader and decoder. It checks the tracks
and all six motion lengths. The fixture advances model counters by
one frame per tick and records draw submissions. It also checks
task cleanup on early retry, cancellation of the exit prompt and
confirmation back to the title. Device rendering and audio calls
use stand-ins.

## Rikimaru Game Over scene

The first two file slots reserve aligned model and texture buffers
and set their ready flags without starting reads. Only the localized
OVER0 file goes through readResourceFile. The three page calls use
the same folded texture hooks as the result screen. The backdrop
loads gameover1.con and later releases gameover1_E.con, retaining
the different retail names.

The camera moves in the YZ plane. Its center lies on the perpendicular
bisector of the start and end points. The code searches whole degrees
before refining the stopping angle and reducing speed over the end
of the arc. The fixture follows the full path, checks the final eye,
and exercises an early retry during the music delay. It tests both
answers to the exit prompt and the two-stage backdrop release. The
particle spawners, texture cache and platform drawing are stand-ins.

## Rikimaru leaves

The tumuji tasks move three groups of 80 leaves. Each leaf gets a
radius, a speed from one of 24 ten-unit bands and three independent
spin timers. The fourth vortex preset is present in the data. The
kareha task starts 100 free leaves, falls through to its running
state and emits one or two more every four ticks. The draw routine
uses the previous height for free leaves and the new height for
orbiting leaves. The two tones come from the sign of the dot
product with the camera direction.

The scheduler test checks 342 initial quads and 343 after four
more ticks with fixed random inputs. It checks both face colors,
the UV inset, the upward gust and the last quad submitted when a
leaf lands. The scene finish flag suppresses the quad and leaves
the emitters alive while their children unlink.

## Title setup and animated layers

The release language selects two initializers. Both load title_E.con
and clear the same 20-byte versus record. Its starts byte is updated
by runMission. The round result branch at 0xa4830 also references the
two win counts, streak and last winner. The six TITLE*.BIN names,
sector counts and seven-entry archive tables survive in the executable.
The initializers read the size and continue immediately. The tests
exercise the active texture-group path with a stand-in for the cache.

The Japanese title layers have individual tasks. The scrolling
backdrop switches texture slots on entering the menu. The flash
moves 84 pixels per frame. The three main glyphs and nine smaller
ones use different zoom rates. The two lettering layers hold for
30 frames before fading their second sprite. The Start prompt uses
a two-sprite alternate callback even though its normal draw uses one.

The host tests run the background through the real scheduler, compare
the skipped and animated logo positions, verify sound channels and
watch the prompt and flash retire. They also test hiding the background
during both update and alternate draws. The two menu loops are stubbed
at this stage.

## Japanese title menu

The layer mask is edge triggered. Six bits launch a sweep, three
logo glyphs, the pair of lettering tasks and the Start prompt.
The full intro reaches the prompt after 300 frames. Start also
queues the nine later glyphs, one every four frames.

The five-row list wraps around the previous selection. It uses two
six-tick slides to skip the two-player row with a single controller.
A nonnegative first rank in Rikimaru's slot 12 inserts stage 17 at
index four and moves the last option to five. The two-player
submenu cancels automatically if the second controller leaves.

The fixture now runs startTitleMenu through the Japanese controller,
drawing callbacks and scheduler. It checks the intro and skip, a
disconnect, both versions of index four, the delay while a save task
is active, returning from options and the idle exit. Simulated devices,
music, warnings and submenu callbacks supply the external events.

## Localized title and shared menu flow

The localized controller pulses the Start prompt and fades in the
menu over eight ticks. The background darkens by 13 per RGB channel
on each tick. The list skips the locked stage 17 option. The
localized table places the session entry ahead of the unlock check
in the switch, and the Japanese controller places it after. The
shared cases in menu_flow.inl keep both orders and the different
timeout checks, music states and page restores.

The title test runs both controllers. It checks the pulsing prompt,
the timer during a save warning, selection with two controllers,
the additional entry, the idle timeout and the return to the
tutorial menu. Tutorial choice two enters stage 28 directly. Only
the ordinary localized exit releases title_E.con in this controller.
Submenu completion, device status and music acknowledgements are
still supplied by the fixture.

## Tutorial selection and movie playback

The Tutor task draws four categories. Three have lists of nine,
eight and eight movies. The fourth signals the title to enter
stage 28. The Scren task scrolls one background strip by one
sixteenth of a texel per tick. The loader keeps the allocation for
a TUTOR*.BIN archive until tutorial_E.con loads successfully.

The former upload hook is a folded no-op. The menu still looks up
its unused argument using the Xbox texture slot as an index from
the original 32-page table, reaching into the adjacent sprite
storage. The union in TutorialMenu represents both views of the
allocation. The film viewer also selects the original start sector
and length before using tutorialMovies to open a looping XMV by
filename. It converts the menu coordinates into a 224 by 160 movie
rectangle at (368, 136). Cancel closes the movie and resumes the
same lesson row.

The title fixture now drives both tutorial paths through the actual
tasks. It delays the texture load by one tick, visits all 25 movie
entries and checks their paths, illustration IDs, viewport, rate
and stop controls. It tests category wrapping and restoration of
the title cursor. The movie decoder and graphics calls are simulated.
The separate disc tests check the XMV files through the movie code.

## Options pages and save choices

The Optio task loads option_E.con, sharing the four-layer Scren
background with the tutorial. Each release has twelve descriptors.
The first five restore the main options menu from different submenus
and choose a regional callback and sprite table. The other seven
are shared. The destination descriptor specifies both the moves for
the old page and the moves for the new page. Each row slides over
eight frames after its own delay. It borrows the sprite height to
remember the target opacity. The last three sprites are a separate
array for contextual help.

The labels in optn1.dds and optn2.dds identify settings[0] as the
stealth kill switch. The Japanese menu inserts a regional effects
toggle and puts save and load last. The brightness chart displays
bright.dds until canceled. The save menu can switch auto-save, run
a manual save or load, and apply settings when a load task finishes.
SELop repeats the sound preview while either horizontal direction
is held and counts the playback tick in its interval.

The host fixture runs the allocator and task scheduler with simulated
graphics, audio, save operations and input. It checks a delayed group
load, menu wrapping, accepting and reverting settings, both transfer
directions, brightness, controller release and 50/60 Hz sound timing.

## Volume, voice and controller settings

The sound page updates two sliders immediately, and confirm restores
the selected value from the new-game settings. A new horizontal press
on the effects row starts the SELop task. English, French and region
six can select a third voice choice. Its B-side label and confirmation
depend on bit zero of the save flags. Changing voices releases all
three sets of banks and clears the cache. The output-mode editor and
restart sequence for track 28 are still compiled, although the menu
skips the corresponding artwork and never selects that editor.

The controller page edits one column. It inverts the saved mapping,
swaps two physical buttons and writes the inverse back. It also sets
vibration and the manual camera toggle used in the player update.
The closing animation draws one more frame after clearing both port
assignments. In that frame, port -2 reads the eight icon positions
from 0x1ba2728, in zero-filled memory immediately before the file.
SaveBuffer includes this prefix so the icon lookup stays in bounds.
All file transfers and resets still use the 0x434-byte data member.

The native tests check both volume extremes, repeat task ownership,
locked and unlocked voices, bank cleanup, the retained music restart,
button remapping, motor pulses, default settings and the final icon
positions. The audio, vibration and storage interfaces are simulated.

## New abilities and mission records

The New Abilities menu has eleven entries each for Rikimaru and
Ayame, then eight for Tesshu. It checks the earned flag for each
mission. The two halves of the detail artwork use the same order,
30 entries apart. Locked skills share a strip on the character
sheet and play the error sound on confirmation. The cursor receives
two consecutive vertical positions. The second one reaches the
renderer.

Records shows up to eight rows, ending at the first negative rank
in layout one. Each character has a separate mission label order.
Row twelve draws a single rank, and Tesshu needs no scroll arrows.
Cleared missions show the score without leading zeros and the best
time in minutes, seconds and tenths. Uncleared rows repeat a blank
tile in the two numeric columns. The character transition slides the
old column 192 pixels and brings the next one in from the other side.

The options fixture opens all 30 descriptions, checks the locked
states, and captures the packets for the scores and times using the
recovered digit renderer. It verifies character wrapping, scroll
repeat, the last rank column, missing values and the slide endpoints.

## Mission narration and scrolling text

The Narra task chooses music by character and mission. It waits for
the scene bank and starts channel one after the screen fades in.
The first sheet stays fixed and up to four text sheets move over
two translucent scrolling layers. A Japanese release moves the text
to the right. Other releases move it up. The distance depends on the
text language, and the duration comes from the voice language. Both
selectors use English timings for B-side. The 50 Hz conversion
truncates and adds a frame.

The preview fixture drives all 31 narrated mission slots using the
recovered mission list and scheduler. It pairs each of the six text
languages with a different voice language, follows the scroll through
the extra 64 pixels of travel, and tests Start during B-side playback.
The audio and drawing calls are simulated. It delays music and scene
readiness, checks the two scrolling layers and verifies channel and
bank teardown before the task returns control.

## Loading routes, spline and hints

Each character has ten ordinary route pointers and two for stages
29 and 30. The data is arranged by travel sequence, while callers
index the pointers by stage ID. Stage nine uses the stage eight
destination label. Stages ten through 28 use the first route as a
fallback. An origin of 255 hides the start label and trail.

The route reader can reposition the start, set a destination and
pan, pan independently, or end the script. All 36 supplied routes
specify a duration of 300. The interpolation step is half the
reciprocal of that value. A quadratic B-spline with four control
points supplies two continuous trail segments.

The hint strip uses texture 19. The upper 72 pixels stay visible
and three 48-pixel bands fade in succession over 960 time units
each. The character-specific strip index is still computed. The
native fixture checks route selection for every stage ID, command
completion, spline endpoints, opacity clamps and hint strip UVs.

## Loading screen animation

The stage loader and this task share a completion word. On the
map, the task waits for the route and the full 256-pixel label
even when the stage is ready early. The arrow follows the newest
spline sample. Two samples behind it, dots become visible and
shrink to a minimum radius of three pixels. The original inclusive
index check is preserved. The supplied routes finish well within
the 256-point array.

The map uses texture 17, then 18 for markers and labels, and 19
for hints. Stages 29 and 30 keep the map even in split screen.
Off the map, stages 20 through 25 use a full-screen image. The
others draw a black rectangle. These paths immediately mark the
label as complete. The scheduler fixture checks all 31 stage IDs
in three layouts, early and delayed readiness, split-screen
exceptions, the zoom, fade to white and task removal.

## Multiplayer menu setup and panel animation

The mission controller passes a mode byte through the result word.
A zero selects the three-character cooperative menu and a one
selects the twenty-character versus grid. Both paths share the
camera, smoke, backdrop and three texture groups. The loader starts
them once and retries only the music. The backdrop follows the same
result word to detect when to remove itself.

The English name sheet identifies the portraits, including the two
dog entries. The mission sheets distinguish cooperative objectives
from versus descriptions and show the four time choices. The old
archive directory lists 34 pages per language. The task has 33 page
slots before the packet array. As on the tutorial screen, the folded
upload hook can read a slot inside the packet storage by Xbox texture
ID. The texture cache handles the visible image.

The input check combines a repeat block, session closure and a held
fade. The native fixture checks all eight combinations, both loader
branches, music retries, panel delay and shrinking height. A falling
panel submits its final image even on the frame it marks itself for
removal.

## Multiplayer stage and time selection

The picker uses the first rank of each extra mission to hide
locked rows. Directional input skips them and stops at the list
ends. The local unlock code clears negative ranks. In an online
session the six session ranks take precedence and the code stays
unconsumed. Cooperative play uses the mission description sheet.
Versus adds the four time choices and swaps to the stage text.

Either local pad can operate the picker. Online, the host sends
previews and sends the final choice once while awaiting a reply.
The guest reads the row and time from the low and high bytes of
the remote choice. A confirmation sets bit 8 and the reply uses
bit 32. The selected stage ID and time are committed only after
the marker lands and the music and screen fades are accepted.

Native tests use the game packet encoders with a local capture
function. They check both peers, the interrupt path back to the
roster, all twelve stage mappings, time wrap, row skipping, input
suppression, cancellation, and cleanup after the fade.

## Cooperative and versus roster controllers

The two controllers share their input, portrait, confirmation and
drawing logic in roster.inl. Co-op cycles through three slots and
rejects a duplicate confirmed character. Versus walks a four-column
grid, wraps on each axis and skips negative cells. Locked faces
use a question mark except for the two hidden dog cells. The extra
names Mifuyu and Yuge use separate coordinates outside the two
nine-row columns. The falling tiles have individual delays and
speeds. The first name label crossing the exit threshold triggers
the handoff to stage selection.

Online play uses the local pad in the host or guest slot. The
controllers interpret a changed remote cursor as a cancellation
before applying the peer's confirmation and cancellation signals.
The call sites sign-extend the cursor to an int. The receiver
stores the low half. Co-op increments the retry timer even on
the frame it receives the ready signal. Versus resets the cursors
and leaves immediately. Co-op alone releases 33 old page slots
on exit. Both release the three Xbox texture groups.

The native fixture checks all twenty portrait and name pairings,
grid wrap, locked cells, duplicate picks, unconfirming a portrait,
the missing-controller dialog and both local and network handoffs.
The packet tests capture the host and guest sends locally.

## Character portrait flames

The shared character-selection effect has 500 slots. Multiplayer
uses 180 per player. Every slot in the requested count consumes
random values and responds to wind, while the drawing loop uses
only the first half. The blend switches at one quarter of the
count. Every third sprite has brighter low color bits.

A fifteen-frame burst changes the spawn area, initial velocity,
damping, size and alpha. Each particle cycles through four cells
on texture six. The renderer builds a camera-facing quad around
the position, rotates it in the camera plane and projects the
corners into screen coordinates at a fixed depth. The native
fixture checks both blends, color, projection, particle recycling,
wind, stage exit and the draw-only scheduler pass.

## Multiplayer menu smoke

A separate task animates 100 wisps and draws the active
slots in the first half of the array. The position is measured in a
640 by 448 image. Wisps can drift up to 50 pixels outside the
picture. The upper limits of 690 and 498 are exclusive. The
initial fade-in duration sets the peak alpha, followed by a
one-unit decay. Drawing divides alpha by three.

The native tests check all 100 initializations, both tints, tile
coordinates, depth, the draw-only pass and the asymmetric edge
checks. A stop request is consumed on the next normal update.
The multiplayer tests now run the real smoke task during setup,
cancellation and the stage transition.

## Character portrait heat haze

The single-player selector adds a second particle layer that
distorts the captured image. Its motion shares the flame spawn
and lifetime logic. Each update adds wind once and velocity twice.
The particles retain their initial size and alpha and have no spin.
The draw pass samples a jittered, clamped rectangle of the captured
frame. It uses the same projection and sampling sequence as several
stage effects, followed by a fixed-depth capture command.

The native tests inspect all four vertices in every queued quad
for both request sizes. Fifteen particles produce seven quads and
twenty produce ten. They also check the random draw count, the
double velocity step and the draw-only callback.

## Single-player character selection

The three on-screen positions map to Rikimaru, Tesshu and Ayame.
Unlock bit 2 enables the center position. Otherwise Japanese text
selects a two-figure layout, while the other languages still start
three figures but skip the middle position. The release region
selects the name tiles and the six flame placements independently.
Each move changes the figure poses and distributes local light
indices and ambient colors to the figures and scenery. The fire
task computes two brightness waves but never applies the results.

The selector waits for a signal from the figures before enabling
input and another after a choice. Cancel and confirm are separate
tests, in that order. Both paths wait for the music fade, shut down
the child tasks and defer the result until after freeing the bank.

Native tests exercise six language directories and two region
branches, menu edges, both exit paths, delayed audio across timer
wrap and the projected label packets. The disc test checks the
five texture pages, model, textures and 46 animation tracks across
the three shipped archives. The Japanese file also contains a
packed 640 by 448 texture after the last listed entry. The loader
never requests that trailing page through the directory.

## Character selection scenery and shadows

Legacy mesh IDs 493 through 498 name the two paper panels, the
two shoji, the frame and Tesshu's silhouette. The loader retains
the old offsets but opens individual meshes. The wider layout
moves the two sides out by 60 units and omits the silhouette.
Both layouts start wave tasks whose first callback releases up
to five buffers. No grid is allocated on this path.

The shadow task resizes both sprites around their bottom centers.
On odd frames it picks two random scales and interpolates halfway.
On even frames it adopts the targets directly. The second sprite's
scale reaches the light task even when the first sprite is visible.
The left and right choices queue a subtractive quad. The center
choice and the confirmation sequence omit the shadow.

The scheduler fixture checks model IDs, legacy offsets, placement,
visibility, alternate redraw, the two outer quads and the missing
center shadow. It also checks cleanup with populated wave buffers.

## Character selection poses and confirmation

Rikimaru and Ayame enter from opposite sides over twenty updates.
Tesshu stays at the center. The requested pose changes when the
cursor moves. A separate playing pose lets the focus transitions
blend back into looping clips without retriggering the request.
Confirmation starts two model channels and, for the two outer
figures, delayed sound tasks. Rikimaru's attached model appears
on frame 35 and Ayame's pair on frame 10. Tesshu sets the same
flag on frame 20 but has no attached model.

The Japanese release substitutes track 17 for track 12 on Tesshu's
confirmation. Track numbers count the two header words. The first
15 tracks are identical across all three archives. The additional
track has 151 frames like track 12 but differs in its key data.

The native fixture runs the menu and figure tasks with the game's
external motion clock. Mesh loads, bone evaluation and graphics
submission are simulated. The disc test also feeds each original
bank to the fixture for all three final choices. It checks the
selected offsets, reveal frames, sound counts, completion on the
last frame and the delayed release of every scheduled task.

## Light through the item room window

The window task emits four sides for each of ten slats. Each face
uses the mean world Z as its sort depth. All four corners must
fail the view test to suppress the command. The two window corners
get a distance ramp measured at the opposite ends of the rays.
The packed color already has its bottom three alpha bits set,
so the actual alpha is either 7 or 15. At a distance of 260 the
single-precision calculation still truncates to 7.

The update also wraps two scroll values. The only call to the
beam renderer uses fixed UVs. The alternate callback draws without
scrolling. Tests inspect all 40 commands, full and partial culling,
the alpha transition, redraw, suppression and both stop paths.

## Item room loading and camera paths

The selector temporarily switches to stage 31, uses lighting preset
33 and lays out up to 32 models for the current character. Model
placement stores the rotation in W. Item 23 uses the X axis. Item
5 can substitute packed offset 49 while keeping the same Xbox mesh
ID. The tree lookup overlaps the end of the archive table. Stage
17 reads a zero from the last empty entry and selects file ID 6.

The first pass loads saved stock, caps the stored quantities,
resets the carried slots and restores Tesshu's funds. The entrance
draw tests the unlock bit even for empty cells. Index -1 reads the
last four bytes of the second backup loadout. InventoryStorage
makes that adjacency explicit for both the Xbox and native tests.
The exit pass skips empty cells and draws every populated cell.

Camera paths contain 90 eyes followed by 90 targets. The last
exit frame falls through to finishFade and advances the phase from
1 to 2. The next update repeats the finish before cleanup. Start
goes straight to phase 2. The exit restores the stage, copies only
the first loadout and writes funds back only for Tesshu.

The disc test checks 65 packed entries across three files. Release
value 6 uses two additional pages at the end of the English file.
All 34 distinct offsets point at KMDv models. The Xbox archives
also retain five older model entries per language. The fixture
runs both camera paths with the original data and checks all six
language directories with synthetic tracks, including an empty
cell test with a nonzero second backup.

## Item selection and spending

The cursor follows four links in each of the 32 cells. The highlighted
model gets brighter material colours, a light and a turning marker.
The large icon starts one pixel below the top of the texture cell.
The row of carried icons uses half a pixel. Empty cells can read the
same stock index -1 as in the opening camera move.

The six visible slots include the initial item. Rikimaru and Ayame
start with an allowance of 15. Tesshu starts at -1 and can keep
spending as the counter falls. The menu debits and refunds the price
for all three but only checks and saves money for Tesshu. Removing
the last copy shifts the rest of the row, including a spare slot.

The tests distinguish running out of allowance, slots, stack space
and money. Each warning uses 240 frames, including the first draw.
They also check restocking, the alternate carry limit, both icon
offsets and the Start shortcut into cleanup.

## Mission selection and map previews

The selector reads live mission records. Negative ranks are locked,
zero is available without a grade and 1 through 5 select the rank art.
The loader finds the first mission with layout zero available. Rikimaru
and Ayame can reach index 11, Tesshu stops at 7. The two later map
positions use stage IDs 29 and 30 in the same array as the story stages.

The banner opens in eight steps of 74 pixels. Changing either cursor
coordinate restarts the stage movie. Horizontal input skips a locked
layout. Vertical movement tries the same layout then lower ones and
restores both coordinates if none is available. Crossing the top or
bottom edge skips the button checks for that frame. Confirmation takes
precedence over cancellation. The selected stage and enemy layout are
written immediately, but the caller gets the result only after fading
out and releasing the textures.

The rank row stops at the first locked layout. A test puts a grade
after a gap to distinguish that behaviour from cursor movement. The
arrow switch still has cases 16 and 17 even though the loop ends at
15. The map draws two layers of fog at each side with different
vertical texture ranges and a separate scroll for the last two rows.
The preview window is 144 by 96 with a 16-pixel vertical offset.
Native tests exercise all three characters, both playback rates, the
unlock codes, grade placement and cleanup.

## Stage 1 snow tracks and pool steam

The stage 1 branch of the player startup switch calls the shared
return-zero hook with argument 1 and discards the result. It starts
snowfall, pool steam and tracks. The tracks always follow player zero.
Ayame's footprint is scaled to 85 percent.

The Asiato task alternates joints 25 and 30 at six-frame intervals.
It recycles 128 slots every 768 frames. These visible marks are separate
from the 64 positions maintained by FotMAN. New corners use the normal
already in the slot, then the terrain query records the next normal.
An unchanged X and Z position and X and Z rotation suppress the mark.
Both passes skip the whole trail when the actor's surface byte is set.
One pass adds colour, the second draws a half-alpha shadow five units
higher in render coordinates. Alpha falls on the sampling frame and
every fourth frame after that.

The steam source covers the same rectangle as the stage 1 pool at
height -889. The player position test uses different bounds, including
X equal to 5850 and excluding X equal to 8100. The update checks
camera distance. The draw callback checks squared distance, using
the same 2500-unit limit. All 200 slots take part in spawning, wind
and fading, while only the first 100 can enter the render queue.

Native tests cover both joint positions on the terrain fixture,
stationary marks, both draw passes, all three character scales, the
steam trigger bounds, random draws, alternate callbacks and teardown.

## Waterfall pool ripples, spray and mist

The fallGr task shares its name and diamond-shaped ripple animation
with the stage 26 waterfall. The smaller pool version has radius 300,
checks the active area and draws each active slot without a cutscene
check. The three slots advance one frame counter between them.

The two particle sources begin at the same impact point. The spray
uses 15 slots, accelerates downwards and grows by four per update.
The mist uses 10 slots and rises with constant velocity. On stage 4
a pool can span multiple areas. A nonzero mask takes priority over
the ordinary position check. Both particle sources stop at 2,500
units from the eye. Rings and ripples continue to 3,000 units.

The renderers skip particles whose remaining lifetime has the same
parity as their slot. The Xbox code keeps an unreachable triangle
fan path in each renderer. A constant false test reproduces the
branch, including the different alpha divisors in the unused paths.
The active path draws a diamond with a quarter of the stored alpha.
Tests check both parity groups, the mask and distance boundaries,
frame changes, size culling and the actual colour and UV words.

## Cascade sources and flowing water

Stage 4 starts four cascades, three of which leave the same lip at
different velocities. Ayame's layout adds a fifth. Stage 6 starts two
parallel cascades. Each source starts six tasks covering the falling
particles, the stream and four pool layers. The impact estimate uses
the current velocity and then damps it. The rendered path applies
gravity and drag before moving. The pool is one unit above the
calculated bottom.

The stream stores three points per row in a separate allocation.
Every fifth step contributes a row. The final step overwrites the
last regular sample. After the first update the shape stays fixed
and the texture scrolls. Each pair of rows forms three faces. When
a face spans a half-texture boundary the renderer interpolates the
intersection and emits a second quad. The edges meet at the same
positions, with V ending at 0.495 and resuming at 0.005.

Tests cover all source counts, an impact after two steps, the
5,500-unit boundary, clipping, both sets of colours, the geometry
and UV join, alternate draws and release of the row allocations.

## Area light glows and camera checks

The mission loop requests LIGHTY for stages 0, 16 and 28. Stage 0
returns a null task. The other stages run the same callback during
ordinary updates and alternate draws. The primary eye selects an
area in map 1. Area 1 uses four sites, areas 2 and 5 use one and
the default uses 19. Twelve additional positions follow these
groups before the next known data symbol. No direct code references
to their addresses were found. They remain outside the active counts.

Brightness uses the distance to the camera target. Horizontal and
vertical distances from the eye determine visibility. Four of
every eight ticks apply a 90 percent multiplier. Another test hides
the lights when both the player and camera are past X 11930 and
the player is inside the Y and Z limits. The two views share the
primary camera checks but place each glow 60 units toward their
own eye. Tests use a one-cell area map, inspect both packet streams
and check the thresholds and the texture coordinates actually sent.

## Puppet control hand effect

The caster supplies a single point from joint 19. Handle copies it at
creation and stays there as the caster moves. The host records effect
33 with signed integer coordinates, dropping fractions that the local
effect keeps. Tests compare the recording with the local task.

Of the 30 updates, the first 21 keep the sprites hidden. The next
update reveals both at size 40. The last eight shrink them by 0.3
each. Each view gets a pair of quads with opposite corner offsets
and alpha based on the remaining life before the decrement. Tests
cover both views, alternate drawing, the last visible tick and
cleanup on expiry or stage shutdown.

## Bullet impact smoke, flash and spark trails

The host records one point with effect 82. Each machine starts three
independent tasks. The 45-tick smoke grows as its velocity decays,
the 30-tick flash shrinks and the 12-tick sparks keep four positions
per line. Each slot can restart early in its task. Spark slot zero
also requests a light on initialization. The empty velocity check in
the trail update reproduces VC7.1 register selection and emits no
instructions. Its original expression is unknown.

Smoke and flash reuse the five- and ten-slot layouts of the firing
effects. The average includes expired slots even though the renderer
skips those quads. The horizontal texture coordinate uses a 32.5-pixel
stride. The line list checks the transformed world origin and draws
only the oldest and newest points. Tests inspect the recording,
light, timing, history and both views' packets. Moving one expired
slot changes the shared depth and can cull the entire flash.

## Stage 3 falling screens and transom

Stage 3 creates seven screens from offsets in the object block and
one transom at offset 0x4ce80. The original calls leave the task
addresses in the return register. The callbacks wait for event 3
with mission flags exactly 2. Alternate draws advance model animation
without moving the panels or changing their timers.

Each screen waits zero to nineteen ticks, shakes the camera, tips
up to a quarter turn and settles at its initial height. Both yaw
clamps compare against the original sign. At 80 ticks remaining the
screen emits a wire cloud and burst. The transom bounces 200 units
below its starting point and emits dust 450 units either side every
ten ticks from 90 through 40. The last pair coincides with a shake.
Below 40 ticks both kinds of panel draw on two ticks of every four.

The scenery fixture follows all eight models from the stage loader
through the event, checks the wire and dust tasks and verifies model
release both at expiry and when the stage ends early.

## Weapon trails hitting water and ground

Both wDust tasks watch the eight-sample history of an equipment
attachment. The water source starts at the current slot, the ground
source at the preceding slot. Both updates read the preceding slot
and save the tip even outside attacks. During an attack they require
movement over 10 units and a surface less than 100 times the scale
below the tip. This is a signed difference. The water source requests
a short ripple on stage 16, a wide ripple elsewhere and both sprays.

Enemy models 18 and 27 use the ground path. Each cloud keeps its own
horizontal drift but takes its size and growth from the source's
current weapon length divided by 80 and the source scale. After each
spawn the source advances a 16-entry ring and clears the next flag.
A cloud retires when its flag is cleared or its 50 ticks expire.
The six quads draw only in the first view, including on split screens.
Tests cover inactive swings, both strict thresholds, history and
flag wraparound, water variants, dust movement, drawing and expiry.

## Camera-relative ground mist

The mist is centered 200 units from the primary eye toward its
target. All 48 particles start within a 1200-unit square. Stage 7
uses the floor height and a slower horizontal drift. The other path
uses the clearance query. Both add stage wind. Full distance sets
the desired alpha, remaining life can cap it and horizontal distance
alone can trigger replacement.

Stage 5 weather regions 2 and 4 halve the draw count. Stage 7 hides
the bank in the central box and uses a different tint and blend.
These checks leave motion running. The first view receives a quad
even for alpha 1, which becomes zero in the submitted colour. Tests
cover all three restrictions, both height paths, drift and replacement.

## Seal sites, smoke and orbiting lights

The mission loop requests seals on stages 5 and 11. Only layout 1
starts the task. Each of the five fixed sites has a sphere, six
smoke particles and six orbiting lights. The camera target controls
both particle simulation and submission. Moving beyond 3,000 units
freezes the two groups until the target comes back into range.

The initial orbit step sets only W on each light position. The
allocator clears the other components, so this first draw can submit
lights at the origin. The following step raises the initial orbit
radius from 20 to at least 50 and sets XYZ. The height stays between
0 and 50 units above the site. The frame cycles through ten opacity
levels. Tests verify the first two draws, clipping at and beyond
the boundary, alternate drawing, both clamps, a pause and restart,
and propagation of the stop flag to all five spheres.

## Izu cutscene lightning

The stage 4 cues at cut 38 frame 160 and cut 39 frame 2 create a
bolt with its upper end fixed 900 units above the cue point. Each
update rebuilds points 1 through 28, reversing both horizontal signs
at point 15. The spread shrinks by 40 percent until it reaches 4 or
less. The timer counts down before drawing, leaving 25 visible updates
and a white screen flash at remaining times 13 through 10.

Each of the 29 segments gets 20 screen-space lines plus a world-space
glow at the first point. The end jitter range becomes the starting
range for the next segment. Alternate draws also consume random
values and advance those ranges. The native test follows the whole
bolt, inspecting the projected endpoints, colours, glow texture,
alternate draw, four flash packets and expiry.

## Stage 6 campfire

The stage loader creates one CmpFr at (3418, -4893, -1963). Motion
and drawing require an active area and either eye strictly within
3,000 units. This check includes the secondary eye even though all
64 particles are submitted to view zero. Wind affects existing
particles, which spin, shrink, rise and advance tiles with every
sixth remaining tick. A slot with zero life stops drawing and returns
to the initial phase on the next update.

The scenery test counts the task across stage layouts. The effect
test checks inactive areas, both eyes on the boundary, each eye
alone in range, wind, alternate drawing, recycling and the texture
coordinates of the first and last particles.

## Stage window light beams, panes and spotlight placements

The mission and item room share the active window task pointer.
Stages 1 and 4 use 17 flat panes between them. Those two callbacks
leave the pointer in place at shutdown. The next selection replaces
it even when no stage task starts. Seven other stages have 119
eight-point shafts. Each pair forms one edge, and the last face
wraps around to the first. The scroll values advance, including
when the beam is hidden, but the texture coordinates are fixed.

Stage 2 offsets the first 18 shafts and changes four groups of
brightness values during thunder. Stage 3 sorts by the transformed
last corner instead of the average world Z. Stages 3, 6 and 26
also place spotlights. Stage 10 draws for each view while fading
both against the primary eye. Stage 26 reverses the vertical scroll
and doubles the faded alpha. Stages 4 and 26 hide their windows in
scenes, with a separate area check for stage 4.

The native fixture exercises every route, the pane cutoff, both
stage 10 views, the thunder switch, the additional spots, scrolling,
area masks and cleanup. The item selection tests still cover its
special colour mask and closing flag with the shared face code.

## Item impacts, spark trails and falling fragments

The arrow and item aim code call createItemLight. Replay event 6
starts the same four layers. A four-tick flash lights the scene
once. Five smoke puffs, twenty spark trails and ten falling
fragments run on independent timers. Gun impacts share the smoke
and trail updates, with different speeds, lifetimes and lighting.

The smoke test transforms the centre through a matrix that already
contains the centre translation. The flash tests the camera alone.
Both line lists write a depth before assigning the first midpoint
and then cull each segment separately. Only the midpoint tests
have a defined input. The fragment task requests 0x244 bytes and
initialises ten flags. Its renderer checks twenty. The extra ten
shorts fall inside the zero-filled third block, so the draw loop
skips them before indexing the ten-element arrays.

The native fixture checks replay packing, both views, depth and
colour choices, the cleared flags, culling, deceleration, redraw,
one-shot lighting, staggered expiry and stage shutdown.

## Heavy hit chips, streaks and sphere

Damage flag 0x200000 creates the Blow task at the struck joint.
The task copies the source model's angles once and records the
model ID and hit position in event 4. It expands a fixed sphere
by 20 per tick until the sixth update, when it sets the stop flag.

Each of the twenty chips has its own spin. Drawing uses the rotation of chip
zero for every chip and jitters all nine triangle coordinates again
for every view. The colour constants force opaque alpha despite
the calculated fade. The ten textured streaks translate and then
transform the same corner, doubling each offset at zero rotation.
Their individual delays give way to five-tick fade counters. A
counter reaching zero suppresses drawing on that same update.

The fixture checks the source ID, repeated draws, sample count,
triangle colours, coordinate doubling, sphere lifetime, streak
packets and cleanup at both natural expiry and stage shutdown.

## Weapon wave attack and projected ribbon

The WAVE attack switches from animation 121 to 122 and launches
on frame 7. Its category 13000 collision pulse shares the owner
and hit fields with fire breath. It moves 30 units per update at
60 Hz or 36 at 50 Hz. The range check precedes movement, so the
last step can pass 800. Actor contact and wall traces unregister
the pulse before phase 3 stops its ribbon on the next pass.

The inpuls task copies eight samples backwards from the weapon's
trail ring. One edge follows the tip and the other sits a fifth
of the way from the base to the tip. It emits 28 vertices from
seven spline spans. The doubled fade is doubled again at packing,
so the high byte wraps. Every second update it creates a dim
spout at floor height below the oldest inner point.

The native tests follow both timing modes from the first animation,
check attachment changes, collision responses, range overshoot,
vertex positions, alpha wrap, split and online capture coordinates,
ground effects and task cleanup.

## Joint 11 eye trails and glow layers

The eyes task derives two positions from joint 11. Models 18, 31,
42 and 53 have their own offsets. Other callers share a fifth
pair. The first tick fills four history samples without drawing.
Later ticks pulse the alpha, retaining three old positions but
drawing only two segments per eye. Model 31 uses red, the rest
orange. Health below one suppresses drawing while the history
continues to advance.

Both eyes share a trail depth and a base glow packet. Each eye
also contributes three progressively smaller quads offset towards
the camera. Those quads reuse the base UVs and colour. The base
packet is emitted even if both eyes are clipped. The native tests
exercise all five pairs, joint motion, pulse reversal, health,
split-screen clipping, the stop flag and model retirement.

## Muramasa blade flames and heat haze

The Muramasa task follows a weapon while its parent model is
visible and submitted for the current frame. Attachment 4 uses
the same segment twice. Attachments 6 and 7 read a second segment
from child slot one. They index its base with the main weapon's
trail cursor and its tip with the child's own cursor.

Half of each particle array starts along each segment. The 32
flames and 16 patches of haze drift with the wind. The simulation
fades flame alpha, but the draw code picks a fixed colour for
attachment 7 and a second colour for the other two. The Oni fire
and mirror effects use the same quad construction.

Tests offset the cursors, change the weapon and visibility flags,
switch between both view modes, apply wind and force particles
to expire and respawn on the remaining blade. The D3DX division
helper between the two layers remains excluded.

## Guard cancel flash, sparks and expanding waves

GCncl starts 60 percent along the last weapon segment. Without
an attachment it uses the supplied joint. The long replay record
stores the model and joint, so playback uses the second path.
The startup flash covers the first view. The three ongoing layers
draw for both views in split screen.

The timer runs for 30 updates. The first four add a white light.
A rotating flash loses one alpha unit per update. Forty sparks
start at five times their chosen velocity from the centre. Their
alpha is an eight-bit cast of ten times the lifetime, including
wrap for lifetimes above 25. Two tilted quads expand by 12 per
update and stop drawing once their alpha reaches zero.

The native fixture checks both origins, recording, vertex
coordinates, light duration, packet counts through the final
update, redraw without motion and stage termination.

## Player charge motes and capture fans

Event 8 selects the player. A charge begins with a light at the
cleared task centre. On the first update it follows joint 4. The
twenty motes contract, respawning at a random distance until the
player releases the charge. During release the radius holds at
three. Leaving action 57 sets the same flag at the end of an
update, so the 20-tick countdown starts one update later. A hard
limit at age 300 also retires a held charge.

The eight triangle fans rotate in opposing directions. The centre
vertex is initialised once. Each subsequent fan reuses the last
rim vertex of the previous one, including its transparent colour.
The native fixture checks the shared vertex, negative initial
radius, online and split capture coordinates, per-player release,
initial and sustained lighting, the action check and timeout.

## Attack contact, target selection and turning

The scan keeps the nearest body within 60 degrees either side of
the heading, less than 200 units above or below and within 240
units plus both radii. The first body wins ties. Character 10
aborts the whole search, returning zero without erasing a prior
choice. On stages 10 through 15 a zero return triggers a second
scan of just the other player's entry.

Contact retention is separate. It keeps an existing living target
in preference to a new one and clears a failed pair. A player can
acquire the enemy categories as well as players. Other actors can
acquire only categories 1 through 4. The turning callbacks deduct
the next increment before testing for zero, leaving the last
partial step unapplied. Stick turning ignores requests more than
135 degrees away.

The native contact fixture checks both paths, the search limits,
ties, character 10, the versus fallback, 50 and 60 Hz turning,
target death, action cancellation and the stick clamp.

## Tesshu's charged strike and release timing

Character 2 maps action 57 to the charge. The first animation
starts the joint effect. After it ends the attack accumulates
time while X is held. Crossing 15 or 60 enters the next tier on
the same update, so both damage increments apply at 60. Crossing
180 adds a final bonus and forces release on the next pass.

The short strike opens its attack on frame 17. Both longer strikes
open on frame 11. The latter two event lists match one another
byte for byte at separate addresses. Only the quick strike can
chain to action 58 in the grounded frame 23 to 26 window.

Native tests check both timing modes, release and threshold
updates, automatic release, the learned skill check, movement
caps, the return to idle and the airborne transition.

## Combo recovery and the Upper Straight Combo

The shared step starts behavior 6 and plays the chosen animation.
Players can enter the fall action if the swing ends in midair.
Otherwise they preserve the vertical position when unanchoring.
Other actors wait for the end of the animation and release all
axes. A reversed finish corrects the root position with the offset
from animation zero before returning to idle.

Tesshu uses action 58 for the learned Upper Straight Combo. Its
two attack windows begin on frames 18 and 33. Action 59 takes its
events from slot seven in the character profile. Its slide runs
through frame 40 and it can chain to 58 on frames 34 through 47.
The first update installs a different handler for attachments
17 and 21. Swapping models during the swing leaves it in place.

The native fixture checks the handler choice, the reversed exit,
the slide and input boundaries, vertical release, a fall and the
extra cleanup when the idle animation is zero.

## Mimic Animals, Enrage and Ninja Mind Control

Tesshu can abandon Mimic Animals by releasing the trigger up
to frame 32. After that, the alert takes precedence over the
release. The call plays once before returning to action 16.

His action 56 is Enrage. The sound and voice occur at frame 117
and the bonus starts at frame 119. The host records effect 7
once with the player's index and ten seconds in ticks. This
identifies the same timer in effect playback, attack scaling
and the held actor's damage calculation.

Rikimaru and Ayame use action 56 for Ninja Mind Control. Their
two tables apply the puppet flag at frame 46 and close the hit
at frame 54. Only the attack mask differs. The native tests
cover both masks, alert cancellation, host and client behavior,
both refresh rates and the bonus before and after expiry.

## Floor clearance and landing probes

The clearance check starts at joint one and pushes movement up
by the largest overlap against faces or the terrain. It leaves
the collision body at the joint. Two other queries save and
restore the original body position.

The stealth exit accepts terrain exactly 200 units below the
actor. A longer drop needs a platform in the shortened sweep,
which starts 50 units above the body. The event query starts
90 units above the supplied position and takes the higher floor.

The ledge fixture uses the stage triangle and height map code
to check both kinds of ground, the range boundary, the signed
clearance distance and restoration of all four position fields.

## Stealth kill playback and early exits

The shared ground and aerial sequences pair the actors and
count the stealth kill at startup. The aerial approach checks
the landing and animation end in one update. Tesshu's own aerial
action uses one animation, a negative image on frame 158, the
X-ray on 159 and an unpair command on 212.

B or a vertical gap greater than 90 between paired models can
interrupt playback. An animation end takes priority. The skip
callback chooses a standing, crouching or falling exit and
puts a grounded victim in action 24. It leaves an airborne
victim's action alone. The flash runs on three updates, including
the first, before the state bit clears and control returns.

Native tests cover both signs of the gap, equality, the button
and completion on one frame, the shared landing and finish,
the score increment, the three flashes and both actors' exits.

## Stealth approaches and Tesshu’s needle

The four ground entries choose the motion, camera shot, blend,
heading and event list before passing control to the shared
step. The side entries rotate the pair a quarter turn in opposite
directions. Ayame turns again after the final pose. The shared
aerial entry delays events until the approach ends. Only Rikimaru
uses that entry among the three protagonists on this disc.

Tesshu's front attack attaches the Hari needle model at joint
five. The new task can initialize, attach and draw on one update.
A stage exit or a new action disables its alternate callback,
then the next two updates release the model and destroy the task.

The fixture checks the release frames in all fourteen lists,
the X-ray counts, camera selections, finishing angles and both
needle cleanup paths. It also exercises allocation failure.

## Aerial and step attacks and all six stealth reactions

Ayame follows the victim's vertical movement in her aerial
attack through frame 108. The following frame unpairs the two
before checking input. Across a step the three characters follow
the victim's position until frame 162 or, for Tesshu, 214.
Tesshu moves forward as he drops and uses landing animation 106.
B interrupts the attack and A can interrupt the fall.

Each of the six victim actions selects a shared motion and one
of three event lists by attacker category. The change flag
usually coincides with the attacker's unpair command. Ayame's
step victim sets it at frame 145. Tesshu's sets it twice at 162
and 214. His aerial victim never issues that command.

The native tests check the frame boundaries, following a moving
victim, both interruptions and landing. They run all eighteen
victim cases through a fall, action 24 and clearing the highlight
on the attachment and its second child.

## Stage removal and defeated inventory

Stage response two enters action 80, detaches the actor and
zeros health. It leaves model 15's visibility alone. A live
actor becomes its own shot subject, target and last attacker.

Defeated players skip inventory scattering. Enemies drop the
two money balances first. Both model selections read collected
funds, which normally leaves the second pile using the smaller
model even for 100 or more. Its actual value comes from the
second balance. Item codes 10002 through 10053 follow, one
copy per update. Ordinary drops turn 40 degrees each time.
Caltrops release as a group without advancing the heading.
The equipment check only tests whether a player slot is empty.

Native tests cover both actor types, the visibility exception,
99 and 100, a second balance of 500, repeated items, caltrops,
both random direction values and the limits of the scan.

## Lethal hits and the defeat sequence

Action 23 selects animations 47 through 49 or reaction 180.
Motion 48 shares its list with 180. The list places frame 235
after 253, so the reader cannot reach that effect in ordinary
forward playback. Split screen delays event processing until
frame 10. Collision stops after the midpoint of the motion.
Action 24 bypasses hit selection and joins the same sequence.

The gauge penalty checks categories 100 through 500, a narrower
range than the results counter. After the actor lands, the game
records eligible fallen bodies, drops items and equipment, and
counts down before trying revival. Models 40 through 42 and 55
through 57 fade. Model 54 breaks apart. Model 44 has a separate
aura and exits early.

Tests cover the four reactions, the timing boundaries, category
limits, both refresh rates, equipment and empty player slots,
vanishing, revival, session signals and a second fall after
the body has been registered.

## Enemy bait timing and body alignment

Action 70 uses one animation for character types 48, 51, 65 and
110. The other types start with 51 and then switch to 52. Both
paths take the bait at frame 50. The single motion consumes it
at 160, the second motion at 70. The timed effect uses the bait
owner as source. Eating blocks further bait pickups and searches
until the flag is reset. B abandons the action.

The adjacent position helper moves the model origin, displayed
position and stage position together to follow the body.
Native tests check both timings, all three random outcomes, the
single motion exceptions, cancellation and preserved offsets.

## Nearest living actor search

The hive searches the first player, a second player in split
screen, then the actor collision list. A strict squared distance
comparison excludes the boundary and keeps the earlier actor
on ties. Missing bodies, non-actor categories, character 10 and
health below one are skipped. The native test checks each filter,
ties between players and actors, vertical distance and empty slots.

## Hive sites, bee flight and swarm attacks

One task carries five bees and moves between two sites in stage 3.
Stage 6 has one site. The first player must be in an active area
within 2,800 units. Re-entry copies the new site into each model,
flight center and collision body. The hive body sits 80 units below
the model in the game's downward Y coordinates.

A hit from another bee is ignored. Six projectile categories are
retired before the swarm selects a living actor within 1,000 units
of the hive. The timer starts at 360 and ticks by one at 60 Hz.
At 50 Hz it starts at 300 and ticks by 1.2. One bee at a time gets
shape 3 while chasing. The first carries the sound, which is
retriggered on the update after the 90 tick delay reaches zero.

Steering weaves across a moving center. Circling moves the center
with the model. The looping pattern moves only the model around a
fixed center. The steering offset leaves w unwritten before the
draw path supplies 1. The native fixture initializes local storage
for that read and checks only defined coordinates during flight.

Two early exits matter for collision registration. A returning
bee within the hive radius switches to idle flight before removal.
On stage exit the loop computes each bee address but passes the
hive itself to unregisterBee five times. Leaving the area normally
uses the five distinct bee addresses. The tests exercise all three
paths, both refresh rates, target height, the full hit filter,
serial assignment, sound cadence, redraw and phased teardown.

## Three-hand trap and player escape

HANDS loads model 63 three times. Its two trigger circles use
horizontal distance and an exclusive radius. One free hand at a
time rises 60 units from the player. A miss unregisters the hand
after its reach timer. Contact category 13004 sets action 89 and
the caught bit on the same hand. The remaining hands form a grip
at offsets of plus and minus 60 degrees. Leaving action 89 starts
the reverse animation and a 120 tick cooldown. The task sleeps on
an inactive area only after all three hands have finished.

The contact fixture runs a failed load and retry, redraws all
three hands, checks boundary and state exclusions, then feeds a
real hand through checkSpecialContact and trappedAction. It follows
72 button presses at 60 Hz through escape, checks both supporting
positions, and exercises a missed reach at 50 Hz, area suspension
and shutdown when the player disappears.

## Hot spring and stage 3 wall hazards

SPRING checks state bit 2 and five strict position limits. Until
the first full minute it heals two points per second, clamped
to maximum health. At the minute boundary it starts taking five
points per second down to one. Each damaging tick resets a five
second cooldown. Re-entry during that time immediately resumes
damage. The spring records both sides of each health change for
the gauge.

At 0x2de522 the healing branch passes the small spring task
to clearActorEffect. The actor fields that routine touches are
outside the spring allocation. The native test checks the actual
argument through a stand-in, without dereferencing it. It covers
both timing modes, partial and full cooldown, health limits,
the first damaging tick and shutdown.

Stage 3 starts four SINOBI tasks. Two follow the player along
the first matching strip, restricted to its endpoints. Three
strips follow X and two follow Z. The other two tasks use fixed
positions and area visibility. All four deliver two damage via
category 13010. The test checks each region, exclusive boundaries,
clamping, collision flags, visibility and both exit callbacks.

## Gas vent, magma paths and trap cannons

Stage 7 uses separate tasks for the gas vent, a moving magma
collision body and the cannons. The vent registers on effect bit
0x4000. It renews its serial when it emits smoke, stays active for
five seconds, then waits two seconds and an extra tick. The magma
body advances one diameter at a time and cycles through path pairs
1, 2, 0. Leaving the box removes the body without resetting the
phase. On return, a suspended sweep continues without collision
until the next path begins.

Two cannons use effect bits and a third checks a volume. All
three launch weapon preset 25 toward a fixed point. The other
launchers spawn an item by code. Single shots wait for the item
to be triggered, fallen or retired before destroying their task.
The assignment of phase 100 on spawn failure is overwritten by
the next phase assignment. A single shot then expects a valid
item in phase 99. The native fixture checks activation, the
position boundary, both gas timings, path order and suspension,
projectile targets, successful item lifetime and stage exit.

## Stage 7 trap controller, spikes and blast sites

The player loader starts Trap for stage 7. The controller loads
twelve copies of equipment model 17, then starts three cannons,
a gas vent, a magma sweep and the TrapS shadow pass. A zone change
removes all twelve collision bodies and resets the three phase
counters. The effect flag for the four cannon volley takes priority
over all five position checks. Four separate blast sites share
the contact flags used by category 13002 in checkSpecialContact.
A triggered site emits a central blast followed by one to three
more at random offsets before renewing its serial.

The launched row fires at six tick intervals. Each spike moves
out of the wall for three ticks and pauses before crossing the
room. The hit point follows a rotated local offset. After impact,
the model wobbles at a fixed radius of 190 from the far end,
fades, then returns to its origin. The other rows extend and
retract. Zone 9 uses all twelve slots in three groups of four.
Their start delays run from zero to 40 ticks and reset delays
run in reverse order. The other zones use only one group each.

The native test runs the full controller, switches zones while
spikes are registered and checks the serial change, shot order,
blast radii, model positions, decaying motion, camera shakes,
trails, alternate draws and shadow packets. The shadow pass uses
the primary view and four corners of the model bounds flattened
to the floor height. All four projection tests must return true.

## Player loading, starting positions and stage effects

The player task runs through a 16-way switch. Missing models leave
it at phase 2, so the checkpoint, skills and removal of item 21
happen only once. Phase 14 finishes the collision body and input
history, then sets ActorReady. The network and cable checks guard
fallthrough to phase 15. On a later call that case is entered
directly and waits for ActorActive. Clients select separate update
and redraw callbacks. Both clients and hosts keep the normal
callbacks in the same fields used by enemies.

Each starting vector holds yaw in w. Solo stages 0 through 10
use the character columns, with stages 29 and 30 using rows 10
and 11. Stage 26 gives the non-Rikimaru characters the following
entry in the first player's table. Tesshu in stage 2 uses camera
mode 9 and action 8. The helper sets phase 10 and the loader
immediately resets it to zero. Stage 4 scatters Tesshu's items
before copying his bag. Solo stage effects are selected here,
including the hive on stages 3 and 6 and the hand trap for the
first two characters on stage 5.

Native tests exercise model retries, activation, each story row
and character, the stage 26 branches, both split-screen start
tables for stages 10 through 27, offline and simulated host and
client roles, camera ownership, initial health, recorded stats,
weapon changes, stage effects and both Tesshu phase writes.

## Player recording and client playback

Players and enemies share a 22-byte pose record. The host writes
two rings of 200 player poses. During a paired scene each slot
prefers the scene actor and falls back to the stage player.
A missing attachment leaves the previous record's file number
intact. An attachment without a mesh clears the number. Files
88 and 89 remain visible under the first hide flag, while the
high render bit hides every attachment.

Playback restores health, selects the character or equipment
animation bank and borrows another actor's animations when
requested. The low four bits of the source actor index select
an enemy. The high bits carry the final pose and aim marker
settings. Each client player reads pad zero. With controls locked,
recording neutral input and playing a pose can both increment
the same counter on one update. The redraw callback skips input,
timers and animation stepping.

Native tests cover both slots at every ring position, missing
actors and attachments, paired actions, alternate motion banks,
aim and pose flags, control locks, signals, stage ownership and
redraws. The tests also pass under AddressSanitizer and UBSan.

## Session timing, sound and display playback

The mission loop checks the link, sends queued signals, and times
out after more than eight seconds. It drains inbound packets
before testing signal 4 and the playback pause. The host samples
the assigned port's 18-byte pad state and sends world data in
four-frame groups. Player and enemy data go into the same packet
before the sound and effect pass. The late packet path at 1c477
saves four write cursors. The input receiver uses the first of
those words for its own cursor.

The client waits for both players before advancing the view.
With more than eight frames queued it skips one pose. With more
than sixty it skips four. The two effect cursors take the same
step from the **new** view index, doubling the skip. Enemy poses
advance separately. When the view starts level with the writer,
the game backs it up without a lower bound. At zero this leaves
the index at -1. The test checks the value before the next read.

Each sound frame holds eight IDs and three arrays of coordinates.
The top bits indicate a player, a global sound or a fixed point.
The host records positions even for player sounds. The client uses
the live player when available through the source tag, and builds
a temporary category 5 body for fixed locations. The repeated
assignment for an untagged sound is present in the executable.

Inventory recording starts at the bag cursor and sends at most
seven item numbers and counts. Playback restores those entries
starting at slot zero. The cursor's high nibble carries the pickup
indicator. The extra item's high bit is suppressed on odd flag
values. Stage 20 sends the clock, stage 22 a count and stage 23
the clock plus a combined count. The three objective signals are
consumed in ascending bit order.

Native tests cover the reset seed, selectively cleared buffers,
all 40,000 pairs of view and writer positions, host wrap, timeout
and pause, message ordering, sound sources and overflow, each
inventory rotation and stage branch. They pass under AddressSanitizer
and UBSan. Packet transport and the platform pads are test doubles.

## World packet assembly and event selection

Message 8 contains four frames. Its first 216 bytes include
the sequence, four HUD records, four actor masks, six sets of
four counts and two camera poses. The remaining 1,032 bytes hold
variable records. Each actor mask reserves bits 12 and 13 for
players. Bits 0 through 11 are enemy slots. Each group compares
all four frames to their predecessors, wrapping the first at
zero. Health and attachments refresh every 60 frames. All groups
refresh at sequence zero. Paired scenes normally send only the
players and their target.

Players precede enemies in the record stream. Attachments and
health carry four samples. Poses carry the first and last samples.
Only player animation sources carry the alternate bank bit.
The HUD omits the first item slot and packs two selections into
one byte, mapping negative indices to 15. Marker coordinates and
health displays follow enemy records. Odd display counts have
a two-byte padding record with actor 255.

The sender sorts all four frames' items, effects and sounds
together by increasing squared distance to player two. Ties retain
their original order. The swap flag is written but never tested.
An event needs strictly more than its own size remaining and each
type has a budget of 15. The game counts eligible records, then
copies that many from the beginning of the sorted list. As a
result, one more distant sound can let a sixteenth nearby item
through in its place. Sounds follow all the visual records. The
sender advances the sequence by four even on a failed send.

The native tests change each byte of each actor record across
all 50 batches, check the full fourteen-actor layout and verify
mixed events, equal distances, exact fits and the prefix behavior.
They use the game pool and capture packets locally. The tests pass
under AddressSanitizer and UBSan. The constructors for messages
7 and 8 have matching startup code and initializer table entries.

## World packet decoding and missing frames

The three receivers take copies of the same 1,248-byte message.
Only the player pass resets the record offset. A missing mask bit
repeats the previous frame, wrapping from zero to 199. Movement
uses thirds of the difference between the first and last pose,
truncating the offset before adding it to the start. Item slot zero
is reconstructed as item 0 with count 1. The last HUD record
determines the paired scene and overlay state for the batch.

For a gap the client repeats the last group of four frames. It
suppresses animation changes and one-shot sounds and effects,
keeps item models and clears health display requests. The camera
interpolates every absent frame using the gap length plus two as
divisor. The actor loops use the same divisor but compute the
destination with the actor index on each iteration. Only the
last calculated pose survives in that slot. In the enemy pass
the health clear uses the player cursor and reads use the enemy
cursor. Sound clearing and playback also have distinct cursors.

A late group saves four write positions and fills the earlier
slots. The final pass restores those positions and leaves the
sequence and queue length alone. Tests round-trip a full packet,
a group with no actor changes, mixed effects and sounds, and a
gap across frame 199 followed by a late delivery. They check the
shared record offset against the transmitted length and pass
under AddressSanitizer and UBSan.

## Session sockets, routing and extra guests

Network startup calls the platform in three steps, returning
the first error. The game opens discovery, game datagram and
stream sockets on ports 1001, 1000 and 1002. Open failures stop
setup. The bind, broadcast and nonblocking results are assigned
and ignored. A failed send disables subsequent sends. Shutdown
drains the two datagram queues and closes the accepted stream
as well as the three sockets.

The receiver tries a datagram first. On the stream it accumulates
three header bytes before requesting the rest of the packet.
A would-block result preserves the partial record. The host keeps
the first guest, resets the accept timer and schedules a task for
each additional connection. The task sends message 22, tests the
old wait counter against 600 on each update, closes the socket on
the next update and finally destroys itself.

Every positive receive updates the message timer before the
game checks its type. The dispatcher handles eleven types. Status
checks two user ID words and the low two flag bits. Voice records
pair that identity with ten bytes of data. The lobby update copies
nine attributes. The network's short cursor setter shares an
address with the roster's integer setter. Both definitions and
the shared empty heartbeat callback match separately.

Native tests simulate the platform calls without opening sockets.
They cover setup errors, partial headers and bodies, all handled
messages, unknown types, extra guests and shutdown. The tests
pass under AddressSanitizer and UBSan. Platform socket methods,
voice processing and network imports stay external.

## Lobby records, joining a game and outgoing voice

The two nine-field records store wins, losses, level, current and
longest streaks, 64-bit points and a final service field. Reset
writes the longest losing streak twice and sets the final ID and
type without clearing its value. The record array and five timers
also reproduce their startup entries.

A join request carries the guest name, user ID, level, low word
of the point total, connection rating and eight controls from
the first player's port. Failed address translation leaves the
guest state alone. The dispatcher still returns the request type.
Connection rating uses median delay scaled by lost probes, with
penalties for low bandwidth. The two breaks are 120 and 250.

The 49-byte acceptance payload puts a single mode byte before
the host ID. It transfers character unlocks, ranks, two skill
masks and the stealth-kill setting. Both sides use the low 32
bits of the host counter as the session seed. The guest keeps
its previous setting for later restoration. Cancellation and
busy are separate flags. The decline callback just returns one.

Voice capture stamps each record with the local account ID
and flushes five at a time. The status sender supplies this same
ID, so the receive check compares it to the peer. Tests use an
in-memory transport, synthetic accounts and fixed clock samples.
They cover both join outcomes, address failure, quality limits,
settings transfer, disabled capture and five-record flushes.
They pass under AddressSanitizer and UBSan.

## Versus rankings and provisional losses

The winner byte uses player one for the host. Both peers update
their local record first. A draw resets only the local streaks.
The points formula rewards a win over a higher level more heavily
and charges no points for losing to a higher level. Arithmetic
on the score uses signed 32-bit totals even though the service
field holds 64 bits.

In mode zero the game records a provisional defeat and deducts
`5 × (level + 1)²` points. If that would leave a negative balance it clears
both the balance and the deduction. A later reversal subtracts
the provisional defeat but cannot restore those points.

The upload task uses thresholds of 501, 2001 and 4001. At the top
threshold it writes a separate ranking board and reads two service
fields. A position below 30 percent of the population, or at least
5000 points with a win rate of at least 60 percent, promotes the
player to level four. It writes eight ordinary fields and can send
all nine to the peer before taking a new provisional loss. Failed
polls restart at the ranking write, even on an ordinary upload.
The fourth failure ends the task.

Native tests cover both player roles and all 25 level pairings,
score limits, promotion, demotion, pending requests, retries and
the transmitted score before the deduction. They pass under
AddressSanitizer and UBSan. The names on the external ranking
service calls describe their observed use. No live service is
needed for these checks.

## Voice chat, routing and online presence

The game's callback object has six entries. The first receives
ten-byte voice samples, the second responds to headset events
and the four unused slots return E_NOTIMPL. Two of those slots
share an address. The base constructor and mixer getter also
fold into existing bodies. The audio device comes from the mixer
along with its effects image.

A disabled account, a muted peer or voice mode zero removes
the local talker. Muting just the peer leaves the mode intact.
Inserting a headset promotes speaker output to headset mode.
Removal falls back to speakers and resets the voice mode on the
service. The game samples both device masks, sends status changes
and selects the appropriate host or guest session ID when reporting
presence. All five four-float voice masks match.

Simulated devices exercise startup failure, account restrictions,
headset insertion and removal, muting, registration and status
packets. The native tests pass under AddressSanitizer and UBSan.
The service calls stay external. Fifteen stack forwarding inlines
call the voice engine cluster at 0x31698a through 0x316cd7.
The separate Present inline calls the D3D section at 0x340b30.
These sixteen platform entries are excluded from game totals.

## Friends, recent players and invitation notices

The online menu stores up to 100 packed 86-byte friend records.
It keeps a separate ten-player history. Replaying the same peer
moves the entry to the end, while adding an eleventh removes
the oldest. The ID check includes both 32-bit halves and the
bottom two flag bits. A recent player missing from the friends
list returns index -1. The invitation search falls back to the
last friend index. The title uses that index directly and caches
the last nonempty result. Two matching session IDs suppress a
new invitation.

Startup checks for an accepted invitation. During save loading
the game can then wait for device enumeration, scan up to sixteen
local accounts and draw the recipient's name. The service calls
are external. Native tests use synthetic users and capture calls
to the invite, friend request, block and removal interfaces.

The icon and label routines differ in priority. For example the
recent-player voice icon checks mute first, while the label can
overwrite its mute text with the current peer's headset or speaker
status. The original labels include duplicate strings and trailing
spaces. The number routines cap at 999999 and work right to left.
The small version uses a second set of glyphs at color 0x80808080.
Tests exercise all eight session ID bytes, account matching, stale
title reuse, history ordering, voice states, dialogs and number
layouts. The friends and voice tests pass under AddressSanitizer
and UBSan.

## Connection warnings and dashboard requests

The normal notice task builds a title panel and up to three
prompts once. It handles nineteen codes, including three that
draw an invitation title. B and A are independent tests, so A can
replace an answer in the same frame. A separate task runs the
disconnect dialog until a button closes it or requests the Xbox
dashboard. With a lost link B closes the dialog and A requests
the dashboard. Otherwise A closes it. A normal close reverses
a pending defeat before requesting a ranking update.

The dashboard helper shuts down startup resources, movie playback
and the file queue. For launch types zero, two, three and four
it clears a 3072-byte record and submits it to the platform.
Reason two also sets the target to U and the parameter to three.
The helper returns the failure code if execution continues.

The game's disc-error loop merges the four controllers each frame
with a 7864 dead zone, draws the warning and presents the queue.
Platform controller polling and display calls remain external.
Native tests intercept all launch requests and stop the display
after three synthetic warning frames. The notice tests and the
seven feedback menu choices pass under AddressSanitizer and UBSan.
No network requests or dashboard launches occur in the tests.

## Friend confirmations and player feedback

Removal and blocking save the selected user's 64-bit ID and flags.
Both dialogs scan the current list each frame, comparing the ID and
the low two flag bits. The selected row can move. A missing user
closes either dialog. Only removal also checks the menu input gate.
B wins when both buttons arrive together in a confirmation.

The feedback selector draws the recent player's name and local date.
The first two categories go straight to submission. The remaining
five ask for confirmation, with B returning to the same category.
The selector checks B and A independently, so pressing both together
can leave it in phase 1001. The request task polls until a nonzero
status and closes the handle once. It remains in its last phase.

Native tests exercise all seven categories, both results of the
extra confirmation, list changes and handle cleanup. Time, packet
submission and online services use test doubles. The tests pass
under AddressSanitizer and UBSan.

## Visibility and voice settings

The visibility menu offers two choices. It combines the selected
visibility bit with the session advertising and headset bits.
The game sends the hosted ID when advertising and an empty ID
otherwise. The voice menu distinguishes row selection from
editing. Left and right wrap through three output modes or
five voice masks. B restores the value saved on entry to editing.

When voice is active the game applies the routing or mask to the
voice service. With voice inactive it reports availability for
both nonzero output modes, unless voice is disabled. Disabled
voice resets the mode to off. Unlike the voice menu, the visibility
menu still runs the sprite loop on its closing frame.

Native tests cover all eight visibility combinations, wraparound,
cancellation, active and disabled voice, routing and mask selection.
They pass under AddressSanitizer and UBSan with service calls stubbed.

## Friend and recent-player lists

Each list shows up to three rows. The friend list uses enumeration
order. Recent players appear newest first. Both retain the drawn
sprites behind a child action menu. The recent list contains a
constant-false branch for a single player. In an active session
the arrows dim but scrolling remains enabled.

When a friend is the current opponent, the friend list passes its
row directly to the recent-player voice label and icon functions.
A distinct user can occupy that row, and the game does not check
the row against the ten-entry array. The tests demonstrate the
mismatch with an index valid for both arrays. The recent list
checks audibility against the current opponent for every voice
icon. The voice service itself remains external.

Native tests exercise paging, list order, heading and voice
selection, icon placement, child task results and retained sprites.
They pass under AddressSanitizer and UBSan.

## Friend and recent-player actions

Both menus build an ordered list of actions from the user's
relationship and invitation flags. The friend menu can send an
invitation or return the selected ID for later use. Joining copies
the sender record, with a separate flag for accepting an invitation.
Withdrawing an invitation has its own dialog. A timed exit compares
the old timer value to 30 before incrementing it.

The friend menu follows the selected user after a reorder. The
recent-player menu checks that the user still exists and keeps
the original row. Its block and removal confirmations look up
the matching friend row. On confirmation the game passes the
recent-player row to the friend operation. The native test selects
recent row one, confirms friend row two and observes the block
request for friend row one. Both arrays use synthetic accounts.

Horizontal input toggles the pending mute bit. Cancelling restores
the prior value. Committing updates the stored mute list, with
separate handling for an active voice channel to the current peer.
Native tests cover invitations, changes of row, incoming and
outgoing requests, feedback and voice restrictions. They pass
under AddressSanitizer and UBSan with online services stubbed.

## Friends menu and online exit confirmation

The menu keeps five rows, with separate artwork for an active
session. It holds input during a fade or the game's input lock.
The first four choices open the two player lists and the two
settings dialogs. A pending invitation takes priority over a
friend request unless an invitation is already being joined.
The parent retains its option sprites while the child is open.

The fifth option opens the exit confirmation. Its timer compares
the previous value against ten, so the game sets the exit flags
and returns 100 on the twelfth tick after confirmation. Native
tests cover each route, notification precedence, blocked input,
both exit prompts and the timer under AddressSanitizer and UBSan.

## Online leaderboard pages

The game requests 51 entries near the current player and then
the top 50. Both queries share two retries and one scratch buffer.
After the first result the timer tests its old value against 60.
The second query starts after 62 waiting ticks. Finishing the
second request clears the input lock. B closes an active request.

Each page draws ten rows with the position, player name, points,
rank badge, win percentage and wins over total matches. Both
percentage calculations compile to x87 integer load and division,
a multiply by 100 and a truncating conversion. This unit uses the
compiler's default x87 path. The rest of the build retains SSE.

The top page scans 51 names, including a slot that overlaps the
fields. A union records the overlap. The game assumes at least ten
results and positive match totals in the displayed rows. It can
select a negative start row for a short result set. The tests
exercise populated pages, an absent local name, highlighting,
rounding, shared retries, input gating and cancellation. They pass
under AddressSanitizer and UBSan using synthetic ranking results.

## Lobby loading and multiplayer transitions

The mission process sets the controller port and waits for the
lobby's result. Result 10 starts the music and screen fade sequence.
A stopped track follows a shorter close path. Starting a match
restarts the heartbeat and resets network frame history. The two
session modes select modes two and three before character selection.
Results 100 and 1000 wait for idle music, then reopen the lobby
or return to the title.

The lobby task waits for live_E.con and resets the notification
timer before fading in. Its rotating indicator uses a radius of
100 around (320, 240) and one degree per draw. The last two
vertices are in strip order. Its four color channels pulse with
the cosine of the same angle. Native tests cover the load wait,
both match starts, both exits and 361 draws. They pass under
AddressSanitizer and UBSan with the main lobby callback stubbed.

## Hosted match properties and session retirement

The advertised session ID is at offset 0x20 in a 192-byte object.
The game builds five properties, with IDs 1, 0x100002, 3, 4 and 6.
The name entry points into the host record. Each setter marks its
own value as changed. The remaining four values are 64-bit numbers.
The host constructor, destructor and both startup entries match.

Updates requested during creation or another update coalesce into
one pending update. On creation the game obtains the session ID
and key. Registration error 0x2776 causes one release of the oldest
retired entry and a second attempt. Closing an advertised match
can defer release for 15 seconds. Expiration uses unsigned time
differences and skips unregistering a key that is still current.
Resuming an ID removes it from the retirement queue.

Native tests cover all five properties, pending updates, early
cancellation, timer wraparound, registration retry, ID reuse and
error cleanup. The service calls are external and use synthetic
responses. The tests pass under AddressSanitizer and UBSan.

## Invitation lookup and public match search

The invitation query accepts a single session ID. The public
query accepts five parameters and returns up to 25 records.
An unrestricted bound uses the maximum signed 64-bit value and
type 0xf00000. Public results add two 64-bit fields and a
17-character wide name to the address, session key, slots and
quality pointer. The names of the two numerical fields are
inferred from the game's advertised attributes.

The first connection check filters results. A second pass requests
eight probes per remaining result and updates each quality pointer
as replies arrive. The games and their probe replies can have
different indices after filtering. The original erase operation
uses memcpy even when more than one record follows the removed
row and the ranges could overlap. The native tests remove the
penultimate entry to exercise compaction without overlapping ranges.

Both sets of template instantiations, the search globals and their
startup and shutdown code match. Native tests use simulated search
and probe replies. They cover the single-entry lookup, all 25 slots,
missing and late replies, cancellation and request errors under
AddressSanitizer and UBSan.

The lobby copies the full 80-byte invitation result to 0x5aa318.
Its last field at 0x5aa364 supplies the quality pointer used by
the join request. The other path uses the 130-byte public result.
The sign-in code also identifies the four passcode bytes at offset
32 and the per-user result at offset 108 in each account record.

## Online lobby controller

One callback at 0x2b5f0 covers 113 phases. The source keeps a single
switch with separate includes for sign-in, menu controls, searches,
joining, invitations, hosting, the two player summaries and exit.
The task has space for 16 accounts, four sign-in slots, a four-byte
passcode and 50 sprites. It displays five accounts or hosts per page.
Incoming invitations take priority over requests for three seconds.

The default versus search spans one level on either side of the
local rank with a lower limit of zero. The other choices use that
rank as one bound. Co-op leaves both ends unrestricted. When there
are no results the quick path offers to host, while the custom path
waits up to 60 seconds before retrying. The host and guest repeat
signal 2 until the peer acknowledges. Only versus requests both stat
records and applies a provisional loss. Each summary lasts 240 frames.

Several unusual details are intentional. The custom list reads its
row count inside the draw condition and uses it in the Down path
outside that condition. If the dialog is still opening, the count
can be uninitialized. The host decrements the unsigned public vacancy
count even for private matches, where it wraps from zero. Following a
compatible invitation calls the friend request acceptance helper.
The music restart path writes the next phase twice. Disconnect and
invitation interruptions have separate recovery paths.

The native fixture runs the game search, advertising, friend list,
ranking fields and dialog code with synthetic service responses. It
covers passcode retry, storage changes, alert priority, rank bounds,
delayed and empty searches, connection cancellation, both sides of
the handshake, invitation lookup, guest rejection, private slot
wraparound, the summaries, a link interruption and sign-out. It
passes AddressSanitizer and UBSan on those paths. The fixture uses
open dialogs. It does not exercise an uninitialized row count or
contact a live service. External service and voice wrapper names
describe their apparent roles at the call sites.

## Player HUD, proximity and damage trail

INFO owns the frame, alert, player gauge, delayed damage and target
health tasks. Tesshu has a funds counter outside split-screen.
Character 100 skips the item display. Local split-screen places
the second gauge 320 pixels to the right. A remote player's gauge
tasks still run, but skip submission.

The nearest enemy sets the proximity value to 100 minus distance
times 0.05 through distance 2,000 inclusive. The scale uses the
unclamped result divided by 100. The minimum value is 1 and the
minimum scale is 0.2. Beyond that range a second assignment undoes
the cap and the cleared alert suppresses the number. The task
resets both inputs for the next frame.

The gauge is 88 pixels wide at full health. The second bar holds
the old value for 30 frames, then loses one point per frame. It
clears status bits 4 and 5 upon catching up. Native tests cover
geometry, proximity at and past the cutoff, both healing paths,
the trail, status tints and the parent/child shutdown order under
AddressSanitizer and UBSan.

## Alert symbols and sparks

The four alert values select the tile, pulse, colour and fade.
Value 4 starts effect 13 and five frames of vibration on the
first frame of each pulse. Value 8 has an extra glow pass.
The Japanese display omits the background, tint and first glow at value 2 and starts
the same 40-spark task used for value 8. Changing directly
between those values keeps the existing task.

Each spark gets a random lifetime below 30. The first launch
uses 1.5 times the usual velocity. The task counts down another
30 frames once the alert drops, drawing any remaining sparks.
The packet test checks both languages, the half-scale symbol,
the pulse, vibration, spark velocity, atlas coordinates and
colour, suppression for remote players and shutdown. It also
passes AddressSanitizer and UBSan.

## Item selection, icons and playback

The HUD points at the loadout inside the player actor. Down searches
that bag for the quick item from the separate player loadout, initially
item 3. Up returns to the first slot. The Black button moves left and
a held button cannot immediately repeat during a cursor slide. The
cursor takes five frames to move 40 pixels, snaps on longer jumps
and rotates 12 degrees per frame at 50 Hz or 10 otherwise.

The last byte of each carried slot is the icon radius. A selected icon
grows to 24 pixels. Pending bit 6 starts a shrink, then bit 7 holds
the request until drawing has reduced the radius to zero. The next
update consumes the item. Extra items use that same byte as a signed
blink counter and their count as a three-frame divider.

The 66 atlas regions include the funds icon at index 57. Item 34
uses its own icon for Rikimaru and indexes a second table relative
to character 86 otherwise. Both drawing paths assume that a nonzero
character using that item is in the versus range. The original also
advances extra icons using the previous icon's already scaled X
coordinates. The pickup banner assumes local ownership when online.
The textured explosives label prepares the task sprite and submits
a separate local sprite, leaving some fields untouched.

Native tests exercise held and fresh input, scrolling, item removal,
both screen layouts, character tiles, extra items and pickup notices.
A host frame played on the guest restores the slot order, pickup,
cursor and one selection sound without using the guest's directional
input. These tests pass AddressSanitizer and UBSan with automatic
storage zeroed for untouched packet fields. Network transport and
the Xbox graphics device are outside the fixture.

## Minimap layout, projection and markers

The map opens and closes over ten frames on Back. A second counter
pulses every 60 frames. Area selection reuses the weather regions
in stages 0, 1 and 5. Several stage 2, 3 and 17 boundaries test
player one's render flags and camouflage even when locating an
item. Changing area requests a checkpoint except in stage 3.

Map tiles use a 256-pixel grid. The full-screen map expands to 320
pixels and local split-screen maps expand to 256. Floor and room
tables translate world X and Z to map pixels. A separate tile list
defines the texture pages and dim underlays. Most objectives use
one of two stored points per character. Stage 28 projects three
world targets through the stage 16 bounds as the event advances.
The arrow reads the actor's view heading locally and model rotation
online. Its shadow is drawn first.

Each task can track 30 active items. The host writes the second
player's visible coordinates into the six-point session record
without a capacity check. This code preserves that assumption.
No mission-wide maximum has been established. The guest uses the
recorded coordinates and one generic icon for all such items.

The native tests use the real item iterator, weather and visibility
checks. They cover exact room and floor thresholds, stage remapping,
slide timing, switches between objectives, dim layers, hidden players,
colour and position of item markers, checkpoint requests and passing
two marker positions from host to guest. AddressSanitizer and UBSan
pass with automatic storage zeroed for untouched packet fields.

## Stage animals and movement routes

The Ani tasks use six models, four clip lists and 18 movement
paths. The stage lists select 12 of the paths. Stage 0 chooses
between two frogs and one rodent according to the layout. Stages
3, 5, 26 and 28 use one list each. Model material names include
kaeru00, nezu00 and kabuto_musi00. The cat name for the three
NPC09 variants is inferred from their four-legged silhouette,
raised tail, dimensions, movement and alarm response.

The route interpreter reads four integers per step. Ground movement
turns toward X and Z while the beetle follows a line through 3D
space. Arrival is tested in X and Z even for that line. The frog
leaves the ground at vertical speed −3, adds 0.25 per frame and
lands four units above the floor. Its rest phase tests the old
counter before decrementing. The rodent only accepts a floor height
change smaller than 70 units.

The cat reacts inside 200 units or 80 for particular player states.
It plays sound 3130, emits noise and faces a player for 120 frames.
In split-screen the approach command and the cat's reset condition
both calculate two distances and test the first twice. The native
test preserves that distinction from the initial nearest-player
check. It also exercises all spawn lists, model load retries,
route loops, landing, height limits, clip changes and task release.
AddressSanitizer and UBSan pass.

## Civilian routes, reactions and movement

The character table for NPC00 selects a different set of actions
from the other civilian tables. Both sets use the walking speed,
running speed and turn rate from the actor type. The civilian walk
slows to 66 percent during alarm. With forward input held, the
black button selects a run on patrol and a walk during escape.
NPC00 has no jump check in these handlers. Turning continues on
the frame when a gesture interrupts it, but stops immediately
when the direction is released.

Behavior row 1 uses an eight-point route for all six responses.
It waits for either player to exist and advances at a horizontal
distance strictly below 45, regardless of height. Rows 2 and 3
share civilian patrol, search, threat and escape responses.
Random gesture selection adds one of thirteen bits to the input.
Three bits lack a gesture here. Two branches check the same high
bit, making the later one unreachable. The reaction that starts
with clip 173 holds clip 174 until the old timer reaches zero.
Clip 175 needs both animation completion and anchors to recover.

Each player has three nearby enemy slots. Inserting a closer actor
passes the displaced occupant on to the next slot. An equal distance
leaves the slot alone, so ties can change order after an insertion.
The native test exercises this case, duplicate IDs, two player
indices, route completion, movement, gestures, alarm transitions,
frame timing, obstacle height limits, sight loss and the effect of
injury on escape choices. AddressSanitizer and UBSan pass.

## Enemy decisions, guard conversations and action cleanup

A placement's behavior ID selects one of 77 rows of six responses.
Stance and alert level choose the column. Patrol checks pending
investigations in priority order, then the current route or the
fallback patrol. Three placement bits select the combinations of
search, sighting and combat history that activate a second route.
The separate 114-entry exit table uses the character index and has
15 non-null entries. Two attack exits unregister an embedded
collision body. The paired capture trail exit clears both weapons.

The response names use the model families seen in stage placements.
They describe the usual association. For example, the BS02 handler
also serves a BS20 placement. The table verifies each pointer even
when its function is still external. Only compiled bodies count as
matches. The clash behavior rolls the opponent's press count once,
then waits until three frames past the follow-up threshold to try X.

Behavior 70 pairs guards of opposite variants. A shared signal starts
their four-line exchange within 1,000 units. Each speaker converts
the line lengths independently to 50 Hz before adding them. Both
layouts have six records. In stage 30 layout zero, characters 56 and
55 use the same conversation but resume behaviors 33 and 32. The
stage's behavior switch overrides the table. Behavior 60 uses a
scenery event and three sounds at fixed frame delays. The responder
enters the wait before its partner sets the start flag.

The original dialogue lookup assumes layouts zero and one. The
archive placements for ID 70 use only these two layouts. Behavior
62 selects a return ID only for characters 57, 58 and 61, leaving
the local undefined for any other character. The native test uses
the three supported values. It checks the 12 conversations at
both rates, interruptions, scene timing, the idle loop, all 128
trigger and history combinations, decision priority, clash inputs
and every populated exit. AddressSanitizer and UBSan pass.

## Enemy investigations, combat choices and retreat

Patrol alternates between objects and fallen actors every 32 frames,
staggered by actor index. A fallen actor must be inside the sight
radius, within 100 vertical units, facing the right way from the
observer's perspective and visible. Type 67 notices only its own
kind and other types ignore it. Each observer remembers both
rejected types and the nearest eligible actor in a 32-bit mask.
Indices 1 and 33 share a bit. Once moving, guards look again for an
object every 16 frames and stop inside 40 horizontal units. They
approach fallen actors or a moving target to within 200 units.

The forward floor probe starts 330 units above the point ahead and
traces down by 1,150. A missing hit falls back to the height map
using the raised position. Ground and wall timeouts compare the
previous frame count. The follow delay also tests the old count.
Contact during the light reaction preserves only the light bit.
Returning to a route can clear the fallen or object bit while
leaving the return bit set.

The first eligible item slot wins even when empty. Consumption
precedes the action request. Only a successful request counts
towards the six uses per frame. Item 3 checks health at or below
30 percent using a double constant. Retreat uses a strict comparison
with a single-precision product. At 24 of 80 HP only the item passes.
At 30 of 100 both pass because the product rounds up. A failed
retreat roll disables further tries. A successful roll against a
target with at most 40 percent health leaves the decision open.

Spotting counts use the first row of the digit table for animation
223. Contact outranks distance for tactic selection. Weights are
signed and a roll beyond their sum selects no tactic. Aimed item
responses can attack, sidestep, queue an evasion or break off.
The host test covers these decisions, frame boundaries, perception,
interrupts, both timing modes and the health cases. It passes
AddressSanitizer and UBSan with terrain, sight, animation, audio,
random draws and item launch supplied by the fixture.

## Guard and boss searches, pursuit and stance changes

All ten shared responses for patrol, initial search, watching,
searching and assessing threats now compile at their table addresses.
Guards check the path every eighth step of a walk. A head-on
collision with another actor causes a pause. Other collisions with
actors add forward input to a random turn. Both paths replace the
first duration they roll. Seeing a target starts a watch at range
800, while touching a player starts it at 500. Closing inside that
range shortens the watch to 16 or 20 frames and locks visibility
until the guard remembers the last position.

Guard searches resume phase 1 (local movement) or 51 (approach
the saved position) after a timed turn and pause. Both counters
test the previous value, including zero. An item alert clears the
search timer and can select voice 7 on expiry. The boss begins
a newly selected search movement a frame later than the guard.
When all three nearer attackers retain their slots, the guard
waits while the boss advances.

The pursuit routines share the close-range sidestep and blockage
timer. A guard tests the difference between its own height and
the ground ahead. A boss tests the absolute ground coordinate
against -30 and the absolute target height difference against 50.
The host fixture places both at Y 100 with a floor ahead at Y 40
and a target at the same elevation. Only the guard jumps.

Sixty entries in the character table reference the same alert
and idle actions in slots 0 and 3. The 113 rows before the spotting
digits specify per-character transition frames. The third field
has no observed read. The fourth enables the alert stance, often
before the weapon is visible. Character 52 enables it at frame
10, shows the weapon at 17 and hides it at frame 40 of the reverse
transition. Attachment IDs 17, 21, 22 and 24 skip both visibility
changes. Model 40 skips the draw. The spotting reaction at clip
223 plays sound 78 at a separate character-specific frame.

Native tests exercise both timing modes, search resumption, sight
and collision boundaries, rank contention, stance changes, attack
and jump priority, and model 21's two alert gestures. They pass
AddressSanitizer and UBSan. The fixture supplies obstacle, sight
and input events and records the animation and sound requests.

## Enemy combat profiles

The guard and boss handlers select from 70 combat profiles. Each
has three distributions for choosing between movement and attack,
three for selecting a movement and three for selecting an attack.
The rows are contact, near and far. The handlers supply the distance
cutoffs. The six profiles beyond the 64 distinct handlers are
alternate sets used by BS02, BS03, BS05, BS06 and BS08.

The native test enumerates every roll from 0 to 99 in all 630 rows
and checks the number of times each slot is selected. The EM04
variant for type 56 has a near movement row totaling 140. Entries
9 and 11 receive no rolls. The BS22 far movement row stores a
weight of 10 in slot 15 beyond the count of 13. Rolls 90 to 99
return -1. These are the only two exceptions. AddressSanitizer
and UBSan pass.

## Sentry, ranged and melee combat decisions

The first 22 combat handlers share four sets of decisions. The
placement selects the response, which supplies its own three
distance cutoffs, weights and exceptions. For example, EM00 types
51 and 110 begin pursuit at 400 and 330. Types 50 and 109 differ
only in the table addresses. Their source is shared. The handlers
that test an aimed item can return zero even when the reaction
reported X. They preserve changes to the phase and queued action.

Phase 10 chooses between movement and attack. Exact equality at
the outer range is unusual. The tactic selector returns -1 and
the nonzero test selects phase 40. The attack selector also returns
-1 so the phase persists. A larger distance allows pursuit again.
A few profiles write a turn delay but still select a mode in the
same frame. EM00 types 48, 51 and 110 overwrite a backward command
with X in phase 41, selecting attack variant 150 immediately.

The shorter-range melee handlers have an extra slot before their
jump and grab. Both EM02 type 52 tables give far attack slot 5 a
weight of ten even though those two handlers have no such case.
Those rolls leave the guard in phase 40. The low-health response
of EM04 type 56 queues action 58 before checking aim. Its alternate
behavior omits that check.

The host fixture exercises all 100 rolls in three bands for two
decisions on each profile. It checks pursuit and selection limits,
contact priority, queued and immediate commands, attack variants,
the two-step follow-up, slot denial and target loss. Engagement,
retreat, sight, floor and sound calls are supplied by the fixture.
AddressSanitizer and UBSan pass.

## Remaining regular enemy combat responses

The other 21 handlers complete the EM combat entries in the response
table. EM11 type 66 shares the ranged pursuit distance but can queue
a second action as it backs away. EM29 and EM30 draw an extra roll
for a regular X attack. EM29 chooses variants 1, 2 and 0 in the
proportions 50/20/30. EM30 uses 20/30/50.

EM07 and EM17 consume the attack roll before checking for target
state exactly 0x400. A single extra bit changes the result. Their
phase 41 retreats when the timer starts the frame at zero and advances
immediately on a positive timer. EM06 instead retreats for 60 frames
and takes one more frame to advance. EM09 sets the patrol inhibition
bit even on an empty selection. An occupied effect slot 3 changes
its special attack to X. In its backstep sequence the first frame
increments the counter from 10 to 11 and the twentieth queues input 1.

EM12 type 68 and EM22 can try to grab from below 140 units. They
draw a timer even though they immediately replace it with 10. The
follow-up waits while the contact flag and a player body are both
present. Type 67 checks the character ID before committing to B.
EM15 checks for player events and incoming attacks and uses boss
pursuit. EM23 can roll slot 5 with no matching case.

The host checks cover 25,800 mode and attack rolls for the 43 profiles,
plus both variant distributions, distance boundaries, contact loss,
counter timing and the effect-slot fallback. AddressSanitizer and
UBSan pass.

## Boss and duel attack commands

The combat switch passes both the actor and a pointer to the current
buttons. A decision can write those buttons, change the input retained
for another frame or queue a character action. The three effects are
independent. The 49 routines in boss_attacks.cpp retain the separate
writes. Action numbers refer to the dispatch in applyEnemyInput.

At exactly 300 units BS16 still holds the special attack, BS17 skips
the setup move and BS06 presses X. BS01 allows its special at or below
40 percent health. BS02 scales two randomly drawn timers at 50 Hz.
BS21 and BS22 have different cutoffs for the same three X variants.
BS22 also selects a backward X variant in two stages. Out of 10,000
ordered draw pairs, variants 40 through 80 occur 3,600, 2,400, 800,
1,800 and 1,400 times.

BS08 finishes action 69 before giving itself item 10011. PL02 adds
10026, tries to use it and enters phase 35 even if the item manager
has already handled six uses on that frame. In that case the item
remains in the bag. The host test exercises every command, all roll
pairs and both timing modes. It uses the game inventory and enemy
item code with the animation and item-start calls supplied by the
fixture. AddressSanitizer and UBSan pass.

## Boss and duel combat decisions

The 18 BS and three PL combat responses use 27 tactic profiles.
BS02 checks for opponents 26 and 27. BS03 and BS06 group opponents
1 and 2 together and give 0 its own profile. Their switches leave
the pointers empty for other character IDs. The alternate BS05
response checks split-screen mode. BS08 selects by enemy ID. BS21
and BS22 still read the target's character but use the same profile
for every value. Names follow the placement and response tables.

Most of these handlers store the pending defeat source even before
checking the player event flags. Several can counter a visible attack
before rolling a tactic. Some restart pursuit beyond the outer range
in phases 10 through 40 and others exclude 40. BS10 skips the slot
check and uses a fixed aim timeout of 60. Its follow-up takes two
calls even when the actor is already free to attack. BS13 and BS19
decrement the step timer before testing it in phases 41 and 42.

BS02 can set aside item 10003 once per encounter. For positive max
health the test below 30 percent covers the entire 20 percent branch
that follows. Even at 10 percent a failed roll consumes only one draw.
PL20 uses the same short at actor offset 0x528 to remember whether it
has tried that item. PL01 has a separate helper for 10023. BS02 and
BS18 have an empty attack slot which folds into the existing empty
callback at 0x13c50. It adds no unique instructions.

BS08 and BS18 use two pairs of points in stage 3. They select the
point farther from the target in the XZ plane, preferring point zero
on equality. A raw angular difference below a quarter turn selects
forward movement. The reverse route uses Down for BS08 and action 20
for BS18. The turning correction on subsequent frames wraps to a
half turn in either direction. Retreat ends within 100 units or when
the countdown crosses zero. The field at 0x528 stores the direction
choice for these bosses.

The host test checks all 24,300 combinations of profile, distance band,
decision phase and random roll. BS08 contact preempts the table choice.
The fixture also checks item and health thresholds, the BS22 override,
step timing, target selection, retreat direction and timeout, and BS02
timing at both refresh rates. It uses the recovered tactic, attack,
inventory, heading and pursuit code with fixtures for engagement, sight,
ground probes, retreat input, voice and action boundaries. AddressSanitizer
and UBSan pass.

## Equipment and direction attack selectors

The actor action tables identify which character and input a selector
serves. Slot 18 handles left trigger with X, 54 is an airborne attack,
60 is the regular combo and 61 attacks a prone target. The queued masks
2 and 4 select 58 and 59. Several characters reuse the same selector
for two or three slots. Their action names follow the model names
attached to the animation tables.

The 44 two-way selectors use the same equipment test as Tesshu's
attacks 58 and 59. Attachment IDs 17 and 21 select the alternate
motion. The three player specials can reach a second selector before
a motion starts. Two other selectors give ID 5 its own motion. BS01
attack 58 leaves the original callback installed unless the equipment
is 17 or 21.

BS01, BS05 and BS08 have an extra branch for the right trigger. When
stick speed exceeds one, the test compares the recorded stick direction
to the actor's facing relative to the camera. The absolute wrapped
difference must exceed 135 degrees for a Japanese release or 15 degrees
for the others. The separate reverse attack check always uses 135.

The host test substitutes recording callbacks at the motion boundary.
It verifies the callback at entry and on a second tick with different
equipment. It exercises nested selectors, the two special equipment IDs,
the right trigger, release language, camera rotation and strict angle
and speed comparisons. AddressSanitizer and UBSan pass.

## Attack chains and three-hit timing

AttackWindow holds three signed shorts. Starting at animation frame 5,
the input reader can queue a follow-up before its first permitted
frame. The active window determines when it can start and supplies
the blend for that transition. Only then does the new window take
effect. A last frame of zero sends the swing directly to its end wait.
While attack contact is active or a follow-up can still start, the
game maintains at least two frames of grab protection.

The shared attack entry selects the player or non-player loop by
player index. A player can leave the chain for action 28 when the
animation ends in midair. The player input handlers can interrupt
with action 58, 19 or 57, in that priority order. The dedicated
guard loop checks the whole queued value against seven commands.
A combined value such as 3 misses that switch and can continue
the combo after clearing the attack mask.

The three-hit handlers switch event lists when the phase changes.
EM07 and EM17 share dedicated lists and check newly pressed X.
Most other chains check recent buttons and select lists 8 to 10
from the actor type. BS08 has a phase for list 11 as well. The
alternate EM04 selectors for types 98 and 99 call the same chains
used directly by types 55 and 56.

The test plays all twelve sequences through the third hit and
checks timing, activation, input priority, turning, landing and
interruption. It uses the recovered action, drop, anchor and attack
code and supplies animation playback, model joints, target tracking
and attachment updates at their call boundaries. It also checks a
transition with different old and new blend rates. AddressSanitizer
and UBSan pass.

## Player combo paths

Rikimaru, Ayame and Tesshu each test the right trigger and reverse
direction at entry. A reverse strike disables the next input reader.
Normal chains respond to a new X press. Rikimaru can lunge after
one hit or finish after three. His Opening Combo skill unlocks the
other branch after two hits. The two longer finishers share frame
bounds but have different slides and attack events.

Ayame can take an early directional finisher after two hits only
when the release language is Japanese. She can branch after three
in either language, and Opening Combo enables the fifth attack.
Tesshu's third input requests action 57. A queued action 58 can
replace that request before the current window opens.

The attack-chain test uses the original direction checks and steps
through these paths and the alternate equipment chains. It checks
the attack flags for both versions of Rikimaru's moves, the slide
onset, Ayame's zero-frame blend and Tesshu's delayed handoff. The
stage progression result and skill bits are supplied by the test.
AddressSanitizer and UBSan pass.

## Strikes and grappling hook follow-up

The rising strike keeps three actor contacts in a circular buffer.
Y requests the hook through frame 32. Starting at frame 33 the game
scans slots 2, 1, 0, even after the buffer wraps. A target in the
required hit state must be within 60 degrees of the attacker's heading.
It drops out-of-cone targets and keeps those still waiting for the
hit state. The follow-up releases item 2 at frame 14 and accepts
either nonzero grapple status. Holding X selects action 60, or 18
with the left trigger.

The special strike checks the animation bank and waits until frame
47, 57 or 45 to allow a follow-up. The prone and rising strikes use
the model ID instead. Tests cover these choices, the weapon 5 slide,
the ordinary slide's input interval, the hook slot order after four
contacts and the release and recovery paths. The host supplies the
item, grapple status, sound and animation interfaces. The angle,
motion, action and combo code runs directly. AddressSanitizer and
UBSan pass.

## Wrath of Heaven actions

Both prayers reduce health to one when the prayer clip finishes.
Rikimaru moves from frame 10 through 20, pairs with the victim and
waits two seconds before releasing the pair. The countdown includes
the update at zero. Ayame starts with a higher dash speed and can
repeat the dash up to five times. Each repeat needs a hit and an
eligible actor. The search returns the first candidate within the
horizontal reach and 200 units of height, including both boundaries.

Ayame's prayer sounds at frames 2 and 20 run directly into the
charm events at frames 10 and 110. The reader waits at frame 10
once it has played frame 20. The source keeps the five records in
one array, including the final sentinel. The two item handlers and
the disguise variant use a symbol for element two. The host uses
an array offset and the COFF test checks the alias.

The contact test drives both sides of each attack with the actual
pairing, animation transition and drop code. It checks both timing
modes, damage on landing versus release, knockdown at one health,
defeat, target order, missed attacks and five dashes. Damage amounts
and effect requests are checked at their call boundaries. The host
supplies the models, sound, camera and damage responses. AddressSanitizer
and UBSan pass.

## Match banners and local results

The match tasks retain the caller's result pointer and set it on
completion. The versus intro waits, fades the first label in and
out, then holds and fades the second. The round intro suspends
actors for a refresh-rate-dependent interval. Time up leaves the
suspension in place. A local verdict draws both sides, whereas the
online update draws a single label based on host status. Its alternate
callback still uses the local two-label routine.

The local results read both controllers together. B can override A
in one update. Y opens the exit prompt only if no choice was made.
An accepted exit sets result 3. Both paths wait for the window to
finish closing, then return to the choice phase. The versus task
restores play one update later than the mission task.

The match test steps all these screens through completion and also
checks interruption, score placement and simultaneous inputs. It
uses the recovered sprite builder and supplies tasks, controller
values, session role, packet submission, sound and message windows.
AddressSanitizer and UBSan pass. The online results menus are
separate callbacks.

## Online match results

The online menu shares cursor handling between versus and mission
results. A player can lock in a rematch, or request an exit through
the lobby notice. The game continues to read peer choices while
waiting for the notice. A finish signal with both cursors on the
first row gives result 2. Either player on the other row gives
result 3. The versus screen echoes the finish signal on its ordinary
input path. The mission screen has a 24-step slide before input.

The score labels use local statistics on the left. Win streak
text follows the winner and the highlight follows host status.
Wins, losses and the low 32 bits of points are capped at 999,999
for display. The streak bypasses that limit.

The test supplies scripted input and peer events for both roles
and both menus. It checks output messages at the send boundary,
including their type, size and destination, using the recovered
session packet, signal, cursor and statistics code. It also checks
the score limits, rank icons, notice dismissal and confirmation,
a peer quitting during the prompt, and a forced session exit.
AddressSanitizer and UBSan pass. No live service is involved.

## Player movement and evasion

The movement code reads a stride offset at character type +0x2c.
The adjacent ledge inset at +0x30 is independent. Walking, running
and strafing use the same stick speed but select different speeds
and event lists. The free movement code preserves the constant
branch around the character-specific footstep tracks. Once the
current gait has settled, running takes effect immediately and a
return to walking requires seven consecutive slower samples.
The idle shift compares the old frame counter to 360 before the
increment takes effect.

Lock-on movement turns toward the target independently of the
strafe heading. Both strafing and dodging assign exactly 45 degrees
to the side and exactly 135 degrees to the back in either direction.
X during the forward dodge can start the sliding strike before
frame 23. At frame 23 the ordinary grab, crouch, attack, skill and
jump checks take priority.

Rikimaru and Ayame need Wrath of Heaven, at least two health points
and attachment 1 or 20 for A+B. Tesshu checks Enrage instead.
Several versus characters have their own attachment restrictions.
On a successful directional grab, type 87 can replace both actors'
update callbacks if the grabber is the shot target and the
attachment is different from 17.

The host test sweeps 113 character IDs and four attachment IDs.
It exercises idle and button priority, gait changes, bounded
turning, lock-on direction and dodge follow-ups with the game's
target turning code. Boundaries such as grab collision, wall
clinging and jump attack availability are scripted. AddressSanitizer
and UBSan pass.

## Jumping, wall rebounds and aerial strikes

Actions 30 through 37 use a common jump record. The player and
enemy profile tables each contain six sets of lift, gravity,
speed and drag. The enemy flip explicitly uses the player's
fifth entry. A stationary takeoff waits for the first clip to
end. A running takeoff skips that phase. The second jump is
available from frame 11 and inherits the starting jump's forward
drift flag. Steerable flight reserves 3.6 units of speed before
drag for the stick contribution. A wall rebound reserves 4.5.

The wall kick check has priority at frame 8. The A-button
rebound requires action 35, wall contact and a fresh press.
The rebound shares the original jump's start height. Landing
events use the contact height and the long fall threshold is
strictly greater than 180. Action 35 always uses the long fall
events. The normal jump dispatches those events before checking
landing input. The rebound checks input first.

Air attack selects its tracks and landing attack by appearance.
For example, the Tesshu type has character ID 2 and appearance 9.
The frame 12 attack may never start on a short jump. Some
appearances start an attack on contact if one is not already
active. Blending into the landing clip keeps the hit active.

The host tests cover both timing modes, steering, jump chains,
the flip view reversal, skill cancellation, ceiling and floor
clearance requests, wall input priority and both landing paths.
A sweep of 113 appearance values with two attachment IDs checks
the landing attack and recovery. The test uses the actual attack
and movement code with scripted animation, contact, sound and
camera boundaries. AddressSanitizer and UBSan pass.

## Crouching and directional jumps

Crouch walking measures the last stick heading against pi to
choose a forward, sideways, turning or backward step. The right
trigger redirects the turn into a sidestep. The sideways speed
uses the animation frame and stops at frame 50. An A press uses
the current world heading relative to the actor instead. The
forward sector includes both 45 degree boundaries and the side
sectors include 135 degrees. Both body drag callers push an
unused zero argument. A successful drag takes priority over
Mimic Animals.

The crouch flip reverses the view on frame 23 for model 6 and
frame 30 otherwise. The actual flip flags change earlier, at 15
or 23 respectively. On completion the actor releases the anchors
and subtracts the reversed crouch offset. Ending the animation
while airborne transfers control to action 28.

Tests cover the input boundaries, the two flip timings, a missed
landing, drag and call priority and all four enemy movement
callbacks. Stage alignment, body availability, wall checks and
the animation offset are supplied by the test. AddressSanitizer
and UBSan pass.

## Crawl passages and guard response

Action 8 uses the alignment offset computed while crouching. The
entry clip spreads up to 80 units of correction on each axis over
its duration. The camera stores a point ahead of the player, which
becomes the new X and Z position when the passage takes over.
Camera and action share one passage record. This keeps all three
view floats together on hosts with wider pointers, where the grab
partner occupies eight bytes in another action.

The new task callbacks skip the regular draw and fall checks.
Only player zero updates the stage. Box 1 keeps the player in the
passage on supported stages. Boxes 2 through 5 select an exit
direction. Other results start the exit animation in place. The
regular callbacks resume and the actor returns to a crouch.

If the stage is on full alert, the search accepts living alerted
guards in selected collision categories within 500 horizontal
units and 400 vertical units. The distance comparison never
updates the limit. The last eligible body wins. That guard
triggers a sequence of four explosions, with a separate health
check before each damage roll. Sound cues use the timing mode
while the first explosion uses a 40-tick countdown that must
pass below zero.

The frame tests cover both slots, camera and control locks, four
exit headings, the alignment limits, alert and range boundaries,
competing guards, blast spacing, health history and final requests
in both play modes. Box queries, random draws, sound and explosion
outputs are scripted. AddressSanitizer and UBSan pass.

## Heart animation effect

The Heart task attaches item model 70 to the requested joint.
The pulse scales the basis by 1.20, 1.18 and 1.16 on consecutive
updates, then waits for the countdown to pass below zero. The
cut effect uses joint 5 independently of the attachment joint.
Regional effect mode 4 bypasses task creation. Modes 2 and 3
keep the timer and pose updates and suppress the cut and draw.
Action changes, expiry and the end of a stage all disable the
alternate callback before model release and task destruction.

Tests cover both timing modes, all five regional settings, an
allocation failure, repeated pulses, the cut interval and the
three termination paths. They use the game's transform code
with a fixed camera, scripted random draws and model callbacks.
AddressSanitizer and UBSan pass.

## Feign Death and Cling to Ceiling

Feign Death uses animation bank 6 for the alternate event lists
and bank 9 for the opposite recovery rotation. On frame 42 the
actor supplies both sides of the damage calculation. The base
hit is 15 before protection and difficulty. Once prone, health
drains at roughly two per second with a floor of one. B takes
priority over X. It hands off to the normal knockdown handler,
while X starts a rising strike.

The ceiling stamina field at +0x54e starts at 6,000. Each update
consumes five units at 60 Hz or six at 50 Hz. The actor still
holds at exactly zero. Away from the ceiling, the same field
recovers at six times that rate while below 6,000. The recharge
can overshoot. The warning delay counts down to a negative value
and each new pulse raises the strength by 15. Releasing the
trigger can start a drop as soon as the grab animation ends.
The long fall effects compare the height after releasing the
anchors. The hard landing check uses the contact height and
also requires a released trigger.

Tests cover three animation banks, protection, both recovery
choices, the full stamina countdown in both timing modes, warning
intervals, early release, Mimic Animals, item use and the two
landing animations. They capture the opening hit before difficulty
adjustment and stop at the knockdown handoff. AddressSanitizer
and UBSan pass with a 240-entry animation fixture.

## Lamps, gears and stage fixtures

The 26 lamp placements share the two random starting angles and
increments used by the stage 30 hanging props. Stage 3 checks an
area mask per placement. Stage 6 checks bit 17 for the whole set
and adds a second axis of rotation. Stage 29 only needs an active
stage. The last lamp in stages 3 and 29 has a 180 degree swing.
Their alternate task callback advances the model without changing
the swing angles.

The stage 7 gear pairs turn in opposite directions on every
active update. Both branches of the set check perform the same
rotations. Area 18 controls drawing on the normal update. The
alternate callback bypasses that area check. Each of the ten
larger gears uses a table for its axis, direction and visible
areas. The large gears freeze outside those areas.

Stage 1 copies only three coordinates into the four door models.
Stage 2 reads only two entries from the three-entry prop tables.
The stage 8 fence uses the same three-model task layout as
the smaller gear pairs. Stage 9 leaves the alternate door callback
in place on stage end. Release callbacks free the model before
retiring the task on a later update.

The host tests run the actual task scheduler and block pool with
model, area and random inputs supplied by the fixture. They
exercise the lamp and gear behavior, 19 other scenery models,
group release counts and eventual removal of all stage tasks.
AddressSanitizer and UBSan pass.

## Stage event characters and contact triggers

The BS05 and BS10 tasks use character types 30 and 36. BS05
registers on event 1 when the low seven area bits clear. It
needs a nonzero contact type to set the event flag. BS10 starts
registered. It responds if the player is in the room box or
the first door zone. Event 2 changes the pose and places a
mark and pickup once, even if the model is outside the active
area. Only the height of the mark comes from the standing pose.

Stage 3 puts the heading in the fourth position component and
makes a single mark on the first visible update. Stage 4 uses
the same heading convention for two figures. The oni mask has
its own area mask. Stage 7 uses four pairs of positions for
the platform, Kiku and the two gates. Layout 1 omits Kiku.
Her alternate pass observes the event index and cutscene mode.

The tests run the task queue, collision lists, room and door
checks with the shipped door zones. They cover contacts inside
and outside both volumes, direct progression to event 2, one-time
effects, pause, visibility and three layouts. Models, marks and
pickups use test callbacks. AddressSanitizer and UBSan pass.

## Drop doors and stage 4 wall contacts

The two EvDr tasks use separate travel records for areas 45
and 46. The transition must accept the door index before the
group loses collision. The alternate pass draws without moving
the door. Stage 29 uses two MDOOR tasks with a shared collision
group. Area 47 or mission bit zero arms a separate removal step,
depending on layout.

The stage 4 lamp tests the loaded slot including its ready bit.
A hit switches the lighting group, enables a light volume, pulses
the low enemy-volume bit and leaves the high bit set. The wall
accepts damage class 0xb0000 on layout 1, including Tesshu's
special strike. Retail passes untouched rotation storage when
creating the two vertical cylinders. The host checks use only
the position, radius and height of those bodies.

The task tests cover both frame rates, rejected transitions,
travel limits, area changes, switch contacts, damage filters and
cleanup. Rendering, fades, player queries, sound and the transition
request use test callbacks. AddressSanitizer and UBSan pass.

## Stage 5 seals and one-way gates

The file table separates the four R doors and four A doors.
Each travel record starts at the raised position and ends at
the blocking position. The ninth variant creates a seal stone
on layout 1. It never indexes the eight travel records.

Stone hits consume bits starting at 0x100. Gate slot 1 needs
three bits cleared. The first layout also checks item 10052
for slot 3. Opening begins one update after the sound. Closing
moves on the entry update, sets the latch on arrival and
suppresses the shake on reverse entry. Both directions request
a checkpoint. State 100 only draws.

The task tests use the recovered event and inventory queries,
secondary bodies and model positions. They check each of the
three seals, item denial, event walls on all layouts, forward
and reverse entry, latching and checkpoint calls. Camera, sound,
fade, model and checkpoint operations use test callbacks.
AddressSanitizer and UBSan pass.

## Stage 7 passages, blade cycles and falling ceiling

Areas 60 through 69 select inclusive passage boxes. Both the
camera number and the wall file order vary independently of
the area number. The player sets bit 31 after blending. The
wall holds the player for 30 updates, rotates both transforms
three degrees per update for 60 updates, then waits for the
camera to release control. It preserves the separate area
trigger bits on exit.

Two guillotines start 120 updates apart. They pause for 60
counts at the bottom and refresh the collision serial before
rising. Movement continues away from layer 6, but the hit
segment only follows the blade on that layer. The two event
gates use different conditions on Ayame's layout.

The ceiling warning shakes every eight ticks. The initial
timer and the exit timer test the old count. The first of
twelve descents skips the normal wait. A separate flag selects
camera 11 and the final drop. The alternate callback updates
bounds without submitting a draw.

The wall action test now enters a real passage volume. Task
tests use the game rotation and movement routines with host
matrix arithmetic to check the half turn and retained height.
They cover both blade cycles, the ceiling's lower stop, timer
edges, area exit and the easy-mode fade path. Camera, rendering,
sound and fade completion use test callbacks.

## Stage 7 trapdoors, lift and crushing gears

The actor response reads two inclusive boxes per area. The
first matching lid wins on shared edges. Player indices zero
and one request the warning. Other actors still trigger the
drop. The timing branch retains five vibration frames in both
modes. Once the delay expires, the sound, collision change and
first downward step happen together.

Group 28 owns the lift and group 31 supplies the other collision
surface. Camera 12 holds the input lock until the lift reaches
its lower stop and the camera finishes. The pair and trio of
moving gears share signals within each trap, but only the first
task has a collision group. Contact forces action 80 during the
crush window. The stage dispatcher also returns success for
unrecognized groups.

The tests use single-cell area maps with the shipped boxes, the
recovered floor lookup and control locks, and real stage tasks.
They check shared edges, both warning paths, lift reversal,
gear stops, crush timing, reset and the ceiling response. Camera,
sound, vibration and rendering use test callbacks. AddressSanitizer
and UBSan pass.

## Charm projectiles and warp aiming

The BS06 charm controller stores its collision body separately
from the flying ofuda effect. The spread waits for proximity,
range or split-screen input. The delayed shot traces and counts
distance even on zero-motion updates. A diving shot that reaches
its range adds a second entry to the actor list. The normal
timeout removes one at each cleanup step. Terrain and body
impacts take separate exits.

Warp aiming measures from the supplied position. Its tolerance
selects a return code, while the entire wrapped angle is applied
even when the target was outside that tolerance.

Host tests cover both timing modes, exact proximity, split-screen
input, phase delays, duplicate registration and removal, ground
and body hits, stage end and aiming from an offset. They use the
game task and body lists with test terrain, contact, joint, effect
and audio callbacks. AddressSanitizer and UBSan pass.

## BS06 combo, warp and charm attacks

Actor type 31 uses the boss actions and type 91 has the playable
warp and attack selector. The two combo readers differ on the
second window. The player switches to frame 42 and the guard
reuses frame 17. The directional attack takes precedence over
the equipment choice.

The spread and delayed cast use different frame-event lists on
the same animation. The special launches two parallel charms
from offset origins after frame 28. The downward shot starts
at motion frame 8 and can share an update with landing. A fall
of exactly 180 units still uses the normal landing events.

The warp tracks a candidate destination and accumulated movement
separately. Each step clips before updating either. The end of
the animation commits all three positions. At frame 32, A+B
takes priority over a repeated warp, then X.

The host combat tests cover both combo readers, launch frames,
trajectory signs, the landing threshold, a clipped warp and all
three follow-ups. Animation, effects, terrain clipping, audio
and projectile launches use test callbacks. AddressSanitizer
and UBSan pass.

## BS06 charm counter and contact window

Action 57 checks frames 26 through 99 for a source and a
nonzero contact type. A successful counter hides the actor,
starts a warp effect and creates two independent tasks. Six
charms orbit the original center in staggered triples. A
separate body waits out its 20-count delay before registration.
The alternate pass keeps the charms turning and freezes the
collision timer.

The tests cover frames 25, 26, 99 and 100, contact rejection,
movement and timing of the two tasks, landing and cleanup from
both passes. They use real actor, task and body lists, host
matrix arithmetic and test callbacks for animation, sound and
effects. AddressSanitizer and UBSan pass.

## BS18 gunshots and held targets

The muzzle is joint 12. Players use the facing angle and enemies can
aim at a random joint from 1 through 29 on their target. The speed
is multiplied by 6/5 in 50 Hz mode. The shot checks travel before
each step, so it takes one more level step once it reaches 2,000.
Body hits use the trace point. A terrain hit uses the position
before the step. Both disable the shape and defer unregistration.

The retail task requests 176 bytes for the body and direction.
The allocation occupies a 256-byte block, large enough for the
owner, speed, distance and phase fields that follow them.

The projectile host tests drive the scheduler and body list
through both impacts and stage shutdown. They also check the
blank flash and held target damage, including when the health
bar appears for a player or enemy. Joint positions, traces,
damage, session state, sound and effects use test callbacks.
AddressSanitizer and UBSan pass.

## BS18 volleys, grabs and wire throw

The enemy volley chooses one to five shots. The playable action
starts with one, accepts one X press per animation and stops at
six. Both use the same opening, repeating and ending clips. In
the single-shot action, negative variants use clip 11, but
only -1 substitutes a sound for the normal frame events.

The gun and charm tasks use the same attack pulse layout as
the weapon wave. The category 13000 contact handler finds the
owner after the direction and sets the hit field. The delayed
charm reads this field to stop flight.

The gun grab switches to a wait for animation end if the target
gets free at frame 150 or later. Finishing the hold deals 25
damage and immediately runs the hit reaction. Attachments 17
and 21 instead use the standard grab, which separates the pair
at frame 38 and checks protection at frame 42. The wire throw
has its own landing and recovery. It passes the contact normal
to the wire effect despite initializing an unused vertical vector.

The host tests cover volley limits, sliding frames, the blank
shot, release on both sides of frame 150, alternative equipment,
protected damage, camera release and two-stage landing. The
tests run action, pairing, drop and contact logic with simulated
input, animation timing, damage results and audiovisual calls.
AddressSanitizer and UBSan pass.

## BS08 stance, item placement and combo timing

BS08, BS10 and EM08 decide whether to press X at the halfway
point of a swing. The second decision waits for clip 117 on
the two bosses and clip 118 on EM08. BS10 multiplies by 0.5
where the other two divide by 2.

The playable BS08 can switch to the stance with A+B during
frames 89 through 97. X attacks from the stance, taking
priority over B and the timeout. The enemy instead checks
for a target strictly inside 250 units. Outside that range,
the first cycle prepares an item after frame 158, calls the
voice after 180 and places the item after 195. Joint 7 sets
the horizontal coordinates and the body position supplies Y
minus five. Split-screen skips the camera calls. A close hit
restores music early and the shared exit handles other cases.

The boss action tests check the halfway point, every clip
to event-list mapping, entry and exit timing, fire on a miss,
the item roll boundaries, placement and the camera, volume
and control transitions in both layouts. Animation, item,
camera, hit detection and audio calls use test callbacks.
AddressSanitizer and UBSan pass.

## BS10 charged strike, slide and bow

The player holds A+B. Enemies can hold X or choose a timed
charge. A short release strikes for 20 base damage. At 120
updates the attack uses 30 and sends out a second body that
deals 20. That pulse belongs to the actor. On frame 10 it
starts 100 units ahead of joint 4. It moves 15 per update
or 18 in 50 Hz mode until removal at frame 23.

Only X and Z of the joint offset are initialized in the Xbox
code. The native tests set Y to zero and W to one. The tests
make no claim about the retail values of those components.

The sliding attack plays its own events despite storing a
different list on the actor. The bow creates a task to restore
equipment after the action changes. The original animation
bank selects the attachment. Each arrow launches from frame
30 with a spread of two degrees to either side. Up to three
shots can be queued one at a time.

The host tests exercise both sides of the AI roll and charge
cutoffs, pulse contact lifetime, both speeds, the slide, bow
selection and restoration including shutdown. They also check
the input reset shared by BS11 and another behavior table.
They use the real scheduler and body lists with simulated
animation, equipment and effects. AddressSanitizer and UBSan
pass.

## BS11 attacks, blood pulses and paired actions

The two three-clip attacks run frame events on the first and
last clips. The blood spray plays every 16 frames after blending.
The damaging pulses start on frame 24 and repeat every eight.
Each pulse takes the orientation of joint 9 and the position
of joint 1. It stays still and unregisters on contact or after
ten updates, eight in 50 Hz mode.

The grab reverses the pairing order. This puts the victim in
the attacker's shotTarget slot for the two damage checks. The
victim plays surface effects at frames 45 and 153, while the
attacker hits on frames 46 and 152. An early release applies
a different reaction. The separate throw keeps the usual pair
order and deals damage upon landing.

Host tests cover the combos, pulse spacing and lifetime,
the two damage checks, interrupted grab, landing and recovery.
They use simulated audiovisual calls, joint transforms, frame
progress and damage results with the game scheduler, body lists,
pairing and knockdown code. AddressSanitizer and UBSan pass.

## Duel decisions, combos and PL20 throw

Types 83 and 84 allow a fourth strike. The first input can
include Down, selecting a shorter finish. Both readers check
contact before the window opens and carry a hit forward. They
accept rolls through 95 after contact. On a miss the first
threshold is 50 for PL20 and 30 for PL01. BS16, BS17 and PL02
share a shorter reader. PL02's final choice sets both the
animation and delay. Clip 121 waits 30 updates before a fast
50-damage strike, while clip 120 starts on the next update.

The PL20 throw synchronizes the first three clips with the
victim, then applies gravity until landing. The victim takes
10 damage on impact. If the target gets free in phase 1,
the holder selects phase 100. When the animation ends on that
same update, the subsequent increment takes it to 101. This
callback has no case for 101. The test exercises that state
directly without assuming it occurs during normal play.

Host tests use the game chain, pairing, movement and recovery
code with controlled contact, random rolls, input, animation
and audiovisual callbacks. They check all three duel routes,
the Down branches, delayed finisher, throw and release paths.
AddressSanitizer and UBSan pass.

## BS13 and BS19 strikes, throws and Hadou

The two sets of callbacks share the timing of the swings and
throw. The enemy turns for the second swing. A player controlling
BS19 keeps the current heading. During the throw, BS19 keeps
the victim at the holder's position until frame 70. Landing
costs 20 health and can show a second player's health online.
BS13 does 15 damage and emits the landing material effect.
The separate arm capture creates its spark on frame 75. It
checks for a change of victim action up to and including frame
320, then waits for the holder's animation to end.

The HADOU task registers a body at joint 6 and starts the
enchantment before launch. It checks the owner's action during
the delay. Release on update 47 (39 at 50 Hz) also advances
the flight timer, leaving at most 22 (18) movement steps.
Interruption schedules removal from collision for the next
update. Both interruption and timeout pass through two fade
requests. An impact produces an effect and sound and skips
straight to the last fade request.

Host tests cover heading, movement, paired release, landing,
arm capture, both timing modes, interruption, actor and terrain
impacts, range and stage shutdown. They use the game task and
body lists with controlled inputs, session state, traces and
audiovisual callbacks. AddressSanitizer and UBSan pass.

## BS21 attacks and combo decisions for BS21 and BS22

BS21's charge writes 1 to the weapon and its optional companion
while turning, then clears both when the rush starts. The trail
renderer and the exit callbacks read or clear the same field.
This identifies the word before the secondary attachment pointer
as a capture trail flag. The rush loses ten percent of its speed
per update after frame 13.

The ordinary grab plays its voice from frame 2 and the victim
sound from frame 13. It separates the actors at frame 100.
The longer capture flashes on frame 7. The holder's frame 350
ends the escape check. The victim's own frame 350 triggers the
material effect. An early interruption selects a recovery clip
for the holder or dispatches the victim's hit reaction immediately.

Both decision routines save the route in the behavior phase and
replace the variant with a chain length. Hits can extend the
planned sequence. BS21 can queue actions 20, 21 or 22 instead
of another swing. BS22 routes 60 and 70 fall through to route
80's length selection using the same roll. Their input patterns
and maximum number of strikes still differ.

The host fixtures exercise every initial roll on all 11 routes,
directional input sequences, the 80 and 95 percent hit thresholds,
queued attacks, both trail configurations, release and interruption
of the two captures. AddressSanitizer and UBSan pass.

## BS22 chains, windup and throw

The guard and player paths traverse the same eight routes. Guard
callbacks use Down, while the player opener checks the trigger
and stick direction. Later player swings accept a queued action
before checking X. The animation selects the input window. The
repeated swing can advance through phase 4, then a neutral press
selects the finisher. Its window starts at 255 and ends at zero.

The followup to action 59 accepts a queued action 58 during
frames 24 through 35. Its windup turns until frame 54, when it
normally starts the 40-damage strike. B takes priority on that
frame. Cancellation waits for the windup animation to finish
and clears the trail without releasing the motion anchors.

The throw separates the actors at frame 72. The victim takes 15
damage and recovers using the same drop logic as Ayame's victim,
with different camera, clips and pose. Both the caller and the
timer setter adjust the knockdown delay at 50 Hz. This yields
41 updates for a player and 83 for an enemy.

Host tests cover both controls for all eight routes, each clip's
event selection, queued actions, cancellation, trail and anchor
state, early escape, damage and recovery under both timing modes.
Session state is simulated. AddressSanitizer and UBSan pass.

## Collision cylinder triangles

Each of the cylinder's 30 segments queues two independently
colored triangles in viewport zero. The producer writes an
identity transform and three world-space points with diffuse
color. The callback enables depth writes for one triangle and
returns to the effect pass's texture and depth-write settings.

The host test submits all 60 commands through the effect queue.
It checks radius, height, seam closure, color,
matrix, stride, primitive type and state at the draw boundary,
then checks restoration by the enclosing pass. AddressSanitizer
and UBSan pass with a simulated graphics device.

## BS00 warp, ice, earth, thunder and grab

On stage 9 the warp draws one of eight points, then selects the
first entry strictly farther from the current position in the
horizontal plane. It keeps the original draw if no point beats
it. The other stages skip the move. The grab deals 10 damage on
each of frames 68 and 223, then leads into clips 43 and 44.

The five ice shots span 90 degrees. The effect copies the
direction while the newly allocated body is still zeroed. Only
then does the shot receive its heading. Impact calls the shatter
routine once at contact and again when the task retires. Range
expiry calls it only on retirement.

The earth emitter advances 10 units per update, or 12 at 50 Hz.
It spawns a rock every 12 updates before checking the 2,000-unit
limit. At 50 Hz the fourteenth rock appears at distance 2,004.
At normal speed the sixteenth and last rock appears at 1,910.
Thunder registers a central strike and marks eight positions
around a radius of 500. It strikes those positions in order,
with eight updates between strikes or six at 50 Hz.

Tests use the task scheduler, allocator, collision registrations,
movement and recovery code with controlled draws, animation,
contact, terrain and effect callbacks. Both timing modes pass
with AddressSanitizer and UBSan.

## BS16 and BS17 attacks, paired actions and shared event lists

Both three-hit chains slide for seven animation frames. BS16
moves on the second swing, BS17 on the third. BS16 also guards
before rushing, while BS17 turns throughout a timed rush.

BS16's quake always creates a stationary attack and shakes the
camera. Outside split screen it also starts three rock emitters
120 degrees apart. Each turns five degrees initially and retains
98 percent of the previous turn on every update. The waves
produce 18 rocks at 60 Hz or 15 at 50 Hz. BS17 stops guarding
at the start of the poison cloud. Four pulses launch at intervals
of 16 updates, gaining four units of radius per update.

The three 18-entry tables for BS00, BS16 and BS17 share their
movement events and several attack tracks. BS17's release track
starts at the fourth event of the preceding hold track. Its
separate capture calls the same damage handler on frames 99,
131, 152 and 178. BS16 instead applies two damage every even
frame from 88 to 114 and clears both actors' damage flags.

Host tests run the game chains, waves, task list, collision
registration, grab logic and the capture callbacks stored in
the original event layout. They check both timing modes, split
screen, interruption, protection, release and recovery with
controlled input, animation and effect calls. AddressSanitizer
and UBSan pass.

## BS01 chain, rush and paired attacks

The fourth and fifth swings repeat clips 116 and 117. Only
the fourth swing slides, because the first phase skips the
movement switch. Contact latches the higher threshold before
the input window opens. BS01 accepts a roll equal to the
threshold. After contact the five limits are 97, 97, 97, 95
and 95. After a miss they are 70, 50, 50, 50 and 50.

The capture list calls the same one-point damage routine 21
times. Protection reduces each call to 0.7. The separate
15-point finish at frame 201 bypasses the reduction. The
throw's escape path checks for a holder phase above one and
then for phase one, so neither stable phase allows escape.
The throw list includes the voice cue at frame 45 after its
frame 204 sound. The voice-only slot points into that tail.

Host tests check the six swings for players and guards, the
decision thresholds, rush timing, paired clips, damage calls,
interruption, throw impact, landing and recovery. They call
through the recovered 32-bit event pointers. AddressSanitizer
and UBSan pass.

## BS02 attack routes and input windows

The guard takes one of five routes from the opener selected
by the combat behavior. Each roll waits for the next window.
Later decisions also wait for the corresponding attack phase.
The guard can enter phase four directly from phase one or two.
Its final clip reuses the slide window at frames 20 to 40.
The player has a separate window at frame 60. The neutral
player route can return to phase two on the third swing.

Types 25, 26, 27 and 87 share an 18-slot event table. The
ordinary attacks take their events directly from the tracks
in the table. The special can switch to action 58 after
60 percent of its motion, only for a player.

The chain fixture runs each route, both edges of every roll
threshold, the two directional choices, slide speed, both
cancels and the special's input cutoff. AddressSanitizer and
UBSan pass.

## BS02 drain, capture and landing

The grab using clips 193 and 194 deals 3, 3 and 10 damage.
A fatal hit ends the sequence immediately. The other throw
uses clips 189 through 192. It checks three five-point hits
and then one point every third frame from 345 until phase
advance at 374. The last ten points come on animation end.
With consecutive frames the total before protection is 35.
Only the second and third hits and the short pulses restore
the holder's health, up to maximum health. The damage source
can be the victim itself, while the display uses the paired
actors saved by pairActors.

The capture needs a height difference in the range from
−250 inclusive to −30 exclusive. The probe starts ten units
above the target's ground level and moves down fifteen. A
contact supplies the landing height directly. The terrain
fallback must be less than ten units from the target. A
rejected capture skips both clips and the victim applies
40 damage. The full sequence produces two cuts at frame 95
and applies 50 damage on release at frame 264.

The contact fixture covers each early defeat, health recovery
and clamping, interruption, drop and landing, the boundary
heights, terrain fallback, contact and the airborne rejection.
The camera, sounds, terrain and damage calls are controlled.
AddressSanitizer and UBSan pass.

## BS03 strikes, throw and capture

Types 28 and 88 share the same event list. Slot 7 reuses
the slide track from BS10. Clips 116 through 119 use slots
8 to 11 via a dispatcher also called by the attack
for types 48, 51, 65, 75 and 110. The strike starting on
clip 117 waits one update and clears the previous hit before
dispatch. Clip 85 uses a separate guard and strike track.

The throw starts a drop when shared clip 190 ends. Its 20
damage waits for landing. The capture uses four callbacks
shared with BS17, worth 40 damage before protection. The
holder emits dust at joints 29 and 24 on frame 398. The
victim touches the surface on frame 480 and uses the other
knockdown pose.

Host tests cover guard rolls 74 and 75, event selection,
both interruptions, paired motion, landing and split-screen
vibration, dust and capture damage with and without protection.
AddressSanitizer and UBSan pass.

## BS04 charge, whirlwind, volley and double landing

The charge waits for 90 updates at 60 Hz or 75 at 50 Hz.
Eleven consecutive blocked updates stop it early without
calling endGuard. The whirlwind makes two passes. Sparks
and gusts use animation frames while the hit cadence uses
the two independent action timers. The spinning effect starts
on frame 58 of clip 117 and stops from frame 90 of clip 119.

The volley fires from joints 15 and 19 every ten updates,
including zero and the final timer value. That gives 14 shots
at 60 Hz and 12 at 50 Hz. A player fires along the facing
direction. The AI aims at target joint 9. The task checks
the 2,400-unit limit before advancing, so the last 36-unit
step at 50 Hz can cross that distance. Impact unregisters the
body immediately and the scheduler later frees the task.

The throw shares its opening with BS03. BS04 restores the
anchors for a second fall. Both landings shake the camera
but only the first deals damage.

The boss, projectile and paired-action tests exercise both
timing modes, charge exits, both passes, shot counts and aim,
range, impact, terrain, stage exit and the two landings.
AddressSanitizer and UBSan pass.

## BS05 two-hit chain, rush and capture

The guard and player share a frame 17 to 27 window and the
same two clips. The player checks for a different action
before accepting the follow-up. The guard takes X directly.
The two event tables differ only at indices 14 and 15. The
first uses a three-clip rush and a capture. The second uses
a stationary strike and repeats the opening track.

The rush applies the current speed before multiplying it by
0.9, including on the last frame. The capture deals 25 damage
through a callback at frame 375. The victim checks for an
interrupted holder until frame 430. If the victim leaves
first the holder plays clip 194 instead of the normal turn.

The chain and contact tests check early input, action priority,
movement, the two tables, both interruption paths, protection
and the frame 430 boundary. AddressSanitizer and UBSan pass.

## BS06 enemy warp and follow-up odds

The enemy warp uses the same search as BS00. The random
point supplies the distance to beat. The first strictly
farther destination wins. When none qualifies the original
choice stands. Only stages 4 and 6 move the actor, using
different groups of eight points. The player warp remains
a separate stick-controlled motion.

The guard accepts rolls below 80. A hit before the input
window latches a follow-up threshold of 95 instead of 50.
Both thresholds are inclusive. The chain tests check the
boundary rolls, all eight random choices on both stages and
a stage with no displacement, including placement of the
actor and model. AddressSanitizer and UBSan pass.

## Boss and exit zone completion checks

Followed the stage and layout indices through the callback table
and checked the actor fields against the defeat and action paths.
The search skips empty slots and marks the first model match with
alert state 8. Health below one, the defeat bit in stateFlags and
the ActorReady flag have separate roles. Stage 2 layout 2 uses the
double constant 0.4 against maximum health. Stage 3 layout 2 checks
the player and reads the phase but has no phase handlers.

The host test runs each callback through updateClearEvent. It
checks missing and dead players, script requests, switching from
combat to the event update, the two stage 1 timers at both rates,
and strict bounds on all six faces of the exit boxes. Stage 4
layout 2 requires item 10049 before it latches the exit. The
following frame uses the action in the zone even if the player
has moved outside. AddressSanitizer and UBSan pass.

## Sequential targets and alternate endings

Traced the deliberate switch fallthroughs in stages 0, 2, 3,
4, 6 and 9. The initial search can trigger the first transition
immediately. Stage 3 layout 0 instead returns as soon as it
acquires actor 1, bypassing the check for two fallen enemies.
Stage 4 retains the redundant read and write of the event mask.
The empty function before restoring music shares the common
no-op address and contributes no additional match.

With the first target alive, stage 6 heals the second every
four render frames only above one health, capped at its maximum.
Stage 9 layout 0 waits thirty seconds and tests the previous
counter value. Progress flag zero selects the extra revival
sequence when its value is one. The host test covers the two
endings, fade timing, both stage 0 searches, stage 2's six
removal slots and sixteen spawns, the stage 3 masks and stage 4
target change. AddressSanitizer and UBSan pass.

## Timed missions and stage 5 reinforcements

Stage 7 draws before testing the old frame count. Its twenty
minutes use the active refresh rate. The host test covers the
pause gates, minute boundary, digit formatting, failure on zero,
difficulty-dependent action and both targets. Stage 26 waits
for the time-up banner before requesting action 0x82.

Stage 5 uses the timer storage as a wave index. Each light task
tracks a single enemy and holds a pointer to the shared count.
Two initial slots and nine reinforcements share a limit of four.
The random mask is 5. A repeated positive point uses its predecessor
without updating the saved index. A repeated zero wraps to five
and retries. Checked the roster and coordinates against the table
and tested repeated choices, the ready flag, brightness ramp,
defeat and stage shutdown at both rates. AddressSanitizer and
UBSan pass.

## Mission dispatch and extra stage conditions

Recovered four exit boxes and 48 complete callback records.
The 30 main and six extra records are indexed first by layout.
For stages 20 through 25 the guest table changes the update
function and retains each local drawing callback. Stage 21
uses its own guest update. Stages 10 through 15 select the
versus timer and lock controls. The selector copies a drawing
callback before checking the result of task allocation.

Stage 29 layout 2 skips character 111. For other actors the
defeat check retains logical negation before the ready mask.
Stages 29 and 30 layout 1 compare health against one third of
the maximum. The host test exercises all six extra layouts,
the actor removal ranges and all three local, host and guest
selection paths with stand-ins for pending callbacks. It
passes under AddressSanitizer and UBSan.

## Versus clock and result flow

The versus selector offers five, ten or fifteen minutes and a
no-limit option. At 50 Hz the single-precision division by 1.2
followed by truncation gives 14999, 29999 and 45000 frames.
The clock changes color below thirty seconds and the time-up
banner starts when the old count is negative.

The tests use the real selector and exercise both timer positions,
the three result actions, draws, streak changes and the 99 cap.
In online mode the code updates the lobby, queues signal 4,
waits for the peer, displays the verdict and clears only that
signal. Session and panel calls were simulated locally. The host
test passes under AddressSanitizer and UBSan.

## Training lessons and special stage completion

Compared the five page counts and first texture IDs with the
lesson names in the texture directory. The 15 pages run from
116 to 130. The first lesson restores the player callbacks only.
Later ones also synchronize the model, collision and movement
positions. The fourth restores four opponents and the fifth
restores the final opponent. The return path masks missionFlags
down to bit 1, increments the lesson index and resets the camera.

Checked the stage 28 boundaries, all pages, both screen bars,
backtracking, skipping, mission exit, camera resets and music
retry. Stage 16 waits for two opponents before changing its
target. Its camera cue requires bit 0x80 even when defeat is
already set. Both stages honor the time-up banner. The host
test uses real sprite construction and position and angle math
with simulated drawing, sound and camera output. It passes
under AddressSanitizer and UBSan.

## Cooperative objectives and status displays

Reviewed five stage callbacks and their status displays. The
stealth check handles player defeat first, then victory, then
alert level 8. The escort checks the last point of civilianRoute
with a strict horizontal radius of 45. Enemies targeting the
civilian set the same timer cleared by the enemy master.

Stage 20 (0x9f6e0) remembers the last combined counts of normal kills,
stealth kills, joint stealth kills and sightings. It adds 300, 900 or
2,400 ticks once per changed kill counter. A joint kill increments
both players' counts but only changes the sum once. A new sighting
subtracts 600 and then increments the timer during the upper limit check.

Stage 22 (0x9e9c0) awards 15 points per player for a stealth kill or
joint stealth kill. One shared kill earns 30 points. Normal kills cost
ten. The display and the guest recording use the score clamped at zero.
The verdict uses the original total.
Stage 23 combines both players' counts of item 10051 and tests
for six after handling timeout.

The tests exercise local verdicts and simulated host signals,
including the shared frame recorder, time-up and acknowledgement
paths. They check icon coordinates, colors, scoring thresholds
and the escort boundary. AddressSanitizer and UBSan pass.

## Cooperative guests and paired rounds

The common guest replays recorded totals and acknowledges
the verdict. A time-up signal waits for the banner. Stage 21
runs five rounds, each with a separate character pair. The
host handles placement, restores up to twenty health per player
and resolves both opponents by character. The guest advances
on objective signals. Both fetch the next pair during the fade.
The earlier resource table holds model slots. This table holds
character IDs. Both callers pass the round number as an integer
and the banner saves its low byte.

Ran full local, simulated host and simulated guest victories
and a first-round loss for each. Checked player healing, previous
and new health, enemy removal, control locks, delayed pair loads,
playback, time-up, acknowledgements and result choices. The
session and streaming calls were simulated locally. The host
test passes under AddressSanitizer and UBSan.

## Standby controls, foot ripples and airborne animation

The standby action checks side input even during blending.
Other movement goes through the attack and directional jump
checks. Only players holding B turn the side input into a step.
The independent ripple timers refer to joints 24 and 29 and
test the old frame count. The long idle shares the existing
shift events with playerIdle.

The airborne helper reports animation completion even before
landing. Its caller can therefore switch clips during a fall.
The host test covers speed clamping and acceleration at both
rates, the landing correction, both ripple intervals, suppressed
ripples and conflicting movement and attack inputs. It passes
under AddressSanitizer and UBSan.

## Directional running, backward turns and dodges

The standing and crouching turns share a pair of table pointers
and a turn rate. Releasing Down selects a side step or a stop.
Holding Down without a side direction continues straight back.
Left wins during a backward turn, while a forward run applies
both turn inputs separately. Cancelling the run into a crouch
moves the model by its accumulated offset. Releasing Up instead
adds that offset to this frame's movement.

The four dodges reuse the footstep events of the evasion
action. Model 17 sets the event flag through frame 9. All four
allow standby input from frame 23 and apply the decaying speed
through frame 24. Forward and backward also accept different
queued follow-ups. The movement test checks these boundaries,
the sign of each step, conflicting inputs, the two run exits
and both turn tables. It passes under AddressSanitizer and UBSan.

## Guard turns, movement and aimed arrows

The patrol and alert states use separate clips, step events and
speed fields. Walking moves on its first frame. Characters 46
through 48 have an extra transition to a run while on patrol.
An alert guard can strafe at an 85 degree offset and modify that
speed with either forward or backward input. The forward strike
anchors the model and restores attachment visibility on recovery.

The bow action measurably changes at an absolute height difference
of 200. At smaller differences it targets joint 1 for the initial
shot and aims 80 units above the target origin for up to three
repeat shots. The other branch chooses between three clips and
fires once. The guard test checks both sides of the cutoff, the
repeat limit, the separate variant 100, retreat, strafe, turn and
walk transitions. It passes under AddressSanitizer and UBSan.

## Action 94 and guard blast damage

Action 94 selects one of three defeat sequences. The first
chooses its damage frame and cut joint from the equipped
attachment. The second drops item 3 before applying damage.
The third retires item 9 and triggers a blast when the drop
finishes. All three write damage into the actor's own collision
body and credit the enemy target. The blast clears the owner
assigned during attack setup. The large and small versions
differ in origin, damage and radius.

The host test uses the task scheduler, collision lists, attack
body and drop code. It checks attachment IDs 0 through 25, item
release, both model paths, cut timing, the ten active updates,
unregistration and stage shutdown. Sound, item creation and
damage delivery are observed through test callbacks. The test
passes under AddressSanitizer and UBSan.

## Enemy combo decisions and block rates

Behavior slots 4 and 7 select combo input and blocking. A
contact advances the decision phase before the frame test.
The next hit then has a 90 percent chance of being requested
even if contact ends before the window opens. A miss uses a
separate rate per swing and character. The extra roll at the
button press always succeeds but advances the random sequence.
EM07 compares fractional frames to half the clip length and
EM29 uses the active window and a chosen attack variant.

The guard choices differ even for the same weapon. Attachment
24 leaves the current buttons untouched in EM05 and EM18 but
clears them in EM00. The chain test checks every possible roll
against the hit, miss and block thresholds, remembered contact,
the animation gates, fractional frames and variant selection.
It passes under AddressSanitizer and UBSan.

## Guard strikes and lunge follow-ups

EM03 and EM28 use recent X to queue their second and third
strikes. EM28 has a separate player reader that can choose
clip 120 instead of 118. The second hit moves through frame
16 and decays by a factor of 0.94 on each moving frame.

EM10 and EM23 use a new press of X. Holding Up starts a guard
lunge. For the player, EM23 checks the right trigger and stick
direction, and can also switch into that lunge mid-combo. A
guard finishing clip 118 plays clip 119 first on rolls above
70. The player goes directly to clip 120. The chain test covers
both branches, directional changes, the two slide limits and
the event lists before and after clip transitions. It passes
under AddressSanitizer and UBSan.

## Wall jump, timed charges and EM04 capture

The guard wall jump reuses the forward wall events but exits
to action 18 after its own speed decay. EM02, EM04 and EM23
share clip 141 and have different hit events. EM23 can follow
a confirmed contact after frame 50. Its other slide accepts
action 58 from frames 39 through 50. The charge lasts one second
and applies both movement steps on the transition to clip 128.

EM04 can trigger the large blast on contact, an accumulated
count of blocked frames or a two-second timeout. The timeout
advances one phase further on the same update. The paired grab
halves the protected damage when controlled by a player. A
victim with health at or below one continues the shared clip
even when the holder switches actions.

The chain, blast and paired actor tests cover these cases, both
refresh rates, the cutoffs at frames 153 and 180, item cleanup,
camera reset and knockdown. All three pass under AddressSanitizer
and UBSan.

## EM05 repeating grab and EM06 guard actions

EM05 uses six hit opportunities over three passes through
the hold. Both sides compare the old pass count to two.
Each hit uses the vector from the held actor to the holder
for the cut effect. The victim can advance the shared clip
before landing. The separate sliding attack moves only on
frames 47 through 70.

EM06 serves character types 60, 76, 77 and 78. Their patrol and
alert stances reverse the meaning of the Black button for forward
movement. Attachment 19 skips the usual hide event. Walking and
running retain the remaining speed and braking count when Up is
pressed again. The attack switches to clip 23 on player contact.
The pair and guard tests cover both cancellation paths, each
pass, knockdown, interrupted braking, draw and hide frames,
the special attachment and attack contact. They pass under
AddressSanitizer and UBSan.

## EM08 attacks and paired shots

EM08 repeats the same clip for three swings. The first two
input windows open at frame 21 and close at 27. The spinning
attack refreshes its hit every eight updates. Each refresh
feeds the previous impact time back through the 16-bit field.
The shift in beginAttack uses unsigned arithmetic so the
negative intermediate value wraps as it does on Xbox.

Each volley consists of three bursts of five pairs from
joints 15 and 19. A shot checks the distance it has already
travelled before advancing. This allows 27 steps of 30 at
60 Hz or 23 of 36 at 50 Hz. The task tests cover both rates,
ground and body contacts, split screen, elevation, expiry,
stage shutdown, the full volley and spin, both throws and
the pickup delay. They pass under AddressSanitizer and UBSan.

## EM08 grab, flight and idle

The held actor starts the paired animation immediately when
the holder has already started. Otherwise it waits an update.
The holder applies five points on frames 80, 108 and 120.
Both actors enter knockdown with different turns on release.
The contact tests cover both update orders, the three cuts,
both knockdowns and health display with local and simulated
online players.

Type 100 uses the model 43 input reader on standby and can fire
pairs while airborne. The first use of thrust starts the 400-unit
countdown. Thrust costs two per update and coasting costs one.
Landing interrupts the firing sequence. The player motion tests
exercise the turn limits, separate aim and move directions,
countdown expiry and normal and interrupted bursts. Both suites
pass under AddressSanitizer and UBSan.

## EM09 capture, cloud and trail

Actions 57 and 58 share a rush that can connect within a
vertical gap strictly below 20. The victim uses action 39
and decrements the same timer that the damage handler checks.
Four escape inputs take eight extra ticks off the timer.
With no interruptions the attacker hits at 160, 128, 96,
64, 32 and zero. The contact tests also cover losing the
target action, a killing hit, a blocked path and timeout.

A separate attack moves a damage body through the eight trail
points for 60 updates. The stationary cloud changes its serial
every update while active. Its visual effect lasts 20 ticks
longer than the collision window. The task tests check both
timing modes, trail retraction, normal expiry and shutdown.
Both suites pass under AddressSanitizer and UBSan.

## EM10 slide, rush and homing shot

EM10 and EM23 share the slide for action 59. It moves on
frames 5 through 56, then multiplies the speed by 0.95 after
each movement. EM10's rush starts braking on the same update
as its final full-speed step.

The homing shot takes its position from joint 6. Its launch
delay still permits impacts and accumulates distance with zero
displacement. The transition to steering advances the timer
twice. Pitch and yaw adjustments are capped at 0.08 and 0.05
radians respectively. Natural expiry calls releaseHadou on two
successive updates, while impact calls it once. Stage shutdown
skips that call. The shot tests cover these paths, movement
boundaries and timing at both rates. They pass under
AddressSanitizer and UBSan.

## EM11 melee and aimed shots

Types 48, 51, 65, 75 and 110 share the melee action. A zero
variant picks between one and two attacks. The other variants
enter the shared frame event mapping at clips 117 through 119.
Type 66 fires on frame 30 from joint 10. The normalized target
vector supplies the vertical component only. The shot takes
its horizontal direction from the shooter without normalizing
again. A separate seven-record track controls the close strike.

The shot tests cover the four variants, the optional follow-up,
single and repeating fire, aim at a displaced joint, and impact
at both timing rates. They pass under AddressSanitizer and UBSan.

## EM12 input and movement

Types 10, 67, 68, 69, 70 and 79 share six movement actions.
Patrol walking uses 80 percent of the alert speed and turn rate.
Holding Black converts either turn into a strafe. Up and Down
alter speed along the strafe heading. Releasing the direction
stops the action before its last rotation. The guard tests cover
both stances, movement changes, the two gestures, running attack
interrupts and grab priority under AddressSanitizer and UBSan.

## EM12 leap, bait and escape checks

The type 68 leap is a second copy with a separate jump table.
Both use squared elapsed time and scale time at 50 Hz. Landing
reduces forward speed by 11 percent each update and ends with
a quarter turn. Type 79 eats bait at frames 95 and 175, while
the other types use 20 and 214 for pickup and consumption.

Types 10, 67 and 69 deliver damage via event callbacks. Type
68 checks the holder's frames directly and cuts at joint 4.
Both copies check for escape every second end flag and leave
the flag set on the intervening check. The first roll uses
row one, with thresholds 30, 50, 70 and 90 at zero, five, ten
and twenty presses. Multiple buttons together count once. The
original indexes the seven rows without a bounds check. The
tests exercise the first two rolls and the column boundaries,
both release paths, bait timing and the leap at both rates.
The contact, item and guard suites pass under AddressSanitizer
and UBSan.

## EM15 lunges and EM22 grip

EM15 can approach directly, retreat or step to either side.
The sidestep turns toward the target first. The charge moves
through 30 recovery frames and finishes a quarter turn to the
left. The throw applies 20 damage at frame 132. Its track has
13 sound and voice records followed by four zero bytes before
type 70. The host build supplies a zero record for lookahead.

EM22 uses the held actor's countdown and shot subject. The
uninterrupted hold hits at remaining times 96, 64, 32 and zero.
Four button or stick presses subtract eight extra ticks. With
one press each update after entering the loop, only the hit at
32 remains. The contact tests verify the lunge frame windows,
charge, paired drop, both strikes, both countdown paths,
interruption and launch into the common landing handler under
AddressSanitizer and UBSan.

## EM23 charged shot and EM25 bursts

EM23 type 102 keeps the shot attached to action 57 during its
delay. Changing action cancels it. When released it moves along
the owner's heading and checks collisions until impact or expiry.

EM25 aims at joint 9 from joint 4, including the horizontal
components. A mask of five on the random value selects bursts of
one, two, five or six shots. The delay is paid only once per burst.
The shot tests cover all eight low-bit patterns, both timing modes,
launch, cancellation, impact and natural expiry. AddressSanitizer
and UBSan pass.

## Standing and low pickups and player bait

The selector runs the first step immediately. Standing pickup
collects on animation frame 28. Low pickup tests the old timer
value before advancing, giving two waits of 29 updates. Both
paths mark codes 32 and 47 on the actor. Only the low path
retires all remaining copies of that code.

The player bait action attaches the food at frame 60 and
finishes eating at frame 218. Categories 3000 through 5099 skip
the timed effect. Only a non-player actor can end early with B.
The item suite covers both pickup paths, duplicate and unrelated
items, both effects and the category limits. The tests pass
under AddressSanitizer and UBSan.

## Cutscene props and joint light

The scene and actor scripts index 28 distinct prop lists by
stage and character. Each record holds a task callback, file
index and bank selector. An equipped item inherits the actor's
four nearest lights and ambient index. The two other attached
variants wait for activation, then share the same alternate
callback even though their normal draw modes differ.

Placed props read a slot on the actor or scene manager. They
can disappear and reappear before retirement. The model is
released one update before task destruction. The light uses
joint 5 regardless of the joint field written by the script.

The prop tests run the callbacks from the recovered lists, check
activation, hiding, cancellation, release order and a transformed
light position. Normal, AddressSanitizer and UBSan runs pass.

## Actor playback, speech and camera tracks

The first actor track also owns stage updates, player timers,
view restoration and the checkpoint request. A held scene only
reads a new script on a cut change. Ordinary playback advances
speech and runs the track even on the transition to the end.
A disguise can expire in either path. The actor keeps the last
attachment settings until its usual model returns.

Camera keys store eye and target triples. At 60 Hz the camera
uses each key. At 50 Hz it interpolates between even samples.
Both paths hold the last pair and return one on exhaustion.
Speech records contain an action and the frame and cut of the
next action. At 50 Hz a cue from the skipped frame immediately
before a multiple of six can still play.

Tests cover both camera paths, skipped speech cues, held and
normal cuts, disguise expiry, both action resets, checkpoint
ownership and shutdown. AddressSanitizer and UBSan pass.

## Branch selection and scene images

The two answers, instruction row and cursor are separate
sprites. Up takes priority over down. The navigation sound only
plays on a change and A accepts the new choice immediately.
The selection updates the cut pair and one bit in the current
character's route byte. Bits above seven are truncated.

The scene image commands identify the 24 records once labeled
as lights. Each has color, alpha and a staggered delay. Their
first two words remain unknown. The reset targets the third
word in every record. This accounts for the two layer selectors
immediately following the records. The actual scene lights use
a separate track.

Tests exercise both routes with button and stick input, sound
and fade requests, and the real draw queue. The full-screen
image has the same dimensions at both rates. The Xbox code
still computes a timing value without using it. Normal,
AddressSanitizer and UBSan runs pass.

## Scene command interpreter

The manager reads track zero in 32-bit words. The high byte
chooses the command. Camera and inline caption lengths describe
payload bytes, the light count describes eight-word records
and the image length includes its command. The image records
carry a directory of line offsets. All 12 image commands on
disc use four to eleven text lines. The per-line state tracks
alpha, color and delay.

The interpreter records a branch in the character's progress
when the mission finishes. It distinguishes Rikimaru's stage 4
and 26 clears from Ayame's stage 26 clear. The Japanese caption
test compares a sign-extended byte with 65535. That comparison
cannot succeed and is preserved in the source.

The disc check validates manager payload sizes and runs all
3,768 tracks independently to their declared ends. It observes
14,848 scheduled stops, 3,392 camera tracks and eight credits
requests. The host suite also covers script choices through
mission completion, props, captions, audio commands, queued
music and alternate termination. Sound, lighting, credits
and other external effects use test doubles. Normal,
AddressSanitizer and UBSan runs pass.

## Actor command interpreter

Tracks 1 through 15 control individual actors. Motion starts
relative to the event origin and the previous camera offset.
The exit command distinguishes scene-relative placement,
absolute placement, and restoring the previous pose with the
height recomputed from the floor. Only track 1 can replace
equipment. Each replacement removes the corresponding item.

The lighting command supplies four packed 16-bit indices plus
ambient. All five parameters are 16-bit in the shared setter.
A speech record leaves a final word with a high byte of zero
or 255. The switch ignores it, then continues to the next
command. Treating an all-ones word as an end marker would
stop 1,279 tracks early.

The disc test runs all 56,520 actor tracks through 61,840
schedule changes. It checks 5,739 motion starts, 1,531 speech
blocks, 681 attached and 480 placed props and 392 stage effect
calls. The host substitutes recording functions for the tasks,
model, sound and stage effects. Focused tests cover the exit
variants, all seven equipment switch slots, lighting, speech,
prop allocation failure and the second stop opcode. Normal,
AddressSanitizer and UBSan runs pass.

## Resource pool and file queue lifetimes

The startup entries call the pool and queue constructors and
register their destructors. The pool frees its three arrays
only when it owns them. The file queue always calls shutdown,
signaling the worker and waiting for exit before closing the
thread and event handles.

The file queue test steps the actual worker with simulated file
and synchronization calls. It checks a one-sector short read,
a successful retry from the original offset, release of pending
memory on shutdown and reuse of the external arena. Normal,
AddressSanitizer and UBSan runs pass. The test does not exercise
races between live Xbox threads.

## Lobby and graphics initialization

Value initialization of two session users emits the local
zeroed copy and three global stores in each startup function.
The graphics startup calls shared math constructors through
declarations. Only game storage, startup helpers and their
table slots are recovered. The sky uses two arrays of three
matrices, and the effect view uses six individual matrices.

Only startup references three additional addresses directly.
The identity is explicit. A matrix and a vector are inferred
from the two adjacent extents and the folded default constructor.
Their original names and use are unknown.

## Local mute lists and polling

The game tracks a separate list for each port and polls the shared
service after those lists. A completed or failed enumeration releases
its task. The list stays allocated until shutdown. Only shutdown with a
pending task clears the count. The callers use the low two guest bits
alongside the full user ID and only remove a known entry.

The fixture uses simulated service results for pending, failed and
completed tasks. It checks duplicate suppression, eviction of 25 entries
from a full list of 250, overlapping moves, isolation between controllers
and final shutdown. Normal, AddressSanitizer and UBSan runs pass. The
external service names describe their inferred roles.

## Voice registration and routing

Registration allocates 60 bytes per remote talker using the first
configuration count. Both counts are one in the lobby. The fixture
uses different counts to check the distinction. The call on leaving
a lobby walks the remote users and unregisters each one, which
corrects the earlier recording-related name.

A speaker route silences that port's headset and competes for one
shared output, where a smaller unsigned priority wins. The two
per-port suppression flags are distinct. Only the first has an
identified setter. The second is named for its effect on playback.
The mode pointers, engine calls and SDK forwarding inlines stay
external. Names for those calls describe their observed use.

Normal, AddressSanitizer and UBSan tests run with a simulated engine.
They cover creation failure, guest identity, duplicates, registration
errors, mute and headset changes, speaker priority and teardown.

## Framework calls and font lifetimes

The last 43 candidates have the structure of common Xbox framework
helpers. Their code sits together between the sound module and the
first XTL entry. The endpoint methods use network byte order. The
socket methods forward to XNET, including three calls to select.
Timers use the same performance counter as the base application.
Device enumeration, hotplug and polling use XPP and share four
22-byte pad states and four 220-byte controller records. The graphics
helpers set general material and light defaults. The adjacent vector
division and device creation functions behave like the other library
inlines.

The base application creates devices and drives the virtual initialize,
update and render callbacks. Its data consists of a four-slot default
vtable, frame-rate format and counters, application and device pointers
and pad state. The derived game callbacks, the dashboard and error
handlers, and the global pointer used by the error handler have source.
The common loop, input handling and utility classes remain external.
These boundaries are inferred from behavior and linkage. No SDK
objects were available for an independent signature comparison.
Changes local to Microsoft's framework code could therefore be missed.

Only initialization and finalization refer to the two font objects.
Their 156-byte extent follows from the last field at offset 152.
The member at offset 124 calls the packed resource helpers. The
font and resource implementations stay external. The name and
purpose of each unused instance are unknown.

The call audit checks all 153 platform exclusions for direct calls
into game functions, virtual callbacks and static dependencies.
The two vector and matrix helpers calling the shared return-this
body at 0x301f00 are the only direct references to a game-owned
function. That body also serves as several empty constructors.
The 244 compiler library exclusions have separate VC7.1 probes.

## Actor action and behavior tables

The 113 populated directory entries refer to 78 action tables and
62 behavior tables. Each holds 105 or ten function pointers respectively.
Repeated spans have slot comments so the numeric indices used by
setActorAction and setActorBehavior can be looked up directly.
Names identify the first directory slot using the table and its
appearance folder where known. Multiple slots can reuse a table.

All 456 distinct callback targets lead to reviewed functions. The
idle slots use the Actor signature at the same folded address as
emptyTask. The three player tables reference the joint-action
template instantiations directly. A separate ten-slot table follows
the BS02 actions and repeats the BS20 behavior pointers. Its use is
unknown and no directory entry selects it.

## Actor voice variants and frame cues

playActorVoice indexes consecutive groups of four sound IDs.
The 37 short lists have 21 groups and the 22 extended lists have 28.
The silent value is 0xffff. The directory, including the three leads,
uses 49 different tables of event pointers. Most have 18 slots. The
civilian tables have eight usable slots and BS08 reads slot 18 for
animation 189.

All 366 distinct non-null sequence addresses resolve to named data.
Three are interior pointers, including BS11 slot 16, which starts ten
records into slot 14. The frame drops from 157 to 70 there. The order
is preserved. The directory's Rikimaru run cues are separate from
the directly selected sequence in player_motion.cpp. The names of
19 additional complete sequences outside the directory describe their
contents or placement. Their intended use is unknown.

## Actor records and directory

The 114-element actorTypes array ends in a null pointer. It selects
105 distinct records. Two more complete records between lead player
profiles use IDs 83 and 84 with Rikimaru and Ayame models, different
from the entries selected by those directory indices. Their role is
unknown. Every record uses named voice, blend, action, behavior,
animation and frame-event tables.

Angles are expressed in degrees. Rounding both inputs to single
precision before the conversion, then keeping the product wide until
the division, reproduces all turn rates and view angles. Several
records share a character ID or appearance while varying health,
movement or a single table. The test walks all six pointers in each
104-byte record and checks the two records outside the directory.

## Shared session and stage state

The host and guest addresses, connection flags, mission and layout
indices, fog settings, fade alpha and frame number are shared globals.
Their sizes follow the existing declarations and neighboring fields.
The sky bounds at 0x8d0d60 and previous request list at 0x1bcfed0
are inferred to occupy two vectors and 100 request pairs. The sky
mask ignores its argument and model release bypasses the scan, so
the storage extents are stronger evidence than the intended counts.

## Archive page directories and warning image

The legacy loading records beside the model request tables still
name six ST10 through ST15 files. The versus and co-op sizes,
paths and page lists are shared or equal. No live Xbox reader was
found for these directories. Their labels follow the adjacent
lists and original paths. Each language has a base loading page,
six additional pages and three sets of ten. Distinct ranges fill the
declared length exactly. The mission page lengths round up to the
declared size in 2048-byte sectors.

Each narration directory selects 25 of 33 slots. Two other tables
on either side of those directories span a continuous 0x1c3ed0 bytes
when sorted by offset. Their file is unidentified.

The build regenerates the 128-byte DDS header for the embedded
warning texture from dimensions, format and block geometry. Its
131,072 compressed image bytes come from the original executable.
The linker checks their hash and compares the whole texture.
These bytes are reported separately from source data.

## Scene geometry and shared names

Three directories after the event tables contain six scene pointers
and a stage geometry pointer per slot. Their order is inferred from
stage and scene counts. The structures that follow refer to the
stage 3 binding shifts. Two zero-count groups are in BSS. Two more
groups contain area 12 and have no directory reference. Ayame's
stage 7 group and Tesshu's stage 4 group retain nonzero entries past
the count. No live consumer of the directories has been identified.

The camera and selection poses, frame and scene lists, pause input
and artwork, and mission unlock table and code now have distinct
global names. The compiler embeds types in the original symbol format,
so a separate test checks the source identifiers.

## Developer menus and memory card art

The seven debug pages contain 102 rows in all, including eight
headings. The directory counts omit each heading. The character page points at
player one's column. Player two repeats all 23 choices 270 pixels
to the right. Spaces before the NULs are part of the captions.

The six MEMCARD directories are stored inline, each with nine entries.
The first page in the directory need not be first in the archive.
All 39 sprite layouts use page numbers in range. The three references
to TENCHU3.ICO and the adjacent light settings appear to be icon data.
These records come from the Xbox executable. Neither directory has a
known retail caller.

## Additional poses and presentation tables

A third set of 31 joint offsets follows the player and enemy bind
poses. The adjacent pairs number each joint and connect all 30 children
to joint 0. There is no known reference identifying the model. The
words between poses and the ranges beside draw priorities are named
by location. Their uses and the division into two groups of twenty
squared distances are inferred.

The jump profiles before Tesshu's actor record are byte-identical
to the common player profiles. Three additional lists after Ayame's
attack windows end with frame 255.

Four five-entry presets precede the stock defaults. Their pointer
table fixes the stride. The option meanings, the role of the adjacent
shorts and tile positions, and the association of the unreferenced
art with specific screens are provisional. The three compressed pages
form one contiguous group in the order 0, 2, 1.

## Additional effect and stage data

The two fixed warp tables each have room for three groups of eight
points when including the zero tails. Group selection in fixed_warp.inl
only uses the first group for BS00 and the first two for BS06. The
effect ring has 32 distinct points and a closing vertex. The nine V
coordinates following symbolV are the lower edges computed by the
draw code. Placement names for the other unreferenced vectors, cloth
parameters and effect sites follow adjacent objects and are tentative.

Several unused tables have equivalents in code. The transom offset,
the fence file numbers, and the 22 choices of hanging models agree
with the corresponding stage callbacks. The stage 1 raised areas
repeat five stage 0 records. The layout between stages 17 and 26
has three pointers to one mesh and one slot with no known stage
index. Stage 29 stores the same three area blocks as stage 30 but
counts only two. The stage 30 shifts retain the sizes of the first
two meshes and one of the two remaining meshes, in opposite order.

## Exception table boundaries

The cleanup handlers for ModelPool, AudioMixer bank and scene creation,
the two SoundEffect constructors and MixerThread each have two
associated tables. Only one table in each pair is referenced from the
folded handler. Each pair emits identical bytes when linked at the
same base. At the two retail addresses the pointer to the table itself
changes. The link map now assigns both addresses for all four pairs.

## Alternate scenes and retained state

The Xbox event path formats CSBIN names. Of 579 EVDv files, the
mission tables select 356. The 23 remaining CSBIN files and 200
CSJBIN files contain another 2,280 cuts. Their record boundaries
and track lengths can be checked without assigning live prop tables
or changing the game. The three CSJBIN Japanese caption files fit
all 30 distinct Japanese ranges, with 82 groups and 1,090 strings.
The CSBIN files requested by the loader fit only one of those ranges.

Two Ayame files outside the live tables, C0AS3D2 in CSBIN and C0AS4D2
in CSJBIN, use 0x99 instead of 0x98 for the frame stops. In all 18 cuts,
the first delay gives the first stop and each subsequent delay advances
by its value plus one. Unused actor tracks consist of a single delay
one frame longer than the cut and FF padding. The field once called
captionIndex is therefore named relativeDelay in both interpreters.
The retail code stores this field and returns without updating
nextCommand. The host tests check that behavior.

The draw commands keep two reserved state words which submission
copies and flush ignores. Two unused buffer pointers in Tesshu's
ending are passed to release. The enemy countdown at 0x530 is reset
and decremented but has no identified positive assignment. The names
record those operations without assuming the removed features.
