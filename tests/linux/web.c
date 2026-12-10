/* TODO; Finish parse_data and create send_response() function */
#include <fsl.h>

#define _PAYLOAD "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: 12\r\n\r\nHello World!\r\n\r\n"

typedef struct
{
    string name;
    string route;
    void (*handler_t)();
} _route;

typedef _route *route_t;
typedef _route **routes_t;

typedef struct 
{
    string      ip;
    int         port;
    sock_t      con;
    routes_t    router;
    int         routes;
    string      logs;
} _fws; // FSL WEB SERVER

typedef _fws *fws_t;

typedef struct
{
    string      version; // http/1, 2, 3
    string      url;
    string      route;
    string      type; // GET, POST, HEAD
    int         code; // status code
    map_t       headers;
    map_t       GET;
    map_t       queries;
    map_t       cookies;
    string      body;
    string      ip_addr;

    route_t     route_handler;
    sock_t      con;
} _fwr; // FSL WEB REQUEST

typedef _fwr *fwr_t;

void req_destruct(fwr_t fwr)
{
    if(!fwr) return;

    if(fwr->version)
        _pfree(fwr->version);

    if(fwr->url)
        _pfree(fwr->url);

    if(fwr->route)
        _pfree(fwr->route);

    if(fwr->type)
        _pfree(fwr->type);

    if(fwr->headers)
        map_destruct(fwr->headers);

    if(fwr->GET)
        map_destruct(fwr->GET);

    if(fwr->queries)
        map_destruct(fwr->queries);

    if(fwr->cookies)
        map_destruct(fwr->cookies);

    // if(fwr->body)
    //     _pfree(fwr->body);

    if(fwr->ip_addr)
        _pfree(fwr->ip_addr);

    if(fwr->con)
        sock_close(fwr->con);

    _pfree(fwr);
}

public fws_t init_web_server(string ip, int port, int conc)
{
    _fws ws;
    memzero(&ws, sizeof(_fws));
    ws.con = listen_tcp(ip, port, conc);
    if(!ws.con || ws.con->fd <= 0)
        return NULL;

    ws.ip = ip;
    ws.port = port;
    ws.router = allocate(0, sizeof(_route *));
    ws.routes = 0;
    ws.logs = allocate(0, 1024);

    return to_heap(&ws, sizeof(_fws));
}

public fwr_t parse_web_data(string data, int sz)
{

    AUTO _fwr fwr;
    memzero(&fwr, sizeof(_fwr));

    int line_c = 0, pos = 0;
    sArr lines = split_string(data, '\n', &line_c);
    if(line_c == 0 || !lines)
        return NULL;
        
    fwr.headers = init_map();
    char *key = NULL, *value = NULL;

    int arg_c = 0;
    sArr args = split_string(lines[0], ' ', &arg_c);
    if(arg_c <= 0 || !args) {
        pfree_array((array)lines);
        map_destruct(fwr.headers);
        return NULL;
    }

    for(int i = 1; i < line_c; i++)
    {
        if(str_cmp(lines[i], "\r\n\r\n"))
            break;

        if((pos = find_char(lines[i], ':')) > -1) {
            lines[i][pos] = '\0';
            map_append(fwr.headers, lines[i], lines[i] + pos + 1);
            _printf("Field: %s -> %s\n", lines[i], lines[i] + pos + 1);
        }
    }

    pos = find_string(data, "\r\n\r\n");
    if(pos != -1)
        fwr.body = data + pos;

    if(fwr.headers->len > 0)
        return to_heap(&fwr, sizeof(_fwr));

    map_destruct(fwr.headers);
    return NULL;
}

public fn handle_client()
{
    register void **args asm("r13");
    fwr_t fws = (fwr_t)args[0];
    sock_t client = (sock_t)args[1];

    AUTO string data = sock_read(client, NULL);
    if(!data)
        goto exit;

    println(data);
    fwr_t fwr = NULL;
    if(!(fwr = parse_web_data(data, __get_size__(data) - 1)))
        goto exit;

    int pos = find_key(fwr->headers, "Connection");
    if(str_cmp(fwr->headers->fields[pos]->value, "Close") || str_cmp(fwr->headers->fields[pos]->value, "close")) {
        goto exit;
    }

    sock_write(client, _PAYLOAD);

exit:
    if(fwr)
        req_destruct(fwr);

    sock_close(client);
    __exit(127);
}

public fn listener()
{
    register fws_t fws asm("r13");

    fws->con->listening = true;
    while(fws->con->listening != false)
    {
        sock_t client = sock_accept(fws->con, 1024);
        if(!client)
            continue;

        void *arr[] = {fws, client};
        run_thread(handle_client, arr);
    }

    fws->con->listening = false;
}

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 20);
    init_mem();
    
    fws_t fws = init_web_server(NULL, 80, 9999);
    run_thread(listener, fws);

    char n;
    get_input(&n, 4);
    return 0;
}