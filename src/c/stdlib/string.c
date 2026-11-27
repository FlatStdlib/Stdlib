#include "../../../headers/fsl.h"

public fn ptr_to_str(ptr p, string out)
{
	static const char hex[] = "0123456789abcdef";
	uintptr_t v = (uintptr_t)p;

	out[0] = '0';
	out[1] = 'x';

	int idx = 2;
	for (int i = sizeof(uintptr_t) * 2 - 1; i >= 0; i--) {
		out[idx++] = hex[(v >> (i * 4)) & 0xF]; // it uses incremental idx instead of calculating the inverse position. = speed gain.
	}
	out[idx] = '\0';
}

public string _int_to_str(int num)
{
    int temp = num, c = 0;
    char buff[150] = {0};
    while(temp)
    {
        buff[c++] = '0' + (temp % 10);
        temp /= 10;
    }

    int i;
    for(i = 0; i < c; i++)
    {
        char t = buff[i], n = buff[--c];
        buff[i] = n;
        buff[c] = t;
    }

    return to_heap(buff, i + 1);
}

/* Returns an string on the heap */
public string int_to_str(int num)
{
	int temp = num, c = 0;
    char buff[150] = {0};

	if(num == 0) {
		buff[0] = '0';
		return to_heap(buff, 1);
	}

    while(temp)
    {
        buff[c++] = '0' + (temp % 10);
        temp /= 10;
    }

    int i;
    for(i = 0; i < c; i++)
    {
        char t = buff[i], n = buff[--c];
        buff[i] = n;
        buff[c] = t;
    }

	i++;
	if(i != 150)
		buff[i + 1] = '\0';

	return str_dup(buff);
}

public bool is_str_ascii(string query)
{
	if(!query)
		return false;

	for(int i = 0; query[i] != '\0'; i++)
	{
		if(!is_ascii(query[i]))
			return false;
	}

	return true;
}

public fn _sprintf(string buffer, string format, any* args)
{
	int arg = 0, idx = 0;

	for (int i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%' && format[i + 1] == 'c')
		{
			if(!is_ascii(*(int *)args[arg])) {
				println("Invalid ASCII character!");
				i++, arg++;
				continue;
			}

			buffer[idx++] = '0' + *(int *)args[arg];
			i++, arg++;
			continue;
		} else if (format[i] == '%' && format[i + 1] == 's')
		{
			string s = ((sArr)args)[arg];
			if (!s) s = "(null)";

			for (int c = 0; s[c] != '\0'; c++)
				buffer[idx++] = s[c];

			arg++;
			i++;
			continue;
		}
		else if (format[i] == '%' && format[i + 1] == 'd')
		{
			int t = *(int*)args[arg];
			string num = int_to_str(t);

			for (int c = 0; num[c] != '\0'; c++)
				buffer[idx++] = num[c];

			_pfree(num);
			arg++;
			i++;
			continue;
		}
		else if (format[i] == '%' && format[i + 1] == 'p')
		{
			char ptr_buff[2 + sizeof(uintptr_t) * 2 + 1];
			ptr_to_str(args[arg], ptr_buff);

			for (int c = 0; ptr_buff[c] != '\0'; c++)
				buffer[idx++] = ptr_buff[c];

			arg++;
			i++;
			continue;
		}

		buffer[idx++] = format[i];
	}

	buffer[idx] = '\0';
}

public fn str_append_int(string dest, int num)
{
	int temp = num, c = 0;
	char BUFF[500] = { 0 };
	while (temp)
	{
		BUFF[c++] = '0' + (temp % 10);
		temp /= 10;
	}

	for (int i = 0; i < c; i++)
	{
		char t = BUFF[i], n = BUFF[--c];
		BUFF[i] = n;
		BUFF[c] = t;
	}

	str_append(dest, BUFF);
}

public string str_dup(const string buff)
{
	if(!buff)
		return NULL;

	return to_heap(buff, str_len(buff));
}

public len_t str_len(const string buffer)
{
	if(__get_meta__(buffer)->id == 0x7C)
		return __get_size__(buffer) - 1;

	return _str_len(buffer);
}

public len_t _str_len(const string buffer)
{
	if (!buffer)
		return -1;

	len_t count = 0;
	for (len_t i = 0; buffer[i] != '\0'; i++)
		count++;

	return count;
}

