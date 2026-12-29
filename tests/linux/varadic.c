#include <fsl.h>

#define VARIADIC_FNC __attribute__(("implicit-int"))
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-int"
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"

u64 VARIADIC;
#define _VARIADIC_ VARIADIC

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
        string v = get_next_variadic((ptr)_VARIADIC_, 3);
        println(v);
    }
}

int entry()
{
    ver("6", "FAG", "lol", "fuck", "nigger", 12);

    int i = 0;
    ver("4", "GODDAMIT", "NIGGA");
    return 0;
}
