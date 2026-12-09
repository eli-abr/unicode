/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode.impl.h(1.0.1)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    uc_fput()

#include "../src/unicode.impl.h"
#include <assert.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void) {
    do {
        uc_file_t *f = uc_fopen("res/test_02/test.txt", "w");
        uc_fput(f, U'h');
        uc_fput(f, U'e');
        uc_fput(f, U'l');
        uc_fput(f, U'l');
        uc_fput(f, U'o');
        uc_fput(f, U' ');
        uc_fput(f, U'w');
        uc_fput(f, U'o');
        uc_fput(f, U'r');
        uc_fput(f, U'l');
        uc_fput(f, U'd');
        uc_fclose(f);
        int st = system("diff res/test_02/test.txt res/test_02/file_00.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    do {
        uc_file_t *f = uc_fopen("res/test_02/test.txt", "w");
        uc_fput(f, U'你');
        uc_fput(f, U'好');
        uc_fput(f, U',');
        uc_fput(f, U' ');
        uc_fput(f, U'世');
        uc_fput(f, U'界');
        uc_fclose(f);
        int st = system("diff res/test_02/test.txt res/test_02/file_01.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    return 0;
}