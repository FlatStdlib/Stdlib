#include "../../../headers/fsl.h"
#define _BSD_SOURCE

public sock_t listen_tcp(const string ip, int port, int concurrent)
{
    long sock = __syscall__(AF_INET, 1, 0, 0, 0, 0, _SYS_SOCKET);
    if (sock < 0)
		fsl_panic("unable to create a socket...!");

	if(__FSL_DEBUG__)
		print("Socket successfully created: "), _printi(sock), print("\n");

    /* reuse address */
    int reuse = 1;
    int preuse = 1;
    long cc = __syscall__(sock, SOL_SOCKET, SO_REUSEADDR, (long)&reuse, sizeof(reuse), 0, _SYS_SETSOCKOPT);
    long rc = __syscall__(sock, SOL_SOCKET, SO_REUSEPORT, (long)&preuse, sizeof(preuse), 0, _SYS_SETSOCKOPT);

    /* Disabled bc sometimes its wrong (Unconfirmed) */
    // if (cc < 0 || rc < 0)
	// 	fsl_panic("unable to reuse addr...!");

    /* bind */
    _sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = _htons((unsigned short)port);
    addr.sin_addr.s_addr = ip_to_u32(ip);

    long ret = __syscall__(sock, (long)&addr, sizeof(addr), 0, 0, 0, _SYS_BIND);
    if (ret < 0)
		fsl_panic("unable to bind socket...!");

    /* listen */
    ret = __syscall__(sock, concurrent, 0, 0, 0, 0, _SYS_LISTEN);
	if(ret < 0)
	{
		fsl_panic("unable to listen to socket...!");
	}
	sock_t socket = allocate(0, sizeof(_sock_t));
	socket->fd = sock;
	socket->addr = addr;

	return socket;
}

