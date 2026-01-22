#ifndef TYPES_H
#define TYPES_H

// Ограничения для строк
#define MAX_SERVICE_LEN  50
#define MAX_USERNAME_LEN 50
#define MAX_PASSWORD_LEN 100

// Ограниченяи для буфера
#define MAX_BUFFER_LEN 1024

#define INITIAL_CAPACITY 10

// Количество успешных считываний (нужно для обработки строк базы данных)
#define SUCCESSFUL_READ_COUNT 4

// Название базы данных
#define DATABASE "database.txt"

// Основная структура для хранения сущностей
typedef struct {
    int id;
    char service[MAX_SERVICE_LEN];
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
} PasswordEntity;

// Enum для ошибок базы данных
typedef enum {
    DB_OK = 0,
    DB_ERROR_OPEN = -1,
    DB_ERROR_READ = -2,
    DB_ERROR_WRITE = -3,
    DB_ERROR_INCORRECT_ID = -4,
    DB_ERROR_NOT_FOUND = -5,
} DbStatus;

// Enum для ошибок приложения
typedef enum {
    APP_OK = 0,
    APP_ERROR = -1,
} AppStatus;

#endif // TYPES_H
