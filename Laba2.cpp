#include <iomanip>
#include <iostream>
#include <string>
#include <windows.h>

class Publication {
protected:
    std::string title;
    float price;

public:
    Publication() : title("Без названия"), price(0.0f) {}

    virtual ~Publication() {
        std::cout << "-> Сработал деструктор [Publication] для: \"" << title << "\"\n";
    }

    virtual void getdata() {
        std::cout << "  Введите название: ";
        std::getline(std::cin >> std::ws, title);
        std::cout << "  Введите цену: ";
        std::cin >> price;
    }

    virtual void putdata() const {
        std::cout << "Название: " << title << "\n";
        std::cout << "Цена: " << std::fixed << std::setprecision(2) << price << " руб.\n";
    }
};

class Sales {
protected:
    enum { MONTHS = 3 };
    float sales_array[MONTHS];

public:
    Sales() {
        for (int i = 0; i < MONTHS; ++i) {
            sales_array[i] = 0.0f;
        }
    }

    virtual ~Sales() {
        std::cout << "-> Сработал деструктор [Sales]\n";
    }

    virtual void getdata() {
        std::cout << "  Введите продажи за последние 3 месяца:\n";
        for (int i = 0; i < MONTHS; ++i) {
            std::cout << "    Месяц " << (i + 1) << ": ";
            std::cin >> sales_array[i];
        }
    }

    virtual void putdata() const {
        std::cout << "Продажи за последние 3 месяца:\n";
        for (int i = 0; i < MONTHS; ++i) {
            std::cout << "  - Месяц " << (i + 1) << ": "
                      << std::fixed << std::setprecision(2)
                      << sales_array[i] << " руб.\n";
        }
    }
};

class Book : public Publication, public Sales {
private:
    int pages;

public:
    Book() : pages(0) {}

    ~Book() override {
        std::cout << "-> Сработал деструктор [Book]\n";
    }

    void getdata() override {
        Publication::getdata();
        std::cout << "  Введите количество страниц: ";
        std::cin >> pages;
        Sales::getdata();
    }

    void putdata() const override {
        std::cout << "\n--- ИНФОРМАЦИЯ О КНИГЕ ---\n";
        Publication::putdata();
        std::cout << "Страниц: " << pages << "\n";
        Sales::putdata();
    }
};

class Type : public Publication, public Sales {
private:
    float playing_time;

public:
    Type() : playing_time(0.0f) {}

    ~Type() override {
        std::cout << "-> Сработал деструктор [Type]\n";
    }

    void getdata() override {
        Publication::getdata();
        std::cout << "  Введите время звучания (в минутах): ";
        std::cin >> playing_time;
        Sales::getdata();
    }

    void putdata() const override {
        std::cout << "\n--- ИНФОРМАЦИЯ ОБ АУДИОКНИГЕ ---\n";
        Publication::putdata();
        std::cout << "Время записи: " << playing_time << " мин.\n";
        Sales::putdata();
    }
};

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    {
        std::cout << "=== ВВОД ДАННЫХ ДЛЯ ПЕЧАТНОЙ КНИГИ ===\n";
        Book bookObj;
        bookObj.getdata();

        std::cout << "\n=== ВВОД ДАННЫХ ДЛЯ АУДИОКНИГИ ===\n";
        Type audioObj;
        audioObj.getdata();

        std::cout << "\n======================================\n";
        std::cout << "        ВЫВОД ВСЕХ ДАННЫХ             \n";
        std::cout << "======================================\n";
        bookObj.putdata();
        audioObj.putdata();
    }

    return 0;
}