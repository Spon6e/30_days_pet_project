#include <iostream>
#include <vector>
#include <string>
#include <locale>
#include <iomanip>
const std::int64_t MaxInt = 1000000;
const std::int64_t MinInt = -1000000;
const std::int64_t MaxKol = 10000;

std::vector<std::int64_t> functionInput() {
    std::vector<std::int64_t> inputNumbers;
    std::int64_t numberInInt;
    std::string s;
    getline(std::cin, s);
    s += ' ';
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

void calculationFunk(const std::vector<int64_t>& masEl, int64_t& max, int64_t& min, int64_t& sum, double& srAr, const int& kolElem) {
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
}

void checkCalcul(const std::string& nameTest, const std::vector<int64_t>& masEl, const int64_t& answerMin, const int64_t& answerMax, const int64_t& answerSum, const double& answerSrAr) {
    int64_t max = MinInt - 1, min = MaxInt + 1, sum = 0;
    double srAr;
    int kolElem = masEl.size();
    calculationFunk(masEl, max, min, sum, srAr, kolElem);
    bool test = (max == answerMax) && (min == answerMin) && (sum == answerSum) && (srAr == answerSrAr);
    std::cout << nameTest;
    if (test) {
        std::cout << " - OK" << std::endl;
    }
    else {
        std::cout << " - Fail" << std::endl;
    }

}
void myTests() {
    checkCalcul("basic", { 1, 2, 6 }, 1, 6, 9, 3.0);

    checkCalcul("zero", { 0 }, 0, 0, 0, 0.0);

    checkCalcul("negative", { -9, -2 }, -9, -2, -11, -5.5);

    checkCalcul("limits", { -1000000, 1000000 }, -1000000, 1000000, 0, 0.0);

    checkCalcul("fraction", { 999999, 999999, 1000000 }, 999999, 1000000, 2999998, 2999998.0 / 3.0);

    checkCalcul("max_count", std::vector<std::int64_t>(10000, 1000000), 1000000, 1000000, 10000000000LL, 1000000.0);
}

int main()
{
    setlocale(LC_ALL, "Russian");
    int64_t max = MinInt - 1, min = MaxInt + 1, sum = 0;
    double srAr;
    int kolElem = 0;
    try {
        std::vector<int64_t> masEl = functionInput();
        kolElem = masEl.size();
        //myTests();
        calculationFunk(masEl, max, min, sum, srAr, kolElem);
        std::cout << "Всего чисел:" << kolElem << std::endl;
        std::cout << "Максимальное число:" << max << std::endl;
        std::cout << "Минимальное число:" << min << std::endl;
        std::cout << "Сумма:" << sum << std::endl;
        std::cout << "Среднее арифмитическое:" << std::fixed << std::setprecision(2) << srAr << std::endl;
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
