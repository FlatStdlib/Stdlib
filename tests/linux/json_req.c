#include <fsl.h>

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
    s->buff_len = 4096;

    return s;
}

public fn send_response(sock_t socket, string path, map_t headers, string data)
{
    char resp[1024];

    if(path)
    {
        str_append(resp, "GET ");
        str_append(resp, path);
        str_append(resp, " HTTP/1.1\r\n");
    } else {
        str_append(resp, "GET / HTTP/1.1\r\n");
    }

    print("< "), print(resp);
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

    int pos = 0;
    if((pos = array_contains_str((array)argv, "--headers")) > -1)
    {
        for(int i = pos; i < argc; i++)
        {
            int value = 0;
            if((value = find_char(argv[i], '=')) > 1)
            {
                argv[i][value] = '\0';
                AUTO string copy = to_heap(argv[i], value);
                map_append(default_headers, copy, argv[i] + value + 1);
            }
        }
    }

    u32 ip = dns_resolve(argv[1]);
    sock_t s = _dial_tcp(ip, 80);
    if(!s || s->fd < 0)
        return 1;

    printf("[ + ] Connected....!\n");

    int spos = 0;
    if((spos = find_char(argv[1], '/')) > -1) {
        argv[1][spos] = '\0';
        send_response(s, argv[1] + spos + 1, default_headers, NULL);
    } else {
        send_response(s, NULL, default_headers, NULL);
    }
    
    for(int i = 0; i < default_headers->len; i++)
    {
        printf("< ", default_headers->fields[i]->key, ": ", default_headers->fields[i]->value, "\n");
    }

    printf("[ + ] Reading....!\n");

    AUTO string data = sock_read(s, NULL);
    if(!data || data[0] == '0')
        return 1;

    println(data);

    int vpos = find_string(data, "\r\n\r\n");
    if(vpos > -1)
        println("FOUND");

    map_t map = parse_json(data + vpos + 4, _str_len(data + vpos));
	_printf("Map Keys: %d\n", (ptr)&map->len);
    
    for(int i = 0; i < map->len; i++)
        printf(
            "[ ", map->fields[i]->branch, " ] ", 
            map->fields[i]->key, " -> ", map->fields[i]->value, 
            "\n"
        );
        
    map_destruct(map);
    map_destruct(default_headers);
    sock_close(s);
    return 0;
}
