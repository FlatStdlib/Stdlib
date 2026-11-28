#include "../../../headers/fsl.h"

static u16 dns_u16(u8 *p)
{
    return ((u16)p[0] << 8) | p[1];
}

static u32 dns_u32(u8 *p)
{
    return ((u32)p[0] << 24) |
           ((u32)p[1] << 16) |
           ((u32)p[2] << 8)  |
           p[3];
}

static int dns_skip_name(u8 *buf, int size, int *offset)
{
    int pos = *offset, jumped = 0, steps = 0;
    while(pos < size && steps++ < size)
    {
        u8 len = buf[pos];

        if((len & 0xC0) == 0xC0)
        {
            if(pos + 1 >= size)
                return 0;

            int target = ((len & 0x3F) << 8) | buf[pos + 1];

            if(target >= size)
                return 0;

            if(!jumped)
                *offset = pos + 2;

            pos = target;
            jumped = 1;
            continue;
        }

        if(len == 0)
        {
            if(!jumped)
                *offset = pos + 1;

            return 1;
        }

        if(len & 0xC0)
            return 0;

        pos += len + 1;

        if(!jumped)
            *offset = pos;
    }

    return 0;
}

static int dns_build_query(u8 *buf, string hostname)
{
    int pos = 12;
    int i = 0;

    // Header
    buf[0] = 0x13;
    buf[1] = 0x37;

    buf[2] = 0x01;
    buf[3] = 0x00;

    buf[4] = 0x00;
    buf[5] = 0x01;

    buf[6] = 0;
    buf[7] = 0;

    buf[8] = 0;
    buf[9] = 0;

    buf[10] = 0;
    buf[11] = 0;

    while(hostname[i])
    {
        int start = i;
        int len = 0;

        while(hostname[i] && hostname[i] != '.')
        {
            i++;
            len++;
        }

        if(len == 0 || len > 63)
            return 0;

        buf[pos++] = len;

        for(int j = start; j < start + len; j++)
            buf[pos++] = hostname[j];

        if(hostname[i] == '.')
            i++;

        if(pos >= 480)
            return 0;
    }

    buf[pos++] = 0;

    buf[pos++] = 0;
    buf[pos++] = 1;

    buf[pos++] = 0;
    buf[pos++] = 1;

    return pos;
}


u32 dns_resolve(string hostname)
{
    if(!hostname)
        return 0;

    u8 query[512];
    u8 response[1024];

    int query_size = dns_build_query(query, hostname);

    if(!query_size)
        return 0;

    int fd = __syscall__(AF_INET, 2, 17, 0, 0, 0, _SYS_SOCKET);

    if(fd < 0)
        return 0;

    _sockaddr_in server = {0};

    server.sin_family = AF_INET;
    server.sin_port = 0x3500;
    server.sin_addr.s_addr = 0x01010101;

    // Send query.
    long sent = __syscall__(fd, (long)query, query_size, 0, (long)&server, sizeof(server), _SYS_SENDTO);

    if(sent != query_size)
    {
        __syscall__(fd, 0, 0, 0, 0, 0, _SYS_CLOSE);
        return 0;
    }

    long received = __syscall__(fd, (long)response, sizeof(response), 0, 0, 0, _SYS_RECVFROM);
    __syscall__(fd, 0, 0, 0, 0, 0, _SYS_CLOSE);

    if(received < 12)
        return 0;

    if(response[0] != 0x13 || response[1] != 0x37)
        return 0;

    if(!(response[2] & 0x80))
        return 0;

    if(response[3] & 0x0F)
        return 0;

    int questions = dns_u16(response + 4);
    int answers = dns_u16(response + 6);

    int offset = 12;

    for(int i = 0; i < questions; i++)
    {
        if(!dns_skip_name(response, received, &offset))
            return 0;

        if(offset + 4 > received)
            return 0;

        offset += 4;
    }

    for(int i = 0; i < answers; i++)
    {
        if(!dns_skip_name(response, received, &offset))
            return 0;

        if(offset + 10 > received)
            return 0;

        u16 type = dns_u16(response + offset);
        u16 class = dns_u16(response + offset + 2);
        u16 rdlen = dns_u16(response + offset + 8);

        offset += 10;

        if(offset + rdlen > received)
            return 0;

        if(type == 1 && class == 1 && rdlen == 4)
            return dns_u32(response + offset);

        offset += rdlen;
    }

    return 0;
}