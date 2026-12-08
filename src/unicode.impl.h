/// @type:    impl
/// @file:    unicode.impl.h
/// @version: 0.0.1
/// @author:  Elias Abraham(eliasabrahamemail@gmail.com)
/// @rely:    [null]

#pragma once
#include "unicode.h"
#include <stdlib.h>

static_assert(__STDC_VERSION__ >= 202311L, "this project requires C23");

static
bool uc_unicode_set_trailing(unicode_t *uc, trailing_byte_t t, int n) {
    if (n == 1)      uc->t1 = t;
    else if (n == 2) uc->t2 = t;
    else if (n == 3) uc->t3 = t;
    else return false;
    return true;
}
static
bool uc_unicode_set_lead(unicode_t *uc, lead_byte_t l, int width) {
    if (width == 1)      uc->b1.l = l;
    else if (width == 2) uc->b2.l = l;
    else if (width == 3) uc->b3.l = l;
    else if (width == 4) uc->b4.l = l;
    else return false;
    return true;
}
uc_file_t *uc_fopen(const char *restrict __filename, const char *restrict __modes) {
    uc_file_t *uf = malloc(sizeof(uc_file_t));
    uf->fp = fopen(__filename, __modes);
    uf->tmp = UC_EMPTY;
    return uf;
}
void uc_fclose(uc_file_t *uf) {
    fclose(uf->fp);
    free(uf);
}
int uc_look_width(byte_t b) {
    if (b < 0x80u) return 1; /* 0xxx'xxxx 7*/ /* 7 + 6 * 0 => 7               */
    if (b < 0xc0u) return 0; /* 10xx'xxxx 6*/ /* None                         */
    if (b < 0xe0u) return 2; /* 110x'xxxx 5*/ /* 5 + 6 * 1 => 11 => 1 + 5 * 2 */ 
    if (b < 0xf0u) return 3; /* 1110'xxxx 4*/ /* 4 + 6 * 2 => 16 => 1 + 5 * 3 */
    if (b < 0xf8u) return 4; /* 1111'0xxx 3*/ /* 3 + 6 * 3 => 21 => 1 + 5 * 4 */
    return -1;
}
int uc_look_part(uint32_t u) {
    if (u < 0x7fu)               return 1;
    else if (u < 0x07'ffu)       return 2;
    else if (u < 0xff'ffu)       return 3;
    else if (u < 0x10'ff'ffu)    return 4;
    return -1;
}
int uc_look_len(byte_t *s) {
    int len, width;
    for (len = 0; *s != 0x00u; ++len) {
        width = uc_look_width(*s);
        if (width <= 0) return -1;
        for (++s; --width; ++s) {
            if (uc_look_width(*s)) return -2;
        }
    }
    return len;
}
uint32_t uc_fget(uc_file_t *uf) {
    unicode_t uc = {};
    if (uf->tmp != UC_EMPTY) {
        uc.u32 = uf->tmp;
        uf->tmp = UC_EMPTY;
        return uc.u32;
    }
    int c = fgetc(uf->fp);
    if (c == EOF) return UC_EOF;
    int width = uc_look_width((byte_t)c);
    if (width <= 0) return UC_ERR;
    if (width == 1) return (uint32_t)c;
    uc_unicode_set_lead(&uc, (uint8_t)c, width);
    for (; --width; ) {
        c = fgetc(uf->fp);
        if (c == EOF) return UC_EOF;
        if (uc_look_width((byte_t)c)) return UC_ERR;
        uc_unicode_set_trailing(&uc, (byte_t)c, width);
    }
    return uc.u32;
}
void uc_funget(uc_file_t *uf, uint32_t u) {
    uf->tmp = u;
}
void uc_fput(uc_file_t *__ucfile, uint32_t __src) {
    utf8_t dst;
    if (!uc_convert_utf8(__src, &dst)) return;
    for (int i = 0; i < dst.part; ++i) {
        fputc(dst.str[i], __ucfile->fp);
    }
}
bool uc_convert_utf8(uint32_t __src, utf8_t *__dst) {
    unicode_t uc = {.u32 = __src};
    __dst->u32 = 0u;
    __dst->part = uc_look_part(__src);
    if (__dst->part == 0) return false;
    if (__dst->part == 1) {
        __dst->str[0] = uc.b1.l;
    } else if (__dst->part == 2) {
        __dst->b2.hl = 3u;
        __dst->h1 = 2u;
        __dst->b2.l = uc.b2.l;
        __dst->t1 = uc.t1;
    } else if (__dst->part == 3) {
        __dst->b3.hl = 7u;
        __dst->h1 = 2u;
        __dst->h2 = 2u;
        __dst->b3.l = uc.b3.l;
        __dst->t1 = uc.t2;
        __dst->t2 = uc.t1;
    } else if (__dst->part == 4) {
        __dst->b4.hl = 15u;
        __dst->h1 = 2u;
        __dst->h2 = 2u;
        __dst->h3 = 2u;
        __dst->b4.l = uc.b4.l;
        __dst->t1 = uc.t3;
        __dst->t2 = uc.t2;
        __dst->t3 = uc.t1;
    }
    return true;
}
