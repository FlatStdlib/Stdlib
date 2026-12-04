/* Binary Entry Point */
#include "../../headers/fsl.h"

typedef struct 
{
    string name;
    void *ctx;
    void *mmap;
    u32 mmap_sz;
} _exported_lib;

typedef _exported_lib *lib_t;

lib_t open_lib(string lib_name, string filepath)
{
    fd_t fd = open_file(filepath, 0, 0);
    if(!fd)
        return NULL;

    int sz = file_content_size(fd);
    int _sz = sz / 4096;
    int main_sz = 4096 * _sz < sz ? 4096 * (_sz + 1) : 4096 * _sz;

    u8 *c0de = (u8 *)__sys_mmap(0, main_sz, 0x1 | 0x2 | 0x4, 0x2 | 0x20, -1, 0);
    if(c0de <= 0)
        return NULL;
        
    int bytes = file_read(fd, c0de, sz);
    if(bytes <= 0)
        fsl_warning("Unable to read");

    u64 e_entry = *(u64 *)(c0de + 0x18);

    lib_t lib = allocate(0, sizeof(_exported_lib));
    lib->name = lib_name;
    lib->ctx = c0de + e_entry;
    lib->mmap = c0de;
    lib->mmap_sz = main_sz;

    file_close(fd);
    return lib;
}

fn lib_destruct(lib_t lib)
{
    if(lib->name)
        _pfree(lib->name);

    if(lib->mmap)
        __syscall__((long)lib->mmap, lib->mmap_sz, 0, 0, 0, 0, _SYS_MUNMAP);
}

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 30);
    init_mem();

    void *fnc;
    lib_t lib = open_lib("libtest", "a.out");

    int ret = ((int (*)(string, void **))lib->ctx)("print", &fnc);
    print("Return Value: "), printi(ret), println(NULL);
    
    ((void *(*)(char *))fnc)("TEST\n");
}