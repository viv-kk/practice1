#include "json_parser.h"
#include <cctype>

void JsonParser::skip_whitespace() {
    while (pos < json_str.length() && isspace(json_str[pos])) {
        pos++;
    }
}

String JsonParser::parse_string() {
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

double JsonParser::parse_number() {
    size_t start = pos;
    while (pos < json_str.length() && 
           (isdigit(json_str[pos]) || json_str[pos] == '.' || 
            json_str[pos] == '-' || json_str[pos] == '+')) {
        pos++;
    }
    String num_str = json_str.substr(start, pos - start);
    return num_str.to_double();
}

bool JsonParser::parse_boolean() {
    if (pos + 4 <= json_str.length() && json_str.substr(pos, 4) == "true") {
        pos += 4;
        return true;
    } else if (pos + 5 <= json_str.length() && json_str.substr(pos, 5) == "false") {
        pos += 5;
        return false;
    }
    return false;
}

Vector<String> JsonParser::parse_string_array() {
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

HashMap<String, String> JsonParser::parse_single_object() {
    HashMap<String, String> result;
    
    if (json_str[pos] != '{') return result;
    pos++;
    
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
        
        if (json_str[pos] == '"') {
            String value = parse_string();
            result.put(key, value);
        } else if (isdigit(json_str[pos]) || json_str[pos] == '-' || json_str[pos] == '+') {
            double num = parse_number();
            result.put(key, String::from_double(num));
        } else if (json_str[pos] == 't' || json_str[pos] == 'f') {
            bool b = parse_boolean();
            result.put(key, b ? "true" : "false");
        } else if (json_str[pos] == '[') {
            Vector<String> array_values = parse_string_array();
            String array_str = "[";
            for (size_t i = 0; i < array_values.size(); i++) {
                if (i > 0) array_str += ",";
                array_str += array_values[i];
            }
            array_str += "]";
            result.put(key, array_str);
        }
        
        skip_whitespace();
        if (json_str[pos] == ',') {
            pos++;
        } else if (json_str[pos] == '}') {
            pos++;
            break;
        }
    }
    return result;
}

HashMap<String, String> JsonParser::parse_object() {
    json_str = json_str;
    pos = 0;
    skip_whitespace();
    return parse_single_object();
}

Vector<HashMap<String, String>> JsonParser::parse_array(const String& json) {
    json_str = json;
    pos = 0;
    skip_whitespace();
    
    Vector<HashMap<String, String>> result;
    
    if (json_str[pos] != '[') return result;
    pos++;
    
    while (pos < json_str.length()) {
        skip_whitespace();
        if (json_str[pos] == ']') {
            pos++;
            break;
        }
        
        if (json_str[pos] == '{') {
            HashMap<String, String> obj = parse_single_object();
            result.push_back(obj);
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

HashMap<String, String> JsonParser::parse(const String& json) {
    json_str = json;
    pos = 0;
    skip_whitespace();
    return parse_single_object();
}
