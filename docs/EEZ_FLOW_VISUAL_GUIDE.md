# 🎨 Визуальная настройка событий энкодера в EEZ Studio Flow

## 🎯 Ваша архитектура

Вы используете **визуальный Flow редактор** в EEZ Studio для описания логики:

-   Event: **CLICKED**
-   Handler type: **Flow**
-   В Flow используются LVGL блоки (Change Screen, Group Set Wrap и т.д.)

## 🔧 Проблема и решение

### Проблема

Flow в EEZ Studio не может напрямую различить CLICK и HOLD - он получает только событие CLICKED.

### Решение

Нужно создать **Native Action** в EEZ Studio, которое будет возвращать тип события энкодера, и использовать его в Flow через условные блоки.

## 📋 Настройка (Пошаговая инструкция)

### Шаг 1: Создайте Native Action в EEZ Studio

1. В EEZ Studio откройте вкладку **Actions**
2. Нажмите **"+ Add Action"**
3. Создайте действие: `get_encoder_event_type`
4. Установите:
    - **Type**: Native
    - **Return type**: integer (или создайте enum)

### Шаг 2: Реализуйте Native Action в actions.cpp

```cpp
// Добавьте в actions.cpp
extern "C" int32_t get_encoder_event_type() {
    encoder_event_t event = encoder_get_button_event();
    return (int32_t)event;
}
```

Или с именованными константами:

```cpp
// Значения для использования в Flow
#define EVENT_TYPE_NONE 0
#define EVENT_TYPE_CLICK 1
#define EVENT_TYPE_HOLD 2
#define EVENT_TYPE_PRESSING 3

extern "C" int32_t get_encoder_event_type() {
    encoder_event_t event = encoder_get_button_event();

    switch(event) {
        case ENCODER_EVENT_CLICK:
            return EVENT_TYPE_CLICK;
        case ENCODER_EVENT_HOLD:
            return EVENT_TYPE_HOLD;
        case ENCODER_EVENT_PRESSING:
            return EVENT_TYPE_PRESSING;
        default:
            return EVENT_TYPE_NONE;
    }
}
```

### Шаг 3: Настройте Flow в EEZ Studio

#### Пример 1: Кнопка "Настройки" (из вашего скриншота)

**В EEZ Studio:**

```
┌─────────────────────────┐
│ Button "Настройки"      │
│ Event: CLICKED          │
│ Handler: Flow           │
└────────────┬────────────┘
             ↓
┌────────────┴────────────┐
│ Call Native Action      │
│ get_encoder_event_type  │
│ → Save to variable:     │
│   event_type            │
└────────────┬────────────┘
             ↓
┌────────────┴────────────┐
│ Compare                 │
│ event_type == 1         │
│ (CLICK)                 │
└────┬───────────────┬────┘
  YES│               │NO
     ↓               ↓
┌────┴────┐    ┌────┴────┐
│ Change  │    │ Compare │
│ Screen  │    │ == 2?   │
│ Setup   │    │ (HOLD)  │
└─────────┘    └────┬────┘
                    │YES
                    ↓
               ┌────┴────┐
               │ Back to │
               │  Main   │
               └─────────┘
```

#### Визуальная схема в EEZ Flow:

1. **Call Action** блок:

    - Action: `get_encoder_event_type`
    - Результат сохраняется в переменную

2. **Evaluate** блок (или Compare):

    - Условие: `event_type == 1` (CLICK)
    - True output → Действие для клика
    - False output → Следующая проверка

3. **Evaluate** блок:
    - Условие: `event_type == 2` (HOLD)
    - True output → Действие для длинного нажатия

#### Пример 2: Кнопка "Назад" с универсальной логикой

```
Button "Назад" CLICKED
         ↓
Get event_type (Native Action)
         ↓
┌────────┴────────┐
│ Switch/Case     │
│ on event_type   │
└────┬────────────┘
     │
     ├─ Case 1 (CLICK): Previous Screen
     │
     └─ Case 2 (HOLD): Main Screen
```

### Шаг 4: Создайте переменную в EEZ Studio

1. Откройте вкладку **Variables**
2. Создайте переменную:
    - **Name**: `event_type`
    - **Type**: integer
    - **Default value**: 0

Эта переменная будет хранить результат вызова `get_encoder_event_type`.

## 🎨 Практические примеры Flow

### Пример 1: Навигационная кнопка

**EEZ Studio Flow:**

```
┌─────────────────────┐
│ Button CLICKED      │
└──────────┬──────────┘
           ↓
┌──────────┴──────────┐
│ LVGL Native Action  │
│ get_encoder_event   │
│ type → $event_type  │
└──────────┬──────────┘
           ↓
┌──────────┴──────────┐
│ IF $event_type == 1 │
└──┬───────────────┬──┘
  YES              NO
   ↓               ↓
┌──┴──────┐   ┌───┴────┐
│ Change  │   │ IF == 2│
│ Screen  │   └───┬────┘
│ Next    │      YES
└─────────┘       ↓
              ┌───┴────┐
              │ Change │
              │ Screen │
              │ Main   │
              └────────┘
```

