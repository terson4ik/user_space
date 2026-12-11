/* flags, parser argv, main engine, printing in stdOUT or stdERR */

#ifndef SHOW_FILES_H_SENTRY
#define SHOW_FILES_H_SENTRY

typedef struct {
    char *init_path;

    char *targ_dirs;
    char *targ_files;
    char *targ_suffix;

    char *ignore_dirs;
    char *ignore_files;
    char *ignore_suffix;

    unsigned char is_bin_type : 1;
    unsigned char is_recursion : 1;
} flags;

void get_show_files_help(void);

int parse_flg(char **args, flags *flg);
int parse_dir(const char *path, const flags *flg);


#endif
