#ifndef COLLECTION_H
#define COLLECTION_H

#include "document.h"
#include "hash_map.h"
#include "query_condition.h"
#include <fstream>
using namespace std;

class Collection {
private:
    String name;
    HashMap<String, Document> documents;
    
    String get_filename() const;

public:
    Collection(const String& collection_name);
    Collection(const Collection& other) = default; 
    Collection& operator=(const Collection& other) = default; 
    Collection(Collection&& other) noexcept = default; 
    Collection& operator=(Collection&& other) noexcept = default;
    bool load_from_disk();
    bool save_to_disk();
    String insert(const String& json_data);
    Vector<Document> find(const QueryCondition& condition);
    String remove(const QueryCondition& condition);
    size_t size() const;
};

#endif
