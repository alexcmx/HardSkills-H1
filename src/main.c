#include "stm32f3xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "generator.h"

/* Watch these symbols in GDB: counter changes independently of LED task. */
volatile uint32_t heartbeat_counter;
volatile uint32_t led_toggle_flag;
volatile const char *assert_file;
volatile int assert_line;
TaskHandle_t generatorHandle = NULL;
TaskHandle_t consumerHandle = NULL;
TaskHandle_t statisticHandle = NULL;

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

void setup_button_gpio(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
    (void)RCC->AHBENR;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;

    /* The Nucleo user button is active low on PC13. */
    GPIOC->MODER &= ~GPIO_MODER_MODER13;
    GPIOC->PUPDR &= ~GPIO_PUPDR_PUPDR13;
    GPIOC->PUPDR |= 1U << GPIO_PUPDR_PUPDR13_Pos;

    /* Select port C as the source for EXTI line 13. */
    SYSCFG->EXTICR[3] = (SYSCFG->EXTICR[3] & ~SYSCFG_EXTICR4_EXTI13)
                        | SYSCFG_EXTICR4_EXTI13_PC;

    EXTI->IMR &= ~EXTI_IMR_MR13;
    EXTI->RTSR &= ~EXTI_RTSR_TR13;
    EXTI->FTSR |= EXTI_FTSR_TR13;
    EXTI->PR = EXTI_PR_PR13;
    EXTI->IMR |= EXTI_IMR_MR13;

    NVIC_SetPriority(EXTI15_10_IRQn, 2);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void EXTI15_10_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken;
    xHigherPriorityTaskWoken = pdFALSE;
    uint32_t val = 1;
    if (EXTI->PR & EXTI_PR_PR13) {
        EXTI->PR = EXTI_PR_PR13;
        xTaskGenericNotifyFromISR(generatorHandle,  0, 0xDEAD, eNoAction, &val, &xHigherPriorityTaskWoken);
    }
}

int main(void)
{
    /* ST SystemInit leaves HSI selected, PLL disabled. */
    SystemCoreClockUpdate();
    NVIC_SetPriorityGrouping(3); /* all four implemented bits are preemption */
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    (void)RCC->AHBENR;
    GPIOA->BSRR = GPIO_BSRR_BR_5;
    GPIOA->MODER = (GPIOA->MODER & ~(3UL << 10)) | (1UL << 10);
    setup_button_gpio();
    // configASSERT(xTaskCreate(led_task, "LED", 256, NULL, 1, NULL) == pdPASS);
    // configASSERT(xTaskCreate(counter_task, "counter", 256, NULL, 1, NULL) == pdPASS);
    //
    BaseType_t xReturned;
    xReturned = xTaskCreate(
                       TaskGenerator,           /* Function that implements the task. */
                       "NAME",                  /* Text name for the task. */
                       254,                     /* Stack size in words, not bytes. */
                       ( void * ) 1,            /* Parameter passed into the task. */
                       tskIDLE_PRIORITY + 2,    /* Priority at which the task is created. */
                       &generatorHandle );              /* Used to pass out the created task's handle. */
    xReturned = xTaskCreate(
                       TaskGenerator,           /* Function that implements the task. */
                       "NAME",                  /* Text name for the task. */
                       254,                     /* Stack size in words, not bytes. */
                       ( void * ) 1,            /* Parameter passed into the task. */
                       tskIDLE_PRIORITY + 1,    /* Priority at which the task is created. */
                       &generatorHandle );              /* Used to pass out the created task's handle. */
    xReturned = xTaskCreate(
                       TaskStatistic,           /* Function that implements the task. */
                       "NAME",                  /* Text name for the task. */
                       254,                     /* Stack size in words, not bytes. */
                       ( void * ) 1,            /* Parameter passed into the task. */
                       tskIDLE_PRIORITY,    /* Priority at which the task is created. */
                       &generatorHandle );              /* Used to pass out the created task's handle. */
    vTaskStartScheduler();
    app_assert_failed("scheduler returned", 0);
}
