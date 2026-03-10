#include "bitwise.h"
#include <stdarg.h>

#define TODO return 255

uint8_t clear(uint8_t msk, int pos) { 
  //TODO;
  uint8_t res = msk & ~(1 << pos);
  return res;
}

uint8_t set(uint8_t msk, int pos) { 
  //TODO; 
  uint8_t res;
  res = msk | (1 << pos);
  return res; 
}

bool is_set(uint8_t msk, int pos) { 
  //TODO; 
  bool res;
  res = (msk >> pos) & 1;
  return res;
}

uint8_t lsb(uint16_t wide_msk) {
   //TODO; 
   uint8_t res = ~(1 << 9) & wide_msk;
   return res; 
  }

uint8_t msb(uint16_t wide_msk) { 
  //TODO; 
  uint8_t res = (wide_msk >> 8);
  return res;
}

uint8_t mask(int pos, ...) { 
  //TODO; 
  va_list args;
  va_start(args, pos);

  uint8_t msk = 0;

  int curr = pos;
  while (curr != MSK_END) { 
    msk |= (1 << curr);
    curr = va_arg(args, int);
  }

  va_end(args);
  return msk;
}
