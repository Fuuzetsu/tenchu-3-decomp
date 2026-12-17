# Changelog

## Unreleased

Initial public source preparation for *Tenchu: Return from Darkness* on Xbox.

* Recovered and reviewed all 5,899 identified game functions, their
  associated data and nine NV2A vertex programs. The [source review](docs/HUMANISATION.md)
  records the evidence behind the names and types.
* Reconstructed the retail executable byte for byte with the original
  container, platform and library portions and compressed warning texture
  from a local game copy. See [coverage](docs/BOUNDARIES.md) for details.
* Added a pinned Linux build, a source check that needs no retail files,
  host tests, disc checks and an objdiff v2 progress report.
* Added a read-only CI workflow, checks for private files and a repeatable
  [source packaging process](CONTRIBUTING.md#checking-a-release).
