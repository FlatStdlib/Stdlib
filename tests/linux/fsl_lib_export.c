/* EXPORTED LIB TEST VERSION */
#include <fsl.h>
#include <export.h>

void _print_(char *q)
{
	int sz;
	for(sz = 0; q[sz] != '\0'; sz++);
	register char *buff asm("rsi") = q;
	register long size asm("rdx") = sz;
	register long op asm("rdi") = 1;
	register long wr asm("rax") = 1;
	asm("syscall\n");
}

void print_ln(char *q)
{
	_print_(q);
	_print_("\n");
}

int get_stdin(string b, int sz)
{
	register char *buff asm("rsi") = b;
	register long size asm("rdx") = sz;
	register long op asm("rdi") = 0;
	register long rd asm("rax") = 0;
	asm("syscall\n" "ret\n");
}

EXPORT_TABLE(
	EXPORT_FNC(_print_),
	EXPORT_FNC(print_ln),
	EXPORT_FNC(get_stdin)
);