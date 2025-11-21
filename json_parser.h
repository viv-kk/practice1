#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "hash_map.h"
#include "vector.h"

using namespace std;

class JsonParser {
private:
    String json_str;
    size_t pos;
    
    void skip_whitespace();
    String parse_string();
    double parse_number();
    bool parse_boolean();
    Vector<String> parse_string_array();
    HashMap<String, String> parse_single_object();

public:
    HashMap<String, String> parse_object();
    HashMap<String, String> parse(const String& json);
    Vector<HashMap<String, String>> parse_array(const String& json);
};

#endif
