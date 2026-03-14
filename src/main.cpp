#include "List.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>

// Хелпер для замера времени
template <typename Func>
void benchmark(const std::string& name, Func func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    std::cout << std::left << std::setw(30) << name 
              << ": " << std::fixed << std::setprecision(2) << elapsed.count() << " ms" << std::endl;
}

int main() {
    try {
        List myList;

        // 1. Загрузка из текста
        benchmark("Loading from text (inlet.in)", [&]() {
            myList.LoadFromText("inlet.in");
        });

        if (myList.GetSize() == 0) {
            std::cerr << "Error: List is empty. Check if inlet.in exists and has data." << std::endl;
            return 1;
        }

        // 2. Сериализация в бинарный файл
        benchmark("Serializing to binary", [&]() {
            myList.Serialize("outlet.out");
        });

        // 3. Десериализация в новый объект
        List loadedList;
        benchmark("Deserializing from binary", [&]() {
            loadedList.Deserialize("outlet.out");
        });

        // --- Проверка целостности данных ---
        std::cout << "\nVerification:" << std::endl;
        std::cout << "Original size: " << myList.GetSize() << std::endl;
        std::cout << "Loaded size:   " << loadedList.GetSize() << std::endl;

        if (myList.GetSize() == loadedList.GetSize()) {
            std::cout << "SUCCESS: Sizes match!" << std::endl;
        } else {
            std::cout << "ERROR: Sizes mismatch!" << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "\nFATAL ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}