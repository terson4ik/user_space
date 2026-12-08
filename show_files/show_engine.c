#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include "show_engine.h"
#include "../own_lib/vector.h"

#define BUF_SIZE 4096
#define MAX_PATH 255 /* if need then vector will extended */

/* comparison functions for filter file names */
static int all_files(const char *name);

/* there is checks only a suffix */
static int not_binares_files(const char *name);
static int c_files(const char *name);

#define WRITE_STR(fd, str) write(fd, str, strlen(str))
static int print_file(const char *name);
static int fd_copy(int dest, int src);
static int help_set_targ_file_ptr(int (*target_find_func)(const char *fname),
                                  int (**target_find_ptr)(const char *fname));

static const char err_format_flags_msg[] = "too many target formats (use -f=targets,...)\nexit\n";
static const char not_implement_msg[] = "not implemented yet...\nexiting...\n";
#define PRINT_NOT_IMPLEMENTED() write(STDERR_FILENO, not_implement_msg, sizeof(not_implement_msg)-1);

static const char border[] = "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
#define PRINT_BORDER(fd) write(fd, border, sizeof(border)-1)

const char help_msg[] = "unknown option(s); `show_ex` provide next options(keys):\n"
                               "\t-a -- process all files (use by default)\n"
                               "\t-c -- process all C_type files\n"
                               "\t-p -- process all python_type files\n"
                               "\t-j -- process all java files\n"
                               "\t-t -- process all text files (hex analyze not provided)\n"
                               "\t-r -- recursive walk\n"
                               "\t-d=dir1,dir2...   -- specify target directories\n"
                               "\t-f=file1,file2... -- specify target files\n"
                               "\t-s=c,py... -- specify own file suffix (only letters)\n"
                               "\n";
/* GET_HELP() in the header file with extern help_msg*/

static const char c_suffix[]      = "c";
static const char python_suffix[] = "py";
static const char java_suffix[]   = "java";

/* IMPLEMENTATION */
int parse_flg(char **args, flags *flg,
                     int (**target_file_func)(const char *fname))
{
    flg->targ_dirs      = NULL;
    flg->targ_files     = NULL;
    flg->targ_suffix    = NULL;

    flg->is_python_type = 0;
    flg->is_java_type   = 0;
    flg->is_c_type      = 0;
    flg->is_non_b_type  = 0;
    flg->is_rec         = 0;
    flg->is_custom_type = 0;

    *target_file_func   = NULL;

    /* skip './prog' */
    while (*(++args)) {
        const char *key = *args;
        if (*key != '-' || !*(++key)) {
            GET_HELP();
            return 0;
        }

        for(; *key; key++) {
            switch(*key) {
                case 'a':
                case 'A':
                    if (!help_set_targ_file_ptr(all_files, target_file_func))
                        return 0;
                    break;
                case 'c':
                case 'C':
                    PRINT_NOT_IMPLEMENTED();
                    if (!help_set_targ_file_ptr(c_files, target_file_func))
                        return 0;
                    break;
                case 'p':
                case 'P':
                    PRINT_NOT_IMPLEMENTED();
                    break;
                case 'J':
                case 'j':
                    PRINT_NOT_IMPLEMENTED();
                    break;
                case 't':
                case 'T':
                    if (!help_set_targ_file_ptr(not_binares_files, target_file_func))
                        return 0;
                    break;
                case 'r':
                case 'R':
                    flg->is_rec = 1;
                    break;
                case 'd':
                case 'D':
                    PRINT_NOT_IMPLEMENTED();
                    return 0;
                    break;
                case 'f':
                case 'F':
                    PRINT_NOT_IMPLEMENTED();
                    return 0;
                    break;
                case 's':
                case 'S':
                    PRINT_NOT_IMPLEMENTED();
                    return 0;
                    break;
                default :
                    GET_HELP();
                    return 0;
            }
        }
    }

    *target_file_func = (!*target_file_func) ? all_files : *target_file_func;
    return 1;
}

#define BUILD_FULL_PATH(vec, pt, dnt) do { \
        vector_add_str(vec, pt); \
        vector_add_str(vec, dnt->d_name); \
} while(0)
int parse_dir(const char *path, const flags *flg,
                     int (*is_target_file)(const char *fname))
{
    DIR *dir;
    struct dirent *dent;

    vector *full_path = vector_new(255); /* most commonly size */
    if (!full_path) {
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

        vector_reset(full_path);
        BUILD_FULL_PATH(full_path, path, dent);

        if (dent->d_type == DT_DIR) {
            if (flg->is_rec) {
                vector_add_c(full_path, '/');
                parse_dir(vector_see_arr(full_path), flg, is_target_file);
            }
            continue;
        }

        if (is_target_file(dent->d_name))
            print_file(vector_see_arr(full_path));

    }

    closedir(dir);
    vector_dispose(full_path);
    return 1;
}


static int print_file(const char *name)
{
    int fd;

    WRITE_STR(STDOUT_FILENO, name);
    PRINT_BORDER(STDOUT_FILENO);

    fd = open(name, O_RDONLY);
    if (fd == -1) {
        perror(name);
        return 0;
    }
    
    fd_copy(STDOUT_FILENO, fd);
    close(fd);

    PRINT_BORDER(STDOUT_FILENO);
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

static int all_files(const char *name)
{
    return (*name) ? 1 : 0; /* name "" is incorrect */
}

static int c_files(const char *name)
{
    size_t len = strlen(name);
    if (len < 3) /* minimum one char to non suffix part */
        return 0;

    return ((name[len-1] == 'c' || name[len-1] == 'h') 
            && name[len-2] == '.') ? 1 : 0;
}

static int not_binares_files(const char *name)
{
    return (strstr(name, ".")) ? 1 : 0; /* if file has the dot, then it's probably non binaries */
}

static int help_set_targ_file_ptr(int (*target_find_func)(const char *fname),
                                  int (**target_find_ptr)(const char *fname))
{
    if (*target_find_ptr) {
        write(STDERR_FILENO, err_format_flags_msg, sizeof(err_format_flags_msg));
        return 0;
    } else {
        *target_find_ptr = target_find_func;
        return 1;
    }
}
