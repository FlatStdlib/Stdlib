/*
*
*	[ clib+ ]
*
*	- An alternative minimal C backend ( -nostdlib -nostdinc )
*
*/
#pragma once

extern char _OUTPUT_[4096], _EXTERNAL_[1024];
extern int __FSL_DEBUG__;
#ifndef __NO_FSL__
	#define __FSL__
	
		#define _FSL_OS
		#define _FSL_INT_H
		#define _FSL_CHAR_H
		#define _FSL_STR_H
		#define _FSL_ARR_H
		#define _FSL_MAP_H
		#define _FSL_MEM_H
		#define _FSL_FILE_H
		#define _FSL_SOCKET_H
		#define _FSL_THREAD_H
		#define _FSL_EXPORTS_H
		#define _FSL_INTERNAL_H
		#define _FSL_ALLOCATOR_H

		#define _FSL_SIGHANDLER_H
	
	// #define printf(...) \
	// 	print_args((string []){__VA_ARGS__, 0})

	#define _printf(format, ...) \
			_sprintf(_OUTPUT_, format, (void *[]){__VA_ARGS__, 0}); \
			print(_OUTPUT_);

	#define print_em(...) \
		print_args((string []){__VA_ARGS__, 0});

	#define nullptr_t ((void *)0)
	#define emptyptr_t ((void *)-1)
	
	#define PANIC ((void *)0x01000010)
	#define EXCEPTION ((void *)0x01000011)
#endif

/*
	Auto Architecture Detection

	Disable by using DISABLE_AUTO_ARCH_DET
	followed by a specific architecture for compilation
*/
#ifndef __NO_ASM__
	#define __NO_ASM__
	#include "asm.h"
#endif

/*
	Built-in Types
*/
typedef signed char			i8;
typedef signed short int	i16;

#define i32_MIN 			-0x80000000
#define i32_MAX 			0x7FFFFFFF
typedef signed int 			i32;

typedef signed long long 	i64;

typedef unsigned char 		u8;
typedef unsigned short 		u16;
typedef unsigned int		u32;
typedef unsigned long long 	u64;

/* string */
typedef char* 				string;

/* general array */
typedef void** 				array;

/* int array and char array */
typedef i32* 				iArr;
typedef string* 			sArr;

typedef void* 				any;

#define public
#define private static
#define HEAP_USED
#define HEAP_MODIFIED
#define RETURN_HEAP
typedef void 				fn;
typedef void* 				(*handler_t)();

/* Backend and allocator Purposes Only */
typedef void* 				ptr;

/* Counters */
typedef i32 				len_t;
typedef i32					pos_t;

#define bool				i8
#define true				1
#define false				0

/*
	Compiler Detection - Disable GLIBC Shit

	Why? Even though you dont use GLIBC includes, it will still to use it and error as conflicting types
*/
#if defined(__TINYC__) || defined(__GNUC__)
	/* 
		Alot of libc libs, have __GLIBC_INTERNAL_STARTING_HEADER_IMPLEMENTATION 
		Disable it
	*/
	#undef __GLIBC_INTERNAL_STARTING_HEADER_IMPLEMENTATION
	#define NULL                    ((void *)0)
	// Redeclaring from stddef.h exactly the same to avoid name confliction
	typedef unsigned long int		size_t;
	typedef unsigned long int		uintptr_t;
#endif

#if defined(_WIN32) || defined(_WIN64)
public fn ptr_to_str(ptr p, string out);
#endif

/* Global Function Declaraction */
long _syscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);
fn __syscall(long syscall, long arg1, long arg2, long arg3, long arg4, long arg5, long arg6);

/*
    @DOC
        @params System-V ABI

        @returns long

	@Note:
		Universal Syscall Function
*/
long __syscall__(long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long sys);
long ___syscall__(long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long sys);

/* Some Compiler(s) Requirements */
static u64 udiv64(u64 a, u64 b);
i64 __divdi3(i64 a, i64 b);
long long __moddi3(long long a, long long b);

