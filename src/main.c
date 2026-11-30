#include "stm32f3xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "generator.h"

/* Watch these symbols in GDB: counter changes independently of LED task. */
volatile uint32_t heartbeat_counter;
volatile const char *assert_file;
volatile int assert_line;

void app_assert_failed(const char *file, int line)
{
    __disable_irq();
    assert_file = file;
    assert_line = line;
    for (;;) { __NOP(); }
}
void vApplicationMallocFailedHook(void) { app_assert_failed("heap exhausted", 0); }
void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    app_assert_failed(name, -1);
}
// static void led_task(void *arg)
// {
//     (void)arg;
//     TickType_t last = xTaskGetTickCount();
//     for (;;) {
//         GPIOA->ODR ^= GPIO_ODR_5;
//         xTaskDelayUntil(&last, pdMS_TO_TICKS(500));
//     }
// }

// static void counter_task(void *arg)
// {
//     (void)arg;
//     for (;;) {
//         ++heartbeat_counter;
//         vTaskDelay(pdMS_TO_TICKS(100));
//     }
// }


int main(void)
{
    /* ST SystemInit leaves HSI selected, PLL disabled. */
    SystemCoreClockUpdate();
    NVIC_SetPriorityGrouping(3); /* all four implemented bits are preemption */
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    (void)RCC->AHBENR;
    GPIOA->BSRR = GPIO_BSRR_BR_5;
    GPIOA->MODER = (GPIOA->MODER & ~(3UL << 10)) | (1UL << 10);
    // configASSERT(xTaskCreate(led_task, "LED", 256, NULL, 1, NULL) == pdPASS);
    // configASSERT(xTaskCreate(counter_task, "counter", 256, NULL, 1, NULL) == pdPASS);
    //
    BaseType_t xReturned;
    TaskHandle_t xHandle = NULL;
    xReturned = xTaskCreate(
                       TaskGenerator,           /* Function that implements the task. */
                       "NAME",                  /* Text name for the task. */
                       254,                     /* Stack size in words, not bytes. */
                       ( void * ) 1,            /* Parameter passed into the task. */
                       tskIDLE_PRIORITY + 1,    /* Priority at which the task is created. */
                       &xHandle );              /* Used to pass out the created task's handle. */
    vTaskStartScheduler();
    app_assert_failed("scheduler returned", 0);
}
