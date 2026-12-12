# Source review

Matching addresses are in [the link map](../config/symbols.txt). The review
below distinguishes the compiler's static initialization code from game methods.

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
  The 48- and 64-byte deferred packet copies include trailing fields whose
  meaning remains unknown. The no-op state methods retain their argument
  widths and original calls. Several callers of 0x2aa5d0 use a one-word
  bit reinterpretation instead of the two-word packet interface. This
  may be linker folding. Count the shared code once.
* The shift by 32 in the blend decoder is specific to the pinned compiler
  and target. Its result is unused. These sources target the original x86
  behavior and make no portability guarantee.

## Screen effects and stage setup

Reviewed 13 functions at 0x98240, 0x27bb30 and 0x2b17c0 through 0x2b2693.

* The stage selector is used both with the current stage word at 0x18e412c
  and with special presets. It contains 25 distinct branch destinations
  and 251 one-byte selectors. Presets 26 and 151 share the same path.
  The original values for two unclassified stage settings are retained.
  The squared distance limit is copied into per-view state at 0x9c52c
  and 0x9c9a9. The two infrequently written effect parameters at 0x8e3d94
  and 0x8e3da4 have no identified direct consumer.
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
