#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <unordered_map>
#include <stdexcept>
#include <algorithm>

const char comment = '#';
const char separation = '=';

std::string clearSpace(const std::string& s) {
    std::string obrez1, obrez2;
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos)
        return "";
    size_t sep = s.find(separation);
    if (sep == std::string::npos) {
        return s.substr(start, s.find_last_not_of(" \t\n\r") - start + 1);
    }
    obrez1 = s.substr(start, sep - start);
    size_t end = obrez1.find_last_not_of(" \t\n\r");
    obrez1 = obrez1.substr(0, end + 1);

    end = s.find_last_not_of(" \t\n\r");
    obrez2 = s.substr(sep + 1, end - sep);
    start = obrez2.find_first_not_of(" \t\n\r");
    
    if (start == std::string::npos) {
        obrez2 = "";
    }
    else {
        obrez2 = obrez2.substr(start, end - start + 1);
    }
    return obrez1 + '=' + obrez2;
}

std::vector<std::string> readFile() {
    std::string str, currentStr;
    std::cout << "Напишите название файла:\n";
    std::getline(std::cin, str);
    std::ifstream file(str);
    if (!file.is_open()) {
        throw std::runtime_error("Проблемы с открытием файла");
    }
    std::vector<std::string> strFile;
    while (std::getline(file, currentStr)) {
        currentStr = clearSpace(currentStr);
        strFile.push_back(currentStr);
    }
    if (file.bad()) {
        throw std::runtime_error("Проблемы с чтением из файла");
    }
    return strFile;
}

std::unordered_map<std::string, std::string> reviewStrFile(const std::vector<std::string>& strFile) {
    std::unordered_map<std::string, std::string> finallyStrResult;
    std::string key, value;
    bool sep, com;
    for (int i = 0; i < strFile.size(); ++i) {
        key = "";
        value = "";
        sep = false;
        com = false;
        for (auto k : strFile[i]) {
            if (!sep) {
                if (key.empty()) {
                    if (k == comment) {
                        com = true;
                        break;
                    }
                    if (k == '_' || (k >= 'A' && k <= 'Z') || (k >= 'a' && k <= 'z'))
                        key += k;
                    else {
                        std::string eror = "Строка " + std::to_string(i + 1) + " начинается с недопустимого символа";
                        throw std::runtime_error(eror);
                    }   
                }
                else {
                    if (k == separation) {
                        sep = true;
                        continue;
                    }
                    if (k == '_' || (k >= 'A' && k <= 'Z') || (k >= 'a' && k <= 'z') || (k >= '0' && k <= '9'))
                        key += k;
                    else {
                        std::string eror = "Ключ в строке " + std::to_string(i + 1) + " имеет недопустимый символ";
                        throw std::runtime_error(eror);
                    }
                }
            }
            else {
                value += k;
            }
        }
        if (com) {
            continue;
        }
        if (key.empty() && value.empty()) {
            continue;
        }
        if (!sep) {
            std::string eror = "В строке " + std::to_string(i + 1) + " существует только key и нет разделителя";
            throw std::runtime_error(eror);
        }
        if (value.empty()) {
            std::string eror = "В строке " + std::to_string(i + 1) + " value - пустое";
            throw std::runtime_error(eror);
        }
        if (!finallyStrResult[key].empty()) {
            std::string eror = "В строке " + std::to_string(i + 1) + " происходит дублирование. Повторяется ключ который уже был";
            throw std::runtime_error(eror);
        }
        finallyStrResult[key] = value;
    }
    return finallyStrResult;
}

std::vector<std::string> arrange(const std::unordered_map<std::string, std::string>& s) {
    std::vector<std::string> str;
    for (const std::pair<std::string, std::string>& pa : s) {
        str.push_back(pa.first);
    }
    std::sort(str.begin(), str.end());
    return str;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::unordered_map<std::string, std::string> key_value;
    std::vector<std::string> allStrFile;
    std::vector<std::string> arrangement;
    try {
        allStrFile = readFile();
        key_value = reviewStrFile(allStrFile);
        arrangement = arrange(key_value);
        if (arrangement.empty()) {
            std::cout << "Параметров: 0\n";
            return 0;
        }
        for (auto i : arrangement) {
            std::cout << i << "=" << key_value[i] << "\n";
        }
        return 0;
    }
    catch (const std::runtime_error& er) {
        std::cout << er.what();
        return 1;
    }
}
