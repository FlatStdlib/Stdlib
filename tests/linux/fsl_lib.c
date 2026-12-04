#define _FSL_EXPORTS_H
#include <fsl.h>

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fn;
    lib_t lib = open_lib("libtest", "a.out");

    int ret = ((int (*)(string, void **))lib->ctx)("_print", &fn);
    if(!fn)
        fsl_warning("Unable to find function");

    void (*fnc)(char *) = fn;
    print("Return Value: "), printi(ret), println(NULL);
    fnc("TEST\n");
}