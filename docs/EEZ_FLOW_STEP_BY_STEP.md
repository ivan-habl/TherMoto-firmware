# 📋 Пошаговая инструкция: EEZ Studio Flow для кнопки энкодера

## Цель

Настроить кнопку UI так, чтобы она реагировала на **быстрый клик** и **долгое нажатие** энкодера по-разному.

---

## 🎯 Шаг 1: Настройка кнопки в EEZ Studio

### 1.1 Выберите кнопку на экране

В визуальном редакторе EEZ Studio выберите кнопку, которую хотите сделать интерактивной.

### 1.2 Настройте свойства в панели Properties

#### ✅ FLAGS секция:

-   **Clickable**: `✅ включено` (Literal)
-   **Click focus**: `✅ включено` (если нужно, чтобы кнопка получала фокус)

#### ✅ EVENTS секция:

В **Event handlers** добавьте:

```
Event: CLICKED
Handler type: Flow
```

---

## 🎯 Шаг 2: Создайте Flow для обработки нажатия

### 2.1 Создайте новый Action (если нужен)

1. Перейдите на вкладку **Actions**
2. Нажмите `+` для создания нового Action
3. Назовите его, например: `handle_settings_button`
4. **Implementation type**: Flow

### 2.2 Постройте Flow

#### Вариант A: Простой (одно действие для любого нажатия)

```
┌────────────────────────────────────┐
│ [Start]                            │
│    ↓                                │
│ [get_encoder_event_type]           │
│    ↓                                │
│ [ваше действие]                    │
│    ↓                                │
│ [End]                              │
└────────────────────────────────────┘
```

#### Вариант B: С разделением по типу нажатия (РЕКОМЕНДУЕТСЯ)

```
┌─────────────────────────────────────────────────┐
│ [Start]                                         │
│    ↓                                            │
│ [get_encoder_event_type]                       │
│    ↓                                            │
│ [SwitchCase]                                   │
│  ├─ variable: g_encoder_event_type             │
│  ├─ case 1: → [Действие для CLICK]            │
│  └─ case 2: → [Действие для HOLD]             │
│                                                 │
└─────────────────────────────────────────────────┘
```

---

## 🎯 Шаг 3: Детальная настройка блоков Flow

### 3.1 Блок Start

-   Просто перетащите из палитры `Basic` → `Start`

### 3.2 Блок get_encoder_event_type

1. Из палитры `User Actions` перетащите блок
2. Выберите action: `get_encoder_event_type`
3. Этот блок установит глобальную переменную `g_encoder_event_type`

### 3.3 Блок SwitchCase (для разделения логики)

#### Настройки SwitchCase:

```
variable: g_encoder_event_type
```

#### Добавьте случаи (cases):

**Case 1 (Быстрый клик):**

```
value: 1
description: Quick Click
```

→ Подключите действие (например, `Change Screen`)

**Case 2 (Длинное нажатие):**

```
value: 2
description: Long Hold
```

→ Подключите другое действие (например, `Set Variable`)

---

## 🎯 Шаг 4: Примеры Flow для разных сценариев

### Пример 1: Кнопка "Настройки"

**Быстрый клик**: Открыть экран настроек
**Долгое нажатие**: Вернуться на главный экран

```
[Start] → [get_encoder_event_type] → [SwitchCase]
                                          ├─ case 1 → [Change Screen] → Setup
                                          └─ case 2 → [Change Screen] → Main
```

### Пример 2: Кнопка "Старт/Стоп"

**Быстрый клик**: Запустить процесс
**Долгое нажатие**: Сбросить и остановить

```
[Start] → [get_encoder_event_type] → [SwitchCase]
                                          ├─ case 1 → [SetVariable] → state=running
                                          └─ case 2 → [SetVariable] → state=stopped
```

### Пример 3: Кнопка со счётчиком

**Быстрый клик**: Увеличить на 1
**Долгое нажатие**: Сбросить в 0

