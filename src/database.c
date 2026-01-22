#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "types.h"

// static -> для работы только в этом файле
static PasswordEntity *entities = NULL;
static int entitiesCount = 0;
static int entitiesCapacity = 0;

static int ensureCapacity(void) {
    if (entitiesCount >= entitiesCapacity) {
        int newCapacity = entitiesCapacity == 0 ? INITIAL_CAPACITY : entitiesCapacity * 2;
        // Проверка указателя через временный указатель
        PasswordEntity *tmp = realloc(entities, newCapacity * sizeof(PasswordEntity));
        if (tmp == NULL) {
            fprintf(stderr, "Error loading data from the database\n");
            return DB_ERROR_READ;
        }
        // Указатель проверен, можно использовать
        entities = tmp;
        entitiesCapacity = newCapacity;
    }
    return DB_OK;
}

static int dbGenerateNewId(void) {
    // Если нет сущностей, то возвращаем первый айди
    if (entitiesCount == 0) {
        return 1;
    }
    
    int maxId = entities[0].id;
    for (int i = 1; i < entitiesCount; i++) {
        if (entities[i].id > maxId) {
            maxId = entities[i].id;
        }
    }
    // Возвращаем следующий доступный айди
    return maxId + 1;
}

int dbInit(void) {
    // Открытие БД и проверка на ошибки
    FILE *file = fopen(DATABASE, "r");
    if (file == NULL) {
        fprintf(
            stderr,
            "Database opening error: %s\n",
            strerror(errno)
        );
        return DB_ERROR_OPEN;
    }
    
    // Буфер для считывания каждой строки из файла
    char line[MAX_BUFFER_LEN];
    // Цикл для загрузки всех записей из БД
    while (fgets(line, sizeof(line), file) != NULL) {
        // Расширяем массив, если нужно
        if (ensureCapacity() != DB_OK) {
            free(entities);
            fclose(file);
            entitiesCount = 0;
            entitiesCapacity = 0;
            return DB_ERROR_READ;
        }
        // Форматированное считывание со строки (буфера)
        int result = sscanf(
            line,
            "%d %49s %49s %99s", // указано, сколько макксимум текста считается
            &entities[entitiesCount].id,
            entities[entitiesCount].service,
            entities[entitiesCount].username,
            entities[entitiesCount].password
        );
        // Проверка на количество успешных считываний
        if (result != SUCCESSFUL_READ_COUNT) {
            fprintf(
                stderr,
                "Error reading a string from the database (invalid format): %s\n",
                strerror(errno)
            );
            // Пропускаем строку, если не удалось считать
            continue;
        }
        // Увеличиваем количество сущностей
        entitiesCount++;
    }
    // Закрываем файл
    fclose(file);

    return DB_OK;
}

int dbClose(void) {
    // Открытие БД и проверка на ошибки
    FILE *file = fopen(DATABASE, "w");
    if (file == NULL) {
        fprintf(
            stderr,
            "Database opening error: %s\n",
            strerror(errno)
        );
        return DB_ERROR_OPEN;
    }
    // Проход по массиву объектов и сохранение их в БД (в самом конце скрипта, когда пользователь выходит из главного меню)
    for (int i = 0; i < entitiesCount; i++) {
        int result = fprintf(
            file,
            "%d %s %s %s\n",
            entities[i].id,
            entities[i].service,
            entities[i].username,
            entities[i].password
        );
        // Проверка, что fprintf не выдал ошибку
        if (result < 0) {
            fprintf(stderr, "Error writing to database\n");
            fclose(file);
            return DB_ERROR_WRITE;
        }
    }
    // Закрываем файл и освобождаем память
    fclose(file);
    free(entities);
    entities = NULL;
    entitiesCount = 0;
    entitiesCapacity = 0;

    return DB_OK;
}

// *entity - указатель на сущность (изменяем ID)
int dbAdd(PasswordEntity *entity) {
    // Проверка на емкость массива
    if (ensureCapacity() != DB_OK) {
        return DB_ERROR_READ;
    }
    // Генерируем новый ID и присваиваем его
    int newId = dbGenerateNewId();
    entity->id = newId;
    entities[entitiesCount].id = newId;

    // Присваивание значений и добавление ноль терминатора
    strncpy(entities[entitiesCount].service, entity->service, MAX_SERVICE_LEN - 1);
    entities[entitiesCount].service[MAX_SERVICE_LEN - 1] = '\0';

    strncpy(entities[entitiesCount].username, entity->username, MAX_USERNAME_LEN - 1);
    entities[entitiesCount].username[MAX_USERNAME_LEN - 1] = '\0';

    strncpy(entities[entitiesCount].password, entity->password, MAX_PASSWORD_LEN - 1);
    entities[entitiesCount].password[MAX_PASSWORD_LEN - 1] = '\0';

    entitiesCount++;
    return DB_OK;
}

// id - айди записи
PasswordEntity *dbGet(int id) {
    // Проверяю айди на валидность
    if (id <= 0) {
        fprintf(stderr, "Incorrect ID\n");
        return NULL;
    }
    // Поиск нужной сущности
    for (int i = 0; i < entitiesCount; i++) {
        if (entities[i].id == id) {
            return &entities[i];
        }
    }
    // Ошибка "Not found"
    return NULL;
}

PasswordEntity *dbGetAll(void) {
    return entities;
}

int dbGetCount(void) {
    return entitiesCount;
}

// id - айди записи, *entity - указатель на константу (нельзя изменить данные)
PasswordEntity *dbUpdate(int id, const PasswordEntity *entity) {
    // Поиск сущности
    PasswordEntity *toUpdate = dbGet(id);
    if (toUpdate == NULL) {
        fprintf(stderr, "Update error: entity not found\n");
        return NULL;
    }
    // Обновляю данные
    strncpy(toUpdate->service, entity->service, MAX_SERVICE_LEN - 1);
    toUpdate->service[MAX_SERVICE_LEN - 1] = '\0';

    strncpy(toUpdate->username, entity->username, MAX_USERNAME_LEN - 1);
    toUpdate->username[MAX_USERNAME_LEN - 1] = '\0';

    strncpy(toUpdate->password, entity->password, MAX_PASSWORD_LEN - 1);
    toUpdate->password[MAX_PASSWORD_LEN - 1] = '\0';

    return toUpdate;
}

// id - айди записи
int dbDelete(int id) {
    // Находим индекс элемента для удаления
    int indexToDelete = -1;
    for (int i = 0; i < entitiesCount; i++) {
        if (entities[i].id == id) {
            indexToDelete = i;
            break;
        }
    }
    
    // Ошибка, если не нашли
    if (indexToDelete == -1) {
        fprintf(stderr, "Delete error: entity with ID %d not found\n", id);
        return DB_ERROR_NOT_FOUND;
    }
    
    // Сдвигаем все элементы после удаляемого влево
    for (int i = indexToDelete; i < entitiesCount - 1; i++) {
        entities[i] = entities[i + 1];
    }
    
    // Уменьшаем счётчик
    entitiesCount--;
    
    return DB_OK;
}

int dbDeleteAll(void) {
    // Простая очистка всего
    free(entities);
    entities = NULL;
    entitiesCount = 0;
    entitiesCapacity = 0;
    return DB_OK;
}
