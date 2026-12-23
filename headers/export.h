#pragma once

#ifndef EXPORT_H
#define EXPORT_H

/* LIBS THAT NEEDS SYMBOLS EXPORTED, USES THIS FILE */
typedef struct
{
    const char *name;
    void *function;
} export_t;

#define EXPORT_FNC(x) \
    {#x, (void *)x}

#define EXPORT_TABLE(...) \
    int find_fnc(char *find, void **handle, int get_arr) \
    { \
        static export_t FNCS[] = {__VA_ARGS__, {0, 0}}; \
        for(export_t *fnc = FNCS; fnc->name; fnc++) \
        { \
            if(str_cmp((string)fnc->name, find)) \
            { \
                if(get_arr) { *handle = (void *)&FNCS[0]; } else { *handle = fnc->function; } \
                return 1; \
            } \
        } \
        return 69; \
    }

#endif
