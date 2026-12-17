# Project status

The Xbox inventory has 6,405 function starts. All 5,899 identified game
functions have matching, reviewed C++ source. Another 109 functions come
from the compiler and 397 are classified as libraries or shared framework
code. Every surveyed start is accounted for.

The [verification guide](docs/VERIFICATION.md) explains how to reproduce
the comparisons. The [source review](docs/HUMANISATION.md) records how
the code was interpreted. The [boundary breakdown](docs/BOUNDARIES.md)
accounts for preserved code, data and gaps.

## Open questions

* Some field names and types are inferred from a single use or an
  initializer. A second caller, asset reference or runtime observation
  could clarify these. See the [actor directory](docs/HUMANISATION.md#actor-records-and-directory)
  for examples.
* The [43 framework candidates](docs/HUMANISATION.md#framework-calls-and-font-lifetimes)
  are classified by behavior and linkage. Local changes to those helpers
  may be indistinguishable from the original framework.
* The original types and boundaries of [unreferenced storage](docs/BOUNDARIES.md#storage-and-aliases)
  remain unknown. These gaps receive no source credit.
* Host tests simulate platform services. Xbox hardware and Xbox Live
  behavior remain untested.

## Recovery history

The earlier research journal contains intermediate counts and hypotheses.
In a Git checkout, read it at the end of the reconstruction with
`git show 7318007:PLAN.md`. The current [inventory](config/functions.txt),
[review ranges](config/review.txt) and [link map](config/symbols.txt)
are the inputs to the [progress report](tools/progress.py).
