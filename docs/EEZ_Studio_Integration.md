# Интеграция файлов EEZ Studio в проект Hot Table Controller

## 🔧 Механизм интеграции

Интеграция UI, созданного в EEZ Studio, в проект ESP32 реализована через комбинацию автоматической генерации кода, системы сборки PlatformIO и патчинга для совместимости с LVGL 9.x.

### 📂 Структура интеграции

```
📁 lib/ui/                          # UI файлы, сгенерированные EEZ Studio
├── 📄 eez-flow.cpp/.h              # EEZ Framework (LVGL binding)
├── 📄 screens.c/.h                 # Определения экранов и объектов
├── 📄 vars.c/.h                    # Система переменных для обмена данными
├── 📄 actions.c/.h                 # Обработчики событий (редактируемые)
├── 📄 styles.c/.h                  # Стили отображения
├── 📄 fonts.h                      # Определения шрифтов
├── 📄 images.c/.h                  # Графические ресурсы
├── 📄 structs.h                    # Структуры данных
└── 📄 ui.c/.h                      # Главный интерфейс UI

📁 .pio/                            # Кэш PlatformIO
└── 📁 .eez-flow-patched            # Маркер успешного патчинга
```

## 🏗️ Конфигурация сборки (PlatformIO)

### Зависимости и флаги компиляции

```ini
# platformio.ini
[common]
build_flags =
    -D LV_CONF_PATH=\"lv_conf.h\"           # Путь к конфигурации LVGL
    -I include                              # Включения из папки include
    -D LV_TICK_CUSTOM=1                     # Пользовательский обработчик тиков
    -D LV_MEM_CUSTOM=0                      # Использовать встроенный менеджер памяти
    -D LV_ATTRIBUTE_FAST_MEM_USE_DMA=1      # Оптимизация для DMA

lib_deps =
    robtillaart/MAX6675@^0.3.3              # Драйвер датчика температуры
    GyverLibs/EncButton@^3.5.2              # Библиотека энкодера
    lvgl/lvgl@^9.4.0                        # LVGL 9.x
    dlloydev/QuickPID@^3.1.9                # PID регулятор
    dlloydev/sTune@^2.4.0                   # Автотюнинг PID

extra_scripts = extra_script.py             # Скрипт постобработки
```

### Режимы сборки

Проект поддерживает два профиля сборки:

-   **debug** - для разработки с отладочной информацией
-   **release** - для production с оптимизацией

## 🔄 Система патчинга (extra_script.py)

### Автоматический патчинг eez-flow.cpp

Скрипт `extra_script.py` выполняется на этапе сборки и обеспечивает совместимость с LVGL 9.x:

```python
def patch_eez_flow(env):
    """Патчинг eez-flow.cpp для LVGL 9.x с кэшированием"""

    # Проверка необходимости патчинга
    old_patterns = [
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, 0)'
    ]

    # Замена устаревшего синтаксиса LVGL 8.x на LVGL 9.x
    patched_content = content.replace(
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, LV_PART_MAIN)'
    )
```

### Механизм кэширования

```python
# Кэширование результата патчинга
content_hash = hashlib.md5(content.encode()).hexdigest()
patch_marker = Path(".pio/.eez-flow-patched")

if patch_marker.exists():
    cached_hash = patch_marker.read_text().strip()
    if cached_hash == content_hash:
        print("[OK] Already patched, skipping")
        return
```

## 📱 Основной интерфейс UI (ui.c)

### Инициализация EEZ Flow

```c
// lib/ui/ui.c
void ui_init() {
    // Инициализация EEZ Flow с ресурсами
    eez_flow_init(
        assets,                    // Бинарные ресурсы (779 байт)
        sizeof(assets),            // Размер ресурсов
        (lv_obj_t **)&objects,     // Массив объектов LVGL
        sizeof(objects),           // Размер структуры объектов
        images,                    // Графические изображения
        sizeof(images),            // Размер массива изображений
        actions                    // Массив функций-обработчиков
    );
}
```

