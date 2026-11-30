# NUCLEO-F303RE + FreeRTOS

Минимальный GCC/CMake-проект для STM32F303RET6 (Cortex-M4F). Без HAL и CubeIDE.

## Сборка
```sh
cd /home/user/HardSkills/H1
cmake -S . -B build -G Ninja
cmake --build build
python3 scripts/verify_build.py
```
Результат: `build/firmware.elf`, `.bin`, `.hex`, `.map`, `compile_commands.json`.
Нужны arm-none-eabi-gcc с newlib/newlib-nano, CMake, Ninja, Python3. Для прошивки — OpenOCD.

## Конфигурация
- HSI 8 МГц, без PLL/HSE; `SystemCoreClockUpdate()` перед стартом RTOS.
- FLASH 512 КиБ, основная SRAM 64 КиБ; CCM 16 КиБ объявлена, но не используется.
- ARM_CM4F, аппаратный float ABI, fpv4-sp-d16.
- RTOS tick 1000 Гц; `heap_4`, куча 24 КиБ в SRAM.
- Стек каждой пользовательской задачи 256 слов (1024 байта); резерв основного стека 2048 байт.
- LD2 PA5 переключается каждые 500 мс (полный период 1 с).
- Вторая задача увеличивает `heartbeat_counter` каждые 100 мс.
- SVC/PendSV/SysTick принадлежат FreeRTOS. Не добавляйте дублирующие обработчики HAL.
- 4 бита приоритета NVIC, grouping 3. IRQ с числовым приоритетом 0–4 не должны вызывать FreeRTOS API. Для IRQ с приоритетом 5–15 доступны только разрешённые `...FromISR` API. Не оставляйте приоритет 0 для IRQ, использующего RTOS.
- Ошибки assert/heap/stack останавливают CPU в цикле с отключёнными IRQ; смотрите `assert_file`, `assert_line` в отладчике.

## Прошивка — только по явной команде
Подключите USB-разъём встроенного ST-Link платы к машине с проектом.
```sh
cmake --build build --target flash
```
Команда записывает FLASH, проверяет запись и перезапускает MCU. При обычной сборке прошивка НЕ выполняется.

## Отладка
Терминал 1:
```sh
cmake --build build --target debug-server
```
Терминал 2 (нужен `arm-none-eabi-gdb` или `gdb-multiarch`):
```sh
gdb-multiarch -x debug.gdb
```
GDB останавливает/сбрасывает MCU и продолжает до main; загрузки FLASH автоматически нет. Команда `load` записывает ELF, если вы явно её выполните. OpenOCD слушает GDB на 3333. Для USB могут потребоваться системные udev-правила ST-Link. Удалённая плата на Windows автоматически этим проектом не подключается.

## Зависимости (Git submodules, фиксированные версии)

Клонирование проекта вместе с зависимостями (замените `<URL_репозитория>` настоящим адресом):
```sh
git clone --recurse-submodules <URL_репозитория> H1
```
Если проект уже клонирован:
```sh
git submodule update --init --recursive
```
Основной репозиторий хранит ссылки на конкретные коммиты зависимостей, а не копии их исходников.

- FreeRTOS-Kernel V11.3.3: https://github.com/FreeRTOS/FreeRTOS-Kernel — `89592801dd8b73329a7583719b7e3567b50910e5`
- ST cmsis-device-f3 v2.3.9: https://github.com/STMicroelectronics/cmsis-device-f3 — `402c039a0a6d73c31303a05e6a1d6b8b59474fa1`
- ARM CMSIS_5 5.9.0: https://github.com/ARM-software/CMSIS_5 — `2b7495b8535bdcb306dac29b9ded4cfb679d7e5c`

Лицензии сохранены в каталогах upstream внутри `vendor/`. Startup и SystemInit берутся из ST, ядро — из FreeRTOS; изменения upstream не вносились.

## Проверено и ограничения
Реальная сборка GCC 14.2.1 прошла. `scripts/verify_build.py` проверяет начальный SP, адреса Reset/SVC/PendSV/SysTick и резерв SRAM. OpenOCD принимает конфигурацию (проверено без подключения к MCU).
Newlib/libnosys при линковке предупреждает о не реализованных `_read/_write/_close/_lseek`: консольный ввод/вывод не настроен, пример ими не пользуется. Это не UART-проект; `printf` не выводит данные на ST-Link.
Аппаратный запуск НЕ проверен: на сервере ST-Link не обнаружен. Проверка бинарника не заменяет проверку на плате.
