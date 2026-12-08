/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode.impl.h(0.0.1)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    uc_look_len()

#include "../src/unicode.impl.h"
#include <assert.h>
#include <string.h>
char buffer[256];
int main(void) {
    assert(uc_look_len((byte_t *)"你好啊abc") == 6);
    assert(uc_look_len((byte_t *)"ハロー・ワールド") == 8);
    assert(uc_look_len((byte_t *)"hello world\n") == 12);
    assert(uc_look_len((byte_t *)"1234") == 4);
    assert(uc_look_len((byte_t *)"欢迎 世界") == 5);
    assert(uc_look_len((byte_t *)"") == 0);
    assert(uc_look_len((byte_t *)((char *)"你好 世界" + 1)) < 0);
    do {
        strncpy(buffer, "你好", 255u);
        buffer[1] = 'a';
        assert(uc_look_len((byte_t *)buffer) < 0);
    } while (0);
    do {
        strncpy(buffer, "ハロー・ワールド", 255);
        buffer[2] = '1';
        assert(uc_look_len((byte_t *)buffer) < 0);
    } while (0);
    return 0;
}
