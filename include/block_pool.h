#pragma once

class BlockPool {
public:
    void allocate(void **handle, unsigned size);
    void release(void **handle);
};

extern BlockPool resourcePool;
