
#include "../h/_memAllocator.hpp"

bool _memAllocator::isMade = false;

_memAllocator& _memAllocator::getInstance() {
    static _memAllocator instance;
    if(!_memAllocator::isMade) {
        size_t totalMemory = (size_t)HEAP_END_ADDR - (size_t)HEAP_START_ADDR + 1;

        // init header at the beggining heap
        BlockHeader* initialBlock = (BlockHeader*)HEAP_START_ADDR;
        initialBlock->numOfBlocks = totalMemory / MEM_BLOCK_SIZE;
        initialBlock->isFree = true;

        // at the free space (after header) we make FreeNode
        instance.freeHead = (FreeNode*)((char*)initialBlock + _memAllocator::sizeOfHeader);
        instance.freeHead->next = nullptr;

        _memAllocator::isMade = true;
    }
    return instance;
}

void* _memAllocator::_mem_alloc(size_t numOfBlocks) {
    FreeNode* curr = freeHead;
    FreeNode* prev = nullptr;

    while (curr) {
        BlockHeader* header = (BlockHeader*)((char*)curr - sizeOfHeader);

        if (header->numOfBlocks >= numOfBlocks) {
            if (header->numOfBlocks > numOfBlocks) {
                header->numOfBlocks -= numOfBlocks;

                BlockHeader* allocatedHeader = (BlockHeader*)((char*)header + header->numOfBlocks * MEM_BLOCK_SIZE);
                allocatedHeader->numOfBlocks = numOfBlocks;
                allocatedHeader->isFree = false;

                return (char*)allocatedHeader + sizeOfHeader;
            } else {
                header->isFree = false;
                if (prev) prev->next = curr->next;
                else freeHead = curr->next;

                return curr;
            }
        }
        prev = curr;
        curr = curr->next;
    }
    return nullptr;
}

int _memAllocator::_mem_free(void* address) {
    if (!address) return -1;

    BlockHeader* headerToFree = (BlockHeader*)((char*)address - sizeOfHeader);
    headerToFree->isFree = true;

    FreeNode* newNode = (FreeNode*)address;

    if (!freeHead || newNode < freeHead) {
        newNode->next = freeHead;
        freeHead = newNode;
    } else {
        FreeNode* curr = freeHead;
        while (curr->next && curr->next < newNode) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }

    FreeNode* curr = freeHead;
    while (curr && curr->next) {
        BlockHeader* currHeader = (BlockHeader*)((char*)curr - sizeOfHeader);
        BlockHeader* nextHeader = (BlockHeader*)((char*)curr->next - sizeOfHeader);

        if ((char*)currHeader + (currHeader->numOfBlocks * MEM_BLOCK_SIZE) == (char*)nextHeader) {
            currHeader->numOfBlocks += nextHeader->numOfBlocks;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }

    return 0;
}