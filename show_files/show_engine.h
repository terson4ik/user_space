/* flags, parser argv, main engine, printing in stdOUT or stdERR */

#ifndef SHOW_FILES_H_SENTRY
#define SHOW_FILES_H_SENTRY

/* allocation in stack, it has too small size */
struct flags_tag {
    char *targ_dirs;
    char *targ_files;
    char *targ_suffix;

    char *ignore_dirs;
    char *ignore_files;
    char *ignore_suffix;

    unsigned char is_text_type : 1;
    unsigned char is_rec       : 1;
};

int parse_flg(char **args, flags *flg,
                     int (**target_file_func)(const char *fname));

int parse_dir(const char *path, const flags *flg,
                     int (*is_target_file)(const char *fname));

extern const char help_msg[];
#define GET_HELP() write(STDERR_FILENO, help_msg, sizeof(help_msg)-1)

#endif
