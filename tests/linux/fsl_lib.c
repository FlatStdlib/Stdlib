#define _FSL_EXPORTS_H
#include <fsl.h>

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fnc;
    lib_t lib = open_lib("libtest", "a.out");

    int ret = ((int (*)(string, void **))lib->ctx)("print", &fnc);
    print("Return Value: "), printi(ret), println(NULL);
    
    ((void *(*)(char *))fnc)("TEST\n");
}