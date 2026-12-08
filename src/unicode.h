/// @type:    interface
/// @file:    unicode.h
/// @version: 0.0.1
/// @author:  Elias Abraham(eliasabrahamemail@gmail.com)
/// @rely:    unicode.impl.h(0.0.1)
#pragma once

#include <stdint.h>
#include <stdio.h>

#define UC_EOF     ((uint32_t)-1)
#define UC_ERR     ((uint32_t)-2)
#define UC_EMPTY   ((uint32_t)-3)
#define UC_AGE_MIN ((uint32_t)0xd8'00u)
#define UC_AGE_MAX ((uint32_t)0xdf'ffu)
#define UC_MAX     ((uint32_t)0x10'ff'ffu)
typedef union unicode unicode_t;
union unicode {
    uint32_t u32;
    struct {
        uint32_t t1 : 6;
        uint32_t t2 : 6;
        uint32_t t3 : 6;
        uint32_t t4 : 6;
        uint32_t t5 : 6;
        uint32_t _  : 2;
    };
    struct {
        uint32_t l : 8; // 7有效位
        uint32_t _ : 24;
    } b1;
    struct {
        uint32_t t : 6;
        uint32_t l : 6; // 5有效位
        uint32_t _ : 20;
    } b2;
    struct {
        uint32_t t : 12;
        uint32_t l : 5; // 4有效位
        uint32_t _ : 15;
    } b3;
    struct {
        uint32_t t : 18;
        uint32_t l : 4; // 3有效位
        uint32_t _ : 10;
    } b4;
};
typedef struct utf8 utf8_t;

struct utf8 {
    union {
        uint32_t u32;
        char str[4];
        struct {
            uint32_t l: 8;
            uint32_t t1: 6;
            uint32_t h1: 2;
            uint32_t t2: 6;
            uint32_t h2: 2;
            uint32_t t3: 6;
            uint32_t h3: 2;
        };
        struct {
            uint32_t l: 8;
            uint32_t _: 24;
        } b1;
        struct {
            uint32_t l: 6;
            uint32_t hl: 2;
            uint32_t _: 24;
        } b2;
        struct {
            uint32_t l: 5;
            uint32_t hl: 3;
            uint32_t _: 24;
        } b3;
        struct {
            uint32_t l: 4;
            uint32_t hl: 4;
            uint32_t _: 24;
        } b4;
    };
    int part;
};
typedef uint8_t byte_t;
typedef uint8_t lead_byte_t;
typedef uint8_t trailing_byte_t;
typedef struct uc_file uc_file_t;
struct uc_file {
    FILE *fp;
    uint32_t tmp;
};

extern int uc_look_width(byte_t b);
extern int uc_look_len(byte_t *s);
extern int uc_look_part(uint32_t u);
extern bool uc_convert_utf8(uint32_t __src, utf8_t *__dst);

extern uc_file_t *uc_fopen(const char *restrict __fp, const char *restrict __mod);
extern void uc_fclose(uc_file_t *uf);
extern uint32_t uc_fget(uc_file_t *uf);
extern void uc_funget(uc_file_t *uf, uint32_t u);
extern void uc_fput(uc_file_t *uf, uint32_t u);
