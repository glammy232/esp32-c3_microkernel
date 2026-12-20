# Submission

- Repository: <https://github.com/glammy232/esp32-c3_microkernel/>
- Quality CI run: <https://github.com/glammy232/esp32-c3_microkernel/actions/runs/50662997334>
- Project CI run: <https://github.com/glammy232/esp32-c3_microkernel/actions/runs/50662997335>
- Artifacts: <https://github.com/glammy232/esp32-c3_microkernel/actions/runs/50662997335>

Ссылка на Artifacts та же, что и на Project CI run, т.к. артефакты прикреплены внизу страницы запуска CI.

## Что было готово до задания

- Микроядерная RTOS для ESP32-C3: переключение контекста, планировщик,
  systimer, UART, GPIO.

## Что было сделано сейчас
- Исправлены баги, найденные Quality CI:
  - неинициализированная переменная `p` в `syscall.c` (`argraw`, `syscall`) — UB;
  - отсутствие вызовов `init_uart()` и `init_blink()` в `boot.c`;
  - конфликт ручных `typedef` с `<stdint.h>` в `include/kernel/types.h`;
  - неиспользуемые переменные в `say.c`.
- **Quality CI** (`.github/workflows/01-quality.yml`):
  - `cppcheck` (warning, performance, portability);
  - кросс-компиляция синтаксис-чека под RV32;
  - валидация `linker.ld` (ENTRY, bss, stack, memory-регионы);
  - скан TODO/FIXME.
- **Project CI** (`.github/workflows/02-project.yml`):
  - сборка прошивки (`rtos.elf`, `rtos.bin`);
  - отчёт о размерах секций;
  - загрузка артефактов.
