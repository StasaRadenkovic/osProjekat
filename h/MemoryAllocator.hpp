#ifndef PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP
#define PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP

#include "../lib/hw.h"

class MemoryAllocator{
public:
    MemoryAllocator();

    static MemoryAllocator* getInstance();

    void* memAlloc (size_t size);

    int memFree (void*);

    size_t memGetFreeSpace();

    size_t memGetLargestFreeBlock();

    struct BlockDesc{
        size_t size;
        BlockDesc* next;
    };

    static void init();
private:
    BlockDesc *freeHead;


    //void tryToJoin(FreeMemory* prev, FreeMemory* curr);
};

#endif //PROJECT_BASE_V1_1_MEMORYALLOCATOR_HPP
