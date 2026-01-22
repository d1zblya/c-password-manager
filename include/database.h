#ifndef DATABASE_H
#define DATABASE_H

#include "types.h"

// Инициализация и завершение работы с БД
int dbInit(void);
int dbClose(void);

// Операции с базой данных
int dbAdd(PasswordEntity *entity);
PasswordEntity *dbGet(int id);
PasswordEntity *dbGetAll(void);
int dbGetCount(void);
PasswordEntity *dbUpdate(int id, const PasswordEntity *entity);
int dbDelete(int id);
int dbDeleteAll(void);

#endif // DATABASE_H
