# 🎯 Два подхода к обработке событий кнопки энкодера

## 📌 Важно понять разницу!

Существует **два независимых способа** обработки событий кнопки энкодера:

---

## 1️⃣ Глобальный Callback (для всех событий)

### Когда использовать:

-   Логирование всех нажатий
-   Визуальная обратная связь (подсветка, звук)
-   Глобальные действия (не привязанные к конкретным кнопкам)

### Как работает:

```
Нажатие кнопки энкодера →
  encoder_tick() обнаруживает →
    callback вызывается СРАЗУ →
      ваш код выполняется
```

### Пример в [`lib/ui/actions.cpp`](../lib/ui/actions.cpp):

```cpp
void encoder_button_handler(encoder_event_t event) {
    switch (event) {
    case ENCODER_EVENT_CLICK:
        Serial.println("📌 Global: CLICK");
        // Ваш код здесь
        break;

    case ENCODER_EVENT_HOLD:
        Serial.println("📌 Global: HOLD");
        // Например, всегда возвращаться на главный экран
        lv_screen_load(objects.screen_main);
        break;
    }
    // ⚠️ НЕ вызывайте encoder_clear_button_event() здесь!
}

// Регистрация callback в action_encoder_screen_main:
extern "C" void action_encoder_screen_main(lv_event_t *e) {
    encoder_set_group(groups.encoder_group_screen_main);
    encoder_set_button_callback(encoder_button_handler);
}
```

---

## 2️⃣ EEZ Studio Flow (для конкретных кнопок UI)

### Когда использовать:

-   Разные действия для разных кнопок
-   Логика зависит от UI элемента
-   Работа с визуальным Flow редактором

### Как работает:

```
Нажатие кнопки энкодера →
  encoder_tick() обнаруживает →
    Global callback выполняется (если есть) →
      LVGL генерирует CLICKED для сфокусированной кнопки →
        ваш Flow выполняется →
          get_encoder_event_type определяет тип →
            выполняется нужное действие
```

### Настройка в EEZ Studio:

#### Шаг 1: В свойствах кнопки

![Пример из вашего скриншота]

-   **Event**: `CLICKED`
-   **Handler type**: `Flow`
-   **Clickable**: ✅ включено

#### Шаг 2: Создайте Flow

```
┌─────────────────────────────────────────────────┐
│ Button CLICKED Event                             │
├─────────────────────────────────────────────────┤
│                                                  │
│  [Start] → [get_encoder_event_type]             │
│              ↓                                   │
│         [SwitchCase] (g_encoder_event_type)     │
│              ↓                                   │
│       ┌──────┴──────┐                           │
│       ↓             ↓                            │
│   [case 1]      [case 2]                        │
│    CLICK         HOLD                            │
│       ↓             ↓                            │
│  [Ваше         [Ваше                            │
│  действие]      действие]                       │
│                                                  │
└─────────────────────────────────────────────────┘
```

#### Шаг 3: Добавьте блоки в Flow

1. **Начало**: `Start`
2. **Получение типа**: Call Action → `get_encoder_event_type`
3. **Проверка типа**: `SwitchCase` с переменной `g_encoder_event_type`
4. **Действия**:
    - `case 1`: действие для быстрого клика
    - `case 2`: действие для длинного нажатия

### Типы событий:

```cpp
g_encoder_event_type = 0  // ENCODER_EVENT_NONE
g_encoder_event_type = 1  // ENCODER_EVENT_CLICK (< 100 мс)
g_encoder_event_type = 2  // ENCODER_EVENT_HOLD  (> 600 мс)
g_encoder_event_type = 3  // ENCODER_EVENT_PRESSING
```

---

## 🔄 Как они работают вместе

### Последовательность событий:

```
1. Пользователь нажимает кнопку энкодера
   ↓
2. encoder_tick() обнаруживает нажатие
   ↓
3. ✅ Глобальный callback вызывается (если установлен)
   → Выводит логи
   → НЕ сбрасывает событие
   ↓
4. LVGL обрабатывает input
   → Генерирует CLICKED для сфокусированной кнопки
   ↓
5. ✅ Flow в EEZ Studio выполняется
   → get_encoder_event_type получает тип
   → Сбрасывает событие
   → Выполняет нужное действие
```

---

## ⚠️ Важные правила

### ❌ НЕ делайте:

```cpp
// В глобальном callback
void encoder_button_handler(encoder_event_t event) {
    encoder_clear_button_event(); // ❌ ПЛОХО! Flow не получит событие
}
```

### ✅ Делайте:

```cpp
// В get_encoder_event_type (вызывается из Flow)
extern "C" void action_get_encoder_event_type(lv_event_t *e) {
    encoder_event_t event = encoder_get_button_event();
    g_encoder_event_type = (int32_t)event;
    encoder_clear_button_event(); // ✅ ХОРОШО! Сбрасываем после получения
}
```

---

## 🎓 Примеры использования

### Пример 1: Только логирование (Подход 1)

```cpp
void encoder_button_handler(encoder_event_t event) {
    if (event == ENCODER_EVENT_CLICK) {
        Serial.println("Клик!");
    }
}
```

### Пример 2: Разные действия для кнопок (Подход 2)

В EEZ Studio:

-   Кнопка "Старт": CLICKED → Flow с проверкой типа
    -   CLICK: запустить процесс
    -   HOLD: сбросить настройки
-   Кнопка "Настройки": CLICKED → Flow с проверкой типа
    -   CLICK: открыть меню
    -   HOLD: быстрые настройки

### Пример 3: Оба подхода вместе

```cpp
// Глобальный callback для всех нажатий
void encoder_button_handler(encoder_event_t event) {
    Serial.println("Нажатие обнаружено");
    // Воспроизвести звук
}

// + EEZ Studio Flow для каждой кнопки
// Кнопка "Старт": свой Flow
// Кнопка "Стоп": свой Flow
```

---

## 📚 Связанные файлы

-   [`lib/ui/actions.cpp`](../lib/ui/actions.cpp) - примеры обоих подходов
-   [`src/encoder.cpp`](../src/encoder.cpp) - реализация
-   [`include/encoder.h`](../include/encoder.h) - API функции
-   [`ENCODER_QUICK_START.md`](ENCODER_QUICK_START.md) - быстрый старт

---

## 💡 Рекомендации

1. **Для простых проектов**: используйте только Подход 1 (глобальный callback)
2. **Для сложного UI**: используйте Подход 2 (EEZ Studio Flow)
3. **Для максимальной гибкости**: комбинируйте оба подхода

**Главное правило**: Глобальный callback **НЕ должен** вызывать `encoder_clear_button_event()` !
