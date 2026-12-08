/* flags, parser argv, main engine 
 * in *.c file storage the ptrs to functions */

#ifndef SHOW_FILES_H_SENTRY
#define SHOW_FILES_H_SENTRY

typedef struct {
    char *targ_dirs;
    char *targ_files;
    char *targ_suffix;
    unsigned char is_c_type      : 1;
    unsigned char is_python_type : 1;
    unsigned char is_java_type   : 1;
    unsigned char is_non_b_type  : 1;
    unsigned char is_rec         : 1;
    unsigned char is_custom_type : 1;
} flags;

int parse_flg(char **args, flags *flg,
                     int (**target_file_func)(const char *fname));

int parse_dir(const char *path, const flags *flg,
                     int (*is_target_file)(const char *fname));

extern const char help_msg[];
#define GET_HELP() write(STDERR_FILENO, help_msg, sizeof(help_msg)-1)

#endif
