# Recovery log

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
