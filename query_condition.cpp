#include "query_condition.h"
#include <cctype>

QueryCondition::QueryCondition()
    : type(ConditionType::EQUAL), field(""), value("") {
}

QueryCondition::QueryCondition(ConditionType t, const String& f, const String& v) 
    : type(t), field(f), value(v) {}


QueryCondition::QueryCondition(const QueryCondition& other)
    : type(other.type), field(other.field), value(other.value) {
   

    for (size_t i = 0; i < other.in_values.size(); i++) {
        in_values.push_back(other.in_values[i]);
    }
    

    for (size_t i = 0; i < other.sub_conditions.size(); i++) {
        sub_conditions.push_back(other.sub_conditions[i]);
    }
}


QueryCondition& QueryCondition::operator=(const QueryCondition& other) {
    if (this != &other) {
        type = other.type;
        field = other.field;
        value = other.value;
        

        in_values.clear();
        for (size_t i = 0; i < other.in_values.size(); i++) {
            in_values.push_back(other.in_values[i]);
        }
        
        sub_conditions.clear();
        for (size_t i = 0; i < other.sub_conditions.size(); i++) {
            sub_conditions.push_back(other.sub_conditions[i]);
        }
    }
    return *this;
}

QueryCondition::QueryCondition(QueryCondition&& other) noexcept
    : type(other.type), 
      field(std::move(other.field)), 
      value(std::move(other.value)),
      in_values(std::move(other.in_values)),
      sub_conditions(std::move(other.sub_conditions)) {
}

QueryCondition& QueryCondition::operator=(QueryCondition&& other) noexcept {
    if (this != &other) {
        type = other.type;
        field = std::move(other.field);
        value = std::move(other.value);
        in_values = std::move(other.in_values);
        sub_conditions = std::move(other.sub_conditions);
    }
    return *this;
}

void ConditionParser::skip_whitespace() {
    while (pos < json_str.length() && isspace(json_str[pos])) {
        pos++;
    }
}

String ConditionParser::parse_string() {
    if (json_str[pos] != '"') return "";
    pos++;
    
    String result;
    while (pos < json_str.length() && json_str[pos] != '"') {
        if (json_str[pos] == '\\') {
            pos++;
        }
        result += json_str[pos];
        pos++;
    }
    pos++;
    return result;
}

double ConditionParser::parse_number() {
    size_t start = pos;
    while (pos < json_str.length() && 
           (isdigit(json_str[pos]) || json_str[pos] == '.' || 
            json_str[pos] == '-' || json_str[pos] == '+')) {
        pos++;
    }
    String num_str = json_str.substr(start, pos - start);
    return num_str.to_double();
}

bool ConditionParser::parse_boolean() {
    if (pos + 4 <= json_str.length() && json_str.substr(pos, 4) == "true") {
        pos += 4;
        return true;
    } else if (pos + 5 <= json_str.length() && json_str.substr(pos, 5) == "false") {
        pos += 5;
        return false;
    }
    return false;
}

Vector<String> ConditionParser::parse_array() {
    Vector<String> result;
    
    if (json_str[pos] != '[') return result;
    pos++;
    
    while (pos < json_str.length()) {
        skip_whitespace();
        if (json_str[pos] == ']') {
            pos++;
            break;
        }
        
        if (json_str[pos] == '"') {
            result.push_back(parse_string());
        } else if (isdigit(json_str[pos]) || json_str[pos] == '-' || json_str[pos] == '+') {
            double num = parse_number();
            result.push_back(String::from_double(num));
        }
        
        skip_whitespace();
        if (json_str[pos] == ',') {
            pos++;
        } else if (json_str[pos] == ']') {
            pos++;
            break;
        }
    }
    return result;
}

