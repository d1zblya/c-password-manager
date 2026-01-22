#include <stdio.h>
#include <limits.h>
#include "types.h"


int isValidService(const char *service) {
    if (service == NULL) {
        return 0;
    }
    int len = 0;
    while (service[len] != '\0' && len < MAX_SERVICE_LEN) {
        len++;
    }
    return len > 0 && len < MAX_SERVICE_LEN;
}

int isValidUsername(const char *username) {
    if (username == NULL) {
        return 0;
    }
    int len = 0;
    while (username[len] != '\0' && len < MAX_USERNAME_LEN) {
        len++;
    }
    return len > 0 && len < MAX_USERNAME_LEN;
}

int isValidPassword(const char *password) {
    if (password == NULL) {
        return 0;
    }
    int len = 0;
    while (password[len] != '\0' && len < MAX_PASSWORD_LEN) {
        len++;
    }
    return len > 0 && len < MAX_PASSWORD_LEN;
}

int isValidEntity(PasswordEntity *entity) {
    if (entity == NULL) {
        return 0;
    }
    return isValidService(entity->service) &&
           isValidUsername(entity->username) &&
           isValidPassword(entity->password);
}

int maxNumber(int *array, int count) {
    if (array == NULL || count < 0) {
        fprintf(stderr, "Error in finding the maximum number");
    } else if (count == 0) {
        return 0;
    }
    int max = INT_MIN;
    for (int i = 0; i < count; i ++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

void hashPassword(const char *password, char *hashedOutput) {
    if (password == NULL || hashedOutput == NULL) {
        return;
    }

    // Простой алгоритм хеширования djb2
    unsigned long hash = 5381;
    int c;
    int i = 0;

    while ((c = password[i++]) != '\0') {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }

    // Конвертируем хеш в шестнадцатеричную строку
    sprintf(hashedOutput, "%016lx", hash);
}