// Get Start-up App Cmdline Arguments
int 	get_args(char* argv[]);

/*
    @DOC
        @param count     Max count of elements in array
        @param arr       array to iterate
        @param callback  Iterator callback variable
        @param counter   A counter

        @returns n/a
        @note An iterator for array management
*/
#define foreach(count, arr, callback, counter, ...)  					\
        for(int i = 0; i < count; i++) {                                \
                char callback = arr[i];                                 \
                __VA_ARGS__                                             \
        }

/*
	@DOC
		@param count         Max count of elements in array
		@param arr           array to iterate
		@param callback      Iterator callback variable
		@param counter       A counter

		@returns n/a
		@note An iterator for double-pointer array management
*/
#define foreach_ptr(count, arr, callback, counter, ...) 			   \
	for(int i = 0; i < count; i++)                                 \
    {                                                              \
        void *callback = arr[i]                                \
        __VA_ARGS__                                            \
    }

#ifdef _FSL_INTERNAL_H
	#define fsl_panic(msg) 	\
		__fsl_panic(msg, __FILE__, __LINE__);

	#define fsl_warning(msg) \
		__fsl_warning(msg, __FILE__, __LINE__);

	/*
		@DOC
			@return: n/a
			@note: Enable debug mode, stdout
	*/
	public fn			toggle_debug_mode();

	/*
		@DOC
			@param code 		| Exit code

			@return: n/a
			@note: Safety exit app
	*/
	public fn 			__exit(int code);

	/*
		@DOC
			@param app		App Execution
			@param args 	Argument for app including the app at the beginning of the array

			@return: n/a
			@note: Execute an application
	*/
	public fn 			execute(string app, sArr args);

	/*
		@DOC
			@param buffer	Buffer to output
			@param Size		Max size of the buffer to output

			@return: n/a
			@note: Output string to stdout
	*/
	public fn 			print_sz(const string buffer, int sz);

	/*
		@DOC
			@param ch		Char to output

			@return: n/a
			@note: Output char to stdout
	*/
	public fn			printc(const char ch);


	public fn 			_printi_(i32 num);

	/*
		@DOC
			@param num		int to output

			@return: n/a
			@note: Output int to stdout. this is supports num > -1 && num < 10
	*/
	public fn 			printi(int num);

	/*
		@DOC
			@param value 	int to print

			@return: n/a
			@note: Output int to stdout. this is supports num > 9
	*/
	public fn 			_printi(int value);

	/*
		@DOC
			@param buff		buffer to output

			@return: n/a
			@note: Output string to stdout
	*/
	public fn 			print(const string buff);

	/*
		@DOC
			@param buff		buffer to output
			@return: n/a
			@note: Output string to stdout with a newline sequence
	*/
	public fn			println(const string buff);

	/*
		@DOC
			@param buff 	buffer to output
			@param sz		max bytes to output
		@return: n/a
		@note: Output a buffer upto a size
	*/
	public fn 			printsz(const string buff, int sz);

	/*
		@DOC
			@param arr 		Array of strings to output
		@return: n/a
		@note: Output an array of strings
	*/
	public fn 			print_args(sArr arr);

	/*
		@DOC
			@param p 		Pointer to copy
			@param size 	Size for allocation
		@returns: new ptr
		@note: Copy a `ory chunk to a new heap block
	*/
	public ptr			to_heap(ptr p, i32 sz);

	/*
		@DOC
			@param msg 		panic message
			@param file 	file that panic
			@param line		line that panic
		@return: n/a
		@note: Display a warning message
					use marco: fsl_warning() instead
	*/
	public fn 			__fsl_warning(string msg, string file, int line);

	/*
		@DOC
			@param msg 		panic message
			@param file 	file that panic
			@param line		line that panic
		@return: n/a
		@note: Display a panic message and exit with code 1.
					use marco: fsl_panic() instead
	*/
	public fn			__fsl_panic(string msg, string file, int line);
