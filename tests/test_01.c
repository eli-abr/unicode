/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode_impl.h(2.0.0)
/// @rely:     [null]
/// @trust:    UC_File_new() UC_File_free()
/// @check:    UC_File_get()
#include "../src/unicode.h"
#include "../src/unicode_impl.h"
#include <assert.h>

int main(void) {
    do {
        UC_File *f = UC_File_new("res/test_01/file_00.txt", "r");
        UC_Unicode v;
        assert(f != nullptr);
        assert(UC_File_get(f, &v) && v == 0x4f60u); // '你'
        assert(UC_File_get(f, &v) && v == 0x597du); // '好'
        assert(UC_File_get(f, &v) && v == 0x002cu); // ','
        assert(UC_File_get(f, &v) && v == 0x0020u); // ' '
        assert(UC_File_get(f, &v) && v == 0x4e16u); // '世'
        assert(UC_File_get(f, &v) && v == 0x754cu); // '界'
        UC_File_free(f);
    } while (0);
    do {
        UC_File *f = UC_File_new("res/test_01/file_01.txt", "r");
        UC_Unicode v;
        assert(f != nullptr);
        assert(UC_File_get(f, &v) && v == UC_EOF);
        UC_File_free(f);
    } while (0);
    do {
        UC_File *f = UC_File_new("res/test_01/file_02.txt", "r");
        UC_Unicode v;
        assert(f != nullptr);
        assert(UC_File_get(f, &v) && v == U'内');
        assert(UC_File_get(f, &v) && v == U'容');
        assert(UC_File_get(f, &v) && v == U'a');
        assert(UC_File_get(f, &v) && v == U'b');
        assert(UC_File_get(f, &v) && v == U'c');
        assert(UC_File_get(f, &v) && v == UC_EOF);
        UC_File_free(f);
    } while (0);
    return 0;
}
