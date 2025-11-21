#include "nosql_dbms.h"
#include <iostream>

int main(int argc, char* argv[]) {
    NoSQLDBMS dbms;
    String result = dbms.execute_command(argc, argv);
    cout << result.c_str() << endl;
    return 0;
}
