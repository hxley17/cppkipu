//
// Created by Адам on 22.01.2026.
//


#include "kipu.h"

#include <algorithm>
#include <iostream>
#include <fstream>
#include <ranges>
#include <vector>
#include <sstream>
#include <unordered_set>
#include <unordered_map>



///Ахахахах азазаза. А вот и проверка комментариия ахахахаха

// Конструктор открывающая файл
kipu_read::kipu_read(std::string file_name) {

    this->file_name = file_name;
    in.open(file_name);

    if (in.is_open()) {
        std::string line;

        while (std::getline(in, line)) {
            strs.push_back(line);
        }

        parse_file();
    }
}

// Деструктор класса
kipu_read::~kipu_read() {
    if (in.is_open()) {
        in.close();
    }
}

// Вывод содержимого файла
void kipu_read::show_content() {

    if (!strs.empty()) {

        std::cout << "=======[" << file_name << "]=======" << std::endl;
        for (std::string l : strs) {
            std::cout << l << std::endl;
        }
    }
    else {
        std::cout << "No content" << std::endl;
    }

}

// Обычный парсинг файла
void kipu_read::parse_file() {

    if (strs.empty()) return;

    if (strs[0] == "!KIPU!") {
        std::vector<std::string> contents;
        for (int i = 1; i < strs.size(); i++) {
            std::stringstream ss(strs[i]);
            std::string word;

            while (std::getline(ss, word, '=')) {
                contents.push_back(word);
            }
        }

        std::vector<std::string> key, value;

        for (int j = 0; j < contents.size(); j++) {

            std::string c = contents[j];

            //Удаление пробелов в начале и в конце
            c.erase(std::find_if(c.rbegin(), c.rend(), [](unsigned char ch) {
                return !std::isspace(ch);
            }).base(), c.end());

            c.erase(0, c.find_first_not_of(" \t"));


            if (j % 2 == 0) {
                key.push_back(c);
            }
            else {
                value.push_back(c);
            }
        }

        if (key.size() == value.size()) {
            for (int j = 0; j < key.size(); j++) {
                values.insert({key[j], value[j]});
            }
        }

        // Очистка трех векторов
        key.clear();
        value.clear();
    }


}

// Получение значение при вводе элемента
std::string kipu_read::set(std::string name) {

    if (!values.empty()) {
        return values[name];
    }

    return "Nan";

}

std::string kipu_read::type_value(const std::string name) {

    char quote = '\'';
    char d_quote = '"';

    std::string content = values[name];
    std::string result = "";

    // Выводит результат если данные являются строчным
    if (content[0] == d_quote && content[content.size() - 1] == d_quote || content[0] == quote && content.size() - 1 == quote) {
        result = "string";
    }

    // Обрабатывает строку, находя числовые символы
    bool digit_str = std::all_of(content.begin(), content.end(), [](unsigned char ch) {
        return std::isdigit(ch);
    });
    //Выводит результат если данные являются числовыми
    if (digit_str) {
        result = "integer";
    }

    if (content == "true" || content == "false") {
        result = "bool";
    }

    return result;
}




