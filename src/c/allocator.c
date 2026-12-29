#include "../../headers/fsl.h"

#define _HEAP_PAGE_SZ_  4096
int _HEAP_MULTIPLER_    = 2;
int _HEAP_PAGE_         = _HEAP_PAGE_SZ_ * 2;
heap_t _HEAP_ 			= NULL;
int used_mem 			= 0;
int HEAP_DEBUG 			= 0;
const int HEAP_META_SZ 	= sizeof(__meta__);
int allocations = 0;
int freed_allocations = 0;

typedef struct
{
    u64 used;
    u64 size;
    heap_t block;
} mmap_t;

mmap_t MMAPS[10];
int MMAPC = 0;

#if defined(_WIN32) ||  defined(_WIN64)
char _TEST_HEAP_[8192];
#endif

public int __get_total_mem_used__(void) 
{ return used_mem; }

public int __is_heap_init__(void)
{ return (_HEAP_ ? 1 : 0); }

public fn set_heap_sz(int n)
{ _HEAP_PAGE_ = n; }

public fn set_heap_debug(void)
{ HEAP_DEBUG = 1; }

__attribute__((optimize("omit-frame-pointer"))) public fn init_mem(void) {
    long ret;
    #ifdef __i386__
        #warning "[COMP-DEBUG] Compiling for x86"
		register long syscall asm(__EAX__) = _SYS_MMAP_PGOFF;
		register long arg1 asm(__EBX__) = 0;
		register long arg2 asm(__ECX__) = _HEAP_PAGE_;
		register long arg3 asm(__EDX__) = 0x1|0x2;
		register long arg4 asm(__ESI__) = 0x2|0x20;
		register long arg5 asm(__EDI__) = -1;
		register long arg6 asm(__EBP__) = 0;
		asm(EXECUTE_SYSCALL);
        register long check asm(__EAX__);
        ret = check;
    #elif defined(__x86_64__)
        #warning "[COMP-DEBUG] Compiling for x86_64"
        ret = __sys_mmap(0, _HEAP_PAGE_, 0x1|0x2, 0x2|0x20, -1, 0);
    #elif defined(__arm__)
        #warning "[COMP-DEBUG] Compiling for arm"
        ret = __sys_mmap(0, _HEAP_PAGE_, 0x1|0x2, 0x2|0x20, -1, 0);
    #elif defined(_MIPS_SIM)
        #warning "[COMP-DEBUG] Compiling for mips"
        ret = __sys_mmap(0, _HEAP_PAGE_, 0x1|0x2, 0x2|0x20, -1, 0);
    #endif
    
    if (ret <= 0)
        fsl_panic("mmap failed!");
    
    #if defined(_WIN32) || defined(_WIN64)
        // #warning "Using Windows Stack-Based-Heap!"
        _HEAP_ = (heap_t)_TEST_HEAP_;
    #else
        _HEAP_ = (heap_t)ret;
    #endif

    // Clear the heap to mark all memory as free
    mem_set(_HEAP_, 1, _HEAP_PAGE_);

    if (__FSL_DEBUG__)
        print("[ALLOCATOR]: Heap initialized!\n");
}

public fn grow_heap(int next_size)
{
    if(MMAPC == 10) fsl_panic("Cannot grow anymore!");
    MMAPS[MMAPC++] = (mmap_t){
        used_mem, _HEAP_PAGE_, _HEAP_
    };

    _HEAP_ = NULL;
    _HEAP_PAGE_ = next_size == -1 ? _HEAP_PAGE_ + 4096 : next_size;

    init_mem();
}

private int find_space(int space)
{
    for (int i = 0; i <= _HEAP_PAGE_ - space; i++) {
        int free = 1;
        for (int j = 0; j < space; j++) {
            if (((char *)_HEAP_)[i + j] != 1) {
                free = 0;
                break;
            }
        }
        if (free)
            return i;
    }
    return -1;
}

