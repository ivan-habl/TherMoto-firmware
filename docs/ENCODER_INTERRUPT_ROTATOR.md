# 🎯 Оптимизированная интеграция энкодера: InterruptRotator подход

## 📋 Обзор

Данная реализация следует подходу **InterruptRotator** из библиотеки RotaryEncoder, оптимизированному для работы с LVGL. Энкодер полностью обрабатывается через аппаратные прерывания, что обеспечивает:

-   ✅ Нулевую задержку реакции
-   ✅ Минимальную нагрузку на CPU
-   ✅ Отсутствие пропусков импульсов
-   ✅ Полную совместимость с LVGL input device API

## 🏗️ Архитектура

```
┌─────────────────────────────────────────────────────────────┐
│                    АППАРАТНЫЕ ПРЕРЫВАНИЯ                     │
└───────────────────┬─────────────────────────────────────────┘
                    │
    ┌───────────────┴───────────────┐
    │                               │
    ▼                               ▼
┌─────────────────┐         ┌─────────────────┐
│  encoder_isr()  │         │  button_isr()   │
│  (ENCODER A/B)  │         │  (ENCODER SW)   │
└────────┬────────┘         └────────┬────────┘
         │                           │
         │ encoder.tick()            │ Антидребезг
         │ накопление в              │ установка
         │ encoder_diff             │ button_state
         │                           │
         └───────────┬───────────────┘
                     │
                     ▼
         ┌───────────────────────┐
         │  Volatile переменные: │
         │  - encoder_diff       │
         │  - button_state       │
         └───────────┬───────────┘
                     │
                     │ Периодический опрос LVGL
                     ▼
         ┌───────────────────────┐
         │ encoder_read_cb()     │
         │ (LVGL callback)       │
         └───────────┬───────────┘
                     │
                     │ 1. Атомарное чтение encoder_diff
                     │ 2. Обнуление счётчика
                     │ 3. Применение sensitivity
                     │ 4. Чтение button_state
                     │
                     ▼
         ┌───────────────────────┐
         │   LVGL Input Device   │
         │   (TYPE_ENCODER)      │
         └───────────────────────┘
```

## 🔧 Ключевые компоненты

### 1. Volatile переменные

```cpp
// Накопленный дифференциал вращения (обновляется в ISR)
static volatile int32_t encoder_diff = 0;

// Состояние кнопки (обновляется в ISR)
static volatile lv_indev_state_t button_state = LV_INDEV_STATE_RELEASED;

// Время последнего изменения кнопки (для антидребезга)
static volatile unsigned long last_button_change = 0;

// Мьютекс для защиты критических секций (ESP32)
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
```

**Почему volatile?**

-   Переменные модифицируются в ISR и читаются в основном коде
-   Компилятор не должен кешировать их значения
-   Гарантирует актуальность данных

### 2. ISR для вращения энкодера

```cpp
static void encoder_isr() {
    // Обновляем позицию энкодера
    encoder.tick();

    // Получаем изменение и накапливаем в volatile счётчике
    static int32_t last_pos = 0;
    int32_t new_pos = encoder.getPosition();
    encoder_diff += (new_pos - last_pos);
    last_pos = new_pos;
}
```

**Особенности:**

-   `encoder.tick()` вызывается ТОЛЬКО в ISR
-   Дифференциал накапливается между вызовами `encoder_read_cb()`
-   Используется локальная статическая переменная для отслеживания изменений

### 3. ISR для кнопки с антидребезгом

```cpp
static void button_isr() {
    unsigned long now = millis();
    // Простой антидребезг по времени
    if (now - last_button_change > DEBOUNCE_DELAY) {
        button_state = (digitalRead(ENCODER_SW_PIN) == LOW)
            ? LV_INDEV_STATE_PRESSED
            : LV_INDEV_STATE_RELEASED;
        last_button_change = now;
    }
}
```

**Особенности:**

-   Использует `millis()` для временного антидребезга
-   `DEBOUNCE_DELAY` = 50 мс
-   Обновляет volatile `button_state`

### 4. LVGL Read Callback (InterruptRotator подход)

```cpp
static void encoder_read_cb(lv_indev_t *indev, lv_indev_data_t *data) {
    // 1. Атомарное чтение и обнуление дифференциала
    portENTER_CRITICAL(&mux);
    int32_t diff = encoder_diff;
    encoder_diff = 0;
    portEXIT_CRITICAL(&mux);

    // 2. Применяем чувствительность
    data->enc_diff = diff * encoder_sensitivity;

    // 3. Логирование (для отладки)
    if (data->enc_diff != 0) {
        Serial.print("Encoder diff: ");
        Serial.println(data->enc_diff);
    }

    // 4. Обработка кнопки
    data->state = button_state;
}
```

