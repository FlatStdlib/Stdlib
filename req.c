#include <fsl.h>

#define PAYLOAD "GET / HTTP/1.1\r\nHost: api.ipify.org\r\nUser-Agent: fsl-libweb-v1\r\nAccept: */*\r\n\r\n"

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
    s->buff_len = 1024;

    return s;
}

int entry()
{
    u32 ip = dns_resolve("api.ipify.org");
    println("GoT IP");

    sock_t s = _dial_tcp(ip, 80);
    if(!s || s->fd < 0)
        return 1;

    println("[ + ] Connected...!");
    if(sock_write(s, PAYLOAD) <= 0)
        fsl_warning("FAILED");

    println("[ + ] Reading...!");
    string data;
    while(1)
    {
        data = sock_read(s, NULL);
        if(!data)
            break;

        println(data);
    }

    return 0;
}