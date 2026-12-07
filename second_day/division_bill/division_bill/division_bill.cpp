#include <iostream>
#include <vector>
#include <exception>
#include <cmath>
#include <string>
#include <locale>

double maxSum = 1000000.00;
int maxKolPeople = 1000;

class Money {
    int64_t currentMoney;
public:
    Money(double x) : currentMoney(std::round(x * 100)) {};
    Money() : currentMoney(0) {};
    void percentTip(int percent) {
        currentMoney += std::ceil(currentMoney * percent / 100);
    }
    int64_t getMoney() {
        return currentMoney;
    }
    ~Money() {
        //std::cout << "Деструктор сработал";
    }
    Money& operator=(const Money& other) {
        if (this != &other) {
            currentMoney = other.currentMoney;
        }
        return *this;
    }
    Money& operator=(Money&& other) noexcept{
        if (this != &other) {
            currentMoney = other.currentMoney;
            other.currentMoney = 0;
        }
        return *this;
    }
    Money(const Money& other): currentMoney(other.currentMoney){}
    Money(Money&& other) noexcept : currentMoney(other.currentMoney){
        other.currentMoney = 0;
    }
}; 

void parsing(int& kolParts, Money& sum) {
    std::string s;
    getline(std::cin, s);
    std::string currentString;
    s += ' ';
    int kolDot = 0;
    std::vector<std::string> inputEl;
    auto i = s.begin();
    while (i != s.end()) {
        if (*i == ' ' || *i == '\t') {
            if (!currentString.empty()) {
                inputEl.push_back(currentString);
                currentString = "";
                kolDot = 0; 
            }
            i++;
            continue;
        }
        if (*i == '.') {
            if (!currentString.empty() && kolDot == 0) {
                currentString += *i;
                kolDot++;
                i++;
                continue;
            }
            else {
                throw std::exception("Неправильный ввод, непонятная точка");
            }
        }
        if (*i >= '0' && *i <= '9') {
            currentString += *i;
            i++;
            continue;
        }
        else {
            throw std::exception("Неправильный ввод, недопустимые символы");
        }
    }
    if (inputEl.size() != 2) {
        throw std::exception("Неправильный ввод, слишком большое количество аргументов");
    }
    if (inputEl[1].find('.') != std::string::npos) {
        throw std::exception("Вещественное число в количестве частей");
    }
    kolParts = std::stoi(inputEl[1]);
    double check = std::stod(inputEl[0]);
    if (kolParts > maxKolPeople || kolParts < 1) {
        throw std::exception("Неверное количество долей для распределения");
    }
    if (check < 0 || check > maxSum) {
        throw std::exception("Сумма выходит за допустимые пределы");
    }
    else {
        Money currSum(check);
        sum = currSum;
    }
}

std::vector<double> calculationPart(const int& kol, Money& sum) {
    int64_t currentMoney = sum.getMoney();
    int kolRest = kol;
    
    int64_t paymentOnePeople = std::floor(currentMoney / kolRest);
    std::vector<double> parts(kolRest, (paymentOnePeople / 100.0));
    for (int i = 0; i < currentMoney - kolRest * paymentOnePeople; ++i) {
        parts[i] += 0.01;
    }
    return parts;
}
int main()
{
    setlocale(LC_ALL, "Russian");
    Money sum;
    int kol;
    std::vector<double> parts;
    try {
        parsing(kol, sum);
        parts = calculationPart(kol, sum);
        for (int i = 0; i < parts.size(); ++i) {
            std::cout << parts[i] << " ";
        }
        return 0;
    }
    catch (std::exception& x) {
        std::cerr << x.what() << std::endl;
        return 1;
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
