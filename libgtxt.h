#ifndef _LIBGTXT_H_
#define _LIBGTXT_H_
#include <stdint.h>
#include <stdbool.h>

// 0 is reserved for NULL. 1-26 is for a-z
#define G_SHIFT_NUM 28
#define G_SHIFT_SYMBOL 29
#define G_SPACE 30
#define G_SHIFT_UPPER 31

uint16_t encode_char(char in);
bool encode_str(char* in,uint8_t* out, size_t in_size, size_t *out_chars);



#endif // _LIBGTXT_H_