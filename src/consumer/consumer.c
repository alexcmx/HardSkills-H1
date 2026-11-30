#include "consumer.h"
#include "common.h"
#include "projdefs.h"

volatile atomic_uint_fast32_t consumed = 0;
void consume()
{
    uint32_t val;
    if (pdTRUE == xQueueReceive(SampleQueue, &val, pdMS_TO_TICKS(20)))
    {
        atomic_fetch_add(&consumed, 1);
    }
}
void TaskConsumer(void * param){
    for (;;)
    {
        consume();
        vTaskDelay(pdTICKS_TO_MS(5));
    }
}
