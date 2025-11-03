# 🎨 Быстрая настройка EEZ Studio для событий энкодера

## ✅ Что уже готово в коде

В [`lib/ui/actions.cpp`](../lib/ui/actions.cpp) реализована функция:

-   `action_get_encoder_event_type()` - сохраняет тип события в `g_encoder_event_type`

## 📝 Настройка в EEZ Studio (3 шага)

### Шаг 1: В EEZ Studio создайте Action

1. Откройте вкладку **Actions**
2. Действие уже должно быть создано автоматически: `action_get_encoder_event_type`
3. Убедитесь, что Type: **Implementable** (реализовано в C++)

### Шаг 2: Настройте Flow для вашей кнопки

Для кнопки "Настройки" (с вашего скриншота):

1. Выберите кнопку "Настройки"
2. В **Properties** → **Events** → **#1**
3. Event: `CLICKED`
4. Handler type: `Flow`
5. В Flow добавьте блоки:

```
┌─────────────────────┐
│ Start (CLICKED)     │
└──────────┬──────────┘
           ↓
┌──────────┴──────────┐
│ Call Action         │
│ action_get_encoder  │
│ _event_type         │
└──────────┬──────────┘
           ↓
┌──────────┴──────────┐
│ ??? (проверка)      │
│ как получить значе- │
│ ние из глобальной   │
│ переменной C++?     │
└─────────────────────┘
```

### Шаг 3: Два варианта проверки значения

#### Вариант A: Использование переменной EEZ Studio

1. В EEZ Studio создайте **Variable**:

    - Name: `encoder_event_type`
    - Type: `integer`
    - Default: `0`

2. Добавьте `#include "vars.h"` в `actions.cpp` (если нет)

3. Измените функцию в `actions.cpp`:

```cpp
extern "C" void action_get_encoder_event_type(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();
    int32_t event_value = (int32_t)event;

    Serial.print("Action: get_encoder_event_type = ");
    Serial.println(event_value);

    // Сохраняем в переменную EEZ Studio
    set_var_encoder_event_type(event_value);
}
```

4. В Flow используйте:

```
Call Action: action_get_encoder_event_type
    ↓
Evaluate: vars.encoder_event_type == 1
    ↓ YES (CLICK)
LVGL: Change Screen Setup
    ↓ NO
Evaluate: vars.encoder_event_type == 2
    ↓ YES (HOLD)
LVGL: Change Screen Main
```

#### Вариант B: Отдельные действия для CLICK и HOLD

Проще всего создать два отдельных action:

**В `actions.cpp` добавьте:**

```cpp
extern "C" void action_button_settings_click(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("Settings: CLICK - opening setup");
        lv_screen_load(objects.screen_setup);
    }
    else if (event == ENCODER_EVENT_HOLD) {
        Serial.println("Settings: HOLD - back to main");
        lv_screen_load(objects.screen_main);
    }
}
```

**В EEZ Studio Flow:**

```
Button "Настройки" CLICKED
    ↓
Call Action: action_button_settings_click
```

Всё! Action сам определит тип нажатия и выполнит нужное действие.

## 📊 Значения событий

| Значение | Тип события | Время     |
| -------- | ----------- | --------- |
| `0`      | NONE        | -         |
| `1`      | CLICK       | < 100 мс  |
| `2`      | HOLD        | > 600 мс  |
| `3`      | PRESSING    | постоянно |

## 🎯 Рекомендация

**Используйте Вариант B** (отдельные действия) - это проще и понятнее:

-   Для каждой кнопки создайте свой `action_button_xxx_click`
-   В нём используйте `encoder_get_button_event()` для проверки типа
-   Вся логика в одном месте в C++ коде

## 📚 Полная документация

См. [`EEZ_FLOW_VISUAL_GUIDE.md`](EEZ_FLOW_VISUAL_GUIDE.md) для детального руководства.

---

**Важно:** Файлы в `lib/ui/` генерируются EEZ Studio автоматически, поэтому изменения делайте только в `lib/ui/actions.cpp` - этот файл безопасен для редактирования.
