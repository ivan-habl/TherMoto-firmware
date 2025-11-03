# 🔄 Интеграция событий энкодера с EEZ Studio Flow

## 🎯 Концепция

При работе с EEZ Studio Flow, события энкодера привязываются к конкретным элементам интерфейса через встроенные события LVGL (CLICKED, PRESSED, etc.).

## 📊 Архитектура

```
Нажатие энкодера
       ↓
encoder_tick() обнаруживает тип (CLICK/HOLD/PRESSING)
       ↓
LVGL отправляет событие LV_EVENT_CLICKED сфокусированному виджету
       ↓
EEZ Studio Flow перехватывает событие
       ↓
Call Action, определённый в Flow
       ↓
action_xxx() в actions.cpp
       ↓
encoder_get_button_event() определяет тип нажатия
       ↓
Выполнение специфичной логики
```

## 🛠️ Настройка в EEZ Studio

### 1. Создание Actions для виджетов

#### В EEZ Studio:

1. Откройте вкладку **Actions**
2. Нажмите **"+ Add Action"**
3. Создайте действия для ваших элементов:
    - `action_button_start_click`
    - `action_button_stop_click`
    - `action_slider_value_set`
    - и т.д.

### 2. Настройка Flow для виджета

#### Пример: Кнопка "Start"

**В EEZ Studio:**

1. Выберите виджет **Button "Start"**
2. Перейдите в **Properties** → **Events**
3. Найдите событие **CLICKED**
4. Выберите Action: `action_button_start_click`

**В Flow:**

```
Button "Start" CLICKED
        ↓
┌───────────────────┐
│   Call Action     │
│ button_start_click│
└───────────────────┘
```

**В actions.cpp:**

```cpp
extern "C" void action_button_start_click(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("START button: Quick click");
        // Запустить процесс
        set_var_status(1); // Устанавливаем переменную в EEZ

    } else if (event == ENCODER_EVENT_HOLD) {
        Serial.println("START button: Hold");
        // Показать дополнительные опции
        lv_obj_remove_flag(objects.panel_options, LV_OBJ_FLAG_HIDDEN);
    }
}
```

### 3. Различные типы виджетов

#### Переключатель (Switch)

**EEZ Studio:**

-   Widget: Switch
-   Event: CLICKED
-   Action: `action_switch_power`

**actions.cpp:**

```cpp
extern "C" void action_switch_power(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Переключение
        bool state = lv_obj_has_state(sw, LV_STATE_CHECKED);

        if (state) {
            lv_obj_remove_state(sw, LV_STATE_CHECKED);
            Serial.println("Power: OFF");
            set_var_power(0);
        } else {
            lv_obj_add_state(sw, LV_STATE_CHECKED);
            Serial.println("Power: ON");
            set_var_power(1);
        }
    } else if (event == ENCODER_EVENT_HOLD) {
        // Сброс в выключенное состояние
        lv_obj_remove_state(sw, LV_STATE_CHECKED);
        set_var_power(0);
        Serial.println("Power: RESET to OFF");
    }
}
```

#### Слайдер (Slider)

**EEZ Studio:**

-   Widget: Slider
-   Event: CLICKED
-   Action: `action_slider_temperature`

**actions.cpp:**

```cpp
extern "C" void action_slider_temperature(lv_event_t *e) {
    lv_obj_t *slider = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Подтвердить установленное значение
        int32_t value = lv_slider_get_value(slider);
        Serial.printf("Temperature set to: %d°C\n", value);
        set_var_target_temp(value);

        // Можно показать сообщение подтверждения
        lv_label_set_text(objects.label_status, "Temperature set!");

    } else if (event == ENCODER_EVENT_HOLD) {
        // Сбросить в значение по умолчанию
        lv_slider_set_value(slider, 25, LV_ANIM_ON);
        set_var_target_temp(25);
        Serial.println("Temperature reset to 25°C");
    }
}
```

#### Выпадающий список (Dropdown)

**EEZ Studio:**

-   Widget: Dropdown
-   Event: CLICKED
-   Action: `action_dropdown_mode`

**actions.cpp:**

```cpp
extern "C" void action_dropdown_mode(lv_event_t *e) {
    lv_obj_t *dropdown = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Подтвердить выбор
        uint16_t selected = lv_dropdown_get_selected(dropdown);
        Serial.printf("Mode selected: %d\n", selected);
        set_var_operation_mode(selected);

    } else if (event == ENCODER_EVENT_HOLD) {
        // Открыть расширенные настройки для этого режима
        lv_screen_load(objects.screen_advanced_settings);
    }
}
```

## 🎨 Сложные Flow-сценарии

### Сценарий 1: Навигация по меню

**В EEZ Studio Flow:**

```
Screen Menu LOADED
        ↓
Set focused item to first menu item
        ↓
MenuItem CLICKED
        ↓
┌─────────────────────┐
│ Check button event  │
└──────────┬──────────┘
           │
    ┌──────┴──────┐
    │ CLICK?      │
    └──┬───────┬──┘
       YES    NO
        ↓      │
    Open item  │
               ↓
            HOLD?
               ↓
             YES
               ↓
        Back to Main
```

**actions.cpp:**

