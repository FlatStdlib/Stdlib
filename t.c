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

int entry()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    map_t map = init_map();
    int len = 0, line_c = 0, ulen = 0, in_q = false;
    string data = read_file("t.txt", &len);
    if(!data)
        fsl_panic("FAILED");

    // println(data);
    // if(!str_startswith(data, "{") || !str_endswith(data, "}"))
    //     return 1;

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
                    if(ulen > 0) {
                        mem_cpy(branch, value, ulen);
                        mem_cpy(branch, "/", 1);
                        branch_len = ulen + 1;
                        pbranch_len += ulen + 1;

                        print("Path -> "), println(branch_path);
                    }

                    memzero(value, sizeof(value));
                    ulen = 0;
                    continue;
                case '}':
                    if(ulen > 0) {
                        mem_set(branch + (pbranch_len - branch_len), 0, branch_len);
                        pbranch_len -= branch_len;
                        branch_map_append(map, branch, key, value);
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
                    branch_map_append(map, branch, key, value);
                    memzero(value, sizeof(value));
                    memzero(key, sizeof(key));
                    ulen = 0;
                    continue;
            }
        }

        if(ulen == sizeof(value))
        {
            print("HERE");
            memzero(value, sizeof(value));
        }

        value[ulen++] = data[i];
    }
    // map_append(map, "name", "chris");
    // map_append(map, "age", "3");

	int mlen = __get_size__(map->fields) / sizeof(_field);
	_printi(mlen), print("\n");
    for(int i = 0; i < mlen - 1; i++)
        print_args((string []){map->fields[i]->key, " -> ", map->fields[i]->value, "\n", 0});

    return 0;
}
