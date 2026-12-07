// gcc fsl_lib_export.c -o lib.fsl -nostdlib -nostdinc -lfsl -I /usr/include -Wl,-e,find_fnc
#define _FSL_EXPORTS_H
#include <fsl.h>

typedef int (*int_ret)(string buff, int sz);
typedef void (*_fn)(string q);

lib_t fncs[] = {
    &(_exported_lib){"_print_", NULL },
    &(_exported_lib){"get_stdin", NULL },
    &(_exported_lib){"print_ln", NULL },
    NULL
};

#define _print_(x) \
    ((_fn)fncs[0]->ctx)(x)

#define get_stdin(x, y) \
    ((int_ret)fncs[1]->ctx)(x, y)

#define print_ln(x) \
    ((_fn)fncs[2]->ctx)(x)

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fn;
    lib_t lib = open_lib("libtest", "lib.fsl");

    for(int i = 0; i < 3; i++)
    {
        if(lib->ctx(fncs[i]->name, (void **)&fncs[i]->ctx) == 69)
            _printf("Unable to read %s\n", fncs[i]->name);
    }

    char LULZ[255];
    int bytes = get_stdin(LULZ, 255);
    if(bytes <= 2) {
        fsl_warning("Failed");
        mem_cpy(LULZ, "[ x ]\n", 6);
    }

    _print_("Stdin: ");
    _print_(LULZ);
}