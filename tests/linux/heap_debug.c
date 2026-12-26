#include <fsl.h>

__meta__ *CHUNKS[1024];
int len = 0;

int entry(int argc, string argv[])
{
    string n = str_dup("niggers");
    string dck = str_dup("dick");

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

            int sz = __get_size__(chk);
            int f = !sz ? CHUNKS[i]->length : sz;

            string n = i < argc + 1 ? "DEFAULT" : "LEAK";
            _printf("[ %d:%s ]: Chunk Size: %d | ASCII: %s | Bytes: ", &i, n, &f, chk);
            
            char byte[3];
            for(int i = 0; i < f; i++)
            {
                byte_to_hex(((u8 *)chk)[i], byte);
                print(byte), print(i == f - 1 ? " " : ", ");
            }

            println(NULL);
        }
    }

    memzero(_HEAP_, _HEAP_PAGE_);
    return 0;
}