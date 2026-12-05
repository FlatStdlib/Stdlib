#include <fsl.h>

#define SOME_RANDOM_JSON "{" \
"    \"STATUS\": \"OK\"," \
"    \"MESSAGE_RECEIVED\": \"lol\"," \
"    \"person\": {" \
"        \"name\": \"test\"," \
"        \"age\": \"24\"" \
"    }," \
"    \"api_1\": {" \
"        \"api_url\": \"https://api_link.io/api?ip=[HOST]&port=[PORT]&time=[TIME]&method=[METHOD]\"," \
"        \"max_time\": 3000," \
"        \"max_attacks\": 14," \
"        \"cooldown\": 120," \
"        \"methods\": {" \
"            \"udp\": \"[host] [port] [time] [payload_size=] [payload=]\"," \
"            \"tcp\": \"[host] [port] [time] [payload_size=] [payload=]\"," \
"            \"http\": \"[host] [port] [time]\"" \
"        }" \
"    }," \
"    \"api_2\": {" \
"        \"api_url\": \"https://api_link.io/api?ip=[HOST]&port=[PORT]&time=[TIME]&method=[METHOD]\"," \
"        \"max_time\": 3000," \
"        \"max_attacks\": 14," \
"        \"cooldown\": 120," \
"        \"methods\": {" \
"            \"udp\": \"[host] [port] [time] [payload_size=] [payload=]\"," \
"            \"tcp\": \"[host] [port] [time] [payload_size=] [payload=]\"," \
"            \"http\": \"[host] [port] [time]\"" \
"        }" \
"    }" \
"}" 

int entry()
{
    int len = sizeof(SOME_RANDOM_JSON);
    map_t map = parse_json(SOME_RANDOM_JSON, len);
	_printf("Map Keys: %d\n", (ptr)&map->len);
    
    for(int i = 0; i < map->len; i++)
        printf(
            "[ ", map->fields[i]->branch, " ] ", 
            map->fields[i]->key, " -> ", map->fields[i]->value, 
            "\n"
        );
        
    map_destruct(map);
}
