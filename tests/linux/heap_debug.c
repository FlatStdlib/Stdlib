#include <fsl.h>

__meta__ *CHUNKS[1024];
int len = 0;

int entry(int argc, string argv[])
{
    toggle_debug_mode();
    string n = str_dup("niggers");
    string dck = str_dup("dick");

    pfree(dck, 1);
    toggle_debug_mode();
    for(int i = 0; i < _HEAP_PAGE_; i++)
    {
        if(((string)_HEAP_)[i] == 0x7C)
        {
            ptr chunk = _HEAP_ + (i + sizeof(int));
            __meta__ *info = __get_meta__(chunk);

            if(info->id != 0x7C) continue;
            CHUNKS[len++] = info;
        }
    }

    if(len > argc + 1)
    {
        println("\x1b[31m[ + ]\x1b[39m You have leaks!\nChunks Allocated:");
        for(int i = 0; i < len; i++)
        {
            ptr chk = ((char *)CHUNKS[i]) + sizeof(__meta__);
            string n = i < argc + 1 ? "DEFAULT" : "LEAK";
            
            char ptr[150];
            ptr_to_str(CHUNKS[i], ptr);

            int sz = CHUNKS[i]->size > 0 && CHUNKS[i]->length > 0 ? 
                CHUNKS[i]->size * CHUNKS[i]->length :
                CHUNKS[i]->size ? CHUNKS[i]->size : CHUNKS[i]->length;

            _printf("\x1b[32m[ %d:%s ]:\x1b[39m\nChunk Meta: %s\nChunk Block: %p\nS/L: %d/%d -> %d\nASCII: %s\nBytes: ", &i, n, ptr, chk, &CHUNKS[i]->size, &CHUNKS[i]->length, &sz, chk);
            char byte[3];
            for(int i = 0; i < sz; i++)
            {
                byte_to_hex(((u8 *)chk)[i], byte);
                print(byte), print(i == sz - 1 ? " " : ", ");
            }

            println(NULL);
        }
    }

    memzero(_HEAP_, _HEAP_PAGE_);
    return 0;
}