**Критические моменты:**

-   ✅ **Атомарное чтение/обнуление**: `portENTER_CRITICAL` защищает от гонок
-   ✅ **Обнуление после чтения**: Счётчик сбрасывается, дифференциал не теряется
-   ✅ **Применение sensitivity**: Позволяет настроить отклик энкодера
-   ✅ **Прямое чтение button_state**: Volatile переменная, не требует защиты

## 📊 Сравнение с предыдущей реализацией

| Аспект                 | Старая реализация             | InterruptRotator подход   |
| ---------------------- | ----------------------------- | ------------------------- |
| **Вызов tick()**       | В ISR + в loop()              | Только в ISR              |
| **Дифференциал**       | Вычисляется при чтении        | Накапливается в ISR       |
| **Позиция**            | Читается напрямую             | Используется дифференциал |
| **Пропуски**           | Возможны при высокой скорости | Исключены                 |
| **CPU нагрузка**       | Выше (лишний tick)            | Минимальная               |
| **Потокобезопасность** | Неявная                       | Явная (мьютекс)           |

## 🎯 Преимущества InterruptRotator подхода

### 1. Отсутствие пропусков импульсов

```
Быстрое вращение:
ISR срабатывает ───► encoder_diff++
                    encoder_diff++
                    encoder_diff++
LVGL read ─────────► Читает накопленное: +3
                     Обнуляет счётчик
```

### 2. Минимальная задержка

-   Энкодер реагирует на аппаратном уровне
-   Нет зависимости от частоты вызова `lv_timer_handler()`

### 3. Потокобезопасность

-   Критическая секция для атомарных операций
-   Volatile переменные для правильной видимости

### 4. Энергоэффективность

-   `loop()` не содержит опроса энкодера
-   CPU простаивает между событиями

## 📝 Использование

### Инициализация (setup)

```cpp
void setup() {
    Serial.begin(115200);

    // Инициализация дисплея и LVGL
    display_init();

    // Инициализация энкодера
    encoder_init();

    // Инициализация UI
    ui_init();

    // Установка группы для энкодера
    encoder_set_group(groups.encoder_group_screen_main);
}
```

### Главный цикл (loop)

```cpp
void loop() {
    // Обновление дисплея
    display_update();

    // Обработка таймеров LVGL
    // Энкодер работает через прерывания!
    lv_timer_handler();

    vTaskDelay(5);
}
```

**Важно:** `encoder_tick()` больше не нужен в `loop()`!

### Настройка чувствительности

```cpp
// Увеличить отклик (умножить каждый шаг на 2)
encoder_set_sensitivity(2);

// Уменьшить отклик (делитель, используйте дробь через инверсию логики)
encoder_set_sensitivity(1);
```

### Переключение групп при смене экрана

```cpp
extern "C" void action_encoder_screen_setup(lv_event_t *e) {
    encoder_set_group(groups.encoder_group_screen_setup);
}
```

## 🔍 Отладка

### Проверка работы ISR

1. **Раскомментируйте логи в encoder_isr()**:

```cpp
static void encoder_isr() {
    encoder.tick();
    Serial.println("ISR triggered"); // Включить для отладки
    // ...
}
```

2. **Следите за Serial Monitor** при вращении энкодера

### Проверка дифференциала

Функция `encoder_get_diff()` позволяет читать текущее накопленное значение:

```cpp
void loop() {
    int32_t diff = encoder_get_diff();
    if (diff != 0) {
        Serial.print("Accumulated diff: ");
        Serial.println(diff);
    }
    // ...
}
```

### Типичные проблемы

#### Энкодер не реагирует

-   ✅ Проверьте подключение пинов
-   ✅ Убедитесь, что прерывания настроены (см. `encoder_init()`)
-   ✅ Проверьте, что пины поддерживают прерывания

#### Пропуски при быстром вращении

-   ✅ Проверьте LatchMode: `FOUR3` (4 шага на клик)
-   ✅ Увеличьте приоритет прерываний (ESP-IDF)

#### Ложные срабатывания кнопки

-   ✅ Увеличьте `DEBOUNCE_DELAY` (50 → 100 мс)
-   ✅ Проверьте качество контактов

