#ifndef DATABASE_H
#define DATABASE_H

#include "collection.h"
#include "hash_map.h"
#include <filesystem>
using namespace std;

class Database {
private:
    String name;
    HashMap<String, Collection*> collections;
    
    void ensure_directory();

public:
    Database(const String& db_name);
    ~Database();
    Collection& get_collection(const String& collection_name);
    String get_name() const { return name; }
};

#endif
