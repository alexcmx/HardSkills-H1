#ifndef SAMPLE_H
#define SAMPLE_H
#include "stdint.h"

typedef struct
{
    uint32_t seq;
    uint32_t tick;
    uint16_t value;
}sample_t;

#endif // SAMPLE_H
