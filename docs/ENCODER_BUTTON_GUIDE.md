# 📖 Руководство: Обработка событий кнопки энкодера в EEZ Studio

## 🎯 Обзор

Это руководство объясняет, как настроить обработку трёх типов событий нажатия кнопки энкодера:

-   **Клик (Click)** - быстрое нажатие и отпускание (< 100 мс)
-   **Короткое нажатие (Short Press)** - удержание 100-500 мс
-   **Длинное нажатие (Long Hold)** - удержание > 600 мс

## 🔧 Изменения в коде

### 1. Обновлённые файлы

#### `include/encoder.h`

Добавлены новые функции и типы событий:

```cpp
// Типы событий кнопки энкодера
typedef enum {
    ENCODER_EVENT_NONE = 0,
    ENCODER_EVENT_CLICK,       // Быстрый клик
    ENCODER_EVENT_HOLD,        // Длинное нажатие
    ENCODER_EVENT_PRESSING     // Кнопка удерживается
} encoder_event_t;

// Callback для обработки событий кнопки
typedef void (*encoder_button_callback_t)(encoder_event_t event);

// Новые функции
void encoder_set_button_callback(encoder_button_callback_t callback);
encoder_event_t encoder_get_button_event();
bool encoder_is_button_pressed();
```

#### `src/encoder.cpp`

В функции `encoder_tick()` добавлена обработка событий:

```cpp
void encoder_tick() {
    enc.tick();

    // Обработка событий кнопки энкодера
    if (enc.click()) {
        Serial.println("Encoder: CLICK detected");
        last_button_event = ENCODER_EVENT_CLICK;
        if (button_callback) {
            button_callback(ENCODER_EVENT_CLICK);
        }
    }

    if (enc.hold()) {
        Serial.println("Encoder: HOLD detected");
        last_button_event = ENCODER_EVENT_HOLD;
        if (button_callback) {
            button_callback(ENCODER_EVENT_HOLD);
        }
    }
}
```

## 📋 Настройка в EEZ Studio

### Метод 1: Использование Callback функции (Рекомендуется)

Этот метод обрабатывает события автоматически через callback и не требует настройки действий в EEZ Studio для каждого события.

#### Шаг 1: Создайте обработчик в `actions.cpp`

```cpp
void encoder_button_handler(encoder_event_t event) {
    switch (event) {
        case ENCODER_EVENT_CLICK:
            Serial.println("Button: CLICK");
            // Ваша логика для клика
            // Например: подтвердить выбор
            break;

        case ENCODER_EVENT_HOLD:
            Serial.println("Button: HOLD");
            // Ваша логика для длинного нажатия
            // Например: вернуться на главный экран
            lv_screen_load(objects.screen_main);
            break;

        case ENCODER_EVENT_PRESSING:
            // Визуальная обратная связь при удержании
            break;
    }
}
```

#### Шаг 2: Зарегистрируйте callback при загрузке экрана

В `actions.cpp` добавьте в функцию загрузки экрана:

```cpp
extern "C" void action_encoder_screen_main(lv_event_t *e) {
    encoder_set_group(groups.encoder_group_screen_main);
    encoder_set_button_callback(encoder_button_handler);
}
```

#### Шаг 3: В EEZ Studio

1. Откройте ваш проект в EEZ Studio
2. Перейдите в раздел **Pages** (Экраны)
3. Выберите экран (например, `screen_main`)
4. В свойствах экрана найдите **Events** → **ON_SCREEN_LOADED**
5. Создайте действие `action_encoder_screen_main`

### Метод 2: Использование EEZ Studio Flow для конкретных элементов (Рекомендуется для Flow)

Этот метод идеален когда вы описываете логику в EEZ Studio Flow и привязываете события энкодера к конкретным элементам интерфейса.

#### Шаг 1: Настройка Flow в EEZ Studio

1. **Откройте EEZ Studio** и перейдите на вкладку **Flow**
2. **Создайте Flow** для вашего экрана или откройте существующий

#### Шаг 2: Добавьте обработчики событий для элементов

Для каждого элемента, который должен реагировать на энкодер:

1. **Выберите виджет** (например, кнопку, переключатель, слайдер)
2. Откройте его **Properties** → **Events**
3. Найдите событие **CLICKED** (это стандартное событие LVGL для энкодера)
4. В Flow создайте обработчик:

