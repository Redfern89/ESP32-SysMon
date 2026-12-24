/*******************************************************************************
 * Size: 16 px
 * Bpp: 1
 * Opts: --bpp 1 --size 16 --no-compress --stride 1 --align 1 --font MonospaceRegular.ttf --symbols ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя0123456789!"#$%&'()*+,-./:;<=>?@[\]^_`{|}~°№₽  --format lvgl -o monospacereg_16.c
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif



#ifndef MONOSPACEREG_16
#define MONOSPACEREG_16 1
#endif

#if MONOSPACEREG_16

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0x55, 0x54, 0x70,

    /* U+0022 "\"" */
    0x99, 0x90,

    /* U+0023 "#" */
    0xa, 0x9, 0x5, 0xf, 0xf1, 0x41, 0x23, 0xf8,
    0x50, 0x48, 0x24, 0x0,

    /* U+0024 "$" */
    0x10, 0x56, 0xa0, 0x81, 0x81, 0xa1, 0x87, 0xe1,
    0x0,

    /* U+0025 "%" */
    0xf1, 0x21, 0x98, 0x43, 0xb, 0xa8, 0x91, 0x1c,

    /* U+0026 "&" */
    0x30, 0x40, 0x40, 0x21, 0x72, 0x8a, 0x84, 0x8a,
    0x71,

    /* U+0027 "'" */
    0xe0,

    /* U+0028 "(" */
    0x29, 0x49, 0x24, 0x91, 0x10,

    /* U+0029 ")" */
    0x89, 0x22, 0x49, 0x29, 0x40,

    /* U+002A "*" */
    0x10, 0x22, 0x43, 0xf3, 0x5, 0x11, 0x0,

    /* U+002B "+" */
    0x10, 0x23, 0xf8, 0x81, 0x2, 0x0,

    /* U+002C "," */
    0x4a, 0x40,

    /* U+002D "-" */
    0xfc,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0x2, 0x8, 0x10, 0x40, 0x82, 0x4, 0x10, 0x20,
    0x81, 0x4, 0x0,

    /* U+0030 "0" */
    0x7a, 0x28, 0x61, 0x86, 0x18, 0x62, 0x78,

    /* U+0031 "1" */
    0x27, 0x8, 0x42, 0x10, 0x84, 0xf8,

    /* U+0032 "2" */
    0x7a, 0x18, 0x42, 0x10, 0x8c, 0x21, 0xfc,

    /* U+0033 "3" */
    0x7a, 0x10, 0x46, 0x4, 0x10, 0x62, 0x70,

    /* U+0034 "4" */
    0x4, 0x18, 0x51, 0x22, 0x48, 0xbf, 0x82, 0xe,

    /* U+0035 "5" */
    0x7e, 0x81, 0x3, 0xc0, 0x40, 0x40, 0xc2, 0x78,

    /* U+0036 "6" */
    0x3f, 0x8, 0x2c, 0xca, 0x18, 0x61, 0x78,

    /* U+0037 "7" */
    0xfe, 0x20, 0x82, 0x10, 0x41, 0x4, 0x20,

    /* U+0038 "8" */
    0x7a, 0x18, 0x5e, 0x8a, 0x18, 0x61, 0x78,

    /* U+0039 "9" */
    0x7a, 0x18, 0x61, 0x7c, 0x10, 0x42, 0xf0,

    /* U+003A ":" */
    0xf0, 0x3c,

    /* U+003B ";" */
    0x6c, 0x0, 0xd2, 0x80,

    /* U+003C "<" */
    0x1, 0x6, 0x18, 0x60, 0x60, 0x18, 0x6, 0x1,

    /* U+003D "=" */
    0xf8, 0x3e,

    /* U+003E ">" */
    0x80, 0x60, 0x18, 0x6, 0x4, 0x18, 0x60, 0x80,

    /* U+003F "?" */
    0x7a, 0x10, 0x42, 0x10, 0x40, 0xc, 0x30,

    /* U+0040 "@" */
    0x39, 0x8a, 0x3c, 0x99, 0x32, 0x63, 0xc0, 0x78,

    /* U+0041 "A" */
    0x38, 0x6, 0x5, 0x2, 0x81, 0xe1, 0x10, 0x88,
    0x42, 0xf3, 0x80,

    /* U+0042 "B" */
    0xfc, 0x85, 0xb, 0xe4, 0x28, 0x50, 0xa1, 0xfc,

    /* U+0043 "C" */
    0x3e, 0x86, 0x4, 0x8, 0x10, 0x20, 0x20, 0x3c,

    /* U+0044 "D" */
    0xfc, 0x42, 0x42, 0x41, 0x41, 0x41, 0x42, 0x42,
    0xfc,

    /* U+0045 "E" */
    0xfe, 0x81, 0x13, 0xe4, 0x8, 0x10, 0x21, 0xfe,

    /* U+0046 "F" */
    0xfe, 0x81, 0x23, 0xc4, 0x8, 0x10, 0x20, 0xf8,

    /* U+0047 "G" */
    0x3c, 0x8a, 0x4, 0x8, 0x70, 0x60, 0xa2, 0x38,

    /* U+0048 "H" */
    0xe7, 0x42, 0x42, 0x7e, 0x42, 0x42, 0x42, 0x42,
    0xe7,

    /* U+0049 "I" */
    0xfe, 0x20, 0x40, 0x81, 0x2, 0x4, 0x8, 0xfe,

    /* U+004A "J" */
    0x7c, 0x20, 0x82, 0xa, 0x28, 0xa2, 0x70,

    /* U+004B "K" */
    0xef, 0x48, 0x50, 0x50, 0x60, 0x58, 0x48, 0x44,
    0xe3,

    /* U+004C "L" */
    0xe0, 0x81, 0x2, 0x4, 0x8, 0x50, 0xa2, 0xfc,

    /* U+004D "M" */
    0xc1, 0xd8, 0x66, 0x29, 0x4a, 0x54, 0x93, 0x24,
    0x89, 0x2, 0xe1, 0xc0,

    /* U+004E "N" */
    0xe1, 0xd8, 0x25, 0x9, 0x22, 0x48, 0x91, 0x24,
    0x29, 0x6, 0xe0, 0x80,

    /* U+004F "O" */
    0x3c, 0x42, 0x82, 0x81, 0x81, 0x81, 0x82, 0x42,
    0x3c,

    /* U+0050 "P" */
    0xfe, 0x42, 0x41, 0x41, 0x42, 0x7c, 0x40, 0x40,
    0xf0,

    /* U+0051 "Q" */
    0x3c, 0x42, 0x82, 0x81, 0x81, 0x81, 0x82, 0x42,
    0x3c, 0x30, 0x4c,

    /* U+0052 "R" */
    0xfe, 0x41, 0x41, 0x42, 0x7c, 0x48, 0x44, 0x44,
    0xf3,

    /* U+0053 "S" */
    0x7a, 0x28, 0x20, 0x70, 0x30, 0x61, 0xf8,

    /* U+0054 "T" */
    0xff, 0xc4, 0x62, 0x21, 0x0, 0x80, 0x40, 0x20,
    0x10, 0x3e, 0x0,

    /* U+0055 "U" */
    0xe3, 0xa0, 0x90, 0x48, 0x24, 0x12, 0x9, 0x4,
    0x44, 0x1c, 0x0,

    /* U+0056 "V" */
    0xe3, 0xa0, 0x90, 0x44, 0x42, 0x20, 0x90, 0x50,
    0x18, 0x8, 0x0,

    /* U+0057 "W" */
    0xe3, 0xe0, 0x24, 0x89, 0x34, 0x55, 0x15, 0x43,
    0x50, 0x88, 0x22, 0x0,

    /* U+0058 "X" */
    0xc7, 0x44, 0x24, 0x28, 0x10, 0x28, 0x24, 0x44,
    0xc3,

    /* U+0059 "Y" */
    0xc6, 0x89, 0x21, 0x41, 0x2, 0x4, 0x8, 0x38,

    /* U+005A "Z" */
    0xfe, 0x29, 0x4, 0x20, 0x84, 0x51, 0xfc,

    /* U+005B "[" */
    0xea, 0xaa, 0xab,

    /* U+005C "\\" */
    0x82, 0x4, 0x10, 0x20, 0x81, 0x4, 0x8, 0x20,
    0x40,

    /* U+005D "]" */
    0xd5, 0x55, 0x57,

    /* U+005E "^" */
    0x31, 0x68, 0x81,

    /* U+005F "_" */
    0xff,

    /* U+0060 "`" */
    0xc6, 0x20,

    /* U+0061 "a" */
    0x7c, 0x2, 0x3a, 0xc2, 0x82, 0x82, 0x7f,

    /* U+0062 "b" */
    0xc0, 0x20, 0x10, 0xb, 0xc6, 0x12, 0x5, 0x2,
    0x81, 0x61, 0x6f, 0x0,

    /* U+0063 "c" */
    0x3e, 0x86, 0x4, 0x8, 0x8, 0xf, 0x0,

    /* U+0064 "d" */
    0xf, 0x0, 0x80, 0x47, 0xa4, 0x34, 0xa, 0x5,
    0x2, 0x43, 0x1e, 0xc0,

    /* U+0065 "e" */
    0x38, 0x8e, 0xf, 0xf8, 0x8, 0xf, 0x0,

    /* U+0066 "f" */
    0x3d, 0x4, 0x3f, 0x41, 0x4, 0x10, 0x43, 0xc0,

    /* U+0067 "g" */
    0x3d, 0xa1, 0xa0, 0x50, 0x28, 0x12, 0x18, 0xf4,
    0x2, 0x2, 0x3e, 0x0,

    /* U+0068 "h" */
    0xc0, 0x20, 0x10, 0xb, 0xc6, 0x12, 0x9, 0x4,
    0x82, 0x41, 0x71, 0xc0,

    /* U+0069 "i" */
    0x10, 0x4f, 0x4, 0x10, 0x41, 0x4, 0xfc,

    /* U+006A "j" */
    0x8, 0x4e, 0x10, 0x84, 0x21, 0x8, 0x43, 0xe0,

    /* U+006B "k" */
    0xc0, 0x81, 0x2, 0x75, 0xc, 0x18, 0x28, 0x49,
    0x9c,

    /* U+006C "l" */
    0xe0, 0x82, 0x8, 0x20, 0x82, 0x8, 0x23, 0xf0,

    /* U+006D "m" */
    0xf6, 0x24, 0x92, 0x49, 0x24, 0x92, 0x4b, 0xb6,

    /* U+006E "n" */
    0xde, 0x30, 0x90, 0x48, 0x24, 0x12, 0xb, 0x8e,

    /* U+006F "o" */
    0x3c, 0x42, 0x81, 0x81, 0x81, 0x42, 0x3c,

    /* U+0070 "p" */
    0xde, 0x30, 0x90, 0x28, 0x14, 0xb, 0x9, 0x78,
    0x80, 0x40, 0x78, 0x0,

    /* U+0071 "q" */
    0x3d, 0xa1, 0xa0, 0x50, 0x28, 0x12, 0x18, 0xf4,
    0x2, 0x1, 0x3, 0xc0,

    /* U+0072 "r" */
    0xde, 0xc1, 0x2, 0x4, 0x8, 0x38, 0x0,

    /* U+0073 "s" */
    0x7a, 0x18, 0x1e, 0x6, 0x1f, 0x80,

    /* U+0074 "t" */
    0x40, 0x40, 0xfc, 0x40, 0x40, 0x40, 0x40, 0x42,
    0x3c,

    /* U+0075 "u" */
    0xc3, 0x20, 0x90, 0x48, 0x24, 0x12, 0x8, 0xfe,

    /* U+0076 "v" */
    0xe3, 0x90, 0x88, 0x84, 0x41, 0x40, 0xa0, 0x20,

    /* U+0077 "w" */
    0xe3, 0xd0, 0x24, 0x91, 0x54, 0x35, 0xc, 0x82,
    0x20,

    /* U+0078 "x" */
    0xe1, 0x91, 0x5, 0x1, 0x1, 0x41, 0x13, 0x86,

    /* U+0079 "y" */
    0xe3, 0xa0, 0x88, 0x84, 0x41, 0x40, 0xa0, 0x20,
    0x10, 0x8, 0x7c, 0x0,

    /* U+007A "z" */
    0xfe, 0x8, 0x20, 0x82, 0x8, 0x3f, 0x80,

    /* U+007B "{" */
    0x34, 0x44, 0x48, 0x44, 0x44, 0x43,

    /* U+007C "|" */
    0xff, 0xf0,

    /* U+007D "}" */
    0xc2, 0x22, 0x21, 0x22, 0x22, 0x2c,

    /* U+007E "~" */
    0x60, 0x91, 0xe,

    /* U+00B0 "°" */
    0x34, 0x63, 0x16, 0x0,

    /* U+0401 "Ё" */
    0x0, 0xd0, 0x7, 0xf4, 0x8, 0x9f, 0x20, 0x40,
    0x81, 0xf, 0xf0,

    /* U+0410 "А" */
    0x38, 0x6, 0x5, 0x2, 0x81, 0xe1, 0x10, 0x88,
    0x42, 0xf3, 0x80,

    /* U+0411 "Б" */
    0xff, 0x41, 0x41, 0x5c, 0x62, 0x41, 0x41, 0x42,
    0xfc,

    /* U+0412 "В" */
    0xfc, 0x85, 0xb, 0xe4, 0x28, 0x50, 0xa1, 0xfc,

    /* U+0413 "Г" */
    0xfc, 0x89, 0xa, 0x14, 0x8, 0x10, 0x20, 0xe0,

    /* U+0414 "Д" */
    0x7f, 0x11, 0x8, 0x84, 0x42, 0x21, 0x10, 0x88,
    0x44, 0xff, 0xc0, 0x60, 0x30, 0x10,

    /* U+0415 "Е" */
    0xfe, 0x81, 0x13, 0xe4, 0x8, 0x10, 0x21, 0xfe,

    /* U+0416 "Ж" */
    0xdd, 0xa5, 0xa, 0x83, 0x81, 0xc1, 0x51, 0x24,
    0x92, 0x9c, 0x80,

    /* U+0417 "З" */
    0xbb, 0x10, 0x46, 0x8, 0x10, 0x42, 0x78,

    /* U+0418 "И" */
    0xe7, 0x42, 0x46, 0x4a, 0x52, 0x62, 0x42, 0x42,
    0xe7,

    /* U+0419 "Й" */
    0x24, 0x18, 0x0, 0xe7, 0x42, 0x46, 0x4a, 0x52,
    0x62, 0x42, 0x42, 0xe7,

    /* U+041A "К" */
    0xef, 0x48, 0x50, 0x50, 0x60, 0x58, 0x48, 0x44,
    0xe3,

    /* U+041B "Л" */
    0x7f, 0x90, 0x88, 0x44, 0x22, 0x11, 0x8, 0x84,
    0x42, 0xc3, 0x80,

    /* U+041C "М" */
    0xc1, 0xd8, 0x66, 0x29, 0x4a, 0x54, 0x93, 0x24,
    0x89, 0x2, 0xe1, 0xc0,

    /* U+041D "Н" */
    0xe7, 0x42, 0x42, 0x7e, 0x42, 0x42, 0x42, 0x42,
    0xe7,

    /* U+041E "О" */
    0x3c, 0x42, 0x82, 0x81, 0x81, 0x81, 0x82, 0x42,
    0x3c,

    /* U+041F "П" */
    0xff, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    0xe7,

    /* U+0420 "Р" */
    0xfe, 0x42, 0x41, 0x41, 0x42, 0x7c, 0x40, 0x40,
    0xf0,

    /* U+0421 "С" */
    0x3e, 0x86, 0x4, 0x8, 0x10, 0x20, 0x20, 0x3c,

    /* U+0422 "Т" */
    0xff, 0xc4, 0x62, 0x21, 0x0, 0x80, 0x40, 0x20,
    0x10, 0x3e, 0x0,

    /* U+0423 "У" */
    0xe3, 0x90, 0x88, 0x84, 0x41, 0x40, 0xa0, 0x20,
    0x10, 0xf8, 0x0,

    /* U+0424 "Ф" */
    0xfe, 0x20, 0xe6, 0xa9, 0x32, 0x65, 0x3c, 0xfe,

    /* U+0425 "Х" */
    0xc7, 0x44, 0x24, 0x28, 0x10, 0x28, 0x24, 0x44,
    0xc3,

    /* U+0426 "Ц" */
    0xe7, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    0xff, 0x1, 0x1,

    /* U+0427 "Ч" */
    0xe3, 0xa0, 0x90, 0x48, 0x24, 0x12, 0x18, 0xf4,
    0x2, 0x1, 0x80,

    /* U+0428 "Ш" */
    0xff, 0xa4, 0x92, 0x49, 0x24, 0x92, 0x49, 0x24,
    0x92, 0xff, 0x80,

    /* U+0429 "Щ" */
    0xff, 0xa4, 0x92, 0x49, 0x24, 0x92, 0x49, 0x24,
    0x92, 0xff, 0x80, 0x40, 0x20,

    /* U+042A "Ъ" */
    0x7f, 0x21, 0x8, 0x42, 0x16, 0x6, 0x81, 0x10,
    0x44, 0x11, 0xf, 0x80,

    /* U+042B "Ы" */
    0xe3, 0xa0, 0x90, 0x4e, 0x24, 0x92, 0x29, 0x14,
    0x8a, 0xfb, 0x80,

    /* U+042C "Ь" */
    0xe1, 0x4, 0x1c, 0x49, 0x14, 0x52, 0xf8,

    /* U+042D "Э" */
    0xb9, 0x88, 0x10, 0x91, 0xe0, 0x41, 0x2, 0x78,

    /* U+042E "Ю" */
    0xe3, 0x22, 0x91, 0x2f, 0x94, 0x4a, 0x25, 0x12,
    0x8a, 0xe3, 0x0,

    /* U+042F "Я" */
    0x7f, 0x82, 0x82, 0x82, 0x7e, 0x22, 0x22, 0x42,
    0xcf,

    /* U+0430 "а" */
    0x7c, 0x2, 0x3a, 0xc2, 0x82, 0x82, 0x7f,

    /* U+0431 "б" */
    0x4, 0x38, 0x40, 0xbc, 0xc2, 0x81, 0x81, 0x81,
    0x42, 0x3c,

    /* U+0432 "в" */
    0xfc, 0x85, 0xf2, 0x14, 0x28, 0x7f, 0x0,

    /* U+0433 "г" */
    0xfc, 0x89, 0xa, 0x4, 0x8, 0x38, 0x0,

    /* U+0434 "д" */
    0x7e, 0x22, 0x22, 0x22, 0x22, 0x22, 0xff, 0x81,
    0x81,

    /* U+0435 "е" */
    0x38, 0x8e, 0xf, 0xf8, 0x8, 0xf, 0x0,

    /* U+0436 "ж" */
    0xdd, 0x95, 0x7, 0x3, 0x82, 0xa2, 0x4a, 0x72,

    /* U+0437 "з" */
    0xbb, 0x10, 0x46, 0x4, 0x17, 0x80,

    /* U+0438 "и" */
    0xe7, 0x42, 0x46, 0x4a, 0x72, 0x42, 0xe7,

    /* U+0439 "й" */
    0x18, 0x0, 0xe7, 0x42, 0x46, 0x4a, 0x72, 0x42,
    0xe7,

    /* U+043A "к" */
    0xee, 0x50, 0x60, 0x60, 0x50, 0x48, 0xe7,

    /* U+043B "л" */
    0x7f, 0x22, 0x22, 0x22, 0x22, 0x22, 0xc7,

    /* U+043C "м" */
    0xe1, 0xd8, 0x65, 0x29, 0x52, 0x4c, 0x90, 0x2e,
    0x1c,

    /* U+043D "н" */
    0xe7, 0x42, 0x7e, 0x42, 0x42, 0x42, 0xe7,

    /* U+043E "о" */
    0x3c, 0x42, 0x81, 0x81, 0x81, 0x42, 0x3c,

    /* U+043F "п" */
    0xff, 0x42, 0x42, 0x42, 0x42, 0x42, 0xe7,

    /* U+0440 "р" */
    0xde, 0x30, 0x90, 0x28, 0x14, 0xb, 0x9, 0x78,
    0x80, 0x40, 0x78, 0x0,

    /* U+0441 "с" */
    0x3e, 0x86, 0x4, 0x8, 0x8, 0xf, 0x0,

    /* U+0442 "т" */
    0xff, 0xc4, 0x62, 0x21, 0x0, 0x80, 0x40, 0xf8,

    /* U+0443 "у" */
    0xe3, 0xa0, 0x88, 0x84, 0x41, 0x40, 0xa0, 0x20,
    0x10, 0x8, 0x7c, 0x0,

    /* U+0444 "ф" */
    0x38, 0x4, 0x2, 0xf, 0xe8, 0x94, 0x46, 0x23,
    0x11, 0x89, 0x3f, 0x82, 0x1, 0x1, 0xc0,

    /* U+0445 "х" */
    0xe1, 0x91, 0x5, 0x1, 0x1, 0x41, 0x13, 0x86,

    /* U+0446 "ц" */
    0xe7, 0x42, 0x42, 0x42, 0x42, 0x42, 0xff, 0x1,
    0x1,

    /* U+0447 "ч" */
    0xe3, 0xa0, 0x90, 0x48, 0x24, 0x31, 0xe8, 0x6,

    /* U+0448 "ш" */
    0xff, 0xa4, 0x92, 0x49, 0x24, 0x92, 0x4b, 0xfe,

    /* U+0449 "щ" */
    0xff, 0xa4, 0x92, 0x49, 0x24, 0x92, 0x4b, 0xfe,
    0x1, 0x0, 0x80,

    /* U+044A "ъ" */
    0xfc, 0x44, 0x22, 0x1, 0xe0, 0x88, 0x44, 0x7c,

    /* U+044B "ы" */
    0xe3, 0xa0, 0x90, 0x4f, 0x24, 0x52, 0x2b, 0xee,

    /* U+044C "ь" */
    0xe1, 0x4, 0x1e, 0x45, 0x1f, 0x80,

    /* U+044D "э" */
    0x39, 0x8c, 0x8, 0xf1, 0x20, 0x5f, 0x0,

    /* U+044E "ю" */
    0xe3, 0x22, 0x5f, 0x28, 0x94, 0x4a, 0x27, 0x8c,

    /* U+044F "я" */
    0x7e, 0x82, 0x82, 0x7e, 0x22, 0x42, 0xcf,

    /* U+0451 "ё" */
    0x2c, 0x0, 0xe2, 0x38, 0x3f, 0xe0, 0x20, 0x3c,

    /* U+2116 "№" */
    0xd8, 0x28, 0x35, 0xd6, 0x9b, 0x75, 0x82, 0x5f,
    0x20, 0xd0, 0x0, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 154, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 154, .box_w = 2, .box_h = 10, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 154, .box_w = 4, .box_h = 3, .ofs_x = 2, .ofs_y = 7},
    {.bitmap_index = 6, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 18, .adv_w = 154, .box_w = 6, .box_h = 11, .ofs_x = 2, .ofs_y = -1},
    {.bitmap_index = 27, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 35, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 44, .adv_w = 154, .box_w = 1, .box_h = 3, .ofs_x = 4, .ofs_y = 7},
    {.bitmap_index = 45, .adv_w = 154, .box_w = 3, .box_h = 13, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 50, .adv_w = 154, .box_w = 3, .box_h = 13, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 55, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 62, .adv_w = 154, .box_w = 7, .box_h = 6, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 68, .adv_w = 154, .box_w = 3, .box_h = 4, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 70, .adv_w = 154, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 71, .adv_w = 154, .box_w = 2, .box_h = 2, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 72, .adv_w = 154, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 83, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 90, .adv_w = 154, .box_w = 5, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 96, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 103, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 110, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 118, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 126, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 133, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 140, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 147, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 154, .adv_w = 154, .box_w = 2, .box_h = 7, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 154, .box_w = 3, .box_h = 9, .ofs_x = 2, .ofs_y = -2},
    {.bitmap_index = 160, .adv_w = 154, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 168, .adv_w = 154, .box_w = 5, .box_h = 3, .ofs_x = 2, .ofs_y = 3},
    {.bitmap_index = 170, .adv_w = 154, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 178, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 185, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 193, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 204, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 212, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 220, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 229, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 237, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 245, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 253, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 262, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 270, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 277, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 286, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 294, .adv_w = 154, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 306, .adv_w = 154, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 318, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 327, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 336, .adv_w = 154, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 347, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 356, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 363, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 374, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 385, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 396, .adv_w = 154, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 408, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 417, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 425, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 432, .adv_w = 154, .box_w = 2, .box_h = 12, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 435, .adv_w = 154, .box_w = 6, .box_h = 12, .ofs_x = 2, .ofs_y = -2},
    {.bitmap_index = 444, .adv_w = 154, .box_w = 2, .box_h = 12, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 447, .adv_w = 154, .box_w = 6, .box_h = 4, .ofs_x = 2, .ofs_y = 5},
    {.bitmap_index = 450, .adv_w = 154, .box_w = 8, .box_h = 1, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 451, .adv_w = 154, .box_w = 4, .box_h = 3, .ofs_x = 3, .ofs_y = 8},
    {.bitmap_index = 453, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 460, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 472, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 479, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 491, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 498, .adv_w = 154, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 506, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 518, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 530, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 537, .adv_w = 154, .box_w = 5, .box_h = 12, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 545, .adv_w = 154, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 554, .adv_w = 154, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 562, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 570, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 578, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 585, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 597, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 609, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 616, .adv_w = 154, .box_w = 6, .box_h = 7, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 622, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 631, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 639, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 647, .adv_w = 154, .box_w = 10, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 656, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 664, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 676, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 683, .adv_w = 154, .box_w = 4, .box_h = 12, .ofs_x = 2, .ofs_y = -2},
    {.bitmap_index = 689, .adv_w = 154, .box_w = 1, .box_h = 12, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 691, .adv_w = 154, .box_w = 4, .box_h = 12, .ofs_x = 2, .ofs_y = -2},
    {.bitmap_index = 697, .adv_w = 154, .box_w = 8, .box_h = 3, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 700, .adv_w = 154, .box_w = 5, .box_h = 5, .ofs_x = 4, .ofs_y = 6},
    {.bitmap_index = 704, .adv_w = 154, .box_w = 7, .box_h = 12, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 715, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 726, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 735, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 743, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 751, .adv_w = 154, .box_w = 9, .box_h = 12, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 765, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 773, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 784, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 791, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 800, .adv_w = 154, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 812, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 821, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 832, .adv_w = 154, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 844, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 853, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 862, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 871, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 880, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 888, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 899, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 910, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 918, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 927, .adv_w = 154, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 938, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 949, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 960, .adv_w = 154, .box_w = 9, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 973, .adv_w = 154, .box_w = 10, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 985, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 996, .adv_w = 154, .box_w = 6, .box_h = 9, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1003, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1011, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1022, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1031, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1038, .adv_w = 154, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1048, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1055, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1062, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1071, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1078, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1086, .adv_w = 154, .box_w = 6, .box_h = 7, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1092, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1099, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1108, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1115, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1122, .adv_w = 154, .box_w = 10, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1131, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1138, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1145, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1152, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1164, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1171, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1179, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1191, .adv_w = 154, .box_w = 9, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1206, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1214, .adv_w = 154, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 1223, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1231, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1239, .adv_w = 154, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 1250, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1258, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1266, .adv_w = 154, .box_w = 6, .box_h = 7, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1272, .adv_w = 154, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1279, .adv_w = 154, .box_w = 9, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1287, .adv_w = 154, .box_w = 8, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1294, .adv_w = 154, .box_w = 7, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1302, .adv_w = 154, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = -1}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_1[] = {
    0x0, 0x351
};

static const uint16_t unicode_list_3[] = {
    0x0, 0x1cc5
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 176, .range_length = 850, .glyph_id_start = 96,
        .unicode_list = unicode_list_1, .glyph_id_ofs_list = NULL, .list_length = 2, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    },
    {
        .range_start = 1040, .range_length = 64, .glyph_id_start = 98,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    },
    {
        .range_start = 1105, .range_length = 7366, .glyph_id_start = 162,
        .unicode_list = unicode_list_3, .glyph_id_ofs_list = NULL, .list_length = 2, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 4,
    .bpp = 1,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif

};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t monospacereg_16 = {
#else
lv_font_t monospacereg_16 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 15,          /*The maximum line height required by the font*/
    .base_line = 3,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -2,
    .underline_thickness = 1,
#endif
    .static_bitmap = 0,
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if MONOSPACEREG_16*/
