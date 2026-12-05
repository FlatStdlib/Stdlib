#define _FSL_EXPORTS_H
#include <fsl.h>

/* Function Declarations */
void (*_print_)(char *q);
int (*get_stdin)(char *buff, int sz);

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fn;
    lib_t lib = open_lib("libtest", "lib.fsl");

    int ret = lib->ctx("_print_", &fn);
    if(!fn)
        fsl_warning("Unable to find function");

    _printf("Return Value: %d\n", &ret);
    _print_ = fn;

    
    ret = lib->ctx("get_stdin", &fn);
    if(!fn)
        fsl_warning("Unable to find function");

    _printf("Return Value: %d\n", &ret);
    get_stdin = fn;


    char LULZ[255];
    int bytes = get_stdin(LULZ, 255);
    _print_("Stdin: ");
    _print_(LULZ);
}