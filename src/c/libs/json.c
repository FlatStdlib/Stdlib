#include "../../../headers/fsl.h"

//
// MAP_H
//
// TODO; SUPPORT ARRAYS IN THE JSON PARSER

public map_t parse_json(string data, int len)
{
    if(!data || !len)
        return NULL;

    if(!str_startswith(data, "{") || !str_endswith(data, "}"))
        return NULL;

    map_t map = init_map();
    int line_c = 0, ulen = 0, idx = 0, in_q = false;

    char key[100] = {0}, value[100] = {0};
    char branch_path[400] = {0}, branch[255] = {0};
    int pbranch_len = 0, branch_len = 0;

    mem_cpy(branch, "/", 1);
    mem_cpy(branch_path, "/", 1);
    branch_len = 1;
    pbranch_len += 1;
    for(int i = 0; i < len; i++)
    {
        if(data[i] == '"') {
            if(in_q == false)
            {
                in_q = true;
            } else {
                in_q = false;
            }
            
            continue;
        }

        if(!in_q)
        {
            switch(data[i])
            {
                case ' ': continue;
                case '\t': continue;
                case '\n': continue;
                case '{':
                    int nlen = 0;
                    if((nlen = _str_len(key)) > 0) {
                        mem_cpy(branch, key, nlen);
                        str_append(branch_path, key);
                        str_append(branch_path, "/");
                        branch_len = nlen + 1;
                        pbranch_len += nlen + 1;

                        memzero(key, sizeof(key));
                    }

                    memzero(value, sizeof(value));
                    ulen = 0;
                    continue;
                case '}':
                    if(ulen > 0) {
                        branch_map_append(map, branch_path, key, value);
                    }

                    int slen = _str_len(branch);
                    mem_set(branch_path + pbranch_len - slen - 1, 0, slen);
                    pbranch_len -= slen;

                    memzero(value, sizeof(value));
                    memzero(key, sizeof(key));
                    ulen = 0;
                    continue;
                case ':':
                    if(ulen > 0) {
                        mem_cpy(key, value, ulen);
                    }

                    memzero(value, sizeof(value));
                    ulen = 0;
                    continue;

                case ',':
                    if(ulen > 0) {
                        branch_map_append(map, branch_path, key, value);
                        idx++;
                    }

                    memzero(value, sizeof(value));
                    memzero(key, sizeof(key));
                    ulen = 0;
                    continue;
            }
        }

        if(ulen == sizeof(value))
            memzero(value, sizeof(value));

        value[ulen++] = data[i];
    }

    
    if(idx > 0)
        return map;

    map_destruct(map);
    return 0;
}