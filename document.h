#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "hash_map.h"
#include "query_condition.h"
#include "string.h"
#include <ctime>
#include <cstdlib>
using namespace std;

class Document {
private:
    HashMap<String, String> data;
    String id;

    bool evaluate_condition(const QueryCondition& condition, const HashMap<String, String>& doc_data) const;
    bool compare_values(const String& actual, const String& expected, ConditionType op) const;
    bool like_match(const String& value, const String& pattern) const;

public:
    Document();
    Document(const String& json_str);
    Document(const HashMap<String, String>& data_map, const String& doc_id = "");
    Document(const Document& other) = default;
    Document& operator=(const Document& other) = default;
    Document(Document&& other) noexcept = default;
    Document& operator=(Document&& other) noexcept = default;
    String get_id() const;
    void set_data(const HashMap<String, String>& new_data);
    HashMap<String, String> get_data() const;
    String to_json() const;
    bool matches_condition(const QueryCondition& condition) const;
};

#endif
