/* flags, parser argv, main engine, printing in stdOUT or stdERR */

#ifndef SHOW_FILES_H_SENTRY
#define SHOW_FILES_H_SENTRY

/* for print GET_HELP() */
#include <unistd.h>
#include <string.h>

/* allocation in stack, it has too small size */
typedef struct {
    char *targ_dirs;
    char *targ_files;
    char *targ_suffix;

    char *ignore_dirs;
    char *ignore_files;
    char *ignore_suffix;

    unsigned char is_bin_type : 1;
    unsigned char is_recursion : 1;
} flags;

int parse_flg(char **args, flags *flg);

int parse_dir(const char *path, const flags *flg);

extern const char help_msg[];
#define GET_HELP() write(STDERR_FILENO, help_msg, strlen(help_msg))

#endif
