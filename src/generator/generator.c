#include "generator.h"
#include "stdatomic.h"
volatile atomic_uint_fast32_t g_seq = 0;

sample_t generate(){
    sample_t sample = {0};
    sample.seq = atomic_fetch_add(&g_seq, 1);
    sample.tick = xTaskGetTickCount();
    return sample;
}

void TaskGenerator(void * param)
{
    (void)param;
    for( ;; )
    {
        sample_t sample = generate();
        (void)sample;
    }
}