### Тики UI

```c
void ui_tick() {
    eez_flow_tick();              // Обработка логики EEZ Flow
    tick_screen(g_currentScreen); // Обновление текущего экрана
}
```

## 📊 Система переменных (Native Variables)

### Регистрация переменных

```c
// lib/ui/ui.c - Регистрация native переменных
native_var_t native_vars[] = {
    { NATIVE_VAR_TYPE_NONE, 0, 0 },  // Заглушка
    { NATIVE_VAR_TYPE_FLOAT, get_var_temperature_ma6675, set_var_temperature_ma6675 },
    { NATIVE_VAR_TYPE_INTEGER, get_var_setpoint_temperature, set_var_setpoint_temperature },
    { NATIVE_VAR_TYPE_BOOLEAN, get_var_toggle_stune, set_var_toggle_stune },
    { NATIVE_VAR_TYPE_FLOAT, get_var_pid_kp, set_var_pid_kp },
    { NATIVE_VAR_TYPE_FLOAT, get_var_pid_ki, set_var_pid_ki },
    { NATIVE_VAR_TYPE_FLOAT, get_var_pid_kd, set_var_pid_kd },
    { NATIVE_VAR_TYPE_INTEGER, get_var_pid_out, set_var_pid_out },
    { NATIVE_VAR_TYPE_BOOLEAN, get_var_toggle_heater, set_var_toggle_heater },
    { NATIVE_VAR_TYPE_INTEGER, get_var_stune_status, set_var_stune_status },
    { NATIVE_VAR_TYPE_FLOAT, get_var_pid_duty_percent, set_var_pid_duty_percent },
    { NATIVE_VAR_TYPE_BOOLEAN, get_var_pid_reset_emergency, set_var_pid_reset_emergency },
};
```

### Архитектура типов переменных

```c
// Типы native переменных
typedef enum {
    NATIVE_VAR_TYPE_NONE = 0,
    NATIVE_VAR_TYPE_BOOLEAN,       // 1 байт
    NATIVE_VAR_TYPE_INTEGER,       // 4 байта
    NATIVE_VAR_TYPE_FLOAT,         // 4 байта
    NATIVE_VAR_TYPE_STRING,        // указатель + длина
    NATIVE_VAR_TYPE_ENUM,          // 2 байта
} native_var_type_t;
```

## 🎮 Система действий (Actions)

### Регистрация обработчиков событий

```c
// lib/ui/ui.c - Массив действий
ActionExecFunc actions[] = {
    action_to_setup_screen,        // Переход к настройкам
    action_to_main_screen,         // Возврат на главный
};
```

### Интеграция с encoder

```c
// lib/ui/actions.c
void action_to_setup_screen(lv_event_t *e) {
    // Смена группы фокуса энкодера
    lv_indev_set_group(my_indev, groups.encoder_group_screen_setup);
    // Автоматическая установка визуального фокуса
    lv_group_focus_obj(objects.key_to_main_page);
}
```

## 🔄 Поток компиляции

### Этапы сборки

```mermaid
graph TB
    A[PlatformIO Start Build] --> B[extra_script.py]
    B --> C{eez-flow.cpp<br/>уже патчен?}
    C -->|Да| D[Пропустить патчинг]
    C -->|Нет| E[Применить LVGL 9.x патч]
    E --> F[Сохранить хеш в .eez-flow-patched]
    D --> G[Компиляция src/]
    F --> G
    G --> H[Компиляция lib/ui/]
    H --> I[Линковка]
    I --> J[Готовая прошивка]
```

### Постобработка ресурсов

EEZ Studio генерирует файлы в следующем порядке:

1. **Создание проекта** в EEZ Studio с UI дизайном
2. **Экспорт** → Генерация C кода
3. **Копирование** файлов в `lib/ui/`
4. **Сборка** с патчингом через PlatformIO