public bool str_cmp(const string src, const string needle)
{
	if (!src || !needle) return false;

	int len = _str_len(src), slen = _str_len(needle);
	if(len != slen)
		return false;

	for(int i = 0; i < len; i++)
	{
		if(src[i] != needle[i])
			return false;
	}

	return true;
}

public bool str_append_array(string buff, const sArr arr)
{
	if(!buff || !arr)
		return false;

	for(int i = 0; arr[i] != NULL; i++)
		str_append(buff, arr[i]);

	return true;
}

//loop with `i < len` is bad, it overwrites data.
public bool str_append(string buff, const string sub) {
	if (!buff || !sub) return false;

	int idx = _str_len(buff);

	for (int i = 0; sub[i] != '\0'; i++)
		buff[idx++] = sub[i];

	buff[idx] = '\0';
	return true;
}

public bool is_str_lowercase(string buffer)
{
	if(!buffer)
		return false;

	int n = str_len(buffer);
	for(int i = 0; i < n; i++)
	{
		if(buffer[i] < 'a' || buffer[i] > 'z')
			return false;
	}

	return true;
}

public bool is_str_uppercase(string buffer)
{
	if(!buffer)
		return false;

	int n = str_len(buffer);
	for(int i = 0; i < n; i++)
	{
		if(buffer[i] < 'A' || buffer[i] > 'Z')
			return false;
	}

	return true;
}


public i32 count_char(const string buffer, const char ch)
{
	if(!buffer)
		return -1;

	int i, count = 0;
	for(i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] == ch)
			count++;
	}

	return count;
}

public i32 find_char_from_end(const string buffer, const char ch)
{
	int sz = _str_len(buffer);
	for(int i = sz; i != 0; i--)
	{
		if(buffer[i] == i)
			return i;
	}

	return -1;
}

public i32 find_char(const string buffer, const char ch)
{
	return find_char_at(buffer, ch, 1);
}

public i32 find_char_at(const string buffer, const char ch, i32 match)
{
	if(!buffer)
		return -1;

	int i, count = 0;
	for(i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] == ch)
			count++;

		if(match == count)
			return i;
	}

	return -1;
}


public i32 __find_char(const string buffer, const char ch, int sz)
{
	if(!buffer)
		return -1;

	int count = 0;
	for(int i = 0; i < sz; i++)
	{
		if(buffer[i] == ch)
			count++;
	}

	return count;
}

public i32 find_last_char_at(const string buffer, const char ch)
{
    if(buffer || ch)
        return -1;

    int sz = 0;
    if(__get_meta__(buffer)->id == 0x7C)
    {
        sz = __get_size__(buffer);
    } else { sz = str_len(buffer); }

    if(sz == 0)
        return -1;

    for(int i = sz; i != 0; i--)
    {
        if(buffer[i] == ch)
            return i;
    }

    return -1;
}

public int _find_char_at(const string buffer, const char ch, int match, int *start)
{
	if(!buffer)
    	return -1;

	int count = 0;
    for(;buffer[*start] != '\0'; (*start)++)
    {
    	if(buffer[*start] == ch)
        	count++;

		if(count == match)
        	return *start;
	}

	return -1;
}

public int replace_char(string buffer, const char find, const char replace)
{
	if(!buffer)
		return -1;

	int count = 0;
	for(int i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] == find)
		{
			buffer[i] = replace;
			count++;
		}
	}

	return count;
}

public bool replace_char_string(string buffer, const char find, const string q)
{
	if(!buffer)
		return false;

	int qlen = _str_len(q);
	string buff = allocate(0, _str_len(buffer) + qlen);
	int idx = 0;
	for(int i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] == find)
		{
			if(qlen == 1)
			{
				buff[idx++] = q[0];
			} else {
				str_append(buff + i, q);
				i += qlen;
			}
		}
	}

	return true;
}

public bool trim_char(string buff, int ch)
{
	if(!buff)
		return false;

	int idx = 0;
	char new_buff[_str_len(buff)];
	for(int i = 0; buff[i] != '\0'; i++) {
		if(i == ch)
			continue;

		new_buff[idx++] = buff[i];
	}

	new_buff[idx++] = '\0';
	mem_cpy(buff, new_buff, idx);
	return true;
}

