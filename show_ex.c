#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

#include "vector.h"

typedef struct {
    unsigned char is_c_type      : 1;
    unsigned char is_rec         : 1;
    unsigned char is_custom_type : 1;
} flags;

static int parse_flg(char **args, flags *flg, char *type);
static int parse_dir(const char *path, const flags *flg, const char *type);

int main(int argc, char **argv)
{
    flags *flg = malloc(sizeof(*flg));
    char *spec_type;
    parse_flg(argv, flg, spec_type);

    parse_dir(".", flg, spec_type);

    free(flg);
    return 0;
}

static int parse_flg(char **args, flags *flg, char *type)
{
    flg->is_c_type = 0;
    flg->is_rec = 0;
    flg->is_custom_type = 0;

    return 1;
}

static int parse_dir(const char *path, const flags *flg, const char *type);
{
    DIR *dir;
    struct dirent *dent;

    vector *v = vector_new(255); /* most commonly size */
    if (!v) {
        perror("malloc");
        return 0;
    }
    dir = opendir(path);
    if (!dir

    vector_dispose(v);
}
