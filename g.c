#include <fsl.h>
#include <export.h>

void _print(char *q)
{
	int sz;
	for(sz = 0; q[sz] != '\0'; sz++);
	register char *buff asm("rsi") = q;
	register long size asm("rdx") = sz;
	register long op asm("rdi") = 1;
	register long wr asm("rax") = 1;
	asm("syscall\n");
}

void printv(char *q)
{
	_print(q);
	_print("\n");
}

int find_fnc(char *find, void **handle)
{
	EXPORT_TABLE(
		EXPORT_FNC(_print),
		EXPORT_FNC(printv)
	);

	for(int i = 0; i < TOTAL_FNCS; i++)
	{
		if(str_cmp((string)FNCS[i].name, find) == 0)
		{
			*handle = FNCS[i].function;
			return 1;
		}
	}

	return 0;
}