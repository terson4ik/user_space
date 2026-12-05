#include <stdlib.h>
#include <string.h>
#include "vector.h"

struct vector_tag {
    char *buf;
    size_t cur_len, max_len;
};

static int safely_malloc(vector *v, size_t new_s);

vector *vector_new(size_t init_size)
{
    vector *new = malloc(sizeof(*new));
    if (!new)
        return NULL;

    new->buf = malloc(init_size);
    if (!new->buf) {
        free(new);
        return NULL;
    }

    new->cur_len = 0;
    new->max_len = (init_size < 2) ? 2 : init_size;

    new->buf[0] = '\0';
    return new;
}

void vector_dispose(vector *v)
{
    free(v->buf);
    free(v);
}

void vector_reset(vector *v)
{
    v->buf[0]  = '\0';
    v->cur_len = 0;
}

int vector_add_c(vector *v, int c)
{
    if (v->cur_len+1 >= v->max_len)
        if (!safely_malloc(v, v->max_len * 2))
            return 0;

    v->buf[v->cur_len] = c;
    v->cur_len++;
    v->buf[v->cur_len] = '\0';
    return 1;
}

int vector_add_str(vector *v, const char *str)
{
    size_t size = strlen(str);
    if (v->cur_len+size >= v->max_len)
        if (!safely_malloc(v, v->cur_len+size))
            return 0;

    strcpy(v->buf+v->cur_len, str);
    v->cur_len += size;
    return 1;
}

const char *vector_see_arr(vector *v)
{
    return (const char*) v->buf;
}

static int safely_malloc(vector *v, size_t new_s)
{
    char *n = realloc(v->buf, new_s);
    if (!n)
        return 0;

    v->max_len = new_s;
    v->buf = n; /* automatically free() by realloc() */
    return 1;
}