## 📚 API Reference

### Функции инициализации

#### `void encoder_init()`

Инициализирует энкодер и регистрирует LVGL input device.

**Вызывается:** Один раз в `setup()`

**Эффект:**

-   Настраивает пины с pull-up резисторами
-   Создаёт LVGL input device типа `LV_INDEV_TYPE_ENCODER`
-   Регистрирует прерывания на пины A, B и SW

### Функции управления

#### `void encoder_set_group(lv_group_t *g)`

Устанавливает LVGL группу для энкодера.

**Параметры:**

-   `g` - указатель на группу LVGL

**Пример:**

```cpp
encoder_set_group(groups.encoder_group_screen_main);
```

#### `void encoder_set_sensitivity(uint16_t sensitivity)`

Устанавливает чувствительность энкодера (множитель).

**Параметры:**

-   `sensitivity` - множитель (1 = нормально, 2 = вдвое быстрее)

**Пример:**

```cpp
encoder_set_sensitivity(2); // Удвоить скорость
```

### Функции чтения

#### `int32_t encoder_get_value()`

Возвращает текущую абсолютную позицию энкодера.

**Возвращает:** Позиция с момента инициализации

**Пример:**

```cpp
int32_t pos = encoder_get_value();
Serial.println(pos); // Например: 42
```

#### `int32_t encoder_get_diff()`

Возвращает текущий накопленный дифференциал (для отладки).

**Возвращает:** Дифференциал, который будет передан в LVGL при следующем опросе

**Пример:**

```cpp
int32_t diff = encoder_get_diff();
if (diff != 0) {
    Serial.print("Pending diff: ");
    Serial.println(diff);
}
```

#### `lv_indev_t *encoder_get_indev()`

Возвращает указатель на LVGL input device энкодера.

**Возвращает:** Указатель на `lv_indev_t`

**Пример:**

```cpp
lv_indev_t *indev = encoder_get_indev();
lv_group_t *group = lv_indev_get_group(indev);
```

## 🎓 Теоретические основы

### Почему InterruptRotator лучше?

#### 1. Модель опроса (Polling)

```cpp
void loop() {
    encoder.tick(); // Опрос состояния
    // ...
    delay(10); // ⚠️ Возможны пропуски за 10 мс!
}
```

**Проблемы:**

-   Зависит от частоты вызова
-   Пропуски при высокой скорости вращения
-   Задержки реакции

#### 2. Модель прерываний (Interrupt)

```cpp
void encoder_isr() {
    encoder.tick();     // Обработка СРАЗУ
    encoder_diff++;     // Накопление
}

void encoder_read_cb() {
    int diff = encoder_diff; // Чтение накопленного
    encoder_diff = 0;        // Сброс
}
```

**Преимущества:**

-   Реакция на аппаратном уровне
-   Нулевые пропуски
-   Накопление дифференциала

### Гонки данных и критические секции

#### Проблема

```cpp
// ISR (прерывание)
void encoder_isr() {
    encoder_diff++;  // Модификация
}

// Main (основной код)
void encoder_read_cb() {
    int diff = encoder_diff; // Чтение
    encoder_diff = 0;        // Обнуление
}
```

**Гонка:** Что если ISR сработает между чтением и обнулением?

#### Решение: Критическая секция

```cpp
void encoder_read_cb() {
    portENTER_CRITICAL(&mux);  // ← Блокируем прерывания
    int diff = encoder_diff;
    encoder_diff = 0;
    portEXIT_CRITICAL(&mux);   // ← Разблокируем
}
```

**Эффект:** Операция атомарна, гонки исключены.

## 🔗 Связанные документы

-   [`ENCODER_BUTTON_GUIDE.md`](ENCODER_BUTTON_GUIDE.md) - Обработка событий кнопки
-   [`ENCODER_QUICK_START.md`](ENCODER_QUICK_START.md) - Быстрый старт
-   [`EEZ_FLOW_INTEGRATION.md`](EEZ_FLOW_INTEGRATION.md) - Интеграция с EEZ Studio
-   [RotaryEncoder Library](https://github.com/mathertel/RotaryEncoder) - Исходная библиотека

## 📄 Лицензия

Эта реализация базируется на библиотеке RotaryEncoder by Matthias Hertel.

---

**Версия:** 2.0 (InterruptRotator)  
**Дата:** 2025-01-04  
**Автор:** Kilo Code Assistant
