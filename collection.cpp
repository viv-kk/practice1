#include "collection.h"
#include "json_parser.h"
#include <fstream>
#include <cstdio>

Collection::Collection(const String& collection_name) : name(collection_name) {
    load_from_disk();
}

bool Collection::load_from_disk() {
    String filename = get_filename();
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        return true;
    }
    
    String json_content;
    char buffer[4096];
    while (file.read(buffer, sizeof(buffer))) {
        json_content += String(buffer, file.gcount());
    }
    if (file.gcount() > 0) {
        json_content += String(buffer, file.gcount());
    }
    file.close();
    
    if (json_content.empty()) {
        return true;
    }
    
    //парсинг массива доков
    JsonParser parser;
    Vector<HashMap<String, String>> documents_array = parser.parse_array(json_content);

    documents.clear();
    
    for (size_t i = 0; i < documents_array.size(); i++) {//загрузка доков из массива
        HashMap<String, String> doc_data = documents_array[i];
        String doc_id;
        
        if (!doc_data.get("_id", doc_id)) {
            static int counter = 0;
            doc_id = "doc_" + String::from_int(counter++);
        }
        
        Document doc(doc_data, doc_id);//создаем документ объекты в хэш мап
        documents.put(doc_id, doc);
    }
    
    return true;
}

bool Collection::save_to_disk() {
    String filename = get_filename();
    std::ofstream file(filename.c_str());
    if (!file.is_open()) {
        return false;
    }
    
    file << "[" << std::endl;
    auto items = documents.items();
    bool first = true;
    
    for (size_t i = 0; i < items.size(); i++) {
        if (!first) {
            file << "," << std::endl;
        }
        String json_str = items[i].second.to_json();
        file << " " << json_str.c_str();
        first = false;
    }
    file << "]" << std::endl;
    file.close();
    return true;
}

String Collection::get_filename() const {
    return name + ".json";
}

String Collection::insert(const String& json_data) {
    JsonParser parser;
    HashMap<String, String> new_doc_data = parser.parse(json_data);

    static int counter = 0;
    String doc_id = "doc_" + String::from_int(static_cast<int>(std::time(nullptr))) + 
                   "_" + String::from_int(std::rand() % 10000) + "_" + String::from_int(counter++);

    new_doc_data.put("_id", doc_id);
    
    Document new_doc(new_doc_data, doc_id);
    documents.put(doc_id, new_doc);
    
    if (save_to_disk()) {
        return String("Document inserted successfully.");
    } else {
        return String("Error: Failed to save document to disk.");
    }
}

Vector<Document> Collection::find(const QueryCondition& condition) {
    Vector<Document> results;
    auto items = documents.items();//все доки коллекции
    
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].second.matches_condition(condition)) {
            results.push_back(items[i].second);//добавляем подходящие доки
        }
    }
    return results;
}

String Collection::remove(const QueryCondition& condition) {
    Vector<Document> to_remove = find(condition);// находим что удалить
    size_t count = to_remove.size();
    
    for (size_t i = 0; i < to_remove.size(); i++) {
        documents.remove(to_remove[i].get_id());//удаляем из памяти
    }
    
    if (count > 0) {
        if (save_to_disk()) {
            return String::from_int(count) + String(" document(s) deleted successfully.");
        } else {
            return String("Error: Failed to save changes to disk.");
        }
    } else {
        return "No documents found matching the condition.";
    }
}

size_t Collection::size() const {
    return documents.size();
}
