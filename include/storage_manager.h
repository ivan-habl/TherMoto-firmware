#pragma once
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Инициализация файловой системы
void storage_init();

// Загрузка настроек из файла в переменные UI
void storage_load();

// Сохранение текущих переменных UI в файл
void storage_save();

// Периодическая проверка изменений и автосохранение
void storage_tick();

#ifdef __cplusplus
}
#endif
