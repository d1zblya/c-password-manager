#include <stdio.h>
#include <string.h>
#include "crud.h"
#include "database.h"
#include "utils.h"

void createRecord(PasswordEntity* entity) {
    if (entity == NULL) {
        printf("Error: empty entity\n");
        return;
    }

    if (!isValidEntity((PasswordEntity*)entity)) {
        printf("Error: incorrect data\n");
        return;
    }

    // Хешируем пароль перед сохранением
    char hashedPassword[MAX_PASSWORD_LEN];
    hashPassword(entity->password, hashedPassword);
    strncpy(entity->password, hashedPassword, MAX_PASSWORD_LEN - 1);
    entity->password[MAX_PASSWORD_LEN - 1] = '\0';

    int result = dbAdd(entity);
    if (result == DB_OK) {
        printf("Record created successfully with ID: %d\n", entity->id);
        printf("Password is saved in hashed form: %s\n", entity->password);
    } else {
        printf("Error when creating an record\n");
    }
}

PasswordEntity* getRecord(int id) {
    if (id <= 0) {
        printf("Error: incorrect ID\n");
        return NULL;
    }

    PasswordEntity *entity = dbGet(id);
    if (entity == NULL) {
        printf("Record with ID %d not found\n", id);
        return NULL;
    }

    printf("\n=== Record ID: %d ===\n", entity->id);
    printf("Service: %s\n", entity->service);
    printf("Login: %s\n", entity->username);
    printf("Password (hash): %s\n", entity->password);
    printf("=====================\n\n");

    return entity;
}

void updateRecord(int id, const PasswordEntity* entity) {
    if (id <= 0) {
        printf("Error: incorrect ID\n");
        return;
    }

    if (entity == NULL) {
        printf("Error: empty entity\n");
        return;
    }

    if (!isValidEntity((PasswordEntity*)entity)) {
        printf("Error: incorrect data\n");
        return;
    }

    // Создаем копию для хеширования пароля
    PasswordEntity updatedEntity;
    updatedEntity.id = entity->id;
    strncpy(updatedEntity.service, entity->service, MAX_SERVICE_LEN - 1);
    updatedEntity.service[MAX_SERVICE_LEN - 1] = '\0';
    strncpy(updatedEntity.username, entity->username, MAX_USERNAME_LEN - 1);
    updatedEntity.username[MAX_USERNAME_LEN - 1] = '\0';

    // Хешируем новый пароль
    char hashedPassword[MAX_PASSWORD_LEN];
    hashPassword(entity->password, hashedPassword);
    strncpy(updatedEntity.password, hashedPassword, MAX_PASSWORD_LEN - 1);
    updatedEntity.password[MAX_PASSWORD_LEN - 1] = '\0';

    PasswordEntity *result = dbUpdate(id, &updatedEntity);
    if (result != NULL) {
        printf("Record with ID %d has been successfully updated\n", id);
        printf("New password is saved in hashed form.: %s\n", updatedEntity.password);
    } else {
        printf("Error when updating record with ID %d\n", id);
    }
}

void deleteRecord(int id) {
    if (id <= 0) {
        printf("Error: incorrect ID\n");
        return;
    }

    int result = dbDelete(id);
    if (result == DB_OK) {
        printf("Record with ID %d successfully deleted\n", id);
    } else if (result == DB_ERROR_NOT_FOUND) {
        printf("Record with ID %d not found\n", id);
    } else {
        printf("Error when deleting an record\n");
    }
}

void deleteAllRecords(void) {
    int result = dbDeleteAll();
    if (result == DB_OK) {
        printf("All records have been successfully deleted\n");
    } else {
        printf("Error when deleting all records\n");
    }
}