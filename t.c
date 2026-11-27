#include <fsl.h>

string read_file(string filename, int *sz)
{
    if(!filename)
        return NULL;

    fd_t fd = open_file(filename, 0, 0);
    if(!fd)
        return NULL;

    int size = file_content_size(fd);
    string data = allocate(0, size + 1);
    *sz = file_read(fd, data, size);
    file_close(fd);

    if((*sz) > 0)
        return data;

    data[(*sz)] = '\0';
    _pfree(data);
    return NULL;
}

public fn field_Destruct(field_t field)
{
    if(!field)
        return;
        
    if(field->branch)
        _pfree(field->branch);

    if(field->key)
        _pfree(field->key);

    if(field->value)
        _pfree(field->value);

    _pfree(field);
}

public fn map_Destruct(map_t map)
{
    if(!map)
        return;

    for(int i = 0; i < map->len; i++)
    {
        field_Destruct(map->fields[i]);
    }

    _pfree(map);
}

public map_t parse_json(string data, int len)
{
    if(!data || !len)
        return NULL;
        
    if(!str_startswith(data, "{") || !str_endswith(data, "}"))
        return NULL;

    map_t map = init_map();
    int line_c = 0, ulen = 0, idx = 0, in_q = false;

    char key[100], value[100];
    char branch_path[400], branch[255];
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
                        mem_set(branch_path + (pbranch_len - branch_len), 0, _str_len(branch));
                        pbranch_len -= _str_len(branch);
                    }

                    memzero(value, sizeof(value));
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

    map_Destruct(map);
    return 0;
}

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    int len = 0;
    string data = read_file("t.json", &len);
    if(!data)
        return 1;

    map_t map = parse_json(data, len);
	_printi(map->len), print("\n");
    
    for(int i = 0; i < map->len; i++)
        if(str_endswith(map->fields[i]->branch, "/methods/"))
            print_args((string []){"[ ", map->fields[i]->branch, " ] ", map->fields[i]->key, " -> ", map->fields[i]->value, "\n", 0});
        
    map_Destruct(map);
}