```cpp
extern "C" void action_menu_item_select(lv_event_t *e) {
    lv_obj_t *item = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Получаем номер пункта меню
        int item_id = (int)lv_obj_get_user_data(item);

        switch(item_id) {
            case 0:
                lv_screen_load(objects.screen_settings);
                break;
            case 1:
                lv_screen_load(objects.screen_statistics);
                break;
            case 2:
                lv_screen_load(objects.screen_about);
                break;
        }
    } else if (event == ENCODER_EVENT_HOLD) {
        // Длинное нажатие - всегда возврат на главный
        lv_screen_load(objects.screen_main);
    }
}
```

### Сценарий 2: Редактор значений

**В EEZ Studio:**

-   Widget: Label (для отображения значения)
-   Event: CLICKED
-   Action: `action_value_edit`

**actions.cpp:**

```cpp
static bool edit_mode = false;
static int32_t edit_value = 0;

extern "C" void action_value_edit(lv_event_t *e) {
    lv_obj_t *label = lv_event_get_target(e);
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Переключение режима редактирования
        edit_mode = !edit_mode;

        if (edit_mode) {
            Serial.println("Edit mode: ENABLED");
            // Визуально показать режим редактирования
            lv_obj_add_state(label, LV_STATE_EDITED);
            lv_obj_set_style_bg_color(label, lv_color_hex(0xFFFF00), 0);
        } else {
            Serial.println("Edit mode: DISABLED");
            lv_obj_remove_state(label, LV_STATE_EDITED);
            lv_obj_set_style_bg_color(label, lv_color_hex(0xFFFFFF), 0);

            // Сохранить значение
            set_var_edited_value(edit_value);
        }

    } else if (event == ENCODER_EVENT_HOLD) {
        // Отменить изменения
        edit_mode = false;
        lv_obj_remove_state(label, LV_STATE_EDITED);
        Serial.println("Edit mode: CANCELLED");
    }
}
```

### Сценарий 3: Контекстное меню

**В EEZ Studio Flow:**

```
Item CLICKED
     ↓
Check HOLD?
     ↓
    YES
     ↓
Show context menu
     ↓
Context item CLICKED
     ↓
Execute action & hide menu
```

**actions.cpp:**

```cpp
extern "C" void action_show_context_menu(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_HOLD) {
        // Показать контекстное меню
        lv_obj_remove_flag(objects.context_menu, LV_OBJ_FLAG_HIDDEN);
        Serial.println("Context menu shown");
    }
}

extern "C" void action_context_menu_delete(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("Delete action executed");
        // Выполнить удаление
        // ...

        // Скрыть меню
        lv_obj_add_flag(objects.context_menu, LV_OBJ_FLAG_HIDDEN);
    }
}
```

## 🔧 Отладка Flow

### Добавьте логирование в actions.cpp

```cpp
extern "C" void action_button_test(lv_event_t *e) {
    Serial.println("=== Action: button_test ===");

    // Проверяем, откуда пришло событие
    lv_obj_t *target = lv_event_get_target(e);
    Serial.printf("Target object: %p\n", target);

    // Проверяем тип события энкодера
    encoder_event_t event = encoder_get_button_event();
    Serial.printf("Encoder event: %d\n", event);

    // Ваша логика
    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("✓ Processing CLICK");
    }

    Serial.println("======================");
}
```

### Проверка в Serial Monitor

Ожидаемый вывод:

```
=== Action: button_test ===
Target object: 0x3FFB1234
Encoder event: 1
✓ Processing CLICK
======================
```

## 📝 Шаблон Action для Flow

```cpp
extern "C" void action_widget_name_event(lv_event_t *e) {
    // 1. Получить целевой объект (если нужен)
    lv_obj_t *widget = lv_event_get_target(e);

    // 2. Определить тип события энкодера
    encoder_event_t event = encoder_get_button_event();

    // 3. Обработать CLICK
    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("Widget: CLICK");
        // Основное действие при клике
    }

    // 4. Обработать HOLD (опционально)
    else if (event == ENCODER_EVENT_HOLD) {
        Serial.println("Widget: HOLD");
        // Альтернативное действие при длинном нажатии
    }

    // 5. Обработать PRESSING (опционально - для визуальной обратной связи)
    else if (event == ENCODER_EVENT_PRESSING) {
        // Визуальная индикация удержания
    }
}
```

## ✅ Контрольный список для каждого виджета

-   [ ] Создан Action в EEZ Studio
-   [ ] Event CLICKED привязан к Action
-   [ ] Реализован `action_xxx()` в actions.cpp
-   [ ] Используется `encoder_get_button_event()` для определения типа
-   [ ] Обработаны CLICK и HOLD (если нужно)
-   [ ] Добавлено логирование для отладки
-   [ ] Протестированы оба типа нажатий

## 🎯 Лучшие практики

1. **Используйте понятные имена Action** - например, `action_button_start_click` вместо `action_1`
2. **Всегда проверяйте тип события** - используйте `encoder_get_button_event()`
3. **Логируйте события** - это поможет в отладке
4. **HOLD для возврата** - используйте длинное нажатие для возврата на предыдущий экран
5. **Визуальная обратная связь** - показывайте пользователю, что кнопка нажата
6. **Один Action на виджет** - не используйте один Action для разных виджетов

## 🚀 Готовые примеры

См. [`lib/ui/actions.cpp`](../lib/ui/actions.cpp) для готовых примеров интеграции с Flow.

---

**Дата:** 2025-01-03  
**Версия:** 1.0
