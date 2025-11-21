#include "document.h"
#include "json_parser.h"

Document::Document() {
    static int counter = 0;
    id = "doc_" + String::from_int(counter++);
}

Document::Document(const String& json_str) {
    static int counter = 0;
    id = "doc_" + String::from_int(counter++);
    JsonParser parser;
    data = parser.parse(json_str);
}

Document::Document(const HashMap<String, String>& data_map, const String& doc_id) {
    if (doc_id.empty()) {
        static int counter = 0;
        id = "doc_" + String::from_int(counter++);
    } else {
        id = doc_id;
    }
    data = data_map;
}

String Document::get_id() const {
    return id;
}

void Document::set_data(const HashMap<String, String>& new_data) {
    data = new_data;
}

HashMap<String, String> Document::get_data() const {
    return data;
}

String Document::to_json() const {
    String json = "{";
    auto items = data.items();
    bool first = true;
    
    if (!first) json += ",";//1-id
    json += "\"_id\":\"" + id + "\"";
    first = false;
    
    for (size_t i = 0; i < items.size(); i++) {//остальные поля
        if (items[i].first != "_id") {
            if (!first) {
                json += ",";
            }
            json += "\"" + items[i].first + "\":\"" + items[i].second + "\"";
            first = false;
        }
    }
    json += "}";
    return json;
}

bool Document::like_match(const String& value, const String& pattern) const {
    const char* value_str = value.c_str();
    const char* pattern_str = pattern.c_str();
    
    size_t v_pos = 0, p_pos = 0;
    size_t v_len = value.length(), p_len = pattern.length();
    
    while (p_pos < p_len && v_pos < v_len) {
        if (pattern_str[p_pos] == '%') {
            if (p_pos == p_len - 1) return true;//в конце всегда тру
            
            size_t next_p = p_pos + 1;
            while (next_p < p_len && pattern_str[next_p] == '%') next_p++;//если повторяются
            if (next_p >= p_len) return true;
            //след символ после процента в стр значения
            while (v_pos < v_len && value_str[v_pos] != pattern_str[next_p]) {
                v_pos++;
            }
            if (v_pos >= v_len) return false;
            
            p_pos = next_p;
        }
        else if (pattern_str[p_pos] == '_') {
            v_pos++;
            p_pos++;
        }
        else if (pattern_str[p_pos] == value_str[v_pos]) {//совпадение
            v_pos++;
            p_pos++;
        }
        else {
            return false;
        }
    }
    
    return (v_pos == v_len && p_pos == p_len) || 
           (p_pos == p_len - 1 && pattern_str[p_pos] == '%');
}

bool Document::compare_values(const String& actual, const String& expected, ConditionType op) const {
    switch (op) {
        case ConditionType::EQUAL://равенство строк
            return actual == expected;
        
        case ConditionType::GREATER_THAN://больше
            try {
                double a = actual.to_double();
                double b = expected.to_double();
                return a > b;
            } catch (...) {
                return actual > expected;
            }
        
        case ConditionType::LESS_THAN://меньше
            try {
                double a = actual.to_double();
                double b = expected.to_double();
                return a < b;
            } catch (...) {
                return actual < expected;
            }
        
        case ConditionType::LIKE:
            return like_match(actual, expected);
        
        default:
            return false;
    }
}

bool Document::evaluate_condition(const QueryCondition& condition, const HashMap<String, String>& doc_data) const {
    switch (condition.type) {
        case ConditionType::EQUAL:
        case ConditionType::GREATER_THAN:
        case ConditionType::LESS_THAN:
        case ConditionType::LIKE: {
            String actual_value;
            if (!doc_data.get(condition.field, actual_value)) {
                return false;
            }
            return compare_values(actual_value, condition.value, condition.type);
        }
        
        case ConditionType::IN: {
            String actual_value;
            if (!doc_data.get(condition.field, actual_value)) {
                return false;
            }
            for (size_t i = 0; i < condition.in_values.size(); i++) {
                if (actual_value == condition.in_values[i]) {
                    return true;//совпало
                }
            }
            return false;//не нашли
        }
        
        case ConditionType::AND: {
            for (size_t i = 0; i < condition.sub_conditions.size(); i++) {
                if (!evaluate_condition(condition.sub_conditions[i], doc_data)) {
                    return false;
                }
            }
            return true;
        }
        
        case ConditionType::OR: {
            for (size_t i = 0; i < condition.sub_conditions.size(); i++) {
                if (evaluate_condition(condition.sub_conditions[i], doc_data)) {
                    return true;
                }
            }
            return false;
        }
        
        default:
            return false;
    }
}

bool Document::matches_condition(const QueryCondition& condition) const {
    return evaluate_condition(condition, data);
}
