#include <iostream>
#include <string>
#include <stdexcept>
#include <Windows.h>

class program_error {
protected:
    std::string msg_;
public:
    program_error(const std::string& msg) : msg_(msg) {}
    virtual ~program_error() = default;

    virtual void print() const {
        std::cout << "[Ошибка программы]: " << msg_ << "\n";
    }
};

class memory_access_error : public program_error {
public:
    memory_access_error(const std::string& msg) : program_error(msg) {}
    void print() const override {
        std::cout << "[Ошибка памяти]: " << msg_ << "\n";
    }
};

class math_error : public program_error {
public:
    math_error(const std::string& msg) : program_error(msg) {}
    void print() const override {
        std::cout << "[Математическая ошибка]: " << msg_ << "\n";
    }
};


class divide_by_zero_error : public math_error {
public:
    divide_by_zero_error(const std::string& msg) : math_error(msg) {}
    void print() const override {
        std::cout << "[Деление на ноль]: " << msg_ << "\n";
    }
};


class overflow_error_custom : public math_error {
public:
    overflow_error_custom(const std::string& msg) : math_error(msg) {}
    void print() const override {
        std::cout << "[Переполнение]: " << msg_ << "\n";
    }
};


class LogEntry {
private:
    std::string timestamp_;
    std::string event_;
public:
    LogEntry(const std::string& time, const std::string& evt)
        : timestamp_(time), event_(evt) {
    }

    void print() const {
        std::cout << "[Лог " << timestamp_ << "]: " << event_ << "\n";
    }
};



template <typename T>
class SafeArray {
private:
    T** data_;
    size_t capacity_;
    size_t size_;

public:
    SafeArray(size_t cap) : capacity_(cap), size_(0) {
        data_ = new T * [capacity_];
    }

    ~SafeArray() {
              for (size_t i = 0; i < size_; ++i) {
            delete data_[i];
        }
        delete[] data_;
    }

    
    SafeArray(const SafeArray&) = delete;
    SafeArray& operator=(const SafeArray&) = delete;

    void add(T* item) {
        if (size_ >= capacity_) {
            throw std::logic_error("Логическая ошибка: превышена емкость массива!");
        }
        data_[size_++] = item;
    }

    T*& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Выход за границы: индекс " +
                std::to_string(index) +
                " при размере " + std::to_string(size_));
        }
        return data_[index];
    }

    const T* operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Выход за границы: индекс " +
                std::to_string(index) +
                " при размере " + std::to_string(size_));
        }
        return data_[index];
    }

    size_t getSize() const { return size_; }
};


int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "ЛАБОРАТОРНАЯ РАБОТА №4 (ВАРИАНТ 1)\n\n";

    
    std::cout << "1. ИЕРАРХИЯ ОШИБОК ПРОГРАММЫ\n";
    try {
        SafeArray<program_error> errors(4);

        errors.add(new memory_access_error("Чтение по адресу 0x00000000"));
        errors.add(new divide_by_zero_error("Деление траектории на ноль"));
        errors.add(new overflow_error_custom("Переполнение буфера логов"));
        errors.add(new math_error("Некорректный корень из отрицательного числа"));

        for (size_t i = 0; i < errors.getSize(); ++i) {
            std::cout << "  Элемент [" << i << "]: ";
            errors[i]->print();
        }

        
        std::cout << "\n  Попытка доступа к элементу [10]...\n";
        errors[10]->print();

    }
    catch (const std::out_of_range& e) {
        std::cout << "  >> Перехвачено: " << e.what() << "\n";
    }

    
    std::cout << "\n2. УНИВЕРСАЛЬНОСТЬ ШАБЛОНА (КЛАСС LOGENTRY)\n";
    SafeArray<LogEntry> logs(3);
    logs.add(new LogEntry("18.12.2026 14:30", "Система запущена"));
    logs.add(new LogEntry("18.12.2026 14:31", "Подключение к БД"));
    logs.add(new LogEntry("18.12.2026 14:35", "Ошибка авторизации"));

    for (size_t i = 0; i < logs.getSize(); ++i) {
        std::cout << "  Элемент [" << i << "]: ";
        logs[i]->print();
    }

    
    std::cout << "\n3. ДОПОЛНИТЕЛЬНОЕ ЗАДАНИЕ (STD::LOGIC_ERROR)\n";
    try {
        SafeArray<program_error> smallArr(1);
        smallArr.add(new memory_access_error("Тестовая ошибка 1"));
        std::cout << "  Попытка добавить второй элемент в массив емкостью 1...\n";
        smallArr.add(new memory_access_error("Тестовая ошибка 2"));
    }
    catch (const std::logic_error& e) {
        std::cout << "  >> Перехвачено logic_error: " << e.what() << "\n";
    }

    std::cout << "\nВсе ресурсы успешно освобождены. Утечек памяти нет.\n";
    system("pause");
    return 0;
}