```
┌─────────────────┐
│   Widget Event  │
│    CLICKED      │
└────────┬────────┘
         ↓
┌────────┴────────┐
│  Call Action    │
│  my_button_     │
│  click_handler  │
└────────┬────────┘
         ↓
┌────────┴────────┐
│  Your Logic     │
└─────────────────┘
```

#### Шаг 3: Создайте Actions для разных типов нажатий

В EEZ Studio создайте Actions для обработки событий:

**Для клика на конкретном элементе:**

```cpp
extern "C" void action_button1_click(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("Button1: Quick CLICK");
        // Логика для быстрого клика на кнопке 1
    }
}
```

**Для длинного нажатия на элементе:**

```cpp
extern "C" void action_button1_hold(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_HOLD) {
        Serial.println("Button1: HOLD");
        // Логика для длинного нажатия на кнопке 1
        // Например: открыть дополнительное меню
    }
}
```

#### Шаг 4: Привязка к Flow

В EEZ Studio Flow:

1. **Для каждого элемента** создайте отдельный обработчик
2. **В узле Call Action** укажите имя действия
3. **Добавьте условия** если нужно различать типы нажатий:

```
Widget CLICKED Event
      ↓
Check encoder_get_button_event()
      ↓
   ┌──┴──┐
   │ IF  │ event == ENCODER_EVENT_CLICK?
   └──┬──┘
      ├─ YES → Call action_quick_click
      └─ NO  → Check if HOLD
                  ↓
                IF event == ENCODER_EVENT_HOLD?
                  ↓
                YES → Call action_long_hold
```

#### Шаг 5: Пример Flow для переключателя (Switch)

**В EEZ Studio:**

1. Создайте Switch виджет
2. Добавьте событие CLICKED
3. В Flow добавьте логику:

```cpp
extern "C" void action_switch_toggle(lv_event_t *e) {
    lv_obj_t *obj = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Быстрый клик - переключить состояние
        bool state = lv_obj_has_state(obj, LV_STATE_CHECKED);
        if (state) {
            lv_obj_remove_state(obj, LV_STATE_CHECKED);
        } else {
            lv_obj_add_state(obj, LV_STATE_CHECKED);
        }
    } else if (event == ENCODER_EVENT_HOLD) {
        // Длинное нажатие - сбросить в default
        lv_obj_remove_state(obj, LV_STATE_CHECKED);
    }
}
```

#### Шаг 6: Пример для слайдера

```cpp
extern "C" void action_slider_adjust(lv_event_t *e) {
    lv_obj_t *slider = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Клик - зафиксировать значение
        int32_t value = lv_slider_get_value(slider);
        Serial.printf("Slider value set to: %d\n", value);
        // Можно сохранить значение или выполнить действие
    } else if (event == ENCODER_EVENT_HOLD) {
        // Длинное нажатие - сбросить в центр
        lv_slider_set_value(slider, 50, LV_ANIM_ON);
    }
}
```

### Метод 3: Комбинированный подход (Flow + Callback)

Используйте callback для глобальных событий и Flow для элемент-специфичных:

```cpp
void encoder_button_handler(encoder_event_t event) {
    // Глобальная обработка
    if (event == ENCODER_EVENT_HOLD) {
        // Всегда возвращаться на главный экран при длинном нажатии
        lv_screen_load(objects.screen_main);
        return; // Прерываем дальнейшую обработку
    }

    // Если не HOLD, событие передаётся в Flow для конкретных элементов
}
```

В EEZ Studio Flow затем обрабатывайте только CLICK события для конкретных виджетов.

### Метод 3: Использование LVGL Events напрямую

Для более низкоуровневой интеграции:

#### В `main.cpp` или `actions.cpp`:

```cpp
// Создайте глобальный обработчик событий энкодера
void encoder_event_cb(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED) {
        // Проверяем тип события
        encoder_event_t event = encoder_get_button_event();

        if (event == ENCODER_EVENT_CLICK) {
            Serial.println("LVGL: Encoder CLICK");
            // Ваша логика
        }
    }
}

// Зарегистрируйте обработчик
void setup_encoder_events() {
    lv_obj_t *current_screen = lv_screen_active();
    lv_obj_add_event_cb(current_screen, encoder_event_cb, LV_EVENT_ALL, NULL);
}
```

## 🎨 Примеры использования

### Пример 1: Подтверждение выбора при клике