public bool trim_char_idx(string buff, int pos)
{
	if(!buff)
		return false;

	int idx = 0;
	for(int i = 0; buff[i] != '\0'; i++) {
		if(i == pos)
			continue;

		char n = buff[i];
		buff[idx++] = n;
	}

	buff[idx] = '\0';
	return true;
}


//Returns 1 or 0, not the actual position = bug
public pos_t find_string(const string buff, const string needle) {
	if (!buff || !needle) return -1;

	int len = str_len(buff);
	int nlen = str_len(needle);

	for (int i = 0; i <= len; i++) {
		for(int c = 0; c < nlen; c++)
		{
			if(buff[i + c] == needle[c] && c == nlen - 1)
				return i;

			if(buff[i + c] != needle[c])
				break;
		}
	}

	return -1;
}

public sArr split_lines(const string buffer, int* idx)
{
	if (!buffer)
    	return NULL;

	i32 len = str_len(buffer);
    i32 lines = count_char(buffer, '\n');
    sArr arr = allocate(sizeof(string), lines + 1);
    *idx = 0;
    int _len = 0;

    char LINE[len];
    for (int i = 0; i < len; i++)
    {
    	if (buffer[i] == '\0')
        	break;

        if (buffer[i] == '\n')
        {
        	int n = str_len(LINE);
        	if (n == 0)
    	    {
	        	LINE[0] = ' ';
        		LINE[1] = '\0';
        	}

        	LINE[_len] = '\0';
    	    arr[(*idx)++] = str_dup(LINE);

	        sArr new_arr = to_heap(arr, sizeof(string) * ((*idx) + 1));
        	pfree(arr, 1);
    	    arr = new_arr;
	        if (!arr) println("ERR\n");
        	arr[*idx] = NULL;
	    	LINE[0] = '\0';
		    _len = 0;
    		continue;
    	}

    	LINE[_len++] = buffer[i];
    	LINE[_len] = '\0';
    }

	arr[(*idx)++] = str_dup(LINE);
	arr[*idx] = NULL;
    if (*idx > 1)
		return arr;

	pfree_array((array)arr);
	return NULL;
}

public sArr split_string(const string buffer, const char ch, int* idx)
{
	if (!buffer)
		return NULL;

	i32 len = str_len(buffer);
	i32 lines = count_char(buffer, '\n');
	sArr arr = allocate(sizeof(string), lines + 1);
	*idx = 0;
	int _len = 0;

	char LINE[len];
	for (int i = 0; i < len; i++)
	{
		if (buffer[i] == '\0')
			break;

		if (buffer[i] == ch)
		{
			if (_len == 0)
			{
				LINE[0] = '\0';
				arr[(*idx)++] = NULL;
			} else {
				arr[(*idx)++] = str_dup(LINE);
			}

			sArr new_arr = to_heap(arr, sizeof(string) * ((*idx) + 1));
			pfree(arr, 1);
			arr = new_arr;
			if (!arr) println("ERR\n");
			arr[*idx] = NULL;
			LINE[0] = '\0';
			_len = 0;
			continue;
		}

		LINE[_len++] = buffer[i];
		LINE[_len] = '\0';
	}

	
	arr[(*idx)++] = str_dup(LINE);
	arr[*idx] = NULL;
	if (*idx > 1)
		return arr;

	pfree_array((array)arr);
	return NULL;
}

public bool get_sub_str(const string buffer, int start, int end, char *dest)
{
	if(!buffer)
		return -1;
		
	int len = end - start, idx = 0;
    for(int i = 0; buffer[i] != '\0'; i++) {
    	if(i >= start && i <= end) {
    		dest[idx++] = buffer[i];
		}
	}

	dest[idx] = '\0';
	return 0;
}

public bool get_substr_upto(const string buffer, char ch, char *dest)
{
	if(!buffer)
		return false;

    int pos = find_char(buffer, ch);
	if(pos == -1)
		return false;
		
    for(int i = 0; i < pos; i++)
        dest[i] = buffer[i];

    return true;
}

public bool is_number(string buffer)
{
	if(!buffer)
		return false;

	for(int i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] < '0' || buffer[i] > '9')
			return false;
	}

	return true;
}

