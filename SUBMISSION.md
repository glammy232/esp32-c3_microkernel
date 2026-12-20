# Submission

- Repository: <ВСТАВЬ ССЫЛКУ НА РЕПО>
- Quality CI run: <ССЫЛКА НА УСПЕШНЫЙ ЗАПУСК Quality CI>
- Project CI run: <ССЫЛКА НА УСПЕШНЫЙ ЗАПУСК Project CI>
- Artifacts: <ССЫЛКА НА АРТЕФАКТЫ>

## Что было готово до задания

- Микроядерная RTOS для ESP32-C3: переключение контекста, планировщик,
  systimer, UART, GPIO.

## Что было сделано сейчас
- Исправлены баги, найденные Quality CI: неинициализированные
  переменные в `syscall.c`, отсутствие вызовов `init_uart()` и
  `init_blink()`.
- Quality CI: `cppcheck`, кросс-компиляция, валидация `linker.ld`.
- Project CI: сборка `.elf`/`.bin` и отчёт о размерах.
