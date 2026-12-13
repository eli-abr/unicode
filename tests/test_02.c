/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode_impl.h(2.0.0)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    UC_File_put()
#include "../src/unicode.h"
#include "../src/unicode_impl.h"
#include <assert.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void) {
    do {
        UC_File *f = UC_File_new("res/test_02/test.txt", "w");
        UC_File_put(f, U'h');
        UC_File_put(f, U'e');
        UC_File_put(f, U'l');
        UC_File_put(f, U'l');
        UC_File_put(f, U'o');
        UC_File_put(f, U' ');
        UC_File_put(f, U'w');
        UC_File_put(f, U'o');
        UC_File_put(f, U'r');
        UC_File_put(f, U'l');
        UC_File_put(f, U'd');
        UC_File_free(f);
        int st = system("diff res/test_02/test.txt res/test_02/file_00.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    do {
        UC_File *f = UC_File_new("res/test_02/test.txt", "w");
        UC_File_put(f, U'你');
        UC_File_put(f, U'好');
        UC_File_put(f, U',');
        UC_File_put(f, U' ');
        UC_File_put(f, U'世');
        UC_File_put(f, U'界');
        UC_File_free(f);
        int st = system("diff res/test_02/test.txt res/test_02/file_01.txt");
        WIFEXITED(st);
        assert(WEXITSTATUS(st) == 0);
    } while (0);
    return 0;
}