public bool is_empty(string buffer)
{
	if(!buffer)
		return 0;

	for(int i = 0; buffer[i] != '\0'; i++)
	{
		if(buffer[i] != ' ')
			return 0;
	}

	return 1;
}

public fn byte_to_hex(u8 byte, string out) {
    const char hex_chars[] = "0123456789ABCDEF";

    out[0] = hex_chars[(byte >> 4) & 0xF];
    out[1] = hex_chars[byte & 0xF];
    out[2] = '\0';
}

public bool string_reverse(string buffer, char *dest)
{
	if(!buffer)
		return false;

	int len = str_len(buffer);
	for(int i = len - 1, c = 0; c < len; i--, c++) {
		dest[c] = buffer[i];
	}

	return true;
}

public bool str_startswith(string buffer, string needle)
{
    if(!buffer || !needle)
        return false;

    int len = str_len(buffer);
    int slen = str_len(needle);

	if(slen > len)
		return false;
    
    for(int i = 0; i < slen; i++)
    {
        if(buffer[i] != needle[i])
            return false;
    }

    return true;
}

public bool str_endswith(string buffer, string needle)
{
    if(!buffer || !needle)
        return false;

    int len = str_len(buffer);
    int slen = str_len(needle);
    
	if(slen > len)
		return false;

    int start = len - slen;
    for(int i = start, c = 0; buffer[i] != '\0'; i++, c++)
    {
        if(buffer[i] != needle[c])
            return false;
    }

    return true;
}

public bool str_strip_idx_to_end(string buff, int idx)
{
	if(!buff || idx == '\0')
		return false;

	int len = str_len(buff);
	for(int i = idx; i < len; i++)
		buff[i] = '\0';

	return true;
}

public bool str_strip_start_to_idx(string buff, int idx)
{	if(!buff || idx == '\0')
		return false;

	int len = str_len(buff);
	if(idx > len)
		return false;

	for(int i = 0; i != idx; i++)
	{
		buff[i] = '\0';
	}

	return true;
}

public bool str_join(string buffer, array arr, const char delim)
{
	if(!buffer || !arr)
		return false;
	
	
	for(int i = 0; arr[i] != NULL; i++)
	{
		char byte[2] = {0};
		byte[0] = delim;

		str_append(buffer, arr[i]);
		str_append(buffer, byte);
	}

	return true;
}

public bool str_strip(string buffer)
{
    if (!buffer)
        return false;

    int len = str_len(buffer);
    int start = 0;
    int end = len - 1;

    while (start < len && (buffer[start] == ' ' || buffer[start] == '\t'))
        start++;

    while (end >= start && (buffer[end] == ' ' || buffer[end] == '\t'))
        end--;

    int idx = 0;
    for (int i = start; i <= end; i++)
        buffer[idx++] = buffer[i];

    buffer[idx] = '\0';
    return true;
}

string float_to_str(double n, char *out, int precision)
{
    int i = 0;

    if (n < 0) {
        out[i++] = '-';
        n = -n;
    }

    long long ip = (long long)n;
    double fp = n - (double)ip;

    char tmp[32];
    int j = 0;

    if (ip == 0)
        tmp[j++] = '0';

    while (ip > 0)
    {
        tmp[j++] = (ip % 10) + '0';
        ip /= 10;
    }

    while (j--)
        out[i++] = tmp[j];

    if (precision > 0)
    {
        out[i++] = '.';

        while (precision--)
        {
            fp *= 10.0;
            int digit = (int)fp;
            out[i++] = digit + '0';
            fp -= digit;
        }
    }

    out[i] = '\0';
}

public bool str_remove_substr_idx(string buffer, int start, int end)
{
	if(!buffer)
		return false;

	if(start >= end)
		return false;

	int len = str_len(buffer);
	int new_len = len - (end - start);
	char n[new_len];
	for(int i = 0; i < len; i++)
	{
		if(i > start || i < end)
			continue;

		n[i] = buffer[i];
	}

	n[new_len] = '\0';
	mem_cpy(buffer, n, new_len);
	return true;
}

public bool str_insert_char(string buffer, char ch, int pos)
{
	if(!buffer)
		return false;

	int len = str_len(buffer) + 1;
	buffer = reallocate(buffer, len);
	for(int i = 0; i < len; i++)
	{
		
	}
}