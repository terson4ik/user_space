#include "show_engine.h"
#include "../own_lib/vector.h"

int main(int argc, char **argv)
{
    flags flg; /* store in the stack */
    int (*target_type_func)(const char *);

    if (!parse_flg(argv, &flg, &target_type_func))
        return 1;

    /* by default, parse_dir return 0 if OK, then invert it and return its to OS */
    return !parse_dir("./", &flg, target_type_func);
}
