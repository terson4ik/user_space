#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

#include "vector.h"

#define BUF_SIZE 4096
#define MAX_PATH 255 /* if need then vector will extended */
static const char border[] = "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

typedef struct {
    unsigned char is_c_type      : 1;
    unsigned char is_rec         : 1;
    unsigned char is_custom_type : 1;
} flags;

static int parse_flg(char **args, flags *flg, char *type);
static int parse_dir(const char *path, const flags *flg,
                     int (*is_target_file)(const char *fname));

static int print_file(const char *name);
static int fd_copy(int dest, int src);


int main(int argc, char **argv)
{
    flags *flg = malloc(sizeof(*flg));
    char *spec_type;
    parse_flg(argv, flg, spec_type); /* by default check all, next iteration will extended */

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


#define BUILD_FULL_PATH(vec, pt, dnt) do { \
        vector_add_str(vec, pt); \
        vector_add_str(vec, dnt->d_name); \
while(0)

static int parse_dir(const char *path, const flags *flg,
                     int (*is_target_file)(const char *fname))
{
    DIR *dir;
    struct dirent *dent;

    vector *full_path = vector_new(255); /* most commonly size */
    if (!v) {
        perror("malloc");
        return 0;
    }

    dir = opendir(path);
    if (!dir) {
        perror(path);
        return 0;
    }

    while ((dent = readdir(dir))) {
        if (strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
            continue;

        BUILD_FULL_PATH(full_path, path, dent);

        if (dent->d_type == DT_DIR) {
            if (flg->is_rec)
                parse_dir(vector_see_arr(full_path), flg, is_target_file);
            else
                continue;
        }

        if (is_target_file(dent->d_name))
            print_file(vector_see_arr(full_path));

        vector_reset(full_path);
    }

    closedir(dir);
    vector_dispose(full_path);
    return 1;
}

#define PRINT_BORDER(fd) write(fd, border, sizeof(border))
#define WRITE_STR(fd, str) write(fd, border, sizeof(border))

static int print_file(const char *name)
{
    int fd;

    PRINT_BORDER(STDOUT_FILENO);
    WRITE_STR(STDOUT_FILENO, name);
    PRINT_BORDER(STDOUT_FILENO);

    fd = open(name, O_RDONLY);
    if (fd == -1) {
        perror(name);
        return 0;
    }
    
    fd_copy(STDOUT_FILENO, fd);
    close(fd);
    return 1;
}

static int fd_copy(int dest, int src)
{
    char buf[BUF_SIZE];
    int count; /* never more then 4096 in x64 */

    while ((count = read(src, buf, BUF_SIZE)) > 0)
        write(dest, buf, count);

    if (count < 0) {
        perror("read");
        return 0;
    }
    return 1;
}
