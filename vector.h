#ifndef VECTOR_H_SENTRY
#define VECTOR_H_SENTRY

typedef struct vector_tag vector;

vector *vector_new(size_t init_size);
void vector_dispose(vector *v);
void vector_reset(vector *v);

int vector_add_c(vector *v, int c);
int vector_add_str(vector *v, const char *str);

const char *vector_see_arr(vector *v);

#endif
