#include <fsl.h>

#define VARIADIC_FNC __attribute__(("implicit-int"))
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-int"
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"

u64 VARIADIC;
#define _VARIADIC_ VARIADIC

// Backticking for _VARIADIC_
ptr get_next_variadic(ptr a, int pos) { 
    string end = a;
    int i = 0, backticking = 0;
    for(; ; i++, end--) {
        if(*end == 0 && *(end - 1) == 0)
            break;

        if((*end == '\0' || *end == 0) && backticking == pos)
            return end + 1;

        if(*end == '\0')
            backticking++;
    }
         
    return NULL; 
}


// Frontticking for _VARIADIC_ARG_
ptr _get_next_variadic(ptr a, int pos) { 
    string end = a;
    int i = 0, backticking = 0;
    for(; ; i++, end++) {
        if(*end == 0 && *(end - 1) == 0)
            break;

        if((*end == '\0' || *end == 0) && backticking == pos)
            return end + 1;

        if(*end == '\0')
            backticking++;
    }
         
    return NULL; 
}
#pragma GCC diagnostic pop

fn ver(_VARIADIC_)
{
    string p; int i = 0, MAX = 0;

    char c = ((string)_VARIADIC_)[0];
    if (c >= '0' && c <= '9')
        MAX = c - '0';

    /* Variadic Argument Iteration */
    for(i = 1; p = (string)get_next_variadic((ptr)_VARIADIC_, i++);)
    {
        if(i == MAX) { break; }
        println(p);
    }

    /* Index Test */
    if(MAX == 6) {
        print("> Arg: 2 | ");
        string v = get_next_variadic((ptr)_VARIADIC_, 2);
        println(v);
        // printi(v - 4), println(NULL);
    }
}

/*
    Using no argument limit by declaring no argument, If an argument is declared, 
    the passed amount of argument is compared to function argument count during 
    comp-time 
*/
void _test();

int entry()
{
    ver("6", "FAG", "lol", "fuck", "nigger", 12);

    int i = 0;
    ver("4", "GODDAMIT", "NIGGA");


    _test((long)"3rd time", "test", "VARADIC");
    return 0;
}

#define _VARIADIC_TYPE_ u64
#define _VARIADIC_ARGS_ N

/* Adding this to a function would be like adding '...' */
#define _VARIADIC_ARG_ \
    _VARIADIC_TYPE_ _VARIADIC_ARGS_\

void _test(_VARIADIC_ARG_) {
    string v = _get_next_variadic((ptr)_VARIADIC_ARGS_, 1);
    print_em(
        "% ", (string)_VARIADIC_ARGS_, _NL_,
        "% ", (string)_VARIADIC_ARGS_ + 9, _NL_,
        "% Arg: 2 | ", v, _NL_
    );
}