#include "statistic.h"

void TaskStatistic(void * param){
    TickType_t pxPreviousWakeTime = xTaskGetTickCount();
    for (;;)
    {

        xTaskDelayUntil(&pxPreviousWakeTime, pdMS_TO_TICKS(1000));
    }
}
