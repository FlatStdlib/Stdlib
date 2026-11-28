#include <fsl.h>


#define FSL_PAYLOAD "GET / HTTP/1.1\r\nHost: api.ipify.org\r\nUser-Agent: fsl-web-v1\r\nAccept: */*\r\n\r\n"

// wttr.in only seem to return ASCII art when curl user-agent is used
#define PAYLOAD "GET / HTTP/1.1\r\nHost: wttr.in\r\nUser-Agent: curl/8.5.0\r\nAccept: */*\r\n\r\n"

public sock_t _dial_tcp(u32 ip, int port)
{
    fd_t fd = __syscall__(AF_INET, 1, 0, -1, -1, -1, _SYS_SOCKET);
    if(fd < 0)
        return NULL;

    _sockaddr_in addr;
    memzero(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = _htons((unsigned short)port);
    addr.sin_addr.s_addr = _htonl(ip);

    int ret = __syscall__(fd, (long)&addr, sizeof(addr), -1, -1, -1, _SYS_CONNECT);
    if(ret < 0)
        return NULL;

    sock_t s = allocate(0, sizeof(_sock_t));
    s->fd = fd;
    s->addr = addr;
    s->buff_len = 255;

    return s;
}

int entry()
{
    u32 ip = dns_resolve("wttr.in");
    sock_t s = _dial_tcp(ip, 80);
    if(!s || s->fd < 0)
        return 1;

    printf("[ + ] Connected....!\n");
    if(sock_write(s, PAYLOAD) <= 0)
        fsl_warning("FAILED");

    printf("[ + ] Reading....!\n");

    for(int i = 0; i < 40; i++)
    {
        string data = sock_read(s, NULL);
        if(!data || data[0] == '0')
            break;
            
        printf(data);
        _pfree(data);
    }

    return 0;
}