#ifndef GENERATOR_H
#define GENERATOR_H
#include "FreeRTOS.h"
#include "task.h"
#include "sample.h"


sample_t generate();
void TaskGenerator(void * param);

#endif // GENERATOR_H
