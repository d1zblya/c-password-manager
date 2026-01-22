#ifndef CRUD_H
#define CRUD_H

#include "types.h"

void createRecord(PasswordEntity* entity);
PasswordEntity* getRecord(int id);
void updateRecord(int id, const PasswordEntity* entity);
void deleteRecord(int id);
void deleteAllRecords(void);

#endif // CRUD_H
