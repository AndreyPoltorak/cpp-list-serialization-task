#ifndef LIST_H
#define LIST_H

#include <string>
#include <vector>
#include <cstdint>

/**
 * @brief Узел двусвязного списка по условию задачи.
 * Модификация структуры запрещена.
 */
struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

/**
 * @brief Класс для выполнения ТЗ.
 * 
 * Обеспечивает восстановление произвольных ссылок 'rand' через индексы.
 */
class List {
public:

    // --- Конструкторы и деструктор ---

    List() = default;
    
    /** @brief Очищает память, выделенную под все узлы списка. */
    ~List() { Clear(); }

    /** @brief Запрет копирования для предотвращения случайного дублирования тяжелых данных. */
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    /** @brief Перемещение списка (Move-семантика). Передает владение узлами за O(1). */
    List(List&& other) noexcept;
    List& operator=(List&& other) noexcept;

    // --- Основные методы задачи ---

    /**
     * @brief Загрузка из текстового формата <data>;<rand_index>.
     * @param path Путь к входному файлу inlet.in.
     * @throws std::runtime_error при ошибках чтения или выделения памяти.
     */
    void LoadFromText(const std::string& path);

    /**
     * @brief Бинарная сериализация списка в файл.
     * Сложность: O(N log N) по времени, O(N) по доп. памяти.
     */
    void Serialize(const std::string& path) const;

    /**
     * @brief Восстановление списка из бинарного файла.
     * Реализует строгую гарантию исключений: при ошибке состояние списка остается чистым.
     */
    void Deserialize(const std::string& path);

    // --- Вспомогательные методы ---

    /** @brief Удаляет все узлы и обнуляет состояние. */
    void Clear() noexcept;

    /** @brief Возвращает текущее количество узлов в списке. */
    size_t GetSize() const noexcept { return m_size; }

    /** @brief Проверка списка на пустоту. */
    bool Empty() const noexcept { return m_size == 0; }

    /** @brief Доступ к голове списка (только для чтения данных). */
    const ListNode* GetHead() const noexcept { return m_head; }

    // --- Итераторы (для удобства тестирования и обхода) ---
    
    /** @brief Простой итератор для обхода ListNode по 'next'. */
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = ListNode*;
        using difference_type = std::ptrdiff_t;
        using pointer = ListNode**;
        using reference = ListNode*&;

        explicit Iterator(ListNode* ptr) : m_ptr(ptr) {}
        ListNode* operator*() const { return m_ptr; }
        Iterator& operator++() { if (m_ptr) m_ptr = m_ptr->next; return *this; }
        bool operator!=(const Iterator& other) const { return m_ptr != other.m_ptr; }
        bool operator==(const Iterator& other) const { return m_ptr == other.m_ptr; }
    private:
        ListNode* m_ptr;
    };

    Iterator begin() const { return Iterator(m_head); }
    Iterator end() const { return Iterator(nullptr); }

private:
    ListNode* m_head = nullptr;
    ListNode* m_tail = nullptr;
    size_t m_size = 0;

    /** @brief Служебная структура для сопоставления указателей с индексами. */
    struct NodeEntry {
        ListNode* ptr;
        uint32_t index;
    };

    /** @brief Создает отсортированный по адресам вектор пар {указатель, индекс}. */
    std::vector<NodeEntry> CreateSortedLookup() const;

    /** @brief Ищет индекс узла через бинарный поиск в таблице соответствий. */
    int32_t GetNodeIndex(ListNode* target, const std::vector<NodeEntry>& lookup) const;
};

#endif // LIST_H