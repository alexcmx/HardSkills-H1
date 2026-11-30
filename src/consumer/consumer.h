#ifndef CONSUMER_H
#define CONSUMER_H
#include "common.h"

void consume();
void TaskConsumer(void * param);
extern
volatile atomic_uint_fast32_t consumed;
#endif // CONSUMER_H
