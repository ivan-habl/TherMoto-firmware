# 📋 Сводка изменений: Обработка событий кнопки энкодера

## 🎯 Цель

Реализация полноценной обработки трёх типов нажатий кнопки энкодера:

-   **Клик** (< 100 мс)
-   **Короткое нажатие** (100-500 мс)
-   **Длинное нажатие** (> 600 мс)

## 📦 Изменённые файлы

### 1. `include/encoder.h`

**Добавлено:**

-   Перечисление `encoder_event_t` с типами событий
-   Typedef `encoder_button_callback_t` для callback функций
-   Функция `encoder_set_button_callback()` - регистрация обработчика
-   Функция `encoder_get_button_event()` - получение последнего события
-   Функция `encoder_is_button_pressed()` - проверка состояния кнопки

### 2. `src/encoder.cpp`

**Добавлено:**

-   Статические переменные для хранения callback и последнего события
-   Реализация всех новых функций из `encoder.h`
-   Обработка событий в `encoder_tick()`:
    -   `enc.click()` → `ENCODER_EVENT_CLICK`
    -   `enc.hold()` → `ENCODER_EVENT_HOLD`
    -   `enc.pressing()` → `ENCODER_EVENT_PRESSING`
-   Автоматический вызов callback при обнаружении событий
-   Логирование всех событий в Serial

### 3. `lib/ui/actions.cpp`

**Добавлено:**

-   Функция `encoder_button_handler()` - пример глобального обработчика
-   Функция `action_on_encoder_click()` - пример действия для клика
-   Функция `action_on_encoder_hold()` - пример действия для длинного нажатия
-   Регистрация callback в `action_encoder_screen_main()`

### 4. Документация

**Создано:**

-   `docs/ENCODER_BUTTON_GUIDE.md` - полное руководство (384 строки)
-   `docs/ENCODER_QUICK_START.md` - быстрый старт (88 строк)
-   `docs/CHANGES_SUMMARY.md` - этот файл

## 🔧 Как это работает

```
Нажатие кнопки
    ↓
encoder_tick() вызывается в loop()
    ↓
EncButton обнаруживает событие
    ↓
Определяется тип события (click/hold/pressing)
    ↓
Вызывается button_callback (если установлен)
    ↓
Выполняется ваша логика
```

## 💡 Использование

### Простой способ (рекомендуется)

```cpp
// 1. Создайте обработчик
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_CLICK) {
        // Обработка клика
    }
    if (event == ENCODER_EVENT_HOLD) {
        // Обработка длинного нажатия
    }
}

// 2. Зарегистрируйте callback
encoder_set_button_callback(encoder_button_handler);
```

### Через EEZ Studio Actions

```cpp
// Создайте actions в EEZ Studio
extern "C" void action_on_encoder_click(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();
    if (event == ENCODER_EVENT_CLICK) {
        // Ваша логика
    }
}
```

## ✅ Преимущества

1. **Автоматическая обработка** - не нужно проверять события вручную
2. **Гибкость** - три способа использования (callback, actions, прямая проверка)
3. **Совместимость** - работает с существующей функциональностью LVGL
4. **Отладка** - автоматическое логирование всех событий
5. **Независимость от экрана** - callback работает глобально

## 🚨 Важно

-   `encoder_tick()` должен вызываться в `loop()`
-   Callback регистрируется один раз и работает везде
-   События логируются автоматически в Serial
-   LVGL продолжает обрабатывать LV_KEY_ENTER как обычно

## 📚 Дополнительная информация

См. подробные руководства:

-   [`ENCODER_QUICK_START.md`](ENCODER_QUICK_START.md) - быстрый старт
-   [`ENCODER_BUTTON_GUIDE.md`](ENCODER_BUTTON_GUIDE.md) - полное руководство

## 🔍 Тестирование

Откройте Serial Monitor (115200 baud) и проверьте вывод:

```
Encoder: CLICK detected
📌 Button Event: CLICK
```

```
Encoder: HOLD detected
📌 Button Event: HOLD
```

## 🎉 Готово к использованию!

Все изменения совместимы с существующим кодом и не требуют модификации EEZ Studio проекта для базовой работы.

---

**Дата:** 2025-01-03  
**Версия:** 1.0
