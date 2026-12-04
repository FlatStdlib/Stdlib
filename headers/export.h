typedef struct
{
    const char *name;
    void *function;
} export_t;

#define EXPORT_FNC(x) \
    {#x, (void *)x}

#define EXPORT_TABLE(...) \
    export_t FNCS[] = {__VA_ARGS__, {0, 0}}

#define TOTAL_FNCS sizeof(FNCS) / sizeof(export_t)
