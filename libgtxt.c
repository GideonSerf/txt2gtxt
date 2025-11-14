#include "libgtxt.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

// takes a character and gives a 10 bit representation as gtxt. Upper 5 bits are 0 if no shifts.
uint16_t encode_char(char in)
{
  char out_upper, out_lower = 0;

  out_upper = 0;

  if (in == ' ')
  {
    out_lower = G_SPACE;
  }
  else if (97 <= in && in <= 122) // lower case letter
  {
    out_lower = in-96;
  }
  else if (65 <= in && in <= 90) // upper case letter
  {
    out_upper = G_SHIFT_UPPER;
    out_lower = (in | 0x20)-96;
  }
  else if (48 <= in && in <= 57) // number
  {
    out_upper = G_SHIFT_NUM;
    out_lower = in - 47;
  }
  else
  {
    switch (in)
    {
    case '.':
      out_upper = G_SHIFT_NUM;
      out_lower = 11;
      break;
    case ',':
      out_upper = G_SHIFT_NUM;
      out_lower = 12;
      break;
    case '{':
      out_upper = G_SHIFT_NUM;
      out_lower = 13;
      break;
    case '}':
      out_upper = G_SHIFT_NUM;
      out_lower = 14;
      break;
    case ':':
      out_upper = G_SHIFT_NUM;
      out_lower = 15;
      break;
    case '"':
      out_upper = G_SHIFT_NUM;
      out_lower = 16;
      break;
    case '?':
      out_upper = G_SHIFT_NUM;
      out_lower = 17;
      break;
    case '!':
      out_upper = G_SHIFT_NUM;
      out_lower = 18;
      break;
    case '\\':
      out_upper = G_SHIFT_NUM;
      out_lower = 19;
      break;
    case '\'':
      out_upper = G_SHIFT_NUM;
      out_lower = 20;
      break;
    case '+':
      out_upper = G_SHIFT_NUM;
      out_lower = 21;
      break;
    case '-':
      out_upper = G_SHIFT_NUM;
      out_lower = 22;
      break;
    case '(':
      out_upper = G_SHIFT_NUM;
      out_lower = 23;
      break;
    case ')':
      out_upper = G_SHIFT_NUM;
      out_lower = 24;
      break;
    case '&':
      out_upper = G_SHIFT_NUM;
      out_lower = 25;
      break;
    case '%':
      out_upper = G_SHIFT_NUM;
      out_lower = 26;
      break;
    case '*':
      out_upper = G_SHIFT_NUM;
      out_lower = 27;
      break;
    case ';':
      out_upper = G_SHIFT_NUM;
      out_lower = 28;
      break;
    case '=':
      out_upper = G_SHIFT_NUM;
      out_lower = 29;
      break;
    case '$':
      out_upper = G_SHIFT_NUM;
      out_lower = 30;
      break;
    case '#':
      out_upper = G_SHIFT_NUM;
      out_lower = 31;
      break;
    case '/':
      out_upper = G_SHIFT_UPPER;
      out_lower = 27;
      break;
    case '>':
      out_upper = G_SHIFT_UPPER;
      out_lower = 28;
      break;
    case '[':
      out_upper = G_SHIFT_UPPER;
      out_lower = 29;
      break;
    case ']':
      out_upper = G_SHIFT_UPPER;
      out_lower = 30;
      break;
    case '^':
      out_upper = G_SHIFT_UPPER;
      out_lower = 31;
      break;
    case '\n':
      out_upper = G_SHIFT_SYMBOL;
      out_lower = 1;
      break;
    case '~':
      out_upper = G_SHIFT_SYMBOL;
      out_lower = 2;
      break;
    case '@':
      out_upper = G_SHIFT_SYMBOL;
      out_lower = 3;
      break;
    case '<':
      out_upper = G_SHIFT_SYMBOL;
      out_lower = 4;
      break;
    case '_':
      out_upper = G_SHIFT_SYMBOL;
      out_lower = 5;
      break;
    default:
    out_upper = 0;
    out_lower = 0;
      break;
    }
  }

  uint16_t result = (uint16_t)(((uint16_t)(out_upper) << 5) | (uint16_t)(out_lower)); // bitwise or upper and lower
  return result;
}

inline static void shift_in_5_bits(uint64_t *dst, uint8_t src)//shift in lowest 5 bits of src into dst
{
    *dst<<=5;
    uint8_t f = 0x1F & src;
    *dst |= f;
}

inline static void append_uint64(uint64_t in, uint8_t *dst, size_t n) //append n (up to 8) bytes of the uint64_t to the destination 
{
    const size_t width = sizeof(in); // 8
    if (n > width) n = width;

    for (size_t c = 0; c < n; ++c) {
        size_t shift = (n - 1 - c) * 8;
        dst[c] = (uint8_t)(in >> shift);
    }
}


bool encode_str(char* in,uint8_t* out, size_t in_size, size_t *out_chars)
{
  bool result = true;
  size_t added_fields = 0;
  uint64_t buffer=0; // This function uses the u64 as a buffer to hold data before appending it to the output
  int out_index=0;

  if(in_size==0 || in == NULL || out == NULL || out_chars == NULL) //weird arguments
  {
    return false;
  }

  for(int i=0; i<(int)in_size;i++)
  {
    uint16_t c = encode_char(in[i]);
    if(c<32) //no escape character
    {
      shift_in_5_bits(&buffer,(uint8_t)c);
      added_fields++;
    }
    else //an escape character
    {
      if (added_fields==7) // escape char+char will fill up buffer. Only add escape
      {
        shift_in_5_bits(&buffer,(uint8_t)(c>>5));
        append_uint64(buffer,out+out_index,5);
        out_index+=5; // every 5 bytes
        buffer = 0;
        shift_in_5_bits(&buffer,(uint8_t)c);
        added_fields = 1;
      }
      else
      {
        shift_in_5_bits(&buffer,(uint8_t)(c>>5));
        shift_in_5_bits(&buffer,(uint8_t)c);
        added_fields+=2;
      }
    }
    if(added_fields == 8) //buffer filled up
    {
      append_uint64(buffer,out+out_index,5);
      out_index+=5;
      buffer = 0;
      added_fields = 0;
    }
  }
  if(added_fields!=0) //still some data to append
  {
    int x = (5*added_fields)/8 + (((5*added_fields)%8)? 1 : 0); // How many bytes to append now?
    int temp = 8 - (5*added_fields)%8;
    buffer<<=temp; //align with bytes(so no 0s creep in between here)
    append_uint64(buffer,out+out_index,x);
    out_index+=x;
    
  }

  *out_chars = out_index;

  return result;
}