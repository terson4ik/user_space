#include <stdlib.h>
#include <string.h>

struct vector_tag {
    char *buf;
    size_t cur_len, max_len;
};

static int safely_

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
    new->max_len = init_size;

    new->buf[0] = '\0';
    return new;
}

void vector_dispose(vector *v)
{
    free(v->buf);
    free(v);
}

int vector_add_c(vector *v, int c)
{
    
}

int vector_add_str(vector *v, const char *v)
{

}

const char *vector_see_arr(vector *v)
{
    return (const char*) v->buf;
}
