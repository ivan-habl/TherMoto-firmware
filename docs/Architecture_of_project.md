Проект — «Hot Table Controller»: встроенная система на ESP32‑C3 для управления нагревом (термоплата/горячий стол) с интерфейсом на LVGL, сгенерированным в EEZ Studio. Устройство считывает температуру с термопары через MAX6675, регулирует мощность нагревателя через SSR по PID (QuickPID), поддерживает автотюнинг (sTune), телеметрию Teleplot и безопасную остановку при ошибках/перегреве.

Ключевая архитектура и потоки

-   Точка входа и основной цикл:
    -   Инициализация дисплея, энкодера, датчика, UI, Teleplot и PID: [cpp.setup()](src/main.cpp:12)
    -   Периодический опрос энкодера и датчика, цикл регулятора, обновление LVGL: [cpp.loop()](src/main.cpp:33)
-   PID‑регулятор и управление SSR:
    -   Конфигурация QuickPID, выбор тюнингов (дефолт/сохранённые), лимиты, sample time: [cpp.pid_setup()](src/pid_controller.cpp:149)
    -   Основная логика PID, оконный ШИМ для SSR, ветка автотюна, защита: [src/pid_controller.cpp](src/pid_controller.cpp)
-   Пользовательский интерфейс (EEZ Studio, LVGL 9):
    -   Автогенерированные экраны/переменные/действия: [lib/ui/screens.c](lib/ui/screens.c), [lib/ui/vars.c](lib/ui/vars.c), [lib/ui/actions.c](lib/ui/actions.c)
    -   EEZ Flow вызывает native actions и читает события энкодера (CLICK/HOLD) через bridge в actions
-   Датчик температуры:
    -   Чтение MAX6675, обновление переменных UI, базовая диагностика ошибок: [src/max6675_sensor.cpp](src/max6675_sensor.cpp)
-   Телеметрия Teleplot (графики setpoint/pv/output/P/I/D):
    -   Документация и точки интеграции: [docs/TELEPLOT_GUIDE.md](docs/TELEPLOT_GUIDE.md), [src/teleplot.cpp](src/teleplot.cpp), [include/teleplot.h](include/teleplot.h)

Функции и возможности

-   PID‑регулирование нагревателя через SSR (оконный ШИМ, окно PID_WINDOW_MS)
-   Автотюнинг PID (dlloydev/sTune):
    -   Запуск/остановка из UI (EEZ vars), применение найденных Kp/Ki/Kd, возврат в auto
    -   Подробности: [docs/Autotune Principles.md](docs/Autotune Principles.md)
-   Интеграция с EEZ Studio Flow:
    -   Примерная схема связки CLICKED→Native Action→ветвление по типу нажатия энкодера
    -   Подробно: [docs/EEZ_FLOW_INTEGRATION.md](docs/EEZ_FLOW_INTEGRATION.md), [docs/EEZ_FLOW_VISUAL_GUIDE.md](docs/EEZ_FLOW_VISUAL_GUIDE.md)
-   Безопасность:
    -   Аварийная остановка при длительной ошибке датчика и/или превышении абсолютного лимита температуры; вывод SSR принудительно LOW; сброс флага по action из UI
    -   Краткий обзор изменений: [docs/Исправления выполнены.md](docs/Исправления выполнены.md)
-   Аппаратный ввод:
    -   Ротари‑энкодер (в т.ч. события кнопки CLICK/HOLD) с привязкой к LVGL/EEZ Flow, управление фокусом групп

Сборка и окружение

-   Проект на PlatformIO (Arduino framework), LovyanGFX для ST7789, LVGL 9.x, EncButton, QuickPID, sTune
-   Конфигурация окружения/зависимостей: [platformio.ini](platformio.ini)

Итого

-   Это законченное решение для термоплаты: «читаем температуру → считаем PID → управляем SSR», с удобным графическим UI (EEZ Studio + LVGL), автотюнингом и телеметрией. Логика устройства сосредоточена в C++ исходниках, тогда как UI‑слой генерируется средствами EEZ Studio и взаимодействует с прошивкой через переменные и native actions.
