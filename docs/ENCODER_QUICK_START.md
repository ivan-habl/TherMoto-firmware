# 🚀 Быстрый старт: События кнопки энкодера

## Что изменилось

### ✅ Обновлённые файлы:

1. [`include/encoder.h`](../include/encoder.h) - добавлены новые функции и типы событий
2. [`src/encoder.cpp`](../src/encoder.cpp) - реализована обработка событий кнопки
3. [`lib/ui/actions.cpp`](../lib/ui/actions.cpp) - добавлены примеры использования

## 🎯 Три типа событий

| Событие      | Описание        | Время     |
| ------------ | --------------- | --------- |
| **CLICK**    | Быстрый клик    | < 100 мс  |
| **HOLD**     | Длинное нажатие | > 600 мс  |
| **PRESSING** | Удерживается    | постоянно |

## 📝 Настройка для EEZ Studio Flow (Рекомендуется)

Если вы используете EEZ Studio Flow для привязки событий к конкретным элементам:

### Шаг 1: В EEZ Studio создайте Action

1. Откройте вкладку **Actions**
2. Создайте Action, например: `action_button_start_click`

### Шаг 2: Привяжите к виджету через Flow

1. Выберите виджет (кнопку, переключатель и т.д.)
2. В Events найдите **CLICKED**
3. Выберите ваш Action

### Шаг 3: Реализуйте Action в `actions.cpp`

```cpp
extern "C" void action_button_start_click(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();

    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("START: Quick click");
        // Ваш код для клика

        // ВАЖНО: Явно сбрасываем событие после обработки
        encoder_clear_button_event();
    }
    else if (event == ENCODER_EVENT_HOLD) {
        Serial.println("START: Long hold");
        // Ваш код для длинного нажатия

        // ВАЖНО: Явно сбрасываем событие после обработки
        encoder_clear_button_event();
    }
}
```

> **⚠️ ВАЖНО:** Теперь события НЕ сбрасываются автоматически! Вызывайте `encoder_clear_button_event()` после обработки, чтобы предотвратить повторную обработку того же события.

### Шаг 4: Убедитесь, что `encoder_tick()` вызывается в `loop()`

```cpp
void loop() {
    encoder_tick();  // ← Это должно быть
    lv_task_handler();
    delay(5);
}
```

## ✨ Готово!

Теперь каждый элемент может иметь свою логику для клика и длинного нажатия!

---

## 🔄 Альтернатива: Глобальный Callback

Если вы хотите обрабатывать события глобально (не через Flow):

### Шаг 1: Создайте обработчик в `actions.cpp`

```cpp
void encoder_button_handler(encoder_event_t event) {
    switch (event) {
        case ENCODER_EVENT_CLICK:
            Serial.println("CLICK");
            // Ваш код для клика
            encoder_clear_button_event(); // Сбрасываем после обработки
            break;

        case ENCODER_EVENT_HOLD:
            Serial.println("HOLD");
            // Ваш код для длинного нажатия
            lv_screen_load(objects.screen_main); // Например, возврат на главный
            encoder_clear_button_event(); // Сбрасываем после обработки
            break;
    }
}
```

### Шаг 2: Зарегистрируйте callback

```cpp
extern "C" void action_encoder_screen_main(lv_event_t *e) {
    encoder_set_group(groups.encoder_group_screen_main);
    encoder_set_button_callback(encoder_button_handler);  // ← Добавьте эту строку
}
```

## 📖 Полная документация

-   **Работа с Flow**: [`EEZ_FLOW_INTEGRATION.md`](EEZ_FLOW_INTEGRATION.md) - детальное руководство по Flow
-   **Полный гайд**: [`ENCODER_BUTTON_GUIDE.md`](ENCODER_BUTTON_GUIDE.md) - все возможности
-   **Изменения**: [`CHANGES_SUMMARY.md`](CHANGES_SUMMARY.md) - что было сделано

## 🔧 Настройка времени (опционально)

Измените время срабатывания в `encoder_init()`:

```cpp
enc.setClickTimeout(100);   // Время для клика (мс)
enc.setHoldTimeout(600);    // Время для длинного нажатия (мс)
```

## 📊 Пример: Возврат на главный экран

```cpp
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_HOLD) {
        lv_screen_load(objects.screen_main);
        encoder_clear_button_event(); // Сбрасываем после обработки
    }
}
```

---

**Поддержка:** Все события автоматически логируются в Serial Monitor
