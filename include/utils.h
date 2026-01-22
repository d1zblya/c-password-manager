#ifndef UTILS_H
#define UTILS_H

#include "types.h"

// ID management
int generateNewId(void);
int getLastId(void);

// Validation
int isValidPassword(const char *password);
int isValidService(const char *service);
int isValidUsername(const char *username);
int isValidEntity(PasswordEntity *entity);

// Password hashing
void hashPassword(const char *password, char *hashedOutput);

// String utilities
void trimWhitespace(char *str);
void secureEraseString(char *str);

// Math utilities
int maxNumber(int *array, int count);

#endif // UTILS_H
