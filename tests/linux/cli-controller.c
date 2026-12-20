// gcc t.c samsung.o -lfsl $(python3-config --cflags --embed --ldflags)
#include <samsung.h>

#include <fsl.h>
#include <stdio.h>

map_t COMMANDS = NULL;

public map_t setup_cmds()
{
    map_t cmds = init_map();
    map_append(cmds, "vlu",     "KEY_VOLUP");
    map_append(cmds, "vld",     "KEY_VOLDOWN");
    map_append(cmds, "up",      "KEY_UP");
    map_append(cmds, "down",    "KEY_DOWN");
    map_append(cmds, "left",    "KEY_LEFT");
    map_append(cmds, "right",   "KEY_RIGHT");
    map_append(cmds, "ret",     "KEY_RETURN");
    map_append(cmds, "ok",      "KEY_OK");
    map_append(cmds, "home",    "KEY_HOME");
    map_append(cmds, "mute",    "KEY_VOLMUTE");

    return cmds;
}

int main(int argc, char **argv)
{
    init_mem();
    samsung_tv tv;
    if(samsung_tv_init(&tv, "/home/algo/tv-token.txt", "192.168.1.88") != 0)
        return 1;

    COMMANDS = setup_cmds();
    char data[255] = {0};
    int bytes, pos, space;

    while(1)
    {
        print("> ");
        if((bytes = get_input(data, 255)) < 0)
            break;

        data[bytes] = '\0';
        if(data[bytes - 1] == '\r' || data[bytes - 1] == '\n')
            data[bytes - 1] = '\0';

        if(data[bytes - 2] == '\r' || data[bytes - 2] == '\n')
            data[bytes - 2] = '\0';

        if(data[0] == 'q') break;
        
        if((space = find_char(data, ' ')) > -1)
            data[space] = '\0';
        
        _printf("Executed '%s'\n", data);            
        if((pos = find_key(COMMANDS, data)) == -1) {
            continue;
        }

        if(space > -1)
        {
            int m = str_to_int(data + space + 1);
            for(int i = 0; i < m; i++)
                samsung_tv_send_key(&tv, COMMANDS->fields[pos]->value);

        } else { samsung_tv_send_key(&tv, COMMANDS->fields[pos]->value); }

        memzero(data, 255);
        space = -1;
    }

    samsung_tv_close(&tv);
    map_destruct(COMMANDS);

    memzero(_HEAP_, _HEAP_PAGE_);
    uninit_mem();
    return 0;
}
