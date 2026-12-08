/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode.impl.h(0.0.1)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    uc_fput()

#include "../src/unicode.impl.h"
#include <assert.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void) {
    do {
        uc_file_t *file = uc_fopen("res/test_02/test.txt", "w");
        uc_fput(file, U'h');
        uc_fput(file, U'e');
        uc_fput(file, U'l');
        uc_fput(file, U'l');
        uc_fput(file, U'o');
        uc_fput(file, U' ');
        uc_fput(file, U'w');
        uc_fput(file, U'o');
        uc_fput(file, U'r');
        uc_fput(file, U'l');
        uc_fput(file, U'd');
        uc_fclose(file);
        int st = system("diff res/test_02/test.txt res/test_02/file_00.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    do {
        uc_file_t *file = uc_fopen("res/test_02/test.txt", "w");
        uc_fput(file, U'你');
        uc_fput(file, U'好');
        uc_fput(file, U',');
        uc_fput(file, U' ');
        uc_fput(file, U'世');
        uc_fput(file, U'界');
        uc_fclose(file);
        int st = system("diff res/test_02/test.txt res/test_02/file_01.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    return 0;
}