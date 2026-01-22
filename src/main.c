#include <stdio.h>
#include <string.h>
#include "types.h"
#include "database.h"
#include "crud.h"

int showMenu(void) {
    int choice;
    printf("\n=== Password Manager ===\n");
    printf("1. Create record\n");
    printf("2. Show record\n");
    printf("3. Update record\n");
    printf("4. Delete record\n");
    printf("5. Show all records\n");
    printf("6. Delete all records\n");
    printf("0. Exit\n");
    printf("Choice: ");
    scanf("%d", &choice);
    return choice;
}

void handleCreate(void) {
    PasswordEntity entity;

    printf("\n=== Create Record ===\n");
    printf("Enter service name: ");
    scanf("%s", entity.service);

    printf("Enter username: ");
    scanf("%s", entity.username);

    printf("Enter password: ");
    scanf("%s", entity.password);

    createRecord(&entity);
}

void handleGet(void) {
    int id;
    printf("\n=== View Record ===\n");
    printf("Enter record ID: ");
    scanf("%d", &id);

    getRecord(id);
}

void handleUpdate(void) {
    int id;
    PasswordEntity entity;

    printf("\n=== Update Record ===\n");
    printf("Enter record ID: ");
    scanf("%d", &id);

    printf("Enter new service name: ");
    scanf("%s", entity.service);

    printf("Enter new username: ");
    scanf("%s", entity.username);

    printf("Enter new password: ");
    scanf("%s", entity.password);

    entity.id = id;
    updateRecord(id, &entity);
}

void handleDelete(void) {
    int id;
    printf("\n=== Delete Record ===\n");
    printf("Enter record ID: ");
    scanf("%d", &id);

    deleteRecord(id);
}

void handleGetAll(void) {
    printf("\n=== All Records ===\n");
    PasswordEntity *entities = dbGetAll();
    int count = dbGetCount();

    if (entities == NULL || count == 0) {
        printf("Database is empty\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", entities[i].id);
        printf("Service: %s\n", entities[i].service);
        printf("Username: %s\n", entities[i].username);
        printf("Password (hash): %s\n", entities[i].password);
        printf("-------------------\n");
    }
}

void handleDeleteAll(void) {
    char confirm;
    printf("\n=== Delete All Records ===\n");
    printf("Are you sure? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y') {
        deleteAllRecords();
    } else {
        printf("Cancelled\n");
    }
}

int main(void) {
    int choice;

    if (dbInit() != DB_OK) {
        printf("Database initialization error\n");
        return APP_ERROR;
    }

    do {
        choice = showMenu();

        switch (choice) {
        case 1:
            handleCreate();
            break;
        case 2:
            handleGet();
            break;
        case 3:
            handleUpdate();
            break;
        case 4:
            handleDelete();
            break;
        case 5:
            handleGetAll();
            break;
        case 6:
            handleDeleteAll();
            break;
        case 0:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice\n");
            break;
        }
    } while (choice != 0);

    if (dbClose() != DB_OK) {
        printf("Error closing database\n");
        return APP_ERROR;
    }

    return APP_OK;
}