#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "vector.h"

typedef struct {
    unsigned char is_c_type      : 1;
    unsigned char is_rec         : 1;
    unsigned char is_custom_type : 1;
} flags;

static int parse_flg(flags *flg, char *type);
static int parse_dir(const flags *flg, const char *type);

int main(int argc, char **argv)
{
    flags *flg = malloc(sizeof(*flg));
    char *spec_type;
    parse_flg(flg, spec_type);

    parse_dir();

    free(flg);
    return 0;
}
