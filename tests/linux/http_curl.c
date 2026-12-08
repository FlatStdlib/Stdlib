/* A Simple and mini HTTP curl */
#include <fsl.h>

typedef struct 
{
    string  status;     // StatusCode
    int     code;       // Code
    string  version;    // HTTP Version
    string  url;        // URL
    string  path;       // Path
    map_t   headers;    // Headers
    map_t   cookies;    // Cookies
    sock_t  con;        // Con
} http_resposne;

typedef http_resposne *hresp_t;

public fn hresp_destruct(hresp_t h)
{
    if(!h)
        return;

    if(h->url)
        _pfree(h->url);

    if(h->path)
        _pfree(h->path);

    if(h->headers)
        map_destruct(h->headers);

    if(h->cookies)
        map_destruct(h->cookies);

    if(h->con)
        sock_close(h->con);
}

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
    memzero(resp, sizeof(resp));

    if(path)
    {
        str_append(resp, "GET ");
        str_append(resp, path);
        str_append(resp, " HTTP/1.1\r\n");
    } else {
        str_append(resp, "GET / HTTP/1.1\r\n");
    }

    print("< "), print(resp);
    if(headers)
    {
        for(int i = 0; i < headers->len; i++)
        {
            str_append(resp, headers->fields[i]->key);
            str_append(resp, ": ");
            str_append(resp, headers->fields[i]->value);
            str_append(resp, "\r\n");
        }

        str_append(resp, "\r\n");
    }

    if(data) {
        str_append(resp, data);
        str_append(resp, "\r\n");
    }

    sock_write(socket, resp);
}

hresp_t request_url(string url, map_t headers, map_t cookies, string body)
{
    int spos = 0;
    string path = NULL;
    if((spos = find_char(url, '/')) > -1) {
        path = str_dup(url + spos);

        memzero(url + spos, __get_size__(url) - spos);
        url[spos] = '\0';
    }
    
    if(find_key(headers, "Host") == -1)
        map_append(headers, "Host", url);

    http_resposne r;
    memzero(&r, sizeof(http_resposne));
    r.url = str_dup(url);
    r.path = str_dup(path);

    u32 ip = dns_resolve(url);
    sock_t s = _dial_tcp(ip, 80);
    if(!s || s->fd < 0) {
        _pfree(r.url);
        _pfree(r.path);
        return NULL;
    }

    printf("[ + ] Connected....!\n", "[ + ] Writing....!\n");

    r.con = s;
    send_response(s, path, headers, body);
    return (hresp_t)to_heap(&r, sizeof(http_resposne));
}
int entry(int argc, string argv[])
{
    if(argc < 2)
    {
        printf("[ x ] Invalid arguments provided\nUsage ", argv[0], " <url>\n");
        return 1;
    }

    map_t default_headers = init_map();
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

    hresp_t req = request_url(argv[1], default_headers, NULL, NULL);
    /* Debug Headers */
    for(int i = 0; i < default_headers->len; i++)
    {
        printf("< ", default_headers->fields[i]->key, ": ", default_headers->fields[i]->value, "\n");
    }

    printf("[ + ] Reading....!\n");
    AUTO string data = sock_read(req->con, NULL);
    if(!data || data[0] == '0')
        return 1;

    if(array_contains_str((array)argv, "--output") > -1) {
        println(data);
        return 1;
    }

    /* Map Response Body */
    int vpos = find_string(data, "\r\n\r\n");
    if(vpos == -1)
        return 1;

    string body = data + vpos + 4;
    print("> ");
    /* Output data upto end of headers */
    for(int i = 0; i < vpos; i++) {
        printc(data[i]);
        if(data[i] == '\n')
            print("> ");
    }

    map_t map = parse_json(data + vpos + 4, _str_len(data + vpos));
	_printf("\nMap Keys: %d\n", (ptr)&map->len);
    
    for(int i = 0; i < map->len; i++)
        printf(
            "[ ", map->fields[i]->branch, " ] ", 
            map->fields[i]->key, " -> ", map->fields[i]->value, 
            "\n"
        );
        
    hresp_destruct(req);
    return 0;
}