QueryCondition ConditionParser::parse_condition_object() {
    skip_whitespace();
    
    if (json_str[pos] == '{') {
        pos++;
        skip_whitespace();
    }
    
    QueryCondition condition(ConditionType::AND);
    
    while (pos < json_str.length()) {
        skip_whitespace();
        if (json_str[pos] == '}') {
            pos++;
            break;
        }
        
        String key = parse_string();
        skip_whitespace();
        
        if (json_str[pos] != ':') break;
        pos++;
        skip_whitespace();
        
        if (key == "$or") {
            if (json_str[pos] == '[') {
                pos++;
                QueryCondition or_condition(ConditionType::OR);
                
                while (pos < json_str.length()) {
                    skip_whitespace();
                    if (json_str[pos] == ']') {
                        pos++;
                        break;
                    }
                    
                    or_condition.sub_conditions.push_back(parse_condition_object());
                    skip_whitespace();
                    
                    if (json_str[pos] == ',') {
                        pos++;
                    } else if (json_str[pos] == ']') {
                        pos++;
                        break;
                    }
                }
                condition.sub_conditions.push_back(or_condition);
            }
        }
        else if (key == "$and") {
            if (json_str[pos] == '[') {
                pos++;
                QueryCondition and_condition(ConditionType::AND);
                
                while (pos < json_str.length()) {
                    skip_whitespace();
                    if (json_str[pos] == ']') {
                        pos++;
                        break;
                    }
                    
                    and_condition.sub_conditions.push_back(parse_condition_object());
                    skip_whitespace();
                    
                    if (json_str[pos] == ',') {
                        pos++;
                    } else if (json_str[pos] == ']') {
                        pos++;
                        break;
                    }
                }
                condition.sub_conditions.push_back(and_condition);
            }
        }
        else {
            if (json_str[pos] == '{') {
                pos++;
                skip_whitespace();
                
                String operator_key = parse_string();
                skip_whitespace();
                
                if (json_str[pos] != ':') break;
                pos++;
                skip_whitespace();
                
                QueryCondition sub_condition(ConditionType::EQUAL, key, "");
                
                if (operator_key == "$eq") {
                    sub_condition.type = ConditionType::EQUAL;
                    if (json_str[pos] == '"') {
                        sub_condition.value = parse_string();
                    } else {
                        double num = parse_number();
                        sub_condition.value = String::from_double(num);
                    }
                }
                else if (operator_key == "$gt") {
                    sub_condition.type = ConditionType::GREATER_THAN;
                    if (json_str[pos] == '"') {
                        sub_condition.value = parse_string();
                    } else {
                        double num = parse_number();
                        sub_condition.value = String::from_double(num);
                    }
                }
                else if (operator_key == "$lt") {
                    sub_condition.type = ConditionType::LESS_THAN;
                    if (json_str[pos] == '"') {
                        sub_condition.value = parse_string();
                    } else {
                        double num = parse_number();
                        sub_condition.value = String::from_double(num);
                    }
                }
                else if (operator_key == "$like") {
                    sub_condition.type = ConditionType::LIKE;
                    sub_condition.value = parse_string();
                }
                else if (operator_key == "$in") {
                    sub_condition.type = ConditionType::IN;
                    sub_condition.in_values = parse_array();
                }
                
                condition.sub_conditions.push_back(sub_condition);
                skip_whitespace();
                if (json_str[pos] == '}') pos++;
            } else {
                QueryCondition sub_condition(ConditionType::EQUAL, key, "");
                if (json_str[pos] == '"') {
                    sub_condition.value = parse_string();
                } else {
                    double num = parse_number();
                    sub_condition.value = String::from_double(num);
                }
                condition.sub_conditions.push_back(sub_condition);
            }
        }
        
        skip_whitespace();
        if (json_str[pos] == ',') {
            pos++;
        } else if (json_str[pos] == '}') {
            pos++;
            break;
        }
    }
    
    return condition;
}

QueryCondition ConditionParser::parse(const String& json) {
    json_str = json;
    pos = 0;
    skip_whitespace();
    return parse_condition_object();
}
