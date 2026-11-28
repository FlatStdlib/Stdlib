#include "../../../headers/fsl.h"

#define CLONE_SETTLS         0x00080000

#ifdef __x86_64__
long run_thread(void *fnc, void *arg)
{
    void *stack = (void *)__sys_mmap(0, 65536, 0x1|0x2, 0x2|0x20, -1, 0);

    void **sp = (ptr *)((string)stack + 65536);
    sp = (ptr *)((u64)sp & ~0xF);
    sp--;

    *--sp = fnc;
    *--sp = arg;

    register void *n asm("r13") = arg;
    long ret = __syscall__(0x10f00, (long)sp, 0, 0, 0, 0, _SYS_CLONE);

    if(ret == 0)
    {
        println("Child!");
    }

    return ret;
}
#endif