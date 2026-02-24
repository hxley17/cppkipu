


#include "kipu.h"

#include <algorithm>
#include <iostream>
#include <fstream>
#include <ranges>
#include <vector>
#include <sstream>
#include <unordered_map>



/// <!!> - Этот символ означает, что это часть кода стоит изучить и понять как он работает для повторной работы с ним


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
std::string kipu_read::get_element(std::string name) {


    if (!values.empty()) {

        /// <!!> Правильный вывод значения
        /// unordered_map является хэш-таблицей который не имеет упорядоченные элементы
        /// .find() метод для нахождения ключа, если ключа нет, то возвращает unordered_map.end()
        /// .end()  метод который указывает элемент после последнего элемента таблицы, проще говоря элемент "не найдено"

        // Создаем переменную it который ищет по ключу name и возвращает значение
        auto it = values.find(name);

        // Если ключ не существует, то выводит ошибку
        if (it == values.end()) {
            throw "Element not found";
        }
        return it->second;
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




