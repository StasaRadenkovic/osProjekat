#include "../h/MemoryAllocator.hpp"

MemoryAllocator* MemoryAllocator::getInstance() {
    static MemoryAllocator instance;
    return &instance;
}

MemoryAllocator::MemoryAllocator(){
    freeHead = (BlockDesc *) HEAP_START_ADDR;
    freeHead->next = nullptr;
    freeHead->size = ((size_t)(HEAP_END_ADDR) - (size_t)(HEAP_START_ADDR) - sizeof(BlockDesc));
}

void* MemoryAllocator::memAlloc(size_t size){
    if(!freeHead) return nullptr;
    //int blocks = (int) ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    size *= MEM_BLOCK_SIZE;
    char* addr = nullptr;

    BlockDesc *tmp= freeHead, *prev = nullptr;
    while(tmp){
        if(tmp->size >= size+ sizeof(BlockDesc)){
            if(tmp->size - size >= sizeof(BlockDesc)+sizeof(BlockDesc)){
                BlockDesc* newFreeBlock = (BlockDesc*)((char*)tmp + sizeof(BlockDesc) + size);
                newFreeBlock->next = tmp->next;
                newFreeBlock->size = tmp->size - size - sizeof(BlockDesc);
                if(prev) prev->next = newFreeBlock;
                else freeHead = newFreeBlock;
            }
            else{
                if(prev) prev->next = tmp->next;
                else freeHead = tmp->next;
            }
            addr = (char*)tmp + sizeof(BlockDesc);// alocira se prostor za BlockDesc pa onda zeljeni podatak, pa se vraca samo podatak bez desc
            tmp->size = size; // pamti se da je sacuvana size u blokovima sa headerom
            return addr;
        }
        prev = tmp;
        tmp= tmp->next;
    }
    return nullptr;
}
int MemoryAllocator::memFree (void* addr){
    if(!addr) return 0;

    BlockDesc* memDesc = (BlockDesc*)((char*)addr - sizeof(BlockDesc));
    size_t memSize = memDesc->size;

    if ((size_t)memDesc < (size_t)HEAP_START_ADDR || (size_t)memDesc >= (size_t)HEAP_END_ADDR)
        return 0;

    BlockDesc *tmp= freeHead, *prev = nullptr;

    if(!tmp){
        freeHead = memDesc;
        freeHead->next = nullptr;
        return 1;
    }
/*
    while(tmp && (char*)tmp + sizeof(BlockDesc) + tmp->size) <= memDesc){
        if((char*)tmp + sizeof(BlockDesc) + tmp->size == memDesc){//ako se lepi pred
            tmp->size += memSize + sizeof(BlockDesc);
            ind =true;
            memDesc = tmp;
        }
        prev = tmp;
        tmp= tmp->next;
    }

    if(tmp && addrAfter == tmp){//ako se lepi iza
        if(prev){
            if(prev == memDesc){
                prev->size += tmp->size + sizeof(BlockDesc);
                prev->next = tmp->next;
            }
            else {
                prev->next = memDesc;
                memDesc->size = memSize + tmp->size + sizeof(BlockDesc);
                memDesc->next = tmp->next;
            }
        }
        else {
            freeHead = memDesc;
            freeHead->size = memSize + tmp->size + sizeof(BlockDesc);
            freeHead->next = tmp->next;
        }
        ind = true;
    }

    if(ind == false) //ako nema free blokova koji se lepe na nas objekat pravi se novi freeBlok
    {
        if(prev) prev->next = memDesc;
        else freeHead = memDesc;
        memDesc->next = tmp;
    }*/
    while (tmp && tmp < memDesc) {
        prev = tmp;
        tmp = tmp->next;
    }

    // pokušaj da spojiš s prethodnim
    bool mergedPrev = false;
    if (prev) {
        char* prevEnd = (char*)prev + sizeof(BlockDesc) + prev->size;
        if (prevEnd == (char*)memDesc) {
            prev->size += sizeof(BlockDesc) + memSize;
            memDesc = prev;
            mergedPrev = true;
        }
    }

    // pokušaj da spojiš sa sledećim
    if (tmp) {
        char* tmpAddr = (char*)tmp;
        if ((char*)memDesc + sizeof(BlockDesc) + memDesc->size == tmpAddr) {
            memDesc->size += sizeof(BlockDesc) + tmp->size;
            memDesc->next = tmp->next;
        } else {
            memDesc->next = tmp;
        }
    } else {
        memDesc->next = nullptr;
    }

    if (!mergedPrev) {
        if (prev) prev->next = memDesc;
        else freeHead = memDesc;
    }
    return 1;
}
size_t MemoryAllocator::memGetFreeSpace(){
    if(!freeHead) return 0;

    BlockDesc *tmp= freeHead;
    size_t res=0;

    while(tmp){
        res+=tmp->size;
        tmp=tmp->next;
    }

    return res;
}
size_t MemoryAllocator::memGetLargestFreeBlock(){
    if(!freeHead) return 0;

    BlockDesc *tmp= freeHead;
    size_t res=0;

    while(tmp){
        if(tmp->size > res) res = tmp->size;
        tmp=tmp->next;
    }

    return res;
}

void MemoryAllocator::init() {

}