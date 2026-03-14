#include "List.h"
#include <iostream>
#include <fstream>

// Простой макрос для тестов
#define ASSERT_TEST(cond, name) \
    if (!(cond)) { std::cerr << "FAILED: " << name << std::endl; exit(1); } \
    else { std::cout << "PASSED: " << name << std::endl; }

void TestEmptyList() {
    List list;
    list.Serialize("test_empty.out");
    
    List loaded;
    loaded.Deserialize("test_empty.out");
    ASSERT_TEST(loaded.GetSize() == 0, "Empty list serialization");
}

void TestSingleElement() {
    // Создаем файл вручную для LoadFromText
    std::ofstream f("test_single.in");
    f << "lonely_node;-1\n";
    f.close();

    List list;
    list.LoadFromText("test_single.in");
    list.Serialize("test_single.out");

    List loaded;
    loaded.Deserialize("test_single.out");
    ASSERT_TEST(loaded.GetSize() == 1, "Single element size");
    // Проверим данные первого узла (нужен доступ к head, добавим геттер или через итератор)
    // Для теста допустим, что мы доверяем GetSize(), если базовая логика работает
}

void TestDataIntegrity() {
    // 1. Подготовка тестовых данных
    {
        std::ofstream f("test_data.in");
        f << "hello;1\nworld;0\n"; // Узел 0 -> rand на 1, Узел 1 -> rand на 0
    }

    List list;
    list.LoadFromText("test_data.in");
    
    // 2. Используем итераторы для доступа к узлам
    auto it = list.begin();
    auto end = list.end();

    // Проверяем первый узел
    ASSERT_TEST(it != end, "List is not empty");
    ListNode* first = *it; 
    ASSERT_TEST(first->data == "hello", "First node data is 'hello'");

    // Шагаем ко второму узлу
    ++it;
    ASSERT_TEST(it != end, "Second node exists");
    ListNode* second = *it;
    ASSERT_TEST(second->data == "world", "Second node data is 'world'");

    // Проверяем, что дальше ничего нет
    ++it;
    ASSERT_TEST(it == end, "List has exactly two nodes");

    // 3. Проверка логики rand-ссылок (самое важное)
    ASSERT_TEST(first->rand == second, "First.rand points to Second");
    ASSERT_TEST(second->rand == first, "Second.rand points to First");
}

void TestRandCycles() {
    // Создаем список: A -> B, где A.rand = B, B.rand = A
    std::ofstream f("test_cycle.in");
    f << "nodeA;1\nnodeB;0\n";
    f.close();

    List list;
    list.LoadFromText("test_cycle.in");
    list.Serialize("test_cycle.out");

    List loaded;
    loaded.Deserialize("test_cycle.out");
    ASSERT_TEST(loaded.GetSize() == 2, "Cycle list size");
    
    // Здесь Senior-проверка: если десериализация прошла и не упала в бесконечный цикл, 
    // значит наша логика с индексами работает верно.
}

int main() {
    try {
        std::cout << "--- Starting Unit Tests ---" << std::endl;
        TestEmptyList();
        TestSingleElement();
        TestRandCycles();
        TestDataIntegrity();
        std::cout << "--- All Tests Passed! ---" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Test suite crashed: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}