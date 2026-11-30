#include "generator.h"
volatile atomic_uint_fast32_t g_seq = 0;
volatile atomic_uint_fast32_t dropped = 0;
volatile atomic_uint_fast32_t produced = 0;

QueueHandle_t SampleQueue;
sample_t generate(){
    sample_t sample = {0};
    sample.seq = atomic_fetch_add(&g_seq, 1);
    sample.tick = xTaskGetTickCount();
    sample.value = rand();
    return sample;
}

void TaskGenerator(void * param)
{
    (void)param;
    SampleQueue = xQueueCreate(16, sizeof(sample_t));
    TickType_t pxPreviousWakeTime = xTaskGetTickCount();
    for( ;; )
    {
        sample_t sample = generate();
        if(pdTRUE != xQueueSend(SampleQueue, &sample, 10))
        {
            atomic_fetch_add(&dropped, 1);
        }
        else{
            atomic_fetch_add(&produced, 1);
        }
        (void)sample;
        xTaskDelayUntil(&pxPreviousWakeTime, pdMS_TO_TICKS(10));
        if (pdTRUE == xTaskGenericNotifyWait(0, 0, 0, NULL, 0)) break;
    }
}
