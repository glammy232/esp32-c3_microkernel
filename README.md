# Microkernel RTOS for ESP32-C3

Микроядерная RTOS для микроконтроллера ESP32-C3 (RISC-V rv32imc).

## Задача проекта

Демонстрирует минимальное ядро: переключение контекста, обработку
прерываний (systimer), round-robin планировщик и пользовательские
процессы (blink, say, uart).

## Что нового в рамках задания

- Исправлен критический баг в `syscall.c` (неинициализированная
  переменная `p` в `argraw()` и `syscall()` — UB).
- Добавлена инициализация драйверов (`init_uart()`, `init_blink()`)
  в `boot.c`.
- Добавлена система сборки `Makefile` для кросс-компиляции.
- Настроены два CI-процесса (Quality CI и Project CI).

## Архитектура

Архитектура самой ОСРВ микроядерная, однако в данном случае логичнее указать назначение каждого скрипта по отдельности.

boot.S — точка входа, отключение watchdog, вызов mmain
boot.c — очистка секции .bss, инициализация драйверов и планировщика задач
trap.c — обработка прерываний и исключений
trapvec.S — таблица векторов mtvec
timer.c — systimer для периодических прерываний (10 мс)
scheduler.c — round-robin планировщик (3 процесса)
swtch.S — переключение контекста
syscall.c — диспетчер системных вызовов
blink.c — процесс: мигание LED на GPIO8
say.c — процесс: печать в UART
uart.c — драйвер UART0


## Сборка

```bash
# Установить тулчейн (Ubuntu)
sudo apt-get install gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf

# Собрать
make CROSS_COMPILE=riscv64-unknown-elf-

# Посмотреть размеры
make size CROSS_COMPILE=riscv64-unknown-elf-
```

## CI/CD

Два workflow:

1. Quality CI (.github/workflows/01-quality.yml) — статический
анализ (cppcheck), проверка кросс-компиляции, валидация
linker.ld, скан TODO/FIXME.

2. Project CI (.github/workflows/02-project.yml) — сборка
прошивки (.elf, .bin) и генерация отчёта о размерах.
Артефакты доступны на странице запуска.

## Где смотреть результаты

Quality CI: вкладка Actions → Quality CI → последний запуск.

Project CI: вкладка Actions → Project CI → последний запуск
→ блок Artifacts.