public sock_t dial_tcp(string ip, int port)
{
    fd_t fd = __syscall__(AF_INET, 1, 0, -1, -1, -1, _SYS_SOCKET);
    if(fd < 0)
        return NULL;

    _sockaddr_in addr;
    memzero(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = _htons((unsigned short)port);
    addr.sin_addr.s_addr = ip_to_u32(ip);

    int ret = __syscall__(fd, (long)&addr, sizeof(addr), -1, -1, -1, _SYS_CONNECT);
    if(ret < 0)
        return NULL;

    sock_t s = allocate(0, sizeof(_sock_t));
    s->fd = fd;
    s->addr = addr;
    s->buff_len = 1024;

    return s;
}

public sock_t listen_udp(const string ip, int port)
{
    long sock = __syscall__(AF_INET, 2, 0, 0, 0, 0, _SYS_SOCKET);
    if (sock < 0)
		fsl_panic("unable to create a socket...!");

	if(__FSL_DEBUG__)
		print("Socket successfully created: "), _printi(sock), print("\n");

    /* reuse address */
    int reuse = 1;
    int preuse = 1;
    long cc = __syscall__(sock, SOL_SOCKET, SO_REUSEADDR, (long)&reuse, sizeof(reuse), 0, _SYS_SETSOCKOPT);
    long rc = __syscall__(sock, SOL_SOCKET, SO_REUSEPORT, (long)&preuse, sizeof(preuse), 0, _SYS_SETSOCKOPT);

    /* bind */
    _sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = _htons((unsigned short)port);
    addr.sin_addr.s_addr = ip_to_u32(ip);

    long ret = __syscall__(sock, (long)&addr, sizeof(addr), 0, 0, 0, _SYS_BIND);
    if (ret < 0)
		fsl_panic("unable to bind socket...!");

	sock_t socket = allocate(0, sizeof(_sock_t));
	socket->fd = sock;
	socket->addr = addr;

	return socket;
}

public sock_t dial_udp(string ip, int port)
{
    fd_t fd = __syscall__(AF_INET, 2, 0, -1, -1, -1, _SYS_SOCKET);
    if(fd < 0)
        return NULL;

    /* reuse address */
    int reuse = 1;
    int preuse = 1;
    long cc = __syscall__(fd, SOL_SOCKET, SO_REUSEADDR, (long)&reuse, sizeof(reuse), 0, _SYS_SETSOCKOPT);
    long rc = __syscall__(fd, SOL_SOCKET, SO_REUSEPORT, (long)&preuse, sizeof(preuse), 0, _SYS_SETSOCKOPT);

    _sockaddr_in addr;
    memzero(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = _htons((unsigned short)port);
    addr.sin_addr.s_addr = ip_to_u32(ip);

    int ret = __syscall__(fd, (long)&addr, sizeof(addr), -1, -1, -1, _SYS_CONNECT);
    if(ret < 0)
        return NULL;

    sock_t s = allocate(0, sizeof(_sock_t));
    s->fd = fd;
    s->addr = addr;
    s->buff_len = 1024;

    return s;
}

public sock_t sock_accept(sock_t server, len_t len)
{
    int client_fd = 0;
	#if defined(__riscv) || defined(__x86__)
		client_fd = __syscall__(server->fd, 0, 0, -1, -1, -1, _SYS_ACCEPT4);
	#elif defined(__x86_64__)
		client_fd = __syscall__(server->fd, 0, 0, -1, -1, -1, _SYS_ACCEPT);
	#endif

	if(client_fd < 0)
		return NULL;

	sock_t client = allocate(0, sizeof(_sock_t));
	client->fd = client_fd;
	client->buff_len = len;

	return client;
}

public int create_socket(int family, int type, int protocol)
{
    return __syscall__(family, type, protocol, 0, 0, 0, _SYS_SOCKET);
}

public int sock_write(sock_t sock, string buffer)
{
    if(!sock || !buffer)
        return -1;

	return __syscall__(sock->fd, (long)buffer, str_len(buffer), -1, -1, -1, _SYS_WRITE);
}

public string sock_read(sock_t sock, string req)
{
    if(!sock)
        return NULL;

    if(req && sock_write(sock, req) <= 0)
        return NULL;

	char BUFF[sock->buff_len];
	long bytes = __syscall__(sock->fd, (long)BUFF, sock->buff_len, 0, 0, 0, _SYS_READ);
	if(bytes > 0)
	{
		string buffer = allocate(0, bytes + 1);
		mem_cpy(buffer, BUFF, sock->buff_len);
		buffer[bytes] = '\0';
		return buffer;
	}

	return NULL;
}

public fn sock_close(sock_t sock)
{
    if(sock->fd >= 0)
	    __syscall__(sock->fd, -1, -1, -1, -1, -1, _SYS_CLOSE);

	pfree(sock, 1);
}

public int sock_set_read_timeout(sock_t s, int delay)
{
    if (!s || !s->fd)
        return 0;

    struct sleep_t t = { delay / 1000000, delay % 1000000 };
    long ret = __syscall__((long)s->fd, 1, 21, (long)&t, sizeof(t), -1, _SYS_SETSOCKOPT);
    if (ret < 0)
        return 1;

    return 0;
}

public u32 ip_to_u32(string num)
{
    if(!num)
        return 0;

    u32 ip = 0;
    int idx = 0;

    for(int i = 0; num[i] != '\0'; i++)
    {
        if(num[i] == '.')
        {
            idx++;
            continue;
        }

        ((u8 *)&ip)[idx] = ((u8 *)&ip)[idx] * 10 + (num[i] - '0');
    }

    return ip;
}


public string get_socket_ip(sock_t sock)
{
    u32 len     = sizeof(sock->addr);
    char ip[20] = {0};

    if (__syscall__(sock->fd, (long)&sock->addr, (long)&len, -1, -1, -1, _SYS_GETPEERNAME) == 0)
    {
        u8 *p = (u8 *)&sock->addr.sin_addr;
        u32 pos = 0;

        for (u32 i = 0; i < 4; i++)
        {
            u32 n = p[i];
            u32 div = 100;

            while (div)
            {
                u32 digit = n / div;

                if (digit || div == 1 || n >= div)
                    ip[pos++] = '0' + digit;

                n %= div;
                div /= 10;
            }

            if (i < 3)
                ip[pos++] = '.';
        }

        ip[pos] = '\0';
        return to_heap(&ip, sizeof(ip));
    }

    return NULL;
}

public int parse_ipv4(const char *ip, unsigned int *out)
{
    unsigned int res = 0;
    int octet = 0;
    int shift = 24;
    int dots = 0;

    if (!ip || !out)
        return 0;

    while (*ip)
    {
        if (*ip >= '0' && *ip <= '9')
        {
            octet = octet * 10 + (*ip - '0');
            if (octet > 255)
                return 0;
        }
        else if (*ip == '.')
        {
            if (dots >= 3 || shift < 0)
                return 0;
            res |= (octet << shift);
            shift -= 8;
            octet = 0;
            dots++;
        }
        else
        {
            return 0;
        }
        ip++;
    }

    if (dots != 3)
        return 0;

    res |= octet;
    *out = res;
    return 1;
}

public string convert_ip(unsigned int ip) {
    static char buf[16];

    unsigned char b1 = (ip >> 24) & 0xFF;
    unsigned char b2 = (ip >> 16) & 0xFF;
    unsigned char b3 = (ip >> 8)  & 0xFF;
    unsigned char b4 = ip & 0xFF;

    __sprintf(buf, "%u.%u.%u.%u", &b1, &b2, &b3, &b4);
    return buf;
}

public u8 _ntohs(unsigned short x) {
    return (x >> 8) | (x << 8);
}

public u32 _ntohl(unsigned int x) {
    return ((x >> 24) & 0xff) |
           ((x >> 8)  & 0xff00) |
           ((x << 8)  & 0xff0000) |
           ((x << 24) & 0xff000000);
}

public unsigned short _htons(unsigned short x)
{
	return ((x & 0xFF) << 8) | ((x & 0xFF00) >> 8);
}

public unsigned int _htonl(unsigned int x)
{
    return ((x & 0x000000FF) << 24) |
           ((x & 0x0000FF00) << 8)  |
           ((x & 0x00FF0000) >> 8)  |
           ((x & 0xFF000000) >> 24);
}

public bool validate_ip(string q) 
{ 
	if(!q) 
		return false; 
 
	int len = _str_len(q); 
	if(len == 0) 
		return false; 
 
	int min = _str_len("0.0.0.0"); 
	int max = _str_len("255.255.255.255"); 
 
	if(len < min || len > max) 
		return false; 
 
	int dots = count_char(q, '.'); 
	if(dots != 3) 
		return false; 
 
	int argc = 0; 
	sArr args = split_string(q, '.', &argc); 
	if(!args) 
		return false; 
 
	for(int i = 0; i < argc; i++) 
	{ 
		u8 num = str_to_int(args[i]); 
		if(num <= 0 || num > 255) 
			return false; 
	}
 
	pfree_array((array)args); 
	return true; 
} 
