#ifndef QUERY_CONDITION_H
#define QUERY_CONDITION_H

#include "vector.h"
#include "hash_map.h"
using namespace std;

enum class ConditionType {
    EQUAL,
    GREATER_THAN,
    LESS_THAN,
    LIKE,
    IN,
    AND,
    OR
};

struct QueryCondition {
    ConditionType type;
    String field;
    String value;
    Vector<String> in_values;
    Vector<QueryCondition> sub_conditions;
    QueryCondition();
    
    QueryCondition(ConditionType t, const String& f = "", const String& v = "");
    QueryCondition(const QueryCondition& other);
    QueryCondition& operator=(const QueryCondition& other);
    QueryCondition(QueryCondition&& other) noexcept;
    QueryCondition& operator=(QueryCondition&& other) noexc
ept;
    
    ~QueryCondition() = default;    
};

class ConditionParser {
private:
    String json_str;
    size_t pos;
   
    void skip_whitespace();
    String parse_string();
    double parse_number();
    bool parse_boolean();
    Vector<String> parse_array();
    QueryCondition parse_condition_object();
    
public:
    QueryCondition parse(const String& json);
};

#endif
