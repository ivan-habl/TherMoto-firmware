# 🎯 Простое руководство: Кнопка энкодера в EEZ Studio

## ❌ Проблема на вашем скриншоте

В SwitchCase написано:

```
#1 g_encoder_event_type = ENCODER_EVENT_CLICK
```

Должно быть ЧИСЛО:

```
#1 g_encoder_event_type = 1
```

---

## ✅ Правильная настройка (3 шага)

### Шаг 1: Свойства кнопки "Настройки"

```
Properties → FLAGS:
  Clickable: ✅

Properties → EVENTS:
  Event: CLICKED
  Handler type: Flow
```

---

### Шаг 2: Flow для кнопки

```
Кнопка CLICKED →
  [get_encoder_event_type] →
    [SwitchCase]:
      variable: g_encoder_event_type
      #1 value: 1    ← ЦИФРА, не ENCODER_EVENT_CLICK!
      #2 value: 2    ← ЦИФРА, не ENCODER_EVENT_HOLD!
```

---

### Шаг 3: Настройка SwitchCase

#### Откройте Properties для блока SwitchCase:

**Variable:**

```
g_encoder_event_type
```

**Cases (добавьте два):**

**Case #1:**

```
value: 1
description: Quick Click
```

→ Подключите действие для быстрого клика

**Case #2:**

```
value: 2
description: Long Hold
```

→ Подключите действие для долгого нажатия

---

## 📊 Таблица значений

| Значение | Что это        | Когда срабатывает |
| -------- | -------------- | ----------------- |
| `1`      | Быстрый клик   | < 100 мс          |
| `2`      | Долгое нажатие | > 600 мс          |

---

## 🎯 Пример: Кнопка "Настройки"

### Что должно происходить:

-   **Быстрый клик** → открыть экран настроек
-   **Долгое нажатие** → вернуться на главный экран

### Flow:

```
Button "Настройки" CLICKED
  ↓
[get_encoder_event_type]
  ↓
[SwitchCase] (g_encoder_event_type)
  ├─ case 1 → [Change Screen] → Setup
  └─ case 2 → [Change Screen] → Main
```

### Настройки SwitchCase:

```
Variable: g_encoder_event_type

Case 1:
  value: 1
  → подключите Change Screen (Setup)

Case 2:
  value: 2
  → подключите Change Screen (Main)
```

---

## ✅ Проверка

После компиляции и загрузки, нажмите кнопку энкодера на "Настройки".

В Serial Monitor должно быть:

```
📌 Global Callback: CLICK
🎯 Flow: get_encoder_event_type = 1
```

Если видите обе строки - всё работает! 🎉

---

## 🐛 Если не работает

### Проблема 1: Кнопка не реагирует

✅ Проверьте: `Clickable = true` в Properties

### Проблема 2: Видите только "Global Callback"

✅ Проверьте: Event CLICKED настроен на Flow

### Проблема 3: Неправильное действие

✅ Проверьте: в SwitchCase используются цифры 1 и 2, а не названия

---

## 💡 Главное правило

**В SwitchCase всегда используйте ЦИФРЫ:**

-   `1` = быстрый клик
-   `2` = долгое нажатие

**НЕ используйте названия** типа `ENCODER_EVENT_CLICK` - это не сработает!
