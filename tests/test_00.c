/// @type:     test
/// @author:   Elias Abraham(eliasabrahamemail@gmail.com)
/// @target:   unicode_impl.h(2.0.0)
/// @rely:     [null]
/// @trust:    [null]
/// @check:    UC_look_len()
#include "../src/unicode.h"
#include "../src/unicode_impl.h"
#include <assert.h>
#include <string.h>
char buf[256];
int main(void) {
    assert(UC_look_len((UC_Utf8Byte *)"你好啊abc") == 6);
    assert(UC_look_len((UC_Utf8Byte *)"ハロー・ワールド") == 8);
    assert(UC_look_len((UC_Utf8Byte *)"hello world\n") == 12);
    assert(UC_look_len((UC_Utf8Byte *)"1234") == 4);
    assert(UC_look_len((UC_Utf8Byte *)"欢迎 世界") == 5);
    assert(UC_look_len((UC_Utf8Byte *)"") == 0);
    assert(UC_look_len((UC_Utf8Byte *)((char *)"你好 世界" + 1)) < 0);
    do {
        strncpy(buf, "你好", 255u);
        buf[1] = 'a';
        assert(UC_look_len((UC_Utf8Byte *)buf) < 0);
    } while (0);
    do {
        strncpy(buf, "ハロー・ワールド", 255);
        buf[2] = '1';
        assert(UC_look_len((UC_Utf8Byte *)buf) < 0);
    } while (0);
    return 0;
}
