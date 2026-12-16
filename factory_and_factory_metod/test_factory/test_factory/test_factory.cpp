#include <list>
#include <iostream>
#include <memory>

class Document {
public:
    virtual ~Document() = default;
    virtual void load() = 0;
    virtual void create() = 0;
    virtual void save() = 0;
};
class HTMLDocument : public Document {
public:
    void load() override{
        std::cout << "HTML load";
    }
    void create() override {
        std::cout << "HTML create";
    }
    void save() override {
        std::cout << "save HTML";
    }
};
class XMLDocument : public Document {
public:
    void load() override {
        std::cout << "XML load";
    }
    void create() override {
        std::cout << "XML create";
    }
    void save() override {
        std::cout << "save XML";
    }
};
class DocumentCreator {
    std::list<std::unique_ptr<Document>> Dosc;
    virtual std::unique_ptr<Document> create() = 0;
public:
    virtual ~DocumentCreator() = default;
    void newDocument() {
        std::unique_ptr<Document> doc = create();
        doc->create();
        Dosc.push_back(std::move(doc));
    }
};
class XMLCreator : public DocumentCreator {
    std::unique_ptr<Document> create() override {
        return std::make_unique<XMLDocument>();
    }
};
int main()
{
    XMLCreator x;
    x.newDocument();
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
