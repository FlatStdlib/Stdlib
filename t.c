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
    int len = 0;
    string data = read_file("t.json", &len);
    if(!data)
        return 1;

    map_t map = parse_json(data, len);
	_printf("Map Keys: %d\n", (ptr)&map->len);
    
    for(int i = 0; i < map->len; i++)
        print_args((string []){"[ ", map->fields[i]->branch, " ] ", map->fields[i]->key, " -> ", map->fields[i]->value, "\n", 0});
        
    map_Destruct(map);
}
