#include "nosql_dbms.h"
#include "json_parser.h"
#include <iostream>

NoSQLDBMS::NoSQLDBMS() : current_db(nullptr) {}

NoSQLDBMS::~NoSQLDBMS() {
    delete current_db;
}

String NoSQLDBMS::execute_command(int argc, char* argv[]) {
    if (argc < 3) {
        return "Error: Invalid number of arguments. Usage: ./no_sqL_dbms <database> <command> <data>";
    }
    
    String database_name = argv[1];
    String command = argv[2];
    
    if (current_db == nullptr || current_db->get_name() != database_name) {//переключение бд
        delete current_db;
        current_db = new Database(database_name);
    }
    
    if (command == "insert") {
        if (argc < 4) return "Error: Missing JSON data for insert";
        Collection& coll = current_db->get_collection("default");
        return coll.insert(argv[3]);
    }
    else if (command == "find") {
        if (argc < 4) return "Error: Missing condition for find";
        Collection& coll = current_db->get_collection("default");
        ConditionParser parser;
        QueryCondition condition = parser.parse(argv[3]);
        Vector<Document> results = coll.find(condition);
        
        String response = "Found " + String::from_int(results.size()) + " document(s):\n";
        for (size_t i = 0; i < results.size(); i++) {
            response += results[i].to_json() + "\n";
        }
        return response;
    }
    else if (command == "delete") {
        if (argc < 4) return "Error: Missing condition for delete";
        Collection& coll = current_db->get_collection("default");
        ConditionParser parser;
        QueryCondition condition = parser.parse(argv[3]);
        return coll.remove(condition);
    }
    else {
        return "Error: Unknown command '" + command + "'";
    }
}
