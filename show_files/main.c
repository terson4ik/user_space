#include "show_engine.h"
#include "../own_lib/vector.h"

int main(int argc, char **argv)
{
    flags flg; /* store in the stack */

    if (!parse_flg(argv, &flg)) {
        GET_HELP();
        return 1;
    }

    /* by default, parse_dir return 1 if OK, then invert it and return its to OS */
    return !parse_dir("./", &flg);
}
