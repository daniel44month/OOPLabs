#include <cstddef>
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n = 0;
    std::cout << "Введите количество элементов n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "Некорректное значение n\n";
        return 1;
    }

    int* arr = new int[n];

    for (int i = 0; i < n; ++i) {
        std::cout << "arr[" << i << "] = ";
        if (!(std::cin >> arr[i])) {
            std::cout << "Некорректное значение элемента\n";
            delete[] arr;
            arr = nullptr;
            return 1;
        }
    }

    std::cout << "\nСодержимое массива: ";
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << ' ';
    }
    std::cout << "\n";

    std::cout << "\nАдрес начала массива: " << static_cast<void*>(arr) << "\n\n";
    const char* base = reinterpret_cast<const char*>(arr);
    for (int i = 0; i < n; ++i) {
        const char* cur = reinterpret_cast<const char*>(&arr[i]);
        std::ptrdiff_t bytes = cur - base;
        std::cout << "arr[" << i << "]: адрес " << static_cast<void*>(&arr[i])
                  << ", расстояние от начала: " << (&arr[i] - arr)
                  << " эл. (" << bytes << " байт)\n";
    }

    delete[] arr;
    arr = nullptr;
    return 0;
}