#endif

/*
		Memory Utilities
	@File: src/mem.c
*/
#ifdef _FSL_MEM_H
	/*
		@DOC
			@param p		The pointer to zero
			@param size		Amount to zero
		@return: n/a
		@note: Zero an entire memery block
	*/
	public fn 			memzero(any p, size_t size);

	/*
		@DOC
			@param src		Pointer to compare
			@param p		Pointer to compare
			@param size		Max size to compare
		@return: int
		@note: Compare 2 memory block to match
	*/
	public int 			mem_cmp(any src, any p, size_t size);

	/*
		@DOC
			@param dest		Pointer to copy to
			@param src		Pointer to copy from
			@param size		Max size to copy
		@return: n/a
		@note: Copy an entire memory block to another
	*/
	public fn 			mem_cpy(any dest, any src, size_t size);

	
	/* Required for variable zero '= {0};' */
	#if defined(__TINYC__) || defined(__clang__) || defined(__arm__) || defined(_MIPS_SIM)
		#define memset mem_set
	#endif

	/*
		@DOC
			@param p		Pointer to change
			@param ch		New char to set
			@param size		Max size to change

			@return: n/a
			@note: Set a value to the whole memory block
	*/
	public fn 			mem_set(any p, char ch, size_t size);

	/*
		@DOC
			@param dest		Pointer to set user input content
			@param count	Max count of byte to set
		@return: n/a
		@note: Get user input
	*/
	public int 			get_input(string dest, len_t count);
#endif

