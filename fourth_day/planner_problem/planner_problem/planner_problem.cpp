#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <locale>

static std::uint64_t currentKolProblem = 0;
const std::uint64_t maxId = 100;
const int maxBayt = 200;

struct Task {
    std::uint64_t id;
    std::string title;
    bool done = false;
};
class Tasks {
    std::vector<Task> tasks;
public:
    void add(const std::string& s) {
        if (currentKolProblem == maxId) {
            throw std::exception("Лимит id для задач исчерпан");
        }
        if (s.capacity() < maxBayt) {
            tasks.push_back(Task{ ++currentKolProblem, s});
            std::cout << "Добавлена задача " << tasks.back().id << "\n";
        }
        else {
            throw std::exception("Слишком большое название для задачи");
        }
    }
    void list() const {
        for (auto i = 0; i < tasks.size(); ++i) {
            std::cout << std::setw(10) << tasks[i].id << " | ";
            if (tasks[i].done) {
                std::cout << std::setw(13) << "Выполнена";
            }
            else {
                std::cout << std::setw(13) << "Не выполнена";
            }
            std::cout << " | " << tasks[i].title << "\n";
        }
    }
    void done(const std::uint64_t& id) {
        for (auto i = 0; i < tasks.size(); ++i) {
            if (tasks[i].id == id) {
                tasks[i].done = true;
                std::cout << "Задача " << id << " выполнена\n";
                return;
            }
        }
        throw std::exception("Элемента с данным id не существует");
    }
    void remove(const std::uint64_t& id) {
        for (auto i = 0; i < tasks.size(); ++i) {
            if (tasks[i].id == id) {
                tasks.erase(tasks.begin() + i);
                std::cout << "Задача " << id << " удалена\n";
                return;
            }
        }
        throw std::exception("Элемент с данным id не существует");
    }
    
};

void obrez(std::string& s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
        }).base(), s.end()); //база конвертирует обратный итератор в обычный
}

void parsing(const std::string& originallyText, std::string& assignment, std::string& nextValue) {
    auto i = originallyText.begin();
    bool passage = true;
    std::string firstWord, next;
    while (i != originallyText.end()) {
        if (*i != ' ' && *i != '\t') {
            if (passage) {
                firstWord += *i;
            }
            else {
                next += *i;
            }
        }
        else {
            if (passage) {
                if (!firstWord.empty()) {
                    passage = false;
                }
            }
            else {
                if (!next.empty()) {
                    next += *i;
                }
            }
        }
        ++i;
    }
    obrez(next);
    assignment = firstWord;
    nextValue = next;
}

std::uint64_t str_to_int64(const std::string& s) {
    size_t pos;
    auto val = std::stoull(s, &pos);
    if (pos != s.size()) {
        throw std::exception("Индекс который вы вводите не является числом или там есть сторонние элементы");
    }
    else {
        return static_cast<std::uint64_t>(val);
    }
}

int main()
{   
    setlocale(LC_ALL, "Russian");
    std::string assignment;
    Tasks t;
    do {
        std::cout << "Выберите один из вариантов:\n" << "add - Добавить задачу\n"
            << "done - Пометить задачу как выполнено\n" << "remove - Удалить задачу\n"
            << "list - Вывести все задачи\n" << "quit - Выйти из программы\n";
        std::string s, value;
        getline(std::cin, s);
        s += ' ';
        try {
            parsing(s, assignment, value);
            if (assignment == "add") {
                if (value.empty()) {
                    throw std::exception("Название задачи не задано");
                }
                else {
                    t.add(value);
                }
            }
            else if (assignment == "done") {
                if (value.empty()) {
                    throw std::exception("Номер id для выставления задачи в выполнена не задан");
                }
                else {
                    t.done(str_to_int64(value));
                }
            }
            else if (assignment == "list") {
                if (value.empty()) {
                    t.list();
                }
                else {
                    throw std::exception("После list не должно быть никаких данных");
                }
            }
            else if (assignment == "remove") {
                if (value.empty()) {
                    throw std::exception("Не задан номер элемента для удаления");
                }
                else {
                    t.remove(str_to_int64(value));
                }
            }
            else if (assignment != "quit") {
                throw std::exception("Нет такой команды");
            }
        }
        catch (std::exception& ex) {
            std::cerr << ex.what() << "\n";
        }
    } while (assignment != "quit");
}
