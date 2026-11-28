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
    s->buff_len = 1024;

    return s;
}

public fn send_response(sock_t socket, map_t headers, string data)
{
    char resp[1024];
    str_append(resp, "GET / HTTP/1.1\r\n");

    for(int i = 0; i < headers->len; i++)
    {
        str_append(resp, headers->fields[i]->key);
        str_append(resp, ": ");
        str_append(resp, headers->fields[i]->value);
        str_append(resp, "\r\n");
    }
    
    str_append(resp, "\r\n");
    if(data) {
        str_append(resp, data);
        str_append(resp, "\r\n");
    }

    sock_write(socket, resp);
}

int entry(u8 argc, string argv[])
{
    if(argc < 2)
    {
        printf("[ x ] Invalid arguments provided\nUsage ", argv[0], " <url>\n");
        return 1;
    }
    map_t default_headers = init_map();
    map_append(default_headers, "Host", argv[1]);
    map_append(default_headers, "User-Agent", "fsl-web-v1");
    map_append(default_headers, "Accept", "*/*");

    u32 ip = dns_resolve(argv[1]);
    sock_t s = _dial_tcp(ip, 80);
    if(!s || s->fd < 0)
        return 1;

    printf("[ + ] Connected....!\n");
    send_response(s, default_headers, NULL);

    printf("[ + ] Reading....!\n");
    for(int i = 0; i < 2; i++)
    {
        string data = sock_read(s, NULL);
        if(!data || data[0] == '0')
            break;
            
        printf(data);
        _pfree(data);
    }

    return 0;
}