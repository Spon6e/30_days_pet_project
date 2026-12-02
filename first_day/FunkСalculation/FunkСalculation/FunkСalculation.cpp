#include <iostream>
#include <vector>
#include <string>
#include <locale>
const std::int64_t MaxInt = 1000000;
const std::int64_t MinInt = -1000000;
const std::int64_t MaxKol = 10000;

std::vector<std::int64_t> functionInput() {
    std::vector<std::int64_t> inputNumbers;
    std::int64_t numberInInt;
    std::string s;
    getline(std::cin, s);
    auto i = s.begin();
    std::string currentS;
    while (i != s.end()) {
        if (*i == ' ' || *i == '\t') {
            if (!currentS.empty()) {
                numberInInt = std::stoll(currentS);
                if (numberInInt >= MinInt && numberInInt <= MaxInt) {
                    if (inputNumbers.size() < MaxKol) {
                        inputNumbers.push_back(numberInInt);
                        currentS = "";
                    }
                    else {
                        throw std::exception("Слишком много чисел");
                    }
                }
                else {
                    throw std::exception("Число не входит в наш диапазон");
                }
            }
            i++;
            continue;
        }
            
        if (*i == '-') {
            if (!currentS.empty()) {
                throw std::exception("Минус посреди числа");
            }
            else {
                currentS += *i;
                i++;
                continue;
            }
        }
        if (*i >= '0' && *i <= '9') {
            /*
            if (*i == '0' && (currentS.empty() || currentS == "-")) {
                throw std::exception("Числа -0 не существует");
            }
            if (currentS == "0") {
                throw std::exception("Число начинается с 0");
            }
            */
            currentS += *i;
            i++;
        }
        else {
            throw std::exception("Это не число, тут затесался другой символ");
        }
    }
    if (inputNumbers.empty()) {
        throw std::exception("Ввод был пустым");
    }
    return inputNumbers;
}


int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int64_t max = MinInt - 1, min = MaxInt + 1, sum = 0;
    int kolElem = 0;
    float srAr;
    try {
        std::vector<int64_t> masEl = functionInput();
        kolElem = masEl.size();
        for (auto i = masEl.begin(); i != masEl.end(); i++) {
            if (*i > max) {
                max = *i;
            }
            if (*i < min) {
                min = *i;
            }
            sum += *i;
        }
        srAr = sum / (kolElem * 1.0);
        std::cout << "Максимальное число:" << max << std::endl;
        std::cout << "Минимальное число:" << min << std::endl;
        std::cout << "Сумма:" << sum << std::endl;
        std::cout << "Среднее арифмитическое:" << srAr << std::endl;
        return 0;
    }
    catch (std::exception& e) {
        std::cerr << "ERROR: " << e.what();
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
