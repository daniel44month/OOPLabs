#include <iostream>
#include <vector>
#include <string>
#include <windows.h>



template <typename T, typename... Args>
T* create_item(Args&&... args);

class Animal {
protected:
    std::string name_;
    int age_;

    
    Animal(const std::string& name, int age)
        : name_(name), age_(age) {
    }

    template <typename T, typename... Args>
    friend T* create_item(Args&&... args);

public:
    virtual ~Animal() = default;

    virtual void show_info() const {
        std::cout << "[Животное] Имя: " << name_
            << ", Возраст: " << age_ << " лет\n";
    }
};

class Cat : public Animal {
protected:
    bool is_indoor_;

    Cat(const std::string& name, int age, bool is_indoor)
        : Animal(name, age), is_indoor_(is_indoor) {
    }

    template <typename T, typename... Args>
    friend T* create_item(Args&&... args);

public:
    void show_info() const override {
        std::cout << "[Кот] Имя: " << name_
            << ", Возраст: " << age_ << " лет, "
            << (is_indoor_ ? "Домашний" : "Уличный") << "\n";
    }
};

class Dog : public Animal {
protected:
    std::string breed_;

    Dog(const std::string& name, int age, const std::string& breed)
        : Animal(name, age), breed_(breed) {
    }

    template <typename T, typename... Args>
    friend T* create_item(Args&&... args);

public:
    void show_info() const override {
        std::cout << "[Собака] Имя: " << name_
            << ", Возраст: " << age_ << " лет, Порода: " << breed_ << "\n";
    }
};


template <typename T, typename... Args>
T* create_item(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    

    
    std::cout << "   ЗАДАНИЕ 1: ЖИВОТНЫЕ (КОТ И СОБАКА)   \n";
   

    std::vector<Animal*> storage;

    
    storage.push_back(create_item<Cat>("Барсик", 3, true));
    storage.push_back(create_item<Dog>("Рекс", 5, "Немецкая овчарка"));
    storage.push_back(create_item<Cat>("Мурзик", 1, false));
    storage.push_back(create_item<Dog>("Бобик", 2, "Дворняга"));

    std::cout << "\nСписок животных:\n";
    for (const auto* item : storage) {
        item->show_info();
    }

    
    for (auto* item : storage) delete item;
    storage.clear();
    std::cout << "\n[Задание 1] Ресурсы освобождены.\n";

    system("pause");
    return 0;
}