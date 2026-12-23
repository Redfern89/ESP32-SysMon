/*******************************************************************************
 * Size: 14 px
 * Bpp: 1
 * Opts: --bpp 1 --size 14 --no-compress --stride 1 --align 1 --font NotoSansMono-Regular.ttf --symbols АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюяABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!"#$%&'()*+,-./:;<=>?@[\]^_`{|}~ №°─│┌┐└┘├┤┬┴┼═║╔╗╚╝╠╣╦╩╬╭╮╯╰▀▄█▌▐░▒▓■▪●•
 --format lvgl -o monospacereg_14.c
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



#ifndef MONOSPACEREG_14
#define MONOSPACEREG_14 1
#endif

#if MONOSPACEREG_14

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xfe, 0xc0,

    /* U+0022 "\"" */
    0xd9, 0x99,

    /* U+0023 "#" */
    0x12, 0x12, 0x12, 0x7f, 0x24, 0x24, 0xff, 0x24,
    0x28, 0x48,

    /* U+0024 "$" */
    0x11, 0xed, 0x24, 0x91, 0xc1, 0x85, 0x16, 0x5f,
    0x84,

    /* U+0025 "%" */
    0x62, 0x94, 0x94, 0x68, 0x8, 0x16, 0x19, 0x29,
    0x29, 0x46,

    /* U+0026 "&" */
    0x30, 0x48, 0x48, 0x50, 0x20, 0x52, 0x9e, 0x8c,
    0x8c, 0x72,

    /* U+0027 "'" */
    0xf0,

    /* U+0028 "(" */
    0x69, 0x49, 0x24, 0x91, 0x26,

    /* U+0029 ")" */
    0xc9, 0x12, 0x49, 0x25, 0x2c,

    /* U+002A "*" */
    0x20, 0x8f, 0x88, 0x51, 0x60,

    /* U+002B "+" */
    0x10, 0x41, 0x3f, 0x10, 0x41, 0x0,

    /* U+002C "," */
    0x7e,

    /* U+002D "-" */
    0xf0,

    /* U+002E "." */
    0xc0,

    /* U+002F "/" */
    0x18, 0x84, 0x42, 0x31, 0x8, 0x84, 0x0,

    /* U+0030 "0" */
    0x38, 0x9a, 0x3c, 0xd9, 0xb6, 0x68, 0xf1, 0x44,
    0x70,

    /* U+0031 "1" */
    0x33, 0xc1, 0x4, 0x10, 0x41, 0x4, 0x11, 0xf0,

    /* U+0032 "2" */
    0x79, 0x88, 0x10, 0x20, 0xc1, 0x4, 0x10, 0x41,
    0xfc,

    /* U+0033 "3" */
    0x79, 0x10, 0x43, 0x30, 0x30, 0x41, 0x8f, 0xe0,

    /* U+0034 "4" */
    0x8, 0x30, 0xa1, 0x44, 0x89, 0x22, 0x7f, 0x8,
    0x10,

    /* U+0035 "5" */
    0x7f, 0xc, 0x3e, 0xc, 0x10, 0x41, 0xb, 0xc0,

    /* U+0036 "6" */
    0x3c, 0x82, 0x5, 0xec, 0x70, 0x60, 0xc1, 0x44,
    0x78,

    /* U+0037 "7" */
    0xfe, 0xc, 0x10, 0x20, 0x81, 0x6, 0x8, 0x30,
    0x40,

    /* U+0038 "8" */
    0x7a, 0x18, 0x61, 0x79, 0x68, 0x61, 0x8d, 0xe0,

    /* U+0039 "9" */
    0x79, 0x8a, 0xc, 0x1c, 0x6f, 0x40, 0x82, 0xc,
    0xf0,

    /* U+003A ":" */
    0xc3,

    /* U+003B ";" */
    0x50, 0x5, 0x60,

    /* U+003C "<" */
    0x4, 0x33, 0x30, 0xe0, 0xe0, 0xc0,

    /* U+003D "=" */
    0xfc, 0x0, 0x3f,

    /* U+003E ">" */
    0x83, 0x3, 0x3, 0x1d, 0xcc, 0x0,

    /* U+003F "?" */
    0x78, 0x10, 0x41, 0x8, 0xc2, 0x0, 0x20, 0x80,

    /* U+0040 "@" */
    0x3c, 0x62, 0x5d, 0xa5, 0xa5, 0xa5, 0xa5, 0x9a,
    0xc0, 0x62, 0x3c,

    /* U+0041 "A" */
    0x18, 0x18, 0x1c, 0x34, 0x24, 0x26, 0x7e, 0x42,
    0x43, 0xc1,

    /* U+0042 "B" */
    0xfa, 0x18, 0x61, 0xfa, 0x38, 0x61, 0x8f, 0xe0,

    /* U+0043 "C" */
    0x3e, 0x83, 0x4, 0x8, 0x10, 0x20, 0x40, 0x40,
    0x7c,

    /* U+0044 "D" */
    0xf9, 0x1a, 0x1c, 0x18, 0x30, 0x60, 0xc3, 0x8d,
    0xf0,

    /* U+0045 "E" */
    0xfe, 0x8, 0x20, 0xfa, 0x8, 0x20, 0x83, 0xf0,

    /* U+0046 "F" */
    0xfe, 0x8, 0x20, 0xfa, 0x8, 0x20, 0x82, 0x0,

    /* U+0047 "G" */
    0x3e, 0xc3, 0x4, 0x8, 0xf0, 0x60, 0xc1, 0x42,
    0x7c,

    /* U+0048 "H" */
    0x86, 0x18, 0x61, 0xfe, 0x18, 0x61, 0x86, 0x10,

    /* U+0049 "I" */
    0xf9, 0x8, 0x42, 0x10, 0x84, 0x27, 0xc0,

    /* U+004A "J" */
    0x8, 0x42, 0x10, 0x84, 0x21, 0x1f, 0x80,

    /* U+004B "K" */
    0x86, 0x29, 0xac, 0xa3, 0xc9, 0x26, 0x8e, 0x10,

    /* U+004C "L" */
    0x84, 0x21, 0x8, 0x42, 0x10, 0x87, 0xc0,

    /* U+004D "M" */
    0xc7, 0x8f, 0x1d, 0x5a, 0xb5, 0x64, 0xc9, 0x83,
    0x4,

    /* U+004E "N" */
    0xc7, 0x1a, 0x69, 0xa6, 0x59, 0x63, 0x8e, 0x30,

    /* U+004F "O" */
    0x38, 0x8a, 0xc, 0x18, 0x30, 0x60, 0xc1, 0x44,
    0x70,

    /* U+0050 "P" */
    0xfa, 0x38, 0x61, 0x8f, 0xe8, 0x20, 0x82, 0x0,

    /* U+0051 "Q" */
    0x38, 0x8a, 0xc, 0x18, 0x30, 0x60, 0xc1, 0x44,
    0x78, 0x10, 0x20, 0x20,

    /* U+0052 "R" */
    0xf9, 0x1a, 0x14, 0x28, 0xdf, 0x26, 0x44, 0x85,
    0xc,

    /* U+0053 "S" */
    0x7e, 0x8, 0x20, 0x60, 0x60, 0x41, 0xf, 0xe0,

    /* U+0054 "T" */
    0xfe, 0x20, 0x40, 0x81, 0x2, 0x4, 0x8, 0x10,
    0x20,

    /* U+0055 "U" */
    0x86, 0x18, 0x61, 0x86, 0x18, 0x61, 0xcd, 0xe0,

    /* U+0056 "V" */
    0xc1, 0x43, 0x42, 0x62, 0x26, 0x24, 0x34, 0x14,
    0x18, 0x18,

    /* U+0057 "W" */
    0x83, 0xc3, 0xda, 0x5a, 0x5a, 0x5a, 0x6a, 0x66,
    0x66, 0x66,

    /* U+0058 "X" */
    0x42, 0x22, 0x24, 0x1c, 0x18, 0x18, 0x14, 0x24,
    0x62, 0x43,

    /* U+0059 "Y" */
    0xc2, 0x89, 0x11, 0x42, 0x82, 0x4, 0x8, 0x10,
    0x20,

    /* U+005A "Z" */
    0x7c, 0x30, 0x86, 0x10, 0xc2, 0x18, 0xc3, 0xf0,

    /* U+005B "[" */
    0xf2, 0x49, 0x24, 0x92, 0x4e,

    /* U+005C "\\" */
    0x84, 0x10, 0x86, 0x10, 0x82, 0x10, 0xc0,

    /* U+005D "]" */
    0xe4, 0x92, 0x49, 0x24, 0x9e,

    /* U+005E "^" */
    0x0, 0x60, 0xc2, 0x44, 0x90, 0xa1, 0x0,

    /* U+005F "_" */
    0xff,

    /* U+0060 "`" */
    0xb4,

    /* U+0061 "a" */
    0x78, 0x10, 0x5f, 0xc6, 0x18, 0xdd,

    /* U+0062 "b" */
    0x82, 0x8, 0x2e, 0xce, 0x18, 0x61, 0x87, 0x3b,
    0x80,

    /* U+0063 "c" */
    0x3d, 0x8, 0x20, 0x82, 0x4, 0x1f,

    /* U+0064 "d" */
    0x4, 0x10, 0x5f, 0xce, 0x18, 0x61, 0x87, 0x37,
    0x40,

    /* U+0065 "e" */
    0x3c, 0x8e, 0xf, 0xf8, 0x10, 0x10, 0x9f,

    /* U+0066 "f" */
    0xe, 0x10, 0x10, 0xfe, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10,

    /* U+0067 "g" */
    0x77, 0x38, 0x61, 0x86, 0x1c, 0xdf, 0x4, 0x18,
    0xfe,

    /* U+0068 "h" */
    0x82, 0x8, 0x2e, 0xce, 0x18, 0x61, 0x86, 0x18,
    0x40,

    /* U+0069 "i" */
    0x30, 0xc0, 0x3c, 0x10, 0x41, 0x4, 0x10, 0x4f,
    0xc0,

    /* U+006A "j" */
    0x18, 0xc0, 0xf0, 0x84, 0x21, 0x8, 0x42, 0x10,
    0x87, 0xc0,

    /* U+006B "k" */
    0x82, 0x8, 0x23, 0x9a, 0xca, 0x3c, 0x9a, 0x28,
    0x40,

    /* U+006C "l" */
    0xf0, 0x41, 0x4, 0x10, 0x41, 0x4, 0x10, 0x4f,
    0xc0,

    /* U+006D "m" */
    0xff, 0x26, 0x4c, 0x99, 0x32, 0x64, 0xc9,

    /* U+006E "n" */
    0xbb, 0x18, 0x61, 0x86, 0x18, 0x61,

    /* U+006F "o" */
    0x38, 0x8a, 0xc, 0x18, 0x30, 0x51, 0x1c,

    /* U+0070 "p" */
    0xbb, 0x38, 0x61, 0x86, 0x1c, 0xee, 0x82, 0x8,
    0x20,

    /* U+0071 "q" */
    0x75, 0x38, 0x61, 0x86, 0x1c, 0xdd, 0x4, 0x10,
    0x41,

    /* U+0072 "r" */
    0xee, 0x60, 0x81, 0x2, 0x4, 0x8, 0x7c,

    /* U+0073 "s" */
    0x7c, 0x20, 0xc3, 0x84, 0x3e,

    /* U+0074 "t" */
    0x20, 0x8f, 0xc8, 0x20, 0x82, 0x8, 0x20, 0x70,

    /* U+0075 "u" */
    0x86, 0x18, 0x61, 0x86, 0x18, 0xdd,

    /* U+0076 "v" */
    0x87, 0xb, 0x12, 0x64, 0x85, 0xc, 0x18,

    /* U+0077 "w" */
    0x81, 0x81, 0xdb, 0x5a, 0x7a, 0x66, 0x66, 0x66,

    /* U+0078 "x" */
    0xc4, 0x99, 0xa1, 0x83, 0xd, 0x13, 0x42,

    /* U+0079 "y" */
    0x87, 0x89, 0x12, 0x26, 0x85, 0xa, 0x8, 0x10,
    0x60, 0x87, 0x0,

    /* U+007A "z" */
    0xfc, 0x31, 0x84, 0x21, 0x84, 0x3f,

    /* U+007B "{" */
    0x19, 0x8, 0x42, 0x13, 0x4, 0x21, 0x8, 0x41,
    0x80,

    /* U+007C "|" */
    0xff, 0xfe,

    /* U+007D "}" */
    0xc1, 0x8, 0x42, 0x10, 0x64, 0x21, 0x8, 0x4c,
    0x0,

    /* U+007E "~" */
    0x66, 0x58, 0xc0,

    /* U+00B0 "°" */
    0x69, 0x99, 0x60,

    /* U+0401 "Ё" */
    0x48, 0x0, 0x3f, 0x82, 0x8, 0x3e, 0x82, 0x8,
    0x20, 0xfc,

    /* U+0410 "А" */
    0x18, 0x18, 0x1c, 0x34, 0x24, 0x26, 0x7e, 0x42,
    0x43, 0xc1,

    /* U+0411 "Б" */
    0xfe, 0x8, 0x20, 0xfa, 0x38, 0x61, 0x8f, 0xe0,

    /* U+0412 "В" */
    0xfa, 0x18, 0x61, 0xfa, 0x38, 0x61, 0x8f, 0xe0,

    /* U+0413 "Г" */
    0xfc, 0x21, 0x8, 0x42, 0x10, 0x84, 0x0,

    /* U+0414 "Д" */
    0x1e, 0x12, 0x12, 0x12, 0x32, 0x22, 0x22, 0x62,
    0x42, 0xff, 0x81, 0x81, 0x81,

    /* U+0415 "Е" */
    0xfe, 0x8, 0x20, 0xfa, 0x8, 0x20, 0x83, 0xf0,

    /* U+0416 "Ж" */
    0x49, 0x6b, 0x2a, 0x2a, 0x1c, 0x1c, 0x2a, 0x2a,
    0x49, 0x49,

    /* U+0417 "З" */
    0x7a, 0x10, 0x43, 0x70, 0x30, 0x41, 0xf, 0xe0,

    /* U+0418 "И" */
    0x8e, 0x38, 0xe5, 0x96, 0x9a, 0x71, 0xc7, 0x10,

    /* U+0419 "Й" */
    0x49, 0x23, 0x0, 0x8e, 0x38, 0xe5, 0x96, 0x9a,
    0x71, 0xc7, 0x10,

    /* U+041A "К" */
    0x85, 0x12, 0x45, 0xe, 0x1c, 0x2c, 0x4c, 0x89,
    0x8,

    /* U+041B "Л" */
    0x3e, 0x64, 0x89, 0x12, 0x24, 0x48, 0x91, 0x43,
    0x84,

    /* U+041C "М" */
    0xc7, 0x8f, 0x1d, 0x5a, 0xb5, 0x64, 0xc9, 0x83,
    0x4,

    /* U+041D "Н" */
    0x86, 0x18, 0x61, 0xfe, 0x18, 0x61, 0x86, 0x10,

    /* U+041E "О" */
    0x38, 0x8a, 0xc, 0x18, 0x30, 0x60, 0xc1, 0x44,
    0x70,

    /* U+041F "П" */
    0xfe, 0x18, 0x61, 0x86, 0x18, 0x61, 0x86, 0x10,

    /* U+0420 "Р" */
    0xfa, 0x38, 0x61, 0x8f, 0xe8, 0x20, 0x82, 0x0,

    /* U+0421 "С" */
    0x3e, 0x83, 0x4, 0x8, 0x10, 0x20, 0x40, 0x40,
    0x7c,

    /* U+0422 "Т" */
    0xfe, 0x20, 0x40, 0x81, 0x2, 0x4, 0x8, 0x10,
    0x20,

    /* U+0423 "У" */
    0x43, 0x42, 0x22, 0x26, 0x34, 0x1c, 0x18, 0x8,
    0x10, 0x70,

    /* U+0424 "Ф" */
    0x10, 0xfb, 0x5c, 0x99, 0x32, 0x75, 0xbe, 0x10,
    0x20,

    /* U+0425 "Х" */
    0x42, 0x22, 0x24, 0x1c, 0x18, 0x18, 0x14, 0x24,
    0x62, 0x43,

    /* U+0426 "Ц" */
    0x85, 0xa, 0x14, 0x28, 0x50, 0xa1, 0x42, 0x85,
    0xfc, 0x8, 0x10, 0x20,

    /* U+0427 "Ч" */
    0x86, 0x18, 0x61, 0x85, 0xf0, 0x41, 0x4, 0x10,

    /* U+0428 "Ш" */
    0x93, 0x26, 0x4c, 0x99, 0x32, 0x64, 0xc9, 0x93,
    0xfc,

    /* U+0429 "Щ" */
    0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0x92,
    0x92, 0xff, 0x1, 0x1, 0x1,

    /* U+042A "Ъ" */
    0xe0, 0x20, 0x20, 0x20, 0x3e, 0x23, 0x21, 0x21,
    0x23, 0x3e,

    /* U+042B "Ы" */
    0x83, 0x6, 0xc, 0x1f, 0x31, 0x62, 0xc5, 0x9b,
    0xe4,

    /* U+042C "Ь" */
    0x82, 0x8, 0x20, 0xfa, 0x38, 0x61, 0x8f, 0xe0,

    /* U+042D "Э" */
    0xf8, 0x18, 0x18, 0x17, 0xe0, 0x40, 0x83, 0xd,
    0xf0,

    /* U+042E "Ю" */
    0x9d, 0x6e, 0x8d, 0x1e, 0x34, 0x68, 0xd1, 0xb7,
    0x38,

    /* U+042F "Я" */
    0x3e, 0xc5, 0xa, 0x16, 0x27, 0xcc, 0x91, 0x43,
    0x84,

    /* U+0430 "а" */
    0x78, 0x10, 0x5f, 0xc6, 0x18, 0xdd,

    /* U+0431 "б" */
    0xe, 0x71, 0x4, 0xb, 0xd8, 0xe0, 0xc1, 0x82,
    0x8c, 0xf0,

    /* U+0432 "в" */
    0xf4, 0x63, 0xe8, 0xc6, 0x3e,

    /* U+0433 "г" */
    0xf8, 0x88, 0x88, 0x88,

    /* U+0434 "д" */
    0x3c, 0x48, 0x91, 0x26, 0x48, 0x91, 0x7f, 0x83,
    0x6, 0x8,

    /* U+0435 "е" */
    0x3c, 0x8e, 0xf, 0xf8, 0x10, 0x10, 0x9f,

    /* U+0436 "ж" */
    0x92, 0x54, 0x54, 0x38, 0x7c, 0x54, 0xd6, 0x92,

    /* U+0437 "з" */
    0x78, 0x10, 0x4e, 0x4, 0x18, 0x5e,

    /* U+0438 "и" */
    0x8e, 0x39, 0x65, 0xa6, 0x9c, 0x71,

    /* U+0439 "й" */
    0x48, 0xc0, 0x23, 0x8e, 0x59, 0x69, 0xa7, 0x1c,
    0x40,

    /* U+043A "к" */
    0x8e, 0x6b, 0x38, 0xa2, 0xc9, 0xa3,

    /* U+043B "л" */
    0x3e, 0x44, 0x89, 0x12, 0x24, 0x50, 0xe1,

    /* U+043C "м" */
    0xc7, 0x8f, 0x1d, 0x5a, 0xb5, 0x66, 0xc9,

    /* U+043D "н" */
    0x86, 0x18, 0x7f, 0x86, 0x18, 0x61,

    /* U+043E "о" */
    0x38, 0x8a, 0xc, 0x18, 0x30, 0x51, 0x1c,

    /* U+043F "п" */
    0xfe, 0x18, 0x61, 0x86, 0x18, 0x61,

    /* U+0440 "р" */
    0xbb, 0x38, 0x61, 0x86, 0x1c, 0xee, 0x82, 0x8,
    0x20,

    /* U+0441 "с" */
    0x3d, 0x8, 0x20, 0x82, 0x4, 0x1f,

    /* U+0442 "т" */
    0xfc, 0x41, 0x4, 0x10, 0x41, 0x4,

    /* U+0443 "у" */
    0x87, 0x89, 0x12, 0x26, 0x85, 0xa, 0x8, 0x10,
    0x60, 0x87, 0x0,

    /* U+0444 "ф" */
    0x10, 0x20, 0x40, 0x87, 0xda, 0xe4, 0xc9, 0x93,
    0x25, 0xf0, 0x81, 0x2, 0x4, 0x0,

    /* U+0445 "х" */
    0xc4, 0x99, 0xa1, 0x83, 0xd, 0x13, 0x42,

    /* U+0446 "ц" */
    0x85, 0xa, 0x14, 0x28, 0x50, 0xa1, 0x7f, 0x2,
    0x4, 0x8,

    /* U+0447 "ч" */
    0x86, 0x18, 0x61, 0x7c, 0x10, 0x41,

    /* U+0448 "ш" */
    0x93, 0x26, 0x4c, 0x99, 0x32, 0x64, 0xff,

    /* U+0449 "щ" */
    0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0xff,
    0x1, 0x1, 0x1,

    /* U+044A "ъ" */
    0xe0, 0x20, 0x20, 0x3e, 0x21, 0x21, 0x21, 0x3e,

    /* U+044B "ы" */
    0x83, 0x6, 0xf, 0x98, 0xb1, 0x62, 0xf9,

    /* U+044C "ь" */
    0x82, 0x8, 0x3e, 0x86, 0x18, 0x7e,

    /* U+044D "э" */
    0xf0, 0x20, 0x4f, 0x4, 0x18, 0xfe,

    /* U+044E "ю" */
    0x8d, 0x26, 0x4f, 0x99, 0x32, 0x64, 0xc6,

    /* U+044F "я" */
    0x7e, 0x18, 0x61, 0x7d, 0x9c, 0x61,

    /* U+0451 "ё" */
    0x44, 0x0, 0xf2, 0x38, 0x3f, 0xe0, 0x40, 0x42,
    0x7c,

    /* U+2022 "•" */
    0xff, 0x80,

    /* U+2116 "№" */
    0xd0, 0xd0, 0xd2, 0xd5, 0xd5, 0xd5, 0xb5, 0xb6,
    0xb0, 0xb6,

    /* U+2500 "─" */
    0xff, 0x80,

    /* U+2502 "│" */
    0xff, 0xff, 0x80,

    /* U+250C "┌" */
    0xfc, 0x21, 0x8, 0x42, 0x10, 0x80,

    /* U+2510 "┐" */
    0xf8, 0x42, 0x10, 0x84, 0x21, 0x8,

    /* U+2514 "└" */
    0x84, 0x21, 0x8, 0x42, 0x10, 0xf8,

    /* U+2518 "┘" */
    0x8, 0x42, 0x10, 0x84, 0x21, 0xf8,

    /* U+251C "├" */
    0x84, 0x21, 0x8, 0x42, 0x10, 0xfc, 0x21, 0x8,
    0x42, 0x10, 0x80,

    /* U+2524 "┤" */
    0x8, 0x42, 0x10, 0x84, 0x21, 0xf8, 0x42, 0x10,
    0x84, 0x21, 0x8,

    /* U+252C "┬" */
    0xff, 0x84, 0x2, 0x1, 0x0, 0x80, 0x40, 0x20,
    0x10, 0x8, 0x0,

    /* U+2534 "┴" */
    0x8, 0x4, 0x2, 0x1, 0x0, 0x80, 0x40, 0x20,
    0x10, 0xff, 0x80,

    /* U+253C "┼" */
    0x8, 0x4, 0x2, 0x1, 0x0, 0x80, 0x40, 0x20,
    0x10, 0xff, 0x84, 0x2, 0x1, 0x0, 0x80, 0x40,
    0x20, 0x10, 0x8, 0x0,

    /* U+2550 "═" */
    0xff, 0x80, 0x0, 0x1f, 0xf0,

    /* U+2551 "║" */
    0xb6, 0xdb, 0x6d, 0xb6, 0xdb, 0x6d, 0xa0,

    /* U+2554 "╔" */
    0xfe, 0x8, 0x2f, 0xa2, 0x8a, 0x28, 0xa2, 0x8a,
    0x0,

    /* U+2557 "╗" */
    0xfc, 0x10, 0x7d, 0x14, 0x51, 0x45, 0x14, 0x51,
    0x40,

    /* U+255A "╚" */
    0xa2, 0x8a, 0x28, 0xa2, 0x8a, 0x2f, 0x82, 0xf,
    0xc0,

    /* U+255D "╝" */
    0x14, 0x51, 0x45, 0x14, 0x51, 0x7d, 0x4, 0x1f,
    0xc0,

    /* U+2560 "╠" */
    0xa2, 0x8a, 0x28, 0xa2, 0x8a, 0x2f, 0x82, 0xfa,
    0x28, 0xa2, 0x8a, 0x28, 0xa0,

    /* U+2563 "╣" */
    0x14, 0x51, 0x45, 0x14, 0x51, 0x7d, 0x7, 0xd1,
    0x45, 0x14, 0x51, 0x45, 0x14,

    /* U+2566 "╦" */
    0xff, 0x80, 0x0, 0x1e, 0xf1, 0x40, 0xa0, 0x50,
    0x28, 0x14, 0xa, 0x5, 0x0,

    /* U+2569 "╩" */
    0x14, 0xa, 0x5, 0x2, 0x81, 0x40, 0xa0, 0x51,
    0xef, 0x0, 0x0, 0x3f, 0xe0,

    /* U+256C "╬" */
    0x14, 0xa, 0x5, 0x2, 0x81, 0x40, 0xa0, 0x51,
    0xef, 0x0, 0x0, 0x3d, 0xe2, 0x81, 0x40, 0xa0,
    0x50, 0x28, 0x14, 0xa, 0x0,

    /* U+256D "╭" */
    0x7e, 0x21, 0x8, 0x42, 0x10, 0x80,

    /* U+256E "╮" */
    0xf0, 0xc2, 0x10, 0x84, 0x21, 0x8,

    /* U+256F "╯" */
    0x8, 0x42, 0x10, 0x84, 0x23, 0xf0,

    /* U+2570 "╰" */
    0x84, 0x21, 0x8, 0x42, 0x18, 0x78,

    /* U+2580 "▀" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,

    /* U+2584 "▄" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,

    /* U+2588 "█" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff,

    /* U+258C "▌" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xf0,

    /* U+2590 "▐" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xf0,

    /* U+2591 "░" */
    0x92, 0x49, 0x92, 0x49, 0x0, 0x92, 0x49, 0x0,
    0x92, 0x49, 0x92, 0x49, 0x0, 0x92, 0x49,

    /* U+2592 "▒" */
    0x22, 0xdd, 0x76, 0xdd, 0x0, 0x22, 0xdd, 0x0,
    0x22, 0xdd, 0x76, 0xdd, 0x0, 0x22, 0xdd,

    /* U+2593 "▓" */
    0xff, 0x77, 0xdd, 0xff, 0xff, 0xdd, 0x77, 0xff,
    0xff, 0x77, 0xdd, 0xff, 0xff, 0x77, 0xff,

    /* U+25A0 "■" */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80,

    /* U+25AA "▪" */
    0xff, 0x80,

    /* U+25CF "●" */
    0x7b, 0xff, 0xff, 0xfd, 0xe0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 134, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 134, .box_w = 1, .box_h = 10, .ofs_x = 4, .ofs_y = 0},
    {.bitmap_index = 3, .adv_w = 134, .box_w = 4, .box_h = 4, .ofs_x = 2, .ofs_y = 6},
    {.bitmap_index = 5, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 15, .adv_w = 134, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 24, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 34, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 44, .adv_w = 134, .box_w = 1, .box_h = 4, .ofs_x = 4, .ofs_y = 6},
    {.bitmap_index = 45, .adv_w = 134, .box_w = 3, .box_h = 13, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 50, .adv_w = 134, .box_w = 3, .box_h = 13, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 55, .adv_w = 134, .box_w = 6, .box_h = 6, .ofs_x = 2, .ofs_y = 5},
    {.bitmap_index = 60, .adv_w = 134, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 66, .adv_w = 134, .box_w = 2, .box_h = 4, .ofs_x = 3, .ofs_y = -2},
    {.bitmap_index = 67, .adv_w = 134, .box_w = 4, .box_h = 1, .ofs_x = 2, .ofs_y = 3},
    {.bitmap_index = 68, .adv_w = 134, .box_w = 1, .box_h = 2, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 69, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 76, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 85, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 93, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 102, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 110, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 119, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 127, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 136, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 145, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 153, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 162, .adv_w = 134, .box_w = 1, .box_h = 8, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 163, .adv_w = 134, .box_w = 2, .box_h = 10, .ofs_x = 3, .ofs_y = -2},
    {.bitmap_index = 166, .adv_w = 134, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 172, .adv_w = 134, .box_w = 6, .box_h = 4, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 175, .adv_w = 134, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 181, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 189, .adv_w = 134, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 200, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 210, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 218, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 227, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 236, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 244, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 252, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 261, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 269, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 276, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 283, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 291, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 298, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 307, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 315, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 324, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 332, .adv_w = 134, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 344, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 353, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 361, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 370, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 378, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 388, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 398, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 408, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 417, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 425, .adv_w = 134, .box_w = 3, .box_h = 13, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 430, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 437, .adv_w = 134, .box_w = 3, .box_h = 13, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 442, .adv_w = 134, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 449, .adv_w = 134, .box_w = 8, .box_h = 1, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 450, .adv_w = 134, .box_w = 2, .box_h = 3, .ofs_x = 3, .ofs_y = 9},
    {.bitmap_index = 451, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 457, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 466, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 472, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 481, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 488, .adv_w = 134, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 499, .adv_w = 134, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 508, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 517, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 526, .adv_w = 134, .box_w = 5, .box_h = 15, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 536, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 545, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 554, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 561, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 567, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 574, .adv_w = 134, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 583, .adv_w = 134, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 592, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 599, .adv_w = 134, .box_w = 5, .box_h = 8, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 604, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 612, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 618, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 625, .adv_w = 134, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 633, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 640, .adv_w = 134, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 651, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 657, .adv_w = 134, .box_w = 5, .box_h = 13, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 666, .adv_w = 134, .box_w = 1, .box_h = 15, .ofs_x = 4, .ofs_y = -4},
    {.bitmap_index = 668, .adv_w = 134, .box_w = 5, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 677, .adv_w = 134, .box_w = 6, .box_h = 3, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 680, .adv_w = 134, .box_w = 4, .box_h = 5, .ofs_x = 2, .ofs_y = 6},
    {.bitmap_index = 683, .adv_w = 134, .box_w = 6, .box_h = 13, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 693, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 703, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 711, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 719, .adv_w = 134, .box_w = 5, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 726, .adv_w = 134, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 739, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 747, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 757, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 765, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 773, .adv_w = 134, .box_w = 6, .box_h = 14, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 784, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 793, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 802, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 811, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 819, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 828, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 836, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 844, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 853, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 862, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 872, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 881, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 891, .adv_w = 134, .box_w = 7, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 903, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 911, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 920, .adv_w = 134, .box_w = 8, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 933, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 943, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 952, .adv_w = 134, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 960, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 969, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 978, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 987, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 993, .adv_w = 134, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1003, .adv_w = 134, .box_w = 5, .box_h = 8, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1008, .adv_w = 134, .box_w = 4, .box_h = 8, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 1012, .adv_w = 134, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1022, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1029, .adv_w = 134, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1037, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1043, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1049, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1058, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1064, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1071, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1078, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1084, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1091, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1097, .adv_w = 134, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1106, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1112, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1118, .adv_w = 134, .box_w = 7, .box_h = 12, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1129, .adv_w = 134, .box_w = 7, .box_h = 15, .ofs_x = 1, .ofs_y = -4},
    {.bitmap_index = 1143, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1150, .adv_w = 134, .box_w = 7, .box_h = 11, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1160, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1166, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1173, .adv_w = 134, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 1184, .adv_w = 134, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1192, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1199, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 1205, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1211, .adv_w = 134, .box_w = 7, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1218, .adv_w = 134, .box_w = 6, .box_h = 8, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1224, .adv_w = 134, .box_w = 7, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1233, .adv_w = 134, .box_w = 3, .box_h = 3, .ofs_x = 3, .ofs_y = 4},
    {.bitmap_index = 1235, .adv_w = 134, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 1245, .adv_w = 134, .box_w = 9, .box_h = 1, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 1247, .adv_w = 134, .box_w = 1, .box_h = 17, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 1250, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 1256, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1262, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 4, .ofs_y = 5},
    {.bitmap_index = 1268, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 1274, .adv_w = 134, .box_w = 5, .box_h = 17, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 1285, .adv_w = 134, .box_w = 5, .box_h = 17, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1296, .adv_w = 134, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1307, .adv_w = 134, .box_w = 9, .box_h = 9, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 1318, .adv_w = 134, .box_w = 9, .box_h = 17, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1338, .adv_w = 134, .box_w = 9, .box_h = 4, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 1343, .adv_w = 134, .box_w = 3, .box_h = 17, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 1350, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 2, .ofs_y = -4},
    {.bitmap_index = 1359, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = -1, .ofs_y = -4},
    {.bitmap_index = 1368, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = 2, .ofs_y = 3},
    {.bitmap_index = 1377, .adv_w = 134, .box_w = 6, .box_h = 11, .ofs_x = -1, .ofs_y = 3},
    {.bitmap_index = 1386, .adv_w = 134, .box_w = 6, .box_h = 17, .ofs_x = 2, .ofs_y = -3},
    {.bitmap_index = 1399, .adv_w = 134, .box_w = 6, .box_h = 17, .ofs_x = -1, .ofs_y = -3},
    {.bitmap_index = 1412, .adv_w = 134, .box_w = 9, .box_h = 11, .ofs_x = 0, .ofs_y = -4},
    {.bitmap_index = 1425, .adv_w = 134, .box_w = 9, .box_h = 11, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 1438, .adv_w = 134, .box_w = 9, .box_h = 18, .ofs_x = -1, .ofs_y = -4},
    {.bitmap_index = 1459, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 1465, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1471, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 1477, .adv_w = 134, .box_w = 5, .box_h = 9, .ofs_x = 4, .ofs_y = 5},
    {.bitmap_index = 1483, .adv_w = 134, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 1491, .adv_w = 134, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1499, .adv_w = 134, .box_w = 8, .box_h = 17, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1516, .adv_w = 134, .box_w = 4, .box_h = 17, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1525, .adv_w = 134, .box_w = 4, .box_h = 17, .ofs_x = 4, .ofs_y = -3},
    {.bitmap_index = 1534, .adv_w = 134, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1549, .adv_w = 134, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1564, .adv_w = 134, .box_w = 8, .box_h = 15, .ofs_x = 0, .ofs_y = -3},
    {.bitmap_index = 1579, .adv_w = 134, .box_w = 7, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 1586, .adv_w = 134, .box_w = 3, .box_h = 3, .ofs_x = 3, .ofs_y = 3},
    {.bitmap_index = 1588, .adv_w = 134, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 1}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_1[] = {
    0x0, 0x351
};

static const uint16_t unicode_list_3[] = {
    0x0, 0x1bd1, 0x1cc5, 0x20af, 0x20b1, 0x20bb, 0x20bf, 0x20c3,
    0x20c7, 0x20cb, 0x20d3, 0x20db, 0x20e3, 0x20eb, 0x20ff, 0x2100,
    0x2103, 0x2106, 0x2109, 0x210c, 0x210f, 0x2112, 0x2115, 0x2118,
    0x211b, 0x211c, 0x211d, 0x211e, 0x211f, 0x212f, 0x2133, 0x2137,
    0x213b, 0x213f, 0x2140, 0x2141, 0x2142, 0x214f, 0x2159, 0x217e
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
        .range_start = 1105, .range_length = 8575, .glyph_id_start = 162,
        .unicode_list = unicode_list_3, .glyph_id_ofs_list = NULL, .list_length = 40, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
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
const lv_font_t monospacereg_14 = {
#else
lv_font_t monospacereg_14 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 18,          /*The maximum line height required by the font*/
    .base_line = 4,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 1,
#endif
    .static_bitmap = 0,
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if MONOSPACEREG_14*/
