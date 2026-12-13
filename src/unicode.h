/// @type:    interface
/// @file:    unicode.h
/// @version: 2.0.0
/// @author:  Elias Abraham(eliasabrahamemail@gmail.com)
/// @rely:    unicode.impl.h(2.0.0)
#ifndef UNICODE_H
#define UNICODE_H "2.0.0"

#include <stdint.h>
#include <stdio.h>

#define UC_EOF     ((uint32_t)-1)
#define UC_EMPTY   ((uint32_t)-2)
#define UC_AGE_MIN ((uint32_t)0xd8'00u)
#define UC_AGE_MAX ((uint32_t)0xdf'ffu)
#define UC_MAX     ((uint32_t)0x10'ff'ffu)

typedef uint32_t UC_Unicode;
typedef uint8_t UC_Utf8Byte;
typedef uint8_t UC_Utf8Lead;
typedef uint8_t UC_Utf8Tail;
typedef union {
    UC_Unicode u;
    struct {
        UC_Unicode t1 : 6;
        UC_Unicode t2 : 6;
        UC_Unicode t3 : 6;
        UC_Unicode t4 : 6;
        UC_Unicode t5 : 6;
        UC_Unicode _  : 2;
    };
    struct {
        UC_Unicode l : 8; // 7有效位
        UC_Unicode _ : 24;
    } b1;
    struct {
        UC_Unicode t : 6;
        UC_Unicode l : 6; // 5有效位
        UC_Unicode _ : 20;
    } b2;
    struct {
        UC_Unicode t : 12;
        UC_Unicode l : 5; // 4有效位
        UC_Unicode _ : 15;
    } b3;
    struct {
        UC_Unicode t : 18;
        UC_Unicode l : 4; // 3有效位
        UC_Unicode _ : 10;
    } b4;
} UC_UnicodeUnion;
typedef struct {
    union {
        UC_Unicode u;
        UC_Utf8Byte bs[4];
        struct {
            UC_Unicode l: 8;
            UC_Unicode t1: 6;
            UC_Unicode h1: 2;
            UC_Unicode t2: 6;
            UC_Unicode h2: 2;
            UC_Unicode t3: 6;
            UC_Unicode h3: 2;
        };
        struct {
            UC_Unicode l: 8;
            UC_Unicode _: 24;
        } b1;
        struct {
            UC_Unicode l: 6;
            UC_Unicode hl: 2;
            UC_Unicode _: 24;
        } b2;
        struct {
            UC_Unicode l: 5;
            UC_Unicode hl: 3;
            UC_Unicode _: 24;
        } b3;
        struct {
            UC_Unicode l: 4;
            UC_Unicode hl: 4;
            UC_Unicode _: 24;
        } b4;
    };
    int part;
} UC_Utf8Union;
typedef struct {
    FILE *fp;
    UC_Unicode save_end;
} UC_File;

extern int UC_look_width(UC_Utf8Lead p__lead);
extern int UC_look_len(UC_Utf8Byte *p__str);
extern int UC_look_part(UC_Unicode p__value);

extern bool UC_Utf8Union_extract_unicode(UC_Utf8Union *p__self, UC_Unicode p__src);

extern UC_File *UC_File_new(const char *restrict p__filename, const char *restrict p__modes);
extern void UC_File_free(UC_File *p__self);
extern bool UC_File_get(UC_File *restrict p__self, UC_Unicode *restrict p__dst);
extern void UC_File_unget(UC_File *p__self, UC_Unicode p__value);
extern void UC_File_put(UC_File *p__self, UC_Unicode p__value);

#endif