```cpp
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_CLICK) {
        // Получаем сфокусированный объект
        lv_group_t *group = encoder_get_indev()->group;
        if (group) {
            lv_obj_t *focused = lv_group_get_focused(group);
            if (focused) {
                // Симулируем клик по объекту
                lv_event_send(focused, LV_EVENT_CLICKED, NULL);
            }
        }
    }
}
```

### Пример 2: Возврат на главный экран при длинном нажатии

```cpp
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_HOLD) {
        Serial.println("Returning to main screen...");
        lv_screen_load(objects.screen_main);
    }
}
```

### Пример 3: Визуальная обратная связь при удержании

```cpp
void encoder_button_handler(encoder_event_t event) {
    static lv_obj_t *indicator = NULL;

    if (event == ENCODER_EVENT_PRESSING) {
        if (!indicator) {
            // Создаём индикатор удержания
            indicator = lv_obj_create(lv_screen_active());
            lv_obj_set_size(indicator, 50, 50);
            lv_obj_center(indicator);
        }
    } else {
        if (indicator) {
            lv_obj_delete(indicator);
            indicator = NULL;
        }
    }
}
```

### Пример 4: Контекстное меню по длинному нажатию

```cpp
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_HOLD) {
        // Показываем контекстное меню
        lv_obj_remove_flag(objects.context_menu, LV_OBJ_FLAG_HIDDEN);
    } else if (event == ENCODER_EVENT_CLICK) {
        // Скрываем контекстное меню при клике
        lv_obj_add_flag(objects.context_menu, LV_OBJ_FLAG_HIDDEN);
    }
}
```

## 🔍 Отладка

### Проверка событий через Serial Monitor

Все события автоматически логируются в Serial:

```
Encoder: CLICK detected
📌 Button Event: CLICK
```

### Проверка состояния кнопки

```cpp
// В любом месте кода
if (encoder_is_button_pressed()) {
    Serial.println("Button is currently pressed");
}

// Получить последнее событие
encoder_event_t event = encoder_get_button_event();
if (event == ENCODER_EVENT_CLICK) {
    Serial.println("Last event was CLICK");
}
```

## ⚙️ Настройка времени удержания

Если нужно изменить время для длинного нажатия, настройте библиотеку EncButton:

В `encoder.cpp` в функции `encoder_init()` добавьте:

```cpp
void encoder_init() {
    // Настройка времени для клика (мс)
    enc.setClickTimeout(100);  // По умолчанию 500

    // Настройка времени для длинного нажатия (мс)
    enc.setHoldTimeout(600);   // По умолчанию 600

    // ... остальной код
}
```

## 📊 Схема работы

```
Нажатие кнопки энкодера
        ↓
    enc.tick()
        ↓
    ┌─────────────────┐
    │ Определение типа│
    │    события      │
    └────────┬────────┘
             ↓
    ┌────────┴────────┐
    │   enc.click()   │ → ENCODER_EVENT_CLICK
    │   enc.hold()    │ → ENCODER_EVENT_HOLD
    │   enc.pressing()│ → ENCODER_EVENT_PRESSING
    └────────┬────────┘
             ↓
    ┌────────┴────────┐
    │ button_callback │ → Вызов пользовательской функции
    └────────┬────────┘
             ↓
    ┌────────┴────────┐
    │ Ваша логика     │
    └─────────────────┘
```

## ✅ Контрольный список

-   [ ] Обновлены `encoder.h` и `encoder.cpp`
-   [ ] Создан обработчик `encoder_button_handler` в `actions.cpp`
-   [ ] Зарегистрирован callback через `encoder_set_button_callback()`
-   [ ] Проверена работа через Serial Monitor
-   [ ] Настроены Actions в EEZ Studio (если используется метод 2)
-   [ ] Протестированы все три типа нажатий

## 🚨 Важные замечания

1. **Не забудьте вызывать `encoder_tick()`** в основном цикле программы (`loop()`)
2. **Callback регистрируется один раз** и работает на всех экранах
3. **События обрабатываются автоматически** - не нужно добавлять код в каждый экран
4. **LVGL продолжает работать** - базовая функциональность LV_KEY_ENTER сохраняется

## 📚 Дополнительные ресурсы

-   [Документация EncButton](https://github.com/GyverLibs/EncButton)
-   [Документация LVGL Input Devices](https://docs.lvgl.io/master/porting/indev.html)
-   [EEZ Studio Documentation](https://github.com/eez-open/studio)

---

**Версия документа:** 1.0  
**Дата:** 2025-01-03  
**Автор:** Kilo Code Assistant
