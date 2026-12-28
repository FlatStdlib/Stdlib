#include <fsl.h>
public fn grow_heap();

typedef struct
{
    heap_t block;
    u64 size;
} mmap_t;

mmap_t MMAPS[10];
int MMAPC = 0;

public fn _grow_heap(int next_size)
{
    if(MMAPC == 10) fsl_panic("Cannot grow anymore!");
    MMAPS[MMAPC++] = (mmap_t){
        _HEAP_, _HEAP_PAGE_
    };

    _HEAP_ = NULL;
    _HEAP_PAGE_ = !next_size ? _HEAP_PAGE_ * 2 : next_size;

    init_mem();
}

int entry()
{
    printi(_HEAP_PAGE_), println(NULL);
    ptr p = allocate(0, _HEAP_PAGE_ / 2);
    if(!p)
        fsl_panic("fk 1")

    mem_cpy(p, "SKID", 4);
    println(p);
    string v = allocate(0, _HEAP_PAGE_ / 2);
    if(!v) {
        println("fk 2");
        // _grow_heap(0);
        grow_heap();
        v = allocate(0, _HEAP_PAGE_ / 2);
        printi(_HEAP_PAGE_), println(NULL);
    }

    mem_cpy(v, "dick", 4);
    println(v);
    println(p);

    return 0;
}