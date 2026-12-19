#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>

enum class BookType {
    Fiction,
    Technical
};

class Book {
    std::string author_;
    std::string title_;
    BookType type_;

public:
    Book(const std::string& author, const std::string& title, BookType type)
        : author_(author), title_(title), type_(type) {
        if (author_.empty()) {
            throw std::invalid_argument("У книги должен быть автор");
        }
        if (title_.empty()) {
            throw std::invalid_argument("У книги должно быть название");
        }
    }

    const std::string& getAuthor() const { return author_; }
    const std::string& getTitle() const { return title_; }
    BookType getType() const { return type_; }
};

class Library {
    std::vector<Book*> books_;

public:
    Library() = default;
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    ~Library() {
        for (Book* b : books_) {
            delete b;
        }
    }

    void addBook(const std::string& author, const std::string& title, BookType type) {
        Book* book = new Book(author, title, type);
        try {
            books_.push_back(book);
        } catch (...) {
            delete book;
            throw;
        }
    }

    const std::vector<Book*>& getBooks() const { return books_; }
};

void printCountsWithSwitch(const Library& lib) {
    int fiction = 0;
    int technical = 0;
    for (const Book* b : lib.getBooks()) {
        switch (b->getType()) {
            case BookType::Fiction:
                ++fiction;
                break;
            case BookType::Technical:
                ++technical;
                break;
        }
    }
    std::cout << "[switch] Художественных книг: " << fiction << "\n";
    std::cout << "[switch] Технических книг: " << technical << "\n";
}

void printCountsWithoutSwitch(const Library& lib) {
    int fiction = 0;
    int technical = 0;
    for (const Book* b : lib.getBooks()) {
        if (b->getType() == BookType::Fiction) {
            ++fiction;
        } else {
            ++technical;
        }
    }
    std::cout << "[без switch] Художественных книг: " << fiction << "\n";
    std::cout << "[без switch] Технических книг: " << technical << "\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Library lib;

    lib.addBook("Л. Толстой", "Война и мир", BookType::Fiction);
    lib.addBook("А. Пушкин", "Евгений Онегин", BookType::Fiction);
    lib.addBook("М. Булгаков", "Мастер и Маргарита", BookType::Fiction);
    lib.addBook("Б. Страуструп", "Язык программирования C++", BookType::Technical);
    lib.addBook("Т. Кормен", "Алгоритмы: построение и анализ", BookType::Technical);

    try {
        lib.addBook("", "Книга без автора", BookType::Fiction);
    } catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    try {
        lib.addBook("Неизвестный автор", "", BookType::Technical);
    } catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    std::cout << "\nВсего книг в библиотеке: " << lib.getBooks().size() << "\n\n";
    printCountsWithSwitch(lib);
    std::cout << "\n";
    printCountsWithoutSwitch(lib);

    return 0;
}