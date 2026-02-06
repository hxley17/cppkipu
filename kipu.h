//
// Created by Адам on 22.01.2026.
//

#ifndef KIPU_H
#define KIPU_H

#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>

class kipu_read {
public:
    kipu_read(std::string file_name);
    ~kipu_read();
    void show_content();
    std::string set(std::string name);

    std::string type_value(const std::string name);

private:
    void check_filename();
    void parse_file();

private:
    std::string file_name;
    std::ifstream in;
    std::vector<std::string> strs;

    std::unordered_map<std::string, std::string> values;
};

#endif //KIPU_H
