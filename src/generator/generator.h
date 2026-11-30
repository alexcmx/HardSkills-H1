#ifndef GENERATOR_H
#define GENERATOR_H
#include <stdlib.h>
#include <stdio.h>
#include "common.h"
#include "task.h"
#include "sample.h"


void generator_init();
sample_t generate();
void TaskGenerator(void * param);

extern volatile atomic_uint_fast32_t dropped;
extern volatile atomic_uint_fast32_t produced;
#endif // GENERATOR_H
