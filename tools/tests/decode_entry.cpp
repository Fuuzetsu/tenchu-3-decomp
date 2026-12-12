// Host-only harness for the two pure archive routines. The linker drops
// the unused wrapper which calls the game's allocator.
#include "archive.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char **argv)
{
    if (argc != 3)
        return 1;
    unsigned packed = std::atoi(argv[1]);
    unsigned size = std::atoi(argv[2]);
    std::vector<unsigned char> input(packed), output(size);
    if (std::fread(input.data(), 1, packed, stdin) != packed)
        return 2;

    ArchiveDecoder decoder = {};
    initDecoder(&decoder, input.data(), packed);
    if (!decodeEntry(&decoder, output.data()))
        return 3;
    return std::fwrite(output.data(), 1, size, stdout) == size ? 0 : 4;
}
