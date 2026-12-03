#include <fsl.h>

/* Binary Entry Point */
int entry()
{
    fd_t fd = open_file("a.out", 0, 0);

    int sz = file_content_size(fd);
    printi(sz), println(NULL);

    u8 *c0de = (u8 *)__sys_mmap(0, 4096 * 4, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    int bytes = file_read(fd, c0de, sz);
    if(bytes <= 0)
        fsl_warning("Unable to read");

    u64 e_entry = *(u64 *)(c0de + 0x18);

    void *(*n)() = (void *(*)())c0de + e_entry;
    n();

    file_close(fd);
}