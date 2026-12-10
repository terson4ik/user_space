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
#define FIRST_CHAPT_FILE 1024
#define MAX_PATH 255 /* vector will extended */

const char help_msg[] = "unknown option(s):\n"
    "`show_ex` provide next options(keys):\n"
    "\t-a -- process all the files (with binaries)\n"
    "\t-t -- process only text files (use by default)\n" 
    "\t-r -- recursive walk\n\n"
    "\t-d=dir1,dir2...   -- specify target directories\n"
    "\t-f=file1,file2... -- specify target files\n"
    "\t-s=c,py...        -- specify target suffixes (without dots!)\n\n"
    "\t-D=.git,security,...    -- ignoring selected directories\n"
    "\t-F=prog.bin,game.exe... -- ignoring selected files\n"
    "\t-S=jpg,png...           -- ignoring selected suffixes (without dots!)\n"
"\n";
/* GET_HELP() in the header file with extern help_msg */

/* by default I choose 80 chars of '~' */
static const char border[] = "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

#define PRINT_BORDER(fd) write(fd, border, sizeof(border)-1)
#define WRITE_STR(fd, str) write(fd, str, strlen(str))

static void flags_zero_init(flags *flg);
static int is_text_file(const char *name);
static int check_word_by_filter(const char *filter_str, const char *word);
static int check_suffix_by_filter(const char *filter_str, const char *word);
static int valid_flag_list(const char *str);
static int key_is_list(const char *str);

static int print_file(const char *name);
static int fd_copy(int dest, int src);

/* pasts here `ifNdef` if need */
#ifdef NEW_FEATURE
static const char not_implement_msg[] = "not implemented yet...\nexiting...\n";
#  define PRINT_NOT_IMPLEMENTED() write(STDERR_FILENO, not_implement_msg, sizeof(not_implement_msg)-1);
#endif

int parse_flg(char **args, flags *flg)
{
    flags_zero_init(flg);

    /* skip './prog' */
    while (*(++args)) {
        char *key = *args; /* of course, it not changes */
        if (*key != '-' || !*(++key))
            return 0;

        for(; *key; key++) {
            char is_list_option = 0;
            if (key_is_list(key) && !valid_flag_list(key))
                return 0;

            switch(*key) {
                case 't': /* only text */
                case 'T': flg->is_bin_type = 0; break;

                case 'a': /* it also reads bin */
                case 'A': flg->is_bin_type = 1; break;

                case 'r': /* recursion */
                case 'R': flg->is_recursion = 1; break;

        /* key[0]='a', key[1]='=', key[2]=start */
                case 'd': flg->targ_dirs     = key+2; is_list_option = 1; break;
                case 'f': flg->targ_files    = key+2; is_list_option = 1; break;
                case 's': flg->targ_suffix   = key+2; is_list_option = 1; break;

                case 'D': flg->ignore_dirs   = key+2; is_list_option = 1; break;
                case 'F': flg->ignore_files  = key+2; is_list_option = 1; break;
                case 'S': flg->ignore_suffix = key+2; is_list_option = 1; break;

                case 'H': /* help */
                case 'h': return 0;

                default : return 0;
            }

            if (is_list_option)
                break;
        }
    }

    return 1;
}

#define BUILD_FULL_PATH(vec, pt, dnt) do { \
        vector_add_str(vec, pt); \
        vector_add_str(vec, dnt->d_name); \
} while(0)
int parse_dir(const char *path, const flags *flg)
{
    struct dirent *dent;
    DIR *dir;

    vector *full_path = vector_new(MAX_PATH);
    if (!full_path) {
        perror("malloc");
        return 0;
    }

    dir = opendir(path);
    if (!dir) {
        perror(path);
        vector_dispose(full_path);
        return 0;
    }

    while ((dent = readdir(dir))) {
        if (strcmp(dent->d_name, ".") == 0 || strcmp(dent->d_name, "..") == 0)
            continue;

        vector_reset(full_path);
        BUILD_FULL_PATH(full_path, path, dent);

        if (dent->d_type == DT_DIR) {
            if (flg->is_recursion) {
                if (flg->ignore_dirs && check_word_by_filter(flg->ignore_dirs, dent->d_name))
                    continue;
                if (flg->targ_dirs && !check_word_by_filter(flg->targ_dirs, dent->d_name))
                    continue;
                vector_add_c(full_path, '/');
                parse_dir(vector_see_arr(full_path), flg);
            }
            continue;
        }

        if (!flg->is_bin_type)
            if (!is_text_file(vector_see_arr(full_path)))
                continue;

        if (flg->ignore_files && check_word_by_filter(flg->ignore_files, dent->d_name))
            continue;
        if (flg->ignore_suffix && check_suffix_by_filter(flg->ignore_suffix, dent->d_name))
            continue;
        if (flg->targ_files && !check_word_by_filter(flg->targ_files, dent->d_name))
            continue;
        if (flg->targ_suffix && !check_suffix_by_filter(flg->targ_suffix, dent->d_name))
            continue;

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

static int check_word_by_filter(const char *filter_str, const char *word)
{
    if (!word || !filter_str)
        return 0;

    while (*filter_str) {
        const char *word_runner = word;
        for  (; 1; filter_str++, word_runner++) {
            if ((*filter_str == ',' || *filter_str == '\0') && *word_runner == '\0')
                return 1;
            if (*word_runner != *filter_str)
                break;
        }

        for (; *filter_str != ',' && *filter_str != '\0'; filter_str++)
        {}
        filter_str = (*filter_str == ',') ? filter_str+1 : filter_str;
    }
    return 0;
}

static int check_suffix_by_filter(const char *filter_str, const char *word)
{
    const char *suffix = NULL;
    const char *runner;
    if (!word || !filter_str)
        return 0;

    runner = (*word == '.') ? word+1 : word;
    for (; *runner; runner++)
        if (*runner == '.')
            suffix = runner + 1; /* without the dot */

    return (!suffix) ? 0 : check_word_by_filter(filter_str, suffix);
}

static int is_text_file(const char *name)
{
    char buf[FIRST_CHAPT_FILE];
    int i, count, text, fd;

    fd = open(name, O_RDONLY);
    if (fd == -1) {
        perror(name);
        return 0;
    }

    count = read(fd, buf, FIRST_CHAPT_FILE);
    if (count == -1) {
        perror(name);
        close(fd);
        return 0;
    }
    close(fd);

    text = 1;
    for (i = 0; i < count; i++) {
        if (!buf[i]) {
            text = 0;
            break;
        }
    }

    return text;
}

static void flags_zero_init(flags *flg)
{
    flg->targ_dirs      = NULL;
    flg->targ_files     = NULL;
    flg->targ_suffix    = NULL;

    flg->ignore_dirs    = NULL;
    flg->ignore_files   = NULL;
    flg->ignore_suffix  = NULL;

    flg->is_bin_type    = 0;
    flg->is_recursion   = 0;
}

static int valid_flag_list(const char *str)
{
    return str[1] == '=' && str[2] != '\0' && str[2] != ',';
}

static int key_is_list(const char *key)
{
    return *key == 'd' || *key == 'D' ||
           *key == 'f' || *key == 'F' ||
           *key == 's' || *key == 'S';
}
