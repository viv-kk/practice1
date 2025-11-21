#ifndef NOSQL_DBMS_H
#define NOSQL_DBMS_H

#include "database.h"
#include "query_condition.h"
using namespace std;

class NoSQLDBMS {
private:
    Database* current_db;

public:
    NoSQLDBMS();
    ~NoSQLDBMS();
    String execute_command(int argc, char* argv[]);
};

#endif
