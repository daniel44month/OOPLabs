#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>


class Base {
protected:
    int id_;
public:
    Base(int id) : id_(id) {}
    virtual ~Base() = default;

    
    virtual Base* clone() const {
        return new Base(*this);
    }

    virtual void show_behavior() const {
        std::cout << "Объект ID " << id_ << " -> Стандартное поведение [Base]\n";
    }
};

class Derived : public Base {
public:
    Derived(int id) : Base(id) {}

    Base* clone() const override {
        return new Derived(*this);
    }

    void show_behavior() const override {
        std::cout << "Объект ID " << id_ << " -> Расширенное поведение [Derived]\n";
    }
};

void add(std::vector<Base*>& storage, const Base& obj) {
    storage.push_back(obj.clone());
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

  
    std::cout << "   ЗАДАНИЕ 2: BASE / DERIVED + RANDOM   \n";


    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::vector<Base*> storage;
    const int count = 6;

    std::cout << "1. Генерация объектов:\n";
    for (int i = 0; i < count; ++i) {
        int r = std::rand();
        if (r % 2 == 0) {
            Base original_base(i + 1);
            std::cout << "Число " << r << " (чет) -> Base. Отправка копии.\n";
            add(storage, original_base);
        }
        else {
            Derived original_derived(i + 1);
            std::cout << "Число " << r << " (нечет) -> Derived. Отправка копии.\n";
            add(storage, original_derived);
        }
    }

    std::cout << "\n2. Проверка поведения:\n";
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Элемент [" << i << "]: ";
        storage[i]->show_behavior();
    }

    for (auto* obj : storage) delete obj;
    storage.clear();
    std::cout << "\n[Задание 2] Ресурсы освобождены.\n";

    system("pause");
    return 0;
}