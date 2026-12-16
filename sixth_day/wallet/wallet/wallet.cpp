#include <vector>
#include <iostream>
#include <exception>
#include <string>
#include <algorithm>
#include <iomanip>
#include <unordered_map>

const uint64_t maxMoney = 100000000;

void check_float(const std::string& str) {
    if (str.empty()) {
        throw std::runtime_error("Значение float пустое");
    }
    auto i = str.begin();
    if (*i == '-') {
        throw std::runtime_error("Значение суммы отрицательное");
    }
    bool dot = false;
    int kolAfterDot = 0;
    while (i != str.end()) {
        if (*i == '.') {
            if (i == str.begin()) {
                throw std::runtime_error("Какого черта сумма начинается с точки?");
            }
            if (!dot) {
                i++;
                dot = true;
                continue;
            }
            throw std::runtime_error("Какого черта в сумме вторая точка?");
        }
        if (*i >= '0' && *i <= '9') {
            if (dot) {
                if (kolAfterDot < 2) {
                    ++kolAfterDot;
                }
                else {
                    throw std::runtime_error("Слишком много цифр после .");
                }
            }
            i++;
        }
        else {
            throw std::runtime_error("Что за фигня написана в сумме?");
        }
    }
    if (kolAfterDot != 2) {
        throw std::runtime_error("Недостаток цифр после . в сумме");
    }
}

uint64_t reform(const std::string& x) {
    check_float(x);
    uint64_t cM = std::stoull(x.substr(0, x.size() - 3));
    uint64_t cm = std::stoull(x.substr(x.size() - 2, x.size() - 1));
    if (cM > maxMoney / 100) {
        throw std::runtime_error("Недопустимое значение денег(слишком много)");
    }
    cM *= 100;
    if (cM > maxMoney - cm) {
        throw std::runtime_error("Недопустимое значение денег(слишком много)");
    }
    cM += cm;
    return cM;
}

class Money {
    uint64_t currentM;
public:
    Money() {
        currentM = 0;
    }
    Money(const std::string& x) {
        currentM = reform(x);
    }
    Money(const uint64_t& x) {
        if ((x <= maxMoney) && (x >= 0)) {
            currentM = x;
        }
        else {
            throw std::runtime_error("Недопустимое значение денег при создании счета");
        }
    }
    uint64_t getMoney() const{
        return currentM;
    }
    void add(const uint64_t& x) {
        if (currentM + x <= maxMoney)
            currentM += x;
        else
            throw std::runtime_error("После добавления получается недопустимая сумма");
    }
    void substraction(const uint64_t& x) {
        if (currentM >= x)
            currentM -= x;
        else
            throw std::runtime_error("После вычитания получается недопустимая сумма");
    }
    Money& operator=(const Money& x) {
        if (this != &x) {
            currentM = x.currentM;
        }
        return *this;
    }
    Money& operator=(Money&& x) noexcept {
        if (this != &x) {
            currentM = x.currentM;
            x.currentM = 0;
        }
        return *this;
    }
    Money(const Money& other) : currentM(other.currentM) {}
    Money(Money&& other) noexcept : currentM(other.currentM) {
        other.currentM = 0;
    }
};