```
[Start] → [get_encoder_event_type] → [SwitchCase]
                                          ├─ case 1 → [SetVariable] → counter=counter+1
                                          └─ case 2 → [SetVariable] → counter=0
```

---

## 🎯 Шаг 5: Типы событий (справка)

Используйте эти значения в `SwitchCase` или `Evaluate`:

| Значение | Константа                | Описание                  |
| -------- | ------------------------ | ------------------------- |
| `0`      | `ENCODER_EVENT_NONE`     | Нет события               |
| `1`      | `ENCODER_EVENT_CLICK`    | Быстрый клик (< 100 мс)   |
| `2`      | `ENCODER_EVENT_HOLD`     | Долгое нажатие (> 600 мс) |
| `3`      | `ENCODER_EVENT_PRESSING` | Кнопка удерживается       |

---

## 🔧 Шаг 6: Отладка

### 6.1 Проверьте Serial Monitor

После нажатия кнопки энкодера должны появиться логи:

```
📌 Global Callback: CLICK
🎯 Flow: get_encoder_event_type = 1
```

Если видите только первую строку, но не вторую - проблема в настройке Flow.

### 6.2 Проверьте группу фокуса

Убедитесь, что кнопка добавлена в encoder group:

```cpp
// В EEZ Studio: Properties → MISCELLANEOUS → Group
encoder_group_screen_main  // или другая группа
```

### 6.3 Проверьте Clickable флаг

```
Properties → FLAGS → Clickable: ✅
```

---

## 📝 Полный пример кода

### В вашем actions.cpp (уже реализовано):

```cpp
// Глобальный callback (срабатывает первым)
void encoder_button_handler(encoder_event_t event) {
    switch (event) {
    case ENCODER_EVENT_CLICK:
        Serial.println("📌 Global Callback: CLICK");
        break;
    case ENCODER_EVENT_HOLD:
        Serial.println("📌 Global Callback: HOLD");
        break;
    }
    // НЕ вызываем encoder_clear_button_event() здесь!
}

// Для Flow (вызывается из EEZ Studio)
extern "C" void action_get_encoder_event_type(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();
    g_encoder_event_type = (int32_t)event;

    Serial.print("🎯 Flow: get_encoder_event_type = ");
    Serial.println(g_encoder_event_type);

    encoder_clear_button_event(); // Сбрасываем ПОСЛЕ получения
}

// Регистрация callback при загрузке экрана
extern "C" void action_encoder_screen_main(lv_event_t *e) {
    encoder_set_group(groups.encoder_group_screen_main);
    encoder_set_button_callback(encoder_button_handler);
}
```

---

## ✅ Чеклист

-   [ ] Кнопка имеет флаг `Clickable = true`
-   [ ] Кнопка добавлена в encoder group
-   [ ] Event handler настроен: CLICKED → Flow
-   [ ] Flow содержит блок `get_encoder_event_type`
-   [ ] Flow содержит `SwitchCase` с проверкой `g_encoder_event_type`
-   [ ] Действия подключены к case 1 и case 2
-   [ ] Callback зарегистрирован в action_encoder_screen_XXX
-   [ ] В Serial Monitor видны оба лога (Global + Flow)

---

## 🔗 Связанные документы

-   [`ENCODER_TWO_APPROACHES.md`](ENCODER_TWO_APPROACHES.md) - объяснение двух подходов
-   [`ENCODER_QUICK_START.md`](ENCODER_QUICK_START.md) - быстрый старт
-   [`lib/ui/actions.cpp`](../lib/ui/actions.cpp) - реализация функций

---

## 💡 Подсказка

Если кнопка не реагирует:

1. Проверьте, что энкодер вращением может переключать фокус на эту кнопку
2. Убедитесь, что кнопка выделяется (меняет цвет) при фокусе
3. Посмотрите Serial Monitor - должны быть логи о нажатии
4. Если логи есть, но действие не выполняется - проверьте Flow