/*
		Allocator
	@File: src/allocator.c
*/
#ifdef _FSL_ALLOCATOR_H
	#if defined(_C_MALLOC_ALTERNATIVE)
		#define malloc(n) \
			allocate(0, n)
	#endif

	#define AUTO __attribute__((cleanup(__auto_free__)))

	// #define PROT_READ   	0x1
	// #define PROT_WRITE		0x2
	// #define PROT_EXEC   	0x4
	// #define PROT_NONE   	0x0

	// #define MAP_SHARED  	0x01
	// #define MAP_PRIVATE 	0x02
	// #define MAP_FIXED   	0x10
	// #define MAP_ANONYMOUS 	0x20
	// #define MAP_STACK 		0x20000

	typedef void* heap_t;
	extern heap_t               _HEAP_;

	#define _STANDARD_MEM_SZ_   4096
	#define _LARGE_MEM_SZ_      4096 * 3
	extern int					_HEAP_PAGE_;
	extern int                  _HEAP_SZ_;
	extern int                  _HEAP_PAGE_SZ_;
	extern int 					allocations;
	extern int 					freed_allocations;

	#if defined(_WIN32 ) || defined(_WIN64)
	typedef struct {
	#else
	typedef struct __attribute__((packed)) {
	#endif
		int     size;
		size_t  length;
		int     id;
	} __meta__;

	extern const int            HEAP_META_SZ;
	extern int                  used_mem;

	public fn 			set_heap_sz(int n);
	public fn 			set_heap_debug(void);

	public fn        	init_mem(void);
	public fn        	uninit_mem(void);
	public int         	__get_total_mem_used__(void);
	public fn 			grow_heap(int next_size);
	private int			find_space(int space);
	public ptr         	allocate(int sz, int len);
	public ptr  		reallocate(any p, int sz);
	public int         	__get_size__(any ptr);
	public int         	__is_heap_init__();
	public fn 			__auto_free__(ptr p);
	public fn 			pfree_array(array p);
	public fn 			_pfree(any ptr);
	public fn        	pfree(any ptr, int clean);
	public __meta__* 	__get_meta__(any ptr);
	public bool 		is_ptr_valid(ptr p);
#endif

/*
			int
	[ src/stdlib/int.c ]
*/
#ifdef _FSL_INT_H
	public i32			count_int_digits(i32 num);
	public int			str_to_int(const char *s);
#endif

/*
	 		char
	[ src/stdlib/char.c ]
*/
#ifdef _FSL_CHAR_H
	#define NL_CH '\n'
	#define _NL_ "\n"
	public i32 			is_ascii(const char c);
	public i32 			is_lowercase(char c);
	public i32 			is_uppercase(char c);
	public i32 			is_ascii_alpha(const char c);
	public i32 			is_ascii_digit(char c);
#endif

/*
	 		string
	[ src/stdlib/string.c ]
*/
#ifdef _FSL_STR_H
	typedef struct __attribute__((packed))
	{
		i64 len;
		char data[];
	} _string;

	typedef _string *string_t;
	#define _STRING_META_SZ_ sizeof(_string)
	#define __macros_mem_cpy(dest, src, size) 	\
		register void *rdi asm("rdi") = dest;	\
		register void *rsi asm("rsi") = src;	\
		register long rcx asm("rcx") = size;	\
		asm("1:\n\t" 							\
			"lodsb\n\t" 						\
			"stosb\n\t" 						\
			"dec %rcx\n\t" 						\
			"jnz 1b\n\t");

	#define __sprintf(dest, format, ...) \
			_sprintf(dest, format, (void *[]){__VA_ARGS__, 0});

	public fn 			ptr_to_str(ptr p, string out);
	public string		int_to_str(int num);
	public bool			is_str_ascii(string query);
	public fn 			_sprintf(string buffer, string format, any* args);
	public fn 			str_append_int(string dest, int num);
	public len_t 		str_len(const string buffer);
	public len_t 		_str_len(const string buffer);
	public len_t 		str_len(string buffer);
	public string 		str_dup(const string buffer);
	public bool 		str_append_array(string buff, const sArr arr);
	public bool   		str_append(string src, const string sub);
	public bool			str_cmp(const string src, const string needle);
	public pos_t 		find_string(const string buff, const string needle);
	public sArr 		split_lines(const string buffer, int* idx);
	public sArr 		split_string(const string buffer, const char ch, int* idx);
	public bool 		get_sub_str(const string buffer, int start, int end, char *dest);
	public bool 		get_substr_upto(const string buffer, char ch, char *dest);
	public bool 		is_number(string buffer);
	public bool 		is_empty(string buffer);
	public bool 		str_startswith(string buffer, string needle);
	public bool 		str_endswith(string buffer, string needle);
	public bool 		str_strip_idx_to_end(string buff, int idx);
	public bool 		str_strip_start_to_idx(string buff, int idx);
	public fn 			byte_to_hex(u8 byte, string out);
	public bool 		string_reverse(string buffer, char *dest);
	public bool 		str_join(string buffer, array arr, const char delim);
	public bool 		is_str_lowercase(string buffer);
	public bool 		is_str_uppercase(string buffer);
	public i32 			count_char(const string buffer, const char ch);
	public i32 			find_char_from_end(const string buffer, const char ch);
	public i32 			find_char(const string buffer, const char ch);
	public i32 			find_char_at(const string buffer, const char ch, int match);
	public i32 			__find_char(const string buffer, const char ch, int sz);
	public i32 			find_last_char_at(const string buffer, const char ch);
	public i32 			_find_char_at(const string buffer, const char ch, int match, int start);
	public bool 		trim_char(string buff, int ch);
	public bool			trim_char_idx(string buff, int pos);
	public int 			replace_char(string buffer, const char find, const char replace);
	public bool 		replace_char_string(string buffer, const char find, const string q);
	public bool 		str_strip(string buffer);
	public string 		float_to_str(double n, char *out, int precision);
	public bool 		str_remove_substr_idx(string buffer, int start, int end);
#endif

#ifdef _FSL_ARR_H
	public array 		init_array(void);
	public array 		array_merge(array arr, array sub);
	public array		array_append(array arr, ptr p);
	public array 		array_append_insert(array arr, ptr p, int idx);
	public int 			array_contains_ptr(array arr, ptr p);
	public int 			array_contains_str(array arr, string needle);
	public array 		array_reverse(array arr);
#endif


/*
	 		map
	[ src/stdlib/map.c ]
*/
#ifdef _FSL_MAP_H
	typedef struct {
		string branch;
		string key;
		ptr value;
	} _field;

	typedef _field field;
	typedef _field *field_t;
	typedef _field **fields_t;

	typedef struct {
		fields_t 	fields;
		int 		len;
	} _map;

	typedef _map map;
	typedef _map *map_t;

	/*
		src/c/stdlib/map.c
	*/
	public map_t 		init_map(void);
	public bool 		map_append(map_t map, string key, string value);
	public bool 		branch_map_append(map_t map, string branch, string key, string value);
	public bool 		map_append_field(map_t map, field_t field);
	public int 			find_key(map_t map, string key);
	public fn 			field_destruct(field_t field);
	public fn 			map_destruct(map_t map);

	/*
		src/c/libs/json.c
	*/
	public map_t 		parse_json(string data, int len);
#endif

/*
	 		file
	[ src/stdlib/file.c ]
*/
#ifdef _FSL_FILE_H
	typedef u32 fd_t;

	typedef enum FILE_MODE {
		_O_RDONLY 	= 0,		// Read
		_O_WRONLY 	= 01,		// Write
		_O_RDWR 	= 02,		// Read-Write
		_O_CREAT 	= 0100,		// Create
		_O_EXCL 	= 0200,
		_O_NOCTTY 	= 0400,
		_O_TRUNC 	= 01000		// Truncate
	} FILE_MODE;

	/*
		@DOC
			@param filename Filename or path to file
			@param mode 	Open Mode
			@param flags 	flags
		@return: >0 on sucess, -1 on fail
		@note: Open a file stream
	*/
	public fd_t			open_file(const string filename, FILE_MODE mode, int flags);

	/*
		@DOC
			@param fd 		File Descriptor
		@return: >0 on success, -1 on fail
		@note: Retrieve file size
	*/
	public int			file_content_size(fd_t fd);

	/*
		@DOC
			@param fd 		File descriptor
			@param buffer	The buffer to add input to
			@param size 	max size of the buffer
		@return: >0 on scuess, <=0 on fail
		@note: Read file content
	*/
	public int			file_read(fd_t fd, string buffer, int sz);

	/* file_read for unsigned char / u8 */
	#define file_uc_read(fd, buff, sz) file_read

	/*
		@DOC
			@param fd 		File descriptor
			@param buffer	Buffer of data to send
			@param len		max length of the data to send

			@return: >0 on success, -1 on fail
			@note: Write to file
	*/
	public int			file_write(fd_t fd, const string buffer, len_t len);

	/*
		@DOC
			@param fd		File descriptor

			@return: n/a
			@note: close file
	*/
	public fn			file_close(fd_t fd);
#endif

/*
	 		socket
	[ src/stdlib/socket.c ]
*/
#ifdef _FSL_SOCKET_H
	#define AF_INET         2
	#define SOL_SOCKET      1
	#define SO_REUSEADDR    2
	#define SO_REUSEPORT	15
	#define SO_RCVTIMEO 	20

	typedef struct {
	    u16  		sun_family;
	    char 		sun_path[108];
	} _sockaddr_un;

	typedef struct {
	    u16 		sin_family;
	    u16 		sin_port;
	    struct {
			u32 	s_addr;
		} 			sin_addr;
	    u8 			sin_zero[8];
	} _sockaddr_in;

	typedef _sockaddr_in addr_in;

	typedef struct {
	    u16 		sin6_family;
	    u16 		sin6_port;
	    i32 		sin6_flowinfo;
	    struct {
			u8 		s6_addr[16];
		} 			sin6_addr;
	    i32 		sin6_scope_id;
	} _sockaddr_in6;

	typedef struct {
		int         fd;
		addr_in		addr;

		int			buff_len;
		int			listening;
	} _sock_t;

	typedef i32 __sock_t;
	typedef _sock_t sock;
	typedef _sock_t *sock_t;

	public int 			create_socket(int family, int type, int protocol);
	public sock_t 		listen_tcp(const string ip, int port, int concurrent);
	public sock_t 		dial_tcp(string ip, int port);
	public sock_t 		listen_udp(const string ip, int port);
	public sock_t 		dial_udp(string ip, int port);
	public sock_t 		sock_accept(sock_t sock, len_t len);
	public int 			sock_write(sock_t sock, string buffer);
	public string 		sock_read(sock_t sock, string req);
	public u32 			ip_to_u32(string num);
	public string 		get_socket_ip(sock_t sock);
	public int 			parse_ipv4(const char* ip, u32 *out);
	public string 		convert_ip(u32 ip);
	public u8 			_ntohs(unsigned short x);
	public u32			_ntohl(unsigned int x);
	public u16			_htons(u16 x);
	public u32			_htonl(u32 x);
	public bool 		validate_ip(string q);
	public fn 			sock_close(sock_t);
	public int 			sock_set_read_timeout(sock_t s, int delay);

	// net.c
	static u16 		dns_u16(u8 *p);
	static u32 		dns_u32(u8 *p);
	static int 		dns_skip_name(u8 *buf, int size, int *offset);
	static int 		dns_build_query(u8 *buf, string hostname);
	u32 			dns_resolve(string hostname);
#endif

/*
	 		thread
	[ src/stdlib/thread.c ]
*/
#ifdef _FSL_THREAD_H
	/* CLONE FLAGS */
	#define CLONE_VM                    0x00000100
	#define CLONE_FS                    0x00000200
	#define CLONE_FILES                 0x00000400
	#define CLONE_SIGHAND               0x00000800
	#define CLONE_THREAD                0x00008000
	#define CLONE_SYSVSEM               0x00004000
	#define CLONE_PARENT_SETTID         0x00100000
	#define CLONE_CHILD_SETTID          0x01000000
	#define CLONE_CHILD_CLEARTID        0x00200000

	typedef struct {
		void (*fn)(void *);
		void *arg;
	} thread_ctx;

	typedef struct 
	{
		handler_t   fnc;
		ptr         arg;
		bool        shared;
		bool        wait;
		bool        running;
		bool        completed;
		i32         pid;
		i32         ttid;
	} _thread_;

	typedef _thread_ 	thread;
	typedef thread 		*thread_t;
	typedef thread 		**threads_t;

	typedef struct
	{
		threads_t	threads;
		int			idx;
		bool		running;
		i32 		pid;
	} gthread;
	
	public long			run_thread(void *fnc, void *arg);
#endif

/*
	 	 OS-Internal
	[ src/os/internal.c ]
*/
#ifdef _FSL_OS
	public fn 			_usleep(int usec);
	public fn 			_sleep(int sec);
#endif

#ifdef _FSL_SIGHANDLER_H
	extern ptr __LAST_RECOVERABLE_ADDRESS__;
	extern int __SEGFAULT__;
	extern ptr _ONE_ARG_;
	extern ptr _SEC_ARG_;
	extern int __CATCH__;

	#define recoverable(p, arg, aarg) \
		asm(".byte 0x90, 0x90, 0x90"); \
		__LAST_RECOVERABLE_ADDRESS__ = p; \
		_ONE_ARG_ = arg; \
		_SEC_ARG_ = aarg;

	public fn 			_enable_sig_handler(handler_t fnc);
	public fn 			_disable_sig_handler(int sig);
#endif

#ifdef _FSL_EXPORTS_H
	typedef struct 
	{
		string name;
		int (*ctx)(string, void **);
		fd_t file;
		void *mmap;
		u32 mmap_sz;
	} _exported_lib;

	typedef _exported_lib *lib_t;
	lib_t open_lib(string lib_name, string filepath);
	fn lib_destruct(lib_t lib);
#endif