class Bag {
    std::unordered_map<std::string, Money> idPeople;
public:
    Bag(){}
    Bag(const std::string& x, const std::string& y) {
        Money s(y);
        if (!x.empty()) {
            idPeople[x] = s;
        }
        else {
            throw std::runtime_error("Id пользователя пустое");
        }
    }
    void addPeople(const std::string& x, const std::string& y) {
        if (idPeople.find(x) != idPeople.end()) {
            throw std::runtime_error("Пользователь с таким id уже существует");
        }
        else {
            Money s(y);
            idPeople[x] = s;
        }
    } 
    void deletePeople(const std::string& x) {
        if (idPeople.find(x) == idPeople.end()) {
            throw std::runtime_error("Пользователя с таким id не существует");
        }
        else {
            idPeople.erase(x);
        }
    }
    void transaction(const std::string& x, const std::string& y, const std::string& z) {
        if (x == y) {
            throw std::runtime_error("Тут явно какая-то 322 схема с отмывом денег...");
        }
        if (idPeople.find(x) == idPeople.end()) {
            throw std::runtime_error("Отправителя с таким id не существует");
        }
        if (idPeople.find(y) == idPeople.end()) {
            throw std::runtime_error("Получателя с таким id не существует");
        }
        uint64_t cM = reform(z);
        if (cM == 0) {
            throw std::runtime_error("Один дурак пытается другому 0 перевести");
        }
        if (idPeople[x].getMoney() < cM) {
            throw std::runtime_error("Перевод невозможен, отправитель слишком нищий(как я)");
        }
        if (idPeople[y].getMoney() + cM > maxMoney) {
            throw std::runtime_error("Перевод невозможен, получатель ахуел, он будет слишком богат");
        }
        idPeople[x].substraction(Money(cM).getMoney());
        idPeople[y].add(Money(cM).getMoney());
    }
    uint64_t getBalance(const std::string& x) {
        if (idPeople.find(x) == idPeople.end()) {
            throw std::runtime_error("Пользователя с таким id не существует");
        }
        else {
            return idPeople[x].getMoney();
        }
    }
};

std::vector<std::string> parsing(const std::string& str) {
    std::vector<std::string> wrd;
    auto i = str.begin();
    std::string currentWord;
    while (i != str.end()) {
        if (*i == ' ' || *i == '\t' || *i == '\r') {
            if (currentWord.empty()) {
                i++;
                continue;
            }
            wrd.push_back(currentWord);
            currentWord = "";
        }
        else {
            currentWord += *i;
        }            
        i++;
    }
    return wrd;
}


int main()
{
    Bag bad;
    std::string currentStr;
    do {
        std::vector<std::string> myVec;
        if (!std::getline(std::cin, currentStr)) {
            break;
        }
        if (currentStr.empty()) {
            continue;
        }
        currentStr += ' ';
        myVec = parsing(currentStr);
        if (myVec.empty()) {
            continue;
        }
        try {
            currentStr = myVec[0];
            if (currentStr == "create") {
                if (myVec.size() != 3) {
                    throw std::runtime_error("Неправильное количество аргументов для create");
                }
                else {
                    bad.addPeople(myVec[1], myVec[2]);
                    std::cout << "Счет " << myVec[1] << " создан \n";
                }
            }
            else if (currentStr == "transfer") {
                if (myVec.size() != 4) {
                    throw std::runtime_error("Неправильное количество аргументов для transfer");
                }
                else {
                    bad.transaction(myVec[1], myVec[2], myVec[3]);
                    std::cout << "Перевод выполнен \n";
                }
            }
            else if (currentStr == "delete") {
                if (myVec.size() != 2) {
                    throw std::runtime_error("Неправильное количество аргументов для delete");
                }
                else {
                    bad.deletePeople(myVec[1]);
                    std::cout << "Счет " << myVec[1] << " удален \n";
                }
            }
            else if (currentStr == "balance") {
                if (myVec.size() != 2) {
                    throw std::runtime_error("Неправильное количество аргументов для delete");
                }
                else {
                    std::cout << myVec[1] << ": " << bad.getBalance(myVec[1]) / 100 << ".";
                    if (bad.getBalance(myVec[1]) % 100 < 10) {
                        std::cout << "0" << bad.getBalance(myVec[1]) % 100 << "\n";
                    }
                    else {
                        std::cout << bad.getBalance(myVec[1]) % 100 << "\n";
                    }
                    
                }
            }
            else if (currentStr != "quit") {
                throw std::runtime_error("Нету блин такой команды");
            }
            else {
                if (myVec.size() > 1) {
                    currentStr = "";
                    throw std::runtime_error("Ты дурень, ты зачем что-то после quit написал?");
                    
                }
            }
        }
        catch (const std::runtime_error& ex){
            std::cout << ex.what() << "\n";
        }
        catch (const std::out_of_range& ex) {
            std::cout << ex.what() << "\n";
        }
        catch (const std::invalid_argument& ex) {
            std::cout << ex.what() << "\n";
        }
    } while (currentStr != "quit");
    
    return 0;
}
