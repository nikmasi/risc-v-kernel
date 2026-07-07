//
// Created by os on 8/6/23.
//

#ifndef MEM_ALLOCATOR_H
#define MEM_ALLOCATOR_H

#include "../lib/hw.h"

// every block on head (free and not free) have this block header at beggining
struct BlockHeader
{
    size_t numOfBlocks;
    bool isFree;
};

// when block is free, his user space wrate in this node
struct FreeNode
{
    FreeNode* next;
};


class _memAllocator
{
public:
    static _memAllocator& getInstance();

    _memAllocator(const _memAllocator&) = delete;
    _memAllocator& operator=(const _memAllocator&) = delete;

    void* _mem_alloc(size_t numOfBlocks);
    int _mem_free(void* address);

    static constexpr uint64 sizeOfHeader = sizeof(BlockHeader);
private:
    _memAllocator()= default;;

    FreeNode* freeHead = nullptr;
    static bool isMade;
};

#endif //MEM_ALLOCATOR_H