public any allocate(int sz, int len) {
    if (!len) return NULL;

    int space_left = _HEAP_PAGE_ - used_mem;
    int mem_needed = (sz ? sz * len : len) + HEAP_META_SZ;

    if (space_left < mem_needed) {
        if(__FSL_DEBUG__) println("Attemping to grow heap!");
        grow_heap(mem_needed > 4096 ? _HEAP_PAGE_ + mem_needed : -1);
        return allocate(sz, len);
    }

    int spot = find_space(mem_needed);
    if (spot == -1) {
        if(__FSL_DEBUG__) println("Attemping to grow heap!");
        grow_heap(mem_needed > 4096 ? _HEAP_PAGE_ + mem_needed : -1);
        return allocate(sz, len);
    }

    any ptr = (char *)_HEAP_ + spot;
    __meta__ c;
    c.size = sz;
    c.length = len;
    c.id = 0x7C;

    mem_cpy(ptr, &c, HEAP_META_SZ);
    mem_set((char *)ptr + HEAP_META_SZ, 0, mem_needed - HEAP_META_SZ);

    used_mem += mem_needed;

	if(__FSL_DEBUG__)
	{
		char buff[100];
		ptr_to_str(ptr, buff);
		print("[ALLOCATOR]: Allocated "), _printi(sz ? sz * len : len), print(" to "), println(buff);
        int n = sz ? sz * len : len;
	}

    allocations++;
    return (any)((char *)ptr + HEAP_META_SZ);
}

public any reallocate(any p, int sz)
{
    any new_p = allocate(0, sz + 1);
    if(!new_p)
        fsl_panic("Segfault");
    
    int n = __get_size__(p);
    mem_cpy(new_p, p, n);
    pfree(p, 1);

    if(__FSL_DEBUG__)
	{
		char buff[100];
		ptr_to_str(__get_meta__(p), buff);
		print("[ALLOCATOR]: Reallocated "), println(buff); print(" from "), printi(n), print(" to "), printi(sz), print(" "), println(buff);
	}

    return new_p;
}

public bool is_ptr_valid(ptr p)
{
    return p && (p >= _HEAP_ && p <= ((char *)_HEAP_ + _HEAP_PAGE_));
}

public __meta__ *__get_meta__(any ptr)
{
	return ((__meta__ *)((char *)ptr - HEAP_META_SZ));
}

public int __get_size__(any ptr)
{
	__meta__ *info = __get_meta__(ptr);
	return !info->size ? info->length : info->size * info->length;
}

public int __get_array_size__(any ptr)
{ return __get_meta__(ptr)->length; }

public fn pfree_array(array p)
{
    if(!p)
        return;

    if(!is_ptr_valid(p) && __FSL_DEBUG__)
        fsl_warning("Invalid heap pointer!");

    __meta__ *m = __get_meta__(p);
    if(m->id != 0x7C)
        return;

	for(int i = 0; p[i] != NULL; i++)
        if(p[i])
		    pfree(p[i], 1);
}

// for __attribute__((cleanup()))
fn __auto_free__(ptr p)
{
	_printf("[AUTO] Freeing block: %p....\n", *(ptr *)p);
	_pfree(*(void **)p);
}

public fn _pfree(any ptr) { pfree(ptr, 1); }
public fn pfree(any ptr, int clean)
{
    if (!ptr) return;

    if(!is_ptr_valid(ptr) && __FSL_DEBUG__)
        fsl_warning("Invalid heap pointer!");

    __meta__ *m = __get_meta__(ptr);
    if(ptr < _HEAP_ && ptr >= ((char *)_HEAP_ + _HEAP_PAGE_))
        fsl_warning("Invalid heap pointer!");

    int payload = m->size ? m->size * m->length : m->length;
    int total   = payload + HEAP_META_SZ;

	if(__FSL_DEBUG__)
	{
    	char buff[100];
    	ptr_to_str(m, buff);
    	print("[ALLOCATOR]: Freeing "), printi(payload), print(" - memory block @ "), println(buff);
    }

    // if(total == 0)
    //     return;

	if(clean)
    	mem_set(m, 1, total);

    freed_allocations++;
    used_mem -= total;
}

#if !defined(_WIN32) && !defined(_WIN64)
public fn uninit_mem(void)
{
	__syscall__((long)_HEAP_, _HEAP_PAGE_, 0, 0, 0, 0, _SYS_MUNMAP);
}
#endif
