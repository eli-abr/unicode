/// @type:    impl
/// @file:    unicode.impl.h
/// @version: 2.0.0
/// @author:  Elias Abraham(eliasabrahamemail@gmail.com)
/// @rely:    unicode.h(2.0.0)
#ifndef UNICODE_IMPL_H
#define UNICODE_IMPL_H "2.0.0"
#include "unicode.h"
#include <stdlib.h>

static_assert(__STDC_VERSION__ >= 202311L, "this project requires C23");

static
bool UC_UnicodeUnion_set_trailing(UC_UnicodeUnion *p__self, UC_Utf8Tail p__trailing, int p__index) {
    if (p__index == 1)      p__self->t1 = p__trailing;
    else if (p__index == 2) p__self->t2 = p__trailing;
    else if (p__index == 3) p__self->t3 = p__trailing;
    else return false;
    return true;
}
static
bool UC_UnicodeUnion_set_lead(UC_UnicodeUnion *p__self, UC_Utf8Lead p__lead, int p__width) {
    if (p__width == 1)      p__self->b1.l = p__lead;
    else if (p__width == 2) p__self->b2.l = p__lead;
    else if (p__width == 3) p__self->b3.l = p__lead;
    else if (p__width == 4) p__self->b4.l = p__lead;
    else return false;
    return true;
}
int UC_look_width(UC_Utf8Lead p__lead) {
    if (p__lead < 0x80u) return 1; /* 0xxx'xxxx 7*/ /* 7 + 6 * 0 => 7               */
    if (p__lead < 0xc0u) return 0; /* 10xx'xxxx 6*/ /* None                         */
    if (p__lead < 0xe0u) return 2; /* 110x'xxxx 5*/ /* 5 + 6 * 1 => 11 => 1 + 5 * 2 */ 
    if (p__lead < 0xf0u) return 3; /* 1110'xxxx 4*/ /* 4 + 6 * 2 => 16 => 1 + 5 * 3 */
    if (p__lead < 0xf8u) return 4; /* 1111'0xxx 3*/ /* 3 + 6 * 3 => 21 => 1 + 5 * 4 */
    return -1;
}
int UC_look_len(UC_Utf8Byte *p__str) {
    int len, width;
    for (len = 0; *p__str != 0x00u; ++len) {
        width = UC_look_width(*p__str);
        if (width <= 0) return -1;
        for (++p__str; --width; ++p__str) {
            if (UC_look_width(*p__str)) return -2;
        }
    }
    return len;
}
int UC_look_part(UC_Unicode p__value) {
    if (p__value < 0x7fu)               return 1;
    else if (p__value < 0x07'ffu)       return 2;
    else if (p__value < 0xff'ffu)       return 3;
    else if (p__value < 0x10'ff'ffu)    return 4;
    return -1;
}
bool UC_Utf8Union_extract_unicode(UC_Utf8Union *p__self, UC_Unicode p__src) {
    UC_UnicodeUnion uu = {.u = p__src};
    p__self->u = 0u;
    p__self->part = UC_look_part(p__src);
    if (p__self->part == 0) return false;
    if (p__self->part == 1) {
        p__self->bs[0] = uu.b1.l;
    } else if (p__self->part == 2) {
        p__self->b2.hl = 3u;
        p__self->h1 = 2u;
        p__self->b2.l = uu.b2.l;
        p__self->t1 = uu.t1;
    } else if (p__self->part == 3) {
        p__self->b3.hl = 7u;
        p__self->h1 = 2u;
        p__self->h2 = 2u;
        p__self->b3.l = uu.b3.l;
        p__self->t1 = uu.t2;
        p__self->t2 = uu.t1;
    } else if (p__self->part == 4) {
        p__self->b4.hl = 15u;
        p__self->h1 = 2u;
        p__self->h2 = 2u;
        p__self->h3 = 2u;
        p__self->b4.l = uu.b4.l;
        p__self->t1 = uu.t3;
        p__self->t2 = uu.t2;
        p__self->t3 = uu.t1;
    }
    return true;
}
UC_File *UC_File_new(const char *restrict p__filename, const char *restrict p__modes) {
    UC_File *file = malloc(sizeof(UC_File));
    file->fp = fopen(p__filename, p__modes);
    file->save_end = UC_EMPTY;
    return file;
}
void UC_File_free(UC_File *p__self) {
    fclose(p__self->fp);
    free(p__self);
}
bool UC_File_get(UC_File *restrict p__self, UC_Unicode *restrict p__dst) {
    if (p__self->save_end != UC_EMPTY) return *p__dst = p__self->save_end, p__self->save_end = UC_EMPTY, true;
    UC_UnicodeUnion uu = {};
    int c = fgetc(p__self->fp);
    if (c == EOF) return *p__dst = UC_EOF, true;
    int width = UC_look_width((UC_Utf8Lead)c);
    if (width <= 0) return false;
    if (width == 1) return *p__dst = (UC_Unicode)c, true;
    UC_UnicodeUnion_set_lead(&uu, (UC_Utf8Lead)c, width);
    for (; --width; ) {
        c = fgetc(p__self->fp);
        if (c == EOF) return false;
        if (UC_look_width((UC_Utf8Lead)c)) return false;
        UC_UnicodeUnion_set_trailing(&uu, (UC_Utf8Tail)c, width);
    }
    return *p__dst = uu.u, true;
}
void UC_File_unget(UC_File *p__self, UC_Unicode p__value) {
    p__self->save_end = p__value;
}
void UC_File_put(UC_File *p__self, UC_Unicode p__src) {
    UC_Utf8Union dst = {};
    if (!UC_Utf8Union_extract_unicode(&dst, p__src)) return;
    for (int i = 0; i < dst.part; ++i) {
        fputc(dst.bs[i], p__self->fp);
    }
}

#endif
