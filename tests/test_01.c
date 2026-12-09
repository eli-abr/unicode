/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode.impl.h(1.0.1)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    uc_fget()

#include "../src/unicode.impl.h"
#include <assert.h>

int main(void) {
    do {
        uc_file_t *f = uc_fopen("res/test_01/file_00.txt", "r");
        uint32_t v;
        assert(f != nullptr);
        assert(uc_fget(f, &v) && v == 0x4f60u); // '你'
        assert(uc_fget(f, &v) && v == 0x597du); // '好'
        assert(uc_fget(f, &v) && v == 0x002cu); // ','
        assert(uc_fget(f, &v) && v == 0x0020u); // ' '
        assert(uc_fget(f, &v) && v == 0x4e16u); // '世'
        assert(uc_fget(f, &v) && v == 0x754cu); // '界'
        uc_fclose(f);
    } while (0);
    do {
        uc_file_t *f = uc_fopen("res/test_01/file_01.txt", "r");
        uint32_t v;
        assert(f != nullptr);
        assert(uc_fget(f, &v) && v == UC_EOF);
        uc_fclose(f);
    } while (0);
    do {
        uc_file_t *f = uc_fopen("res/test_01/file_02.txt", "r");
        uint32_t v;
        assert(f != nullptr);
        assert(uc_fget(f, &v) && v == U'内');
        assert(uc_fget(f, &v) && v == U'容');
        assert(uc_fget(f, &v) && v == U'a');
        assert(uc_fget(f, &v) && v == U'b');
        assert(uc_fget(f, &v) && v == U'c');
        assert(uc_fget(f, &v) && v == UC_EOF);
        uc_fclose(f);
    } while (0);
    return 0;
}
