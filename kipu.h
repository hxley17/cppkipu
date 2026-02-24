

#ifndef KIPU_H
#define KIPU_H

#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>



/*
 * Класс Kipu
 * - Предназначен для чтения текстовых файлов с важными данными
 * - Файлы должны иметь расширения .txt и .kpu
 * - В начале файла должен быть префикс !KIPU!
 */


class kipu_read {
public:
    kipu_read(std::string file_name);
    ~kipu_read();
    void show_content();
    std::string get_element(std::string name);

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
