/// @type:    impl
/// @file:    unicode.impl.h
/// @version: 1.0.1
/// @author:  Elias Abraham(eliasabrahamemail@gmail.com)
/// @rely:    unicode.h(1.0.1)
#ifndef UNICODE_IMPL_H
#define UNICODE_IMPL_H "1.0.1"
#include "unicode.h"
#include <stdlib.h>

static_assert(__STDC_VERSION__ >= 202311L, "this project requires C23");

static
bool uc_unicode_set_trailing(unicode_t *p__code, trailing_byte_t p__trailing, int p__index) {
    if (p__index == 1)      p__code->t1 = p__trailing;
    else if (p__index == 2) p__code->t2 = p__trailing;
    else if (p__index == 3) p__code->t3 = p__trailing;
    else return false;
    return true;
}
static
bool uc_unicode_set_lead(unicode_t *p__code, lead_byte_t p__lead, int p__width) {
    if (p__width == 1)      p__code->b1.l = p__lead;
    else if (p__width == 2) p__code->b2.l = p__lead;
    else if (p__width == 3) p__code->b3.l = p__lead;
    else if (p__width == 4) p__code->b4.l = p__lead;
    else return false;
    return true;
}
int uc_look_width(lead_byte_t p__lead) {
    if (p__lead < 0x80u) return 1; /* 0xxx'xxxx 7*/ /* 7 + 6 * 0 => 7               */
    if (p__lead < 0xc0u) return 0; /* 10xx'xxxx 6*/ /* None                         */
    if (p__lead < 0xe0u) return 2; /* 110x'xxxx 5*/ /* 5 + 6 * 1 => 11 => 1 + 5 * 2 */ 
    if (p__lead < 0xf0u) return 3; /* 1110'xxxx 4*/ /* 4 + 6 * 2 => 16 => 1 + 5 * 3 */
    if (p__lead < 0xf8u) return 4; /* 1111'0xxx 3*/ /* 3 + 6 * 3 => 21 => 1 + 5 * 4 */
    return -1;
}
int uc_look_len(byte_t *p__str) {
    int len, width;
    for (len = 0; *p__str != 0x00u; ++len) {
        width = uc_look_width(*p__str);
        if (width <= 0) return -1;
        for (++p__str; --width; ++p__str) {
            if (uc_look_width(*p__str)) return -2;
        }
    }
    return len;
}
int uc_look_part(uint32_t p__value) {
    if (p__value < 0x7fu)               return 1;
    else if (p__value < 0x07'ffu)       return 2;
    else if (p__value < 0xff'ffu)       return 3;
    else if (p__value < 0x10'ff'ffu)    return 4;
    return -1;
}
bool uc_convert_utf8(uint32_t p__src, utf8_t *p__dst) {
    unicode_t uc = {.u32 = p__src};
    p__dst->u32 = 0u;
    p__dst->part = uc_look_part(p__src);
    if (p__dst->part == 0) return false;
    if (p__dst->part == 1) {
        p__dst->str[0] = uc.b1.l;
    } else if (p__dst->part == 2) {
        p__dst->b2.hl = 3u;
        p__dst->h1 = 2u;
        p__dst->b2.l = uc.b2.l;
        p__dst->t1 = uc.t1;
    } else if (p__dst->part == 3) {
        p__dst->b3.hl = 7u;
        p__dst->h1 = 2u;
        p__dst->h2 = 2u;
        p__dst->b3.l = uc.b3.l;
        p__dst->t1 = uc.t2;
        p__dst->t2 = uc.t1;
    } else if (p__dst->part == 4) {
        p__dst->b4.hl = 15u;
        p__dst->h1 = 2u;
        p__dst->h2 = 2u;
        p__dst->h3 = 2u;
        p__dst->b4.l = uc.b4.l;
        p__dst->t1 = uc.t3;
        p__dst->t2 = uc.t2;
        p__dst->t3 = uc.t1;
    }
    return true;
}
uc_file_t *uc_fopen(const char *restrict p__filename, const char *restrict p__modes) {
    uc_file_t *file = malloc(sizeof(uc_file_t));
    file->fp = fopen(p__filename, p__modes);
    file->tmp = UC_EMPTY;
    return file;
}
void uc_fclose(uc_file_t *p__file) {
    fclose(p__file->fp);
    free(p__file);
}
bool uc_fget(uc_file_t *restrict p__file, uint32_t *restrict p__dst) {
    if (p__file->tmp != UC_EMPTY) return *p__dst = p__file->tmp, p__file->tmp = UC_EMPTY, true;
    unicode_t uc = {};
    int c = fgetc(p__file->fp);
    if (c == EOF) return *p__dst = UC_EOF, true;
    int width = uc_look_width((byte_t)c);
    if (width <= 0) return false;
    if (width == 1) return *p__dst = (uint32_t)c, true;
    uc_unicode_set_lead(&uc, (uint8_t)c, width);
    for (; --width; ) {
        c = fgetc(p__file->fp);
        if (c == EOF) return false;
        if (uc_look_width((byte_t)c)) return false;
        uc_unicode_set_trailing(&uc, (byte_t)c, width);
    }
    return *p__dst = uc.u32, true;
}
void uc_funget(uc_file_t *p__file, uint32_t p__value) {
    p__file->tmp = p__value;
}
void uc_fput(uc_file_t *p__file, uint32_t p__src) {
    utf8_t dst;
    if (!uc_convert_utf8(p__src, &dst)) return;
    for (int i = 0; i < dst.part; ++i) {
        fputc(dst.str[i], p__file->fp);
    }
}

#endif
