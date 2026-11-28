#include "../../../headers/fsl.h"

public map_t init_map(void)
{
	map_t map = allocate(0, sizeof(_map));
	if(!map)
		fsl_panic("unable to allocate...!");

	map->fields = allocate(0, sizeof(_field));
	map->len = 0;

	return map;
}

public bool map_append(map_t map, string key, string value)
{
	if(!map || !key || !value)
		return false;

	field_t field = allocate(0, sizeof(_field));
	if(!field)
		fsl_panic("segfault");
	field->key = str_dup(key);
	field->value = str_dup(value);

	map->fields[map->len++] = field;
	map->fields = reallocate(map->fields, sizeof(_field) * (map->len + 1));

	return true;
}

public bool branch_map_append(map_t map, string branch, string key, string value)
{
	if(!map || !key || !value)
		return false;

	field_t field = allocate(0, sizeof(_field));
	if(!field)
		fsl_panic("segfault");

	field->branch = str_dup(branch);
	field->key = str_dup(key);
	field->value = str_dup(value);

	map->fields[map->len++] = field;
	map->fields = reallocate(map->fields, sizeof(_field) * (map->len + 1));

	return true;
}

public bool map_append_field(map_t map, field_t field)
{
	if(!map || !field)
		return false;

	map->fields[map->len++] = field;
	map->fields = reallocate(map->fields, sizeof(_field) * (map->len + 1));

	return true;
}

public int find_key(map_t map, string key)
{
	if(!map || !key)
		return -1;

	for(int i = 0; i < map->len; i++)
	{
		if(mem_cmp(map->fields[i]->key, key, str_len(key)))
			return i;
	}

	return -1;
}


public fn field_destruct(field_t field)
{
	if(!field)
		return;

	if(field->branch)
		pfree(field->branch, 1);

	if(field->key)
		pfree(field->key, 1);

	if(field->value)
		pfree(field->value, 1);

	pfree(field, 1);
}

public fn map_destruct(map_t map)
{
	if(!map)
		return;
		
	if(map->fields)
	{
		for(int i = 0; i < map->len; i++)
			field_destruct(map->fields[i]);

		pfree(map->fields, 1);
	}

	pfree(map, 1);
}
