#ifndef VECTOR_H_SENTRY
#define VECTOR_H_SENTRY

#include <stddef.h> /* size_t */
typedef struct vector_tag vector;

vector *vector_new(size_t init_size);
void vector_dispose(vector *v);
void vector_reset(vector *v);

/* i_reset(v, 0) the same of vector reset() */
void vector_reset_i_pos(vector *v, size_t pos);

int vector_add_c(vector *v, int c);
int vector_add_str(vector *v, const char *str);

const char *vector_see_arr(const vector *v);
char vector_see_last_chr(const vector *v);
size_t vector_get_arr_size(const vector *v);

#endif
