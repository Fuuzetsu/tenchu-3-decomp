#pragma once

// Put each definition in a distinct COFF contribution so that its size,
// relocations and original address can be checked independently. The linker
// still rejects duplicate definitions in the source map.
#define DATA_SECTION __declspec(selectany)