## 📐 Конфигурация LVGL

### Основные настройки

```c
// include/lv_conf.h - Ключевые настройки
#define LV_MEM_SIZE (64 * 1024U)        // 64KB для ESP32-C3
#define LV_TICK_CUSTOM 1                 // Пользовательский tick
#define LV_ATTRIBUTE_FAST_MEM_USE DMA    // DMA оптимизация
```

### Настройка дисплея

```c
// src/display.cpp
void display_init() {
    lv_display_t *disp = lv_display_create(320, 240);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf),
                          LV_DISPLAY_RENDER_MODE_PARTIAL);
}
```

## 🛠️ Рабочий процесс разработки

### 1. Модификация UI

```mermaid
graph LR
    A[EEZ Studio] --> B[Изменение UI дизайна]
    B --> C[Export → C code]
    C --> D[Копирование в lib/ui/]
    D --> E[Сборка PlatformIO]
    E --> F[Тестирование на ESP32]
```

### 2. Добавление логики

```mermaid
graph LR
    A[Добавление action] --> B[Редактирование actions.c]
    B --> C[Добавление переменной]
    C --> D[Редактирование vars.c]
    D --> E[Обновление native_vars[]]
    E --> F[Сборка и тест]
```

### 3. Безопасные зоны редактирования

| Файл/Папка            | Редактирование | Описание                |
| --------------------- | -------------- | ----------------------- |
| `lib/ui/actions.c`    | ✅ Да          | Обработчики событий UI  |
| `lib/ui/vars.c`       | ✅ Да          | Native переменные       |
| `lib/ui/screens.c/h`  | ❌ Нет         | Генерируются EEZ Studio |
| `lib/ui/styles.c/h`   | ❌ Нет         | Генерируются EEZ Studio |
| `lib/ui/eez-flow.cpp` | ❌ Нет         | Патчится автоматически  |

## 🚀 Автоматизация процессов

### Интеграция с Git

```bash
# .gitignore - Исключения для EEZ Studio
lib/ui/*.tmp
lib/ui/*_autogen.*
.pio/.eez-flow-patched
```

### CI/CD интеграция

```yaml
# Пример GitHub Actions
- name: Build ESP32
  run: |
      pio run --environment debug
      pio device test
```

## 🔍 Отладка интеграции

### Логирование EEZ Flow

```c
// Включение отладки EEZ в actions.c
void debug_eez_flow() {
    Serial.println("=== EEZ Flow Debug ===");
    Serial.printf("Current screen: %d\n", g_currentScreen);
    Serial.printf("Objects count: %zu\n", sizeof(objects)/sizeof(lv_obj_t*));
    Serial.println("=======================");
}
```

### Проверка патчинга

```bash
# Логи PlatformIO покажут результат патчинга
[PATCH] Patching for LVGL 9.x compatibility...
[OK] Patching complete!
```

## 📈 Оптимизация производительности

### Размеры буферов

```c
// Оптимизированный размер буфера для ESP32-C3
static lv_color_t buf[320 * 240 / 5];  // 15,360 пикселей = 30,720 байт
```

### Частота обновления

```c
// src/display.cpp
void display_update() {
    ui_tick();                           // Сначала логика UI
    lv_timer_handler_run_in_period(5);   // Затем рендеринг (200 Гц)
}
```

## 🛡️ Обработка ошибок

### Graceful degradation

```c
// lib/ui/ui.c - Обработка ошибок инициализации
void safe_ui_init() {
    if (eez_flow_init(...) != EEZ_FLOW_SUCCESS) {
        Serial.println("[ERROR] EEZ Flow init failed!");
        // Fallback к базовому LVGL без EEZ
        basic_lvgl_init();
    }
}
```

Эта архитектура обеспечивает надежную интеграцию визуального UI, созданного в EEZ Studio, с встраиваемой системой управления на ESP32, обеспечивая производительность, масштабируемость и простоту разработки.
