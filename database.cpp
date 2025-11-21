#include "database.h"
#include <sys/stat.h>
#include <sys/types.h>

Database::Database(const String& db_name) : name(db_name) {
    ensure_directory();
}

Database::~Database() {
    auto items = collections.items();
    for (size_t i = 0; i < items.size(); i++) {
        delete items[i].second;
    }
}

void Database::ensure_directory() {
    struct stat st;
    if (stat(name.c_str(), &st) != 0) {
#ifdef _WIN32
        _mkdir(name.c_str());
#else
        mkdir(name.c_str(), 0755);
#endif
    }
}

Collection& Database::get_collection(const String& collection_name) {
    Collection* coll = nullptr;
    if (collections.get(collection_name, coll)) {
        return *coll;
    } else {
        //cоздаем новую коллекцию
        String full_path = name + "/" + collection_name;
        Collection* new_collection = new Collection(full_path);
        collections.put(collection_name, new_collection);
        return *new_collection;
    }
}

