/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode.impl.h(0.0.1)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    uc_fget()

#include "../src/unicode.impl.h"
#include <assert.h>

int main(void) {
    do {
        uc_file_t *fp = uc_fopen("res/test_01/file_00.txt", "r");
        assert(fp != nullptr);
        assert(uc_fget(fp) == 0x4f60u); // '你'
        assert(uc_fget(fp) == 0x597du); // '好'
        assert(uc_fget(fp) == 0x002cu); // ','
        assert(uc_fget(fp) == 0x0020u); // ' '
        assert(uc_fget(fp) == 0x4e16u); // '世'
        assert(uc_fget(fp) == 0x754cu); // '界'
        uc_fclose(fp);
    } while (0);
    do {
        uc_file_t *fp = uc_fopen("res/test_01/file_01.txt", "r");
        assert(fp != nullptr);
        assert(uc_fget(fp) == UC_EOF);
        uc_fclose(fp);
    } while (0);
    do {
        uc_file_t *fp = uc_fopen("res/test_01/file_02.txt", "r");
        assert(fp != nullptr);
        assert(uc_fget(fp) == U'内');
        assert(uc_fget(fp) == U'容');
        assert(uc_fget(fp) == U'a');
        assert(uc_fget(fp) == U'b');
        assert(uc_fget(fp) == U'c');
        assert(uc_fget(fp) == UC_EOF);
        uc_fclose(fp);
    } while (0);
    return 0;
}