**В actions.h добавьте:**

```cpp
extern "C" int32_t get_encoder_event_type();
```

### Пример 2: Переключатель с подтверждением

**Flow:**

```
Switch CLICKED
    ↓
Get event_type
    ↓
IF event_type == 1 (CLICK)
    ↓
    Toggle Switch State
    ↓
ELSE IF event_type == 2 (HOLD)
    ↓
    Show Confirmation Dialog
```

**В EEZ Studio:**

-   Блок 1: Call Native Action `get_encoder_event_type`
-   Блок 2: Evaluate `$event_type == 1`
-   Блок 3: LVGL Action - Toggle state
-   Блок 4: Evaluate `$event_type == 2`
-   Блок 5: LVGL Action - Show dialog

### Пример 3: Слайдер с подтверждением

```
Slider CLICKED
    ↓
Get event_type
    ↓
Switch ($event_type)
    ↓
    Case 1: Set Value + Show "Saved!"
    Case 2: Reset to Default
```

## 🔨 Альтернативный метод: Отдельные Flow для CLICK и HOLD

Если Native Actions сложны, можно использовать два отдельных обработчика:

### В actions.cpp создайте два action:

```cpp
extern "C" void action_on_click_only(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        // Вызываем Flow только для клика
        // Можно установить флаг или переменную
        set_var_action_triggered(1);
    }
}

extern "C" void action_on_hold_only(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_HOLD) {
        // Вызываем Flow только для длинного нажатия
        set_var_action_triggered(2);
    }
}
```

### В EEZ Studio:

1. Создайте **два Event Handler** для одной кнопки
2. Оба на событие **CLICKED**
3. Первый вызывает `action_on_click_only`
4. Второй вызывает `action_on_hold_only`
5. В Flow проверяйте переменную `action_triggered`

## 📊 Полный пример из вашего скриншота

Для кнопки **"Настройки"**:

### В actions.cpp:

```cpp
extern "C" int32_t get_encoder_event_type() {
    return (int32_t)encoder_get_button_event();
}
```

### В EEZ Studio Flow:

1. **Event Handler #1** для кнопки "Настройки":
    - Event: CLICKED
    - Handler type: Flow
2. **Flow содержит:**
    ```
    Start
      ↓
    Call Native: get_encoder_event_type → $event
      ↓
    Evaluate: $event == 1?
      ↓ YES
    LVGL: Change Screen "Setup" FADE_IN Speed=200
      ↓ NO
    Evaluate: $event == 2?
      ↓ YES
    LVGL: Change Screen "Main" FADE_OUT Speed=200
    ```

### В EEZ Studio визуально:

```
[CLICKED] → [Native get_encoder_event_type] → [Compare]
                                                    ↓
                                     ┌──────────────┴──────────────┐
                                     ↓                             ↓
                            [== 1 (CLICK)?]              [== 2 (HOLD)?]
                                     ↓                             ↓
                        [Change Screen Setup]         [Change Screen Main]
```

## 🎯 Шаблон для ваших кнопок

**Для каждой кнопки в EEZ Studio:**

1. **Properties → Events → #1**

    - Event: `CLICKED`
    - Handler type: `Flow`

2. **В Flow редакторе:**
    - Блок 1: `Call Native Action` → `get_encoder_event_type`
    - Блок 2: `Evaluate` → `$event_type == 1`
    - Блок 3: Ваше действие для CLICK
    - Блок 4: `Evaluate` → `$event_type == 2`
    - Блок 5: Ваше действие для HOLD

## ✅ Контрольный список

-   [ ] Создан Native Action `get_encoder_event_type` в EEZ Studio
-   [ ] Реализован `get_encoder_event_type()` в actions.cpp
-   [ ] Создана переменная `event_type` (integer) в Variables
-   [ ] В Flow для кнопки добавлен блок Call Native Action
-   [ ] Добавлены условные блоки (Evaluate) для проверки типа события
-   [ ] Настроены разные действия для CLICK и HOLD
-   [ ] Протестировано через Serial Monitor

## 🐛 Отладка

### В actions.cpp добавьте логирование:

```cpp
extern "C" int32_t get_encoder_event_type() {
    encoder_event_t event = encoder_get_button_event();

    Serial.print("Flow: get_encoder_event_type = ");
    Serial.println((int32_t)event);

    return (int32_t)event;
}
```

### Ожидаемый вывод в Serial Monitor:

```
Encoder: CLICK detected
Flow: get_encoder_event_type = 1
```

## 📚 Дополнительные ресурсы

-   [EEZ Studio Flow Documentation](https://github.com/eez-open/studio/wiki)
-   [LVGL Native Actions](https://docs.lvgl.io/)
-   [`encoder.cpp`](../src/encoder.cpp) - реализация обработки событий

---

**Важно**: Метод с Native Action работает только если вы используете Handler type: **Flow** в EEZ Studio, как показано на вашем скриншоте.

**Дата:** 2025-01-03  
**Версия:** 1.0
