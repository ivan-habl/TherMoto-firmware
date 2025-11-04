# Руководство по использованию Teleplot для визуализации PID

## Описание

Проект теперь поддерживает вывод графиков PID контроллера в реальном времени через расширение [Teleplot](https://github.com/nesnes/teleplot) для VS Code.

## Что выводится

Система автоматически выводит следующие переменные в формате Teleplot:

1. **`setpoint`** - Уставка температуры (°C)
2. **`pv`** - Текущая температура процесса (Process Value, °C)
3. **`output`** - Выход PID контроллера (0-100%)
4. **`p_term`** - Пропорциональная составляющая PID
5. **`i_term`** - Интегральная составляющая PID
6. **`d_term`** - Дифференциальная составляющая PID
7. **`error`** - Ошибка регулирования (setpoint - pv)

## Установка расширения Teleplot

1. Откройте VS Code
2. Перейдите в раздел Extensions (Ctrl+Shift+X)
3. Найдите "Teleplot" (автор: alexnesnes)
4. Нажмите Install

Альтернативно: установите из [VS Code Marketplace](https://marketplace.visualstudio.com/items?itemName=alexnesnes.teleplot)

## Использование

### Шаг 1: Загрузите прошивку

```bash
pio run --target upload
```

### Шаг 2: Откройте Serial Monitor

В VS Code откройте Serial Monitor (порт 115200 baud)

### Шаг 3: Активируйте Teleplot

1. Откройте Command Palette (Ctrl+Shift+P / Cmd+Shift+P)
2. Введите "Teleplot: Open"
3. Или используйте кнопку "Teleplot" на панели справа

### Шаг 4: Подключитесь к Serial порту

В окне Teleplot:

1. Выберите нужный COM-порт (тот же, что и в Serial Monitor)
2. Установите baud rate: **115200**
3. Нажмите "Connect"

### Шаг 5: Наблюдайте графики

Графики появятся автоматически:

-   Каждая переменная отображается отдельным графиком
-   Вы можете масштабировать, панорамировать, скрывать/показывать графики
-   Данные обновляются каждые 100 мс

## Настройка

### Изменение частоты обновления

В файле [`src/teleplot.cpp`](../src/teleplot.cpp) измените константу:

```cpp
#ifndef TELEPLOT_UPDATE_INTERVAL_MS
#define TELEPLOT_UPDATE_INTERVAL_MS 100UL  // Измените на нужное значение (мс)
#endif
```

### Отключение вывода

Вы можете отключить вывод в Teleplot программно:

```cpp
teleplot_set_enabled(false);  // Отключить
teleplot_set_enabled(true);   // Включить
```

### Добавление собственных переменных

Используйте функцию [`teleplot_plot()`](../include/teleplot.h:31):

```cpp
teleplot_plot("my_var", my_value);
```

## Примеры графиков

### Нормальная работа PID

-   `pv` должна стремиться к `setpoint`
-   `output` должен плавно изменяться
-   `error` должна стремиться к нулю

### Автотюнинг (sTune)

-   `setpoint` фиксирована
-   `pv` совершает колебания вокруг уставки
-   `p_term`, `i_term`, `d_term` = 0 (во время теста)
-   `output` управляется алгоритмом sTune

### Перерегулирование

-   `pv` превышает `setpoint` (overshoot)
-   `i_term` может быть слишком большой
-   Необходима корректировка коэффициентов

## Отладка

### Нет графиков в Teleplot

1. Проверьте подключение Serial Monitor
2. Убедитесь, что baud rate = 115200
3. Проверьте, что в Serial выводе есть строки вида `>имя:значение`

### Пример корректного вывода в Serial:

```
>setpoint:200.00
>pv:198.45
>output:45.23
>p_term:12.34
>i_term:8.91
>d_term:0.45
>error:1.55
```

### Слишком много шума на графиках

Увеличьте `TELEPLOT_UPDATE_INTERVAL_MS` в [`src/teleplot.cpp`](../src/teleplot.cpp)

## Файлы проекта

-   **Заголовок**: [`include/teleplot.h`](../include/teleplot.h) - API функции
-   **Реализация**: [`src/teleplot.cpp`](../src/teleplot.cpp) - Логика вывода
-   **Интеграция**: [`src/pid_controller.cpp`](../src/pid_controller.cpp) - Вызовы из PID loop
-   **Инициализация**: [`src/main.cpp`](../src/main.cpp) - Запуск в setup()

## Полезные ссылки

-   [Teleplot на GitHub](https://github.com/nesnes/teleplot)
-   [Документация QuickPID](https://github.com/Dlloydev/QuickPID)
-   [Документация sTune](https://github.com/Dlloydev/sTune)

## Продвинутое использование

### Экспорт данных

Teleplot позволяет экспортировать данные в CSV для дальнейшего анализа в Excel, Python, MATLAB и т.д.

### Синхронизация нескольких графиков

Все графики синхронизированы по времени, что удобно для анализа взаимосвязей между переменными.

### Математические операции

Вы можете создавать вычисляемые графики на основе исходных данных прямо в Teleplot.

---

**Примечание**: Вывод данных происходит автоматически при работе PID контроллера. Никаких дополнительных действий от пользователя не требуется - просто подключите Teleplot к Serial порту.
