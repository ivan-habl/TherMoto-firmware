Добавлена опциональная автоподстройка PID на dlloydev/sTune@^2.4.0 с управлением из UI и сохранением коэффициентов.

Что сделано:

-   Подключена библиотека sTune (видна в дереве зависимостей при сборке) [platformio.ini](platformio.ini).
-   Расширены EEZ vars (без правок autogen vars.h): переключатель автотюна и хранилище коэффициентов Kp/Ki/Kd:
    -   Переключатель: [get_var_toggle_stune()](lib/ui/vars.c:27), [set_var_toggle_stune()](lib/ui/vars.c:31)
    -   Коэффициенты: [get_var_pid_kp()](lib/ui/vars.c:41), [get_var_pid_ki()](lib/ui/vars.c:44), [get_var_pid_kd()](lib/ui/vars.c:47) (+ соответствующие setters)
-   Интегрирован sTune в цикл регулятора с безопасным переключением режимов:
    -   Инициализация/настройка QuickPID и применение сохранённых тюнингов: [pid_setup()](src/pid_controller.cpp:126)
    -   Полный рабочий цикл с веткой автотюна, soft PWM управления SSR и применением найденных коэффициентов: [pid_loop()](src/pid_controller.cpp:152)
    -   Вспомогательные функции автотюна (конфигурация, старт, завершение с сохранением и возвратом в авто режим): [src/pid_controller.cpp](src/pid_controller.cpp:86)
-   Добавлены простые UI-действия для EEZ Studio, чтобы запускать/останавливать автотюн из Flow (файл с actions уже содержит соответствующие вызовы) [lib/ui/actions.c](lib/ui/actions.c).

Как это работает:

-   При установке переключателя автотюна в true ([set_var_toggle_stune()](lib/ui/vars.c:31)), в [pid_loop()](src/pid_controller.cpp:152) запускается тест sTune. На время теста QuickPID переводится в manual, а SSR управляется через softPwm библиотеки sTune с окном, равным PID_WINDOW_MS.
-   По завершении sTune автоматически получает Kp/Ki/Kd и:
    -   Сохраняет их в vars [get_var_pid_kp()](lib/ui/vars.c:41), [get_var_pid_ki()](lib/ui/vars.c:44), [get_var_pid_kd()](lib/ui/vars.c:47)
    -   Применяет их в QuickPID и возвращает PID в automatic
    -   Сбрасывает переключатель автотюна в false ([set_var_toggle_stune()](lib/ui/vars.c:31))
-   При старте устройства [pid_setup()](src/pid_controller.cpp:126) автоматически использует сохранённые коэффициенты, если они не нулевые, иначе берёт дефолт из build flags.

Безопасность и дефолты:

-   Лимит температуры в ходе теста задаётся STUNE_TEMP_LIMIT (по умолчанию 350°C)
-   Параметры теста настраиваются компиляционными флагами (STUNE_INPUT_SPAN, STUNE_OUTPUT_SPAN, STUNE_OUTPUT_STEP, STUNE_TEST_TIME_SEC, STUNE_SETTLE_TIME_SEC, STUNE_SAMPLES) и имеют консервативные значения по умолчанию [src/pid_controller.cpp](src/pid_controller.cpp:46)

Как запускать из UI:

-   Свяжите виджет-переключатель с переменной vars.toggle_stune через Flow (в EEZ Studio), либо используйте actions из [lib/ui/actions.c](lib/ui/actions.c).
-   В процессе теста SSR управляется sTune; после завершения коэффициенты применяются автоматически, и переключатель вернётся в false.

Сборка:

-   Проект успешно собирается, зависимость sTune подтянута:
    -   В выводе сборки присутствует “sTune @ 2.4.0” и компиляция sTune (sTune.cpp/sTan.cpp)

Настройка/кастомизация (опционально, через build_flags):

-   -D STUNE_INPUT_SPAN=300.0f
-   -D STUNE_OUTPUT_SPAN=2000
-   -D STUNE_OUTPUT_STEP=100
-   -D STUNE_TEST_TIME_SEC=600
-   -D STUNE_SETTLE_TIME_SEC=10
-   -D STUNE_SAMPLES=300
-   -D STUNE_TEMP_LIMIT=250.0f

Файлы и точки входа:

-   Основная логика PID+sTune: [src/pid_controller.cpp](src/pid_controller.cpp)
-   Переменные EEZ vars: [lib/ui/vars.c](lib/ui/vars.c)
-   UI Actions для Flow: [lib/ui/actions.c](lib/ui/actions.c)

Результат: автотюнинг PID можно включать/выключать из UI, найденные коэффициенты сохраняются в vars и автоматически применяются. Проект компилируется успешно.
