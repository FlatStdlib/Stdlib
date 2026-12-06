#define _FSL_EXPORTS_H
#include <fsl.h>

typedef int (*int_ret)(char *buff, int sz);
typedef void (*fn_ret)(char *q);

lib_t fncs[] = {
    &(_exported_lib){"_print_", NULL },
    &(_exported_lib){"get_stdin", NULL },
    NULL
};

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fn;
    lib_t lib = open_lib("libtest", "lib.fsl");

    for(int i = 0; i < 2; i++)
    {
        if(lib->ctx(fncs[i]->name, (void **)&fncs[i]->ctx) == 69)
            _printf("Unable to read %s\n", fncs[i]->name);
    }

    char LULZ[255];
    int bytes = ((int_ret)fncs[1]->ctx)(LULZ, 255);
    if(bytes <= 2) {
        fsl_warning("Failed");
        mem_cpy(LULZ, "[ x ]\n", 6);
    }

    ((fn_ret)fncs[0]->ctx)("Stdin: ");
    ((fn_ret)fncs[0]->ctx)(LULZ);
}