#include "show_engine.h"

int main(int argc, char **argv)
{
    flags flg;

    if (!parse_flg(argv, &flg)) {
        get_show_files_help();
        return 1;
    }

    /* parse_dir return 1 if OK, then invert it and return it to OS */
    return !parse_dir(flg.init_path, &flg);
}
