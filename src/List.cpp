#include "List.h"

#include <fstream>
#include <unordered_map>
#include <stdexcept>
#include <algorithm>

List::List(List&& other) noexcept 
    : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
    other.m_head = other.m_tail = nullptr;
    other.m_size = 0;
}

List& List::operator=(List&& other) noexcept {
    if (this != &other) {
        Clear();
        m_head = other.m_head;
        m_tail = other.m_tail;
        m_size = other.m_size;
        other.m_head = other.m_tail = nullptr;
        other.m_size = 0;
    }
    return *this;
}

void List::Clear() noexcept {
    ListNode* curr = m_head;
    while (curr) {
        ListNode* next = curr->next;
        delete curr;
        curr = next;
    }
    m_head = m_tail = nullptr;
    m_size = 0;
}

void List::LoadFromText(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Failed to open text file");

    Clear();
    std::vector<ListNode*> nodes;
    std::vector<int> randIndices;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t sep = line.find_last_of(';');
        if (sep == std::string::npos) continue;

        std::string data = line.substr(0, sep);
        int randIdx = std::stoi(line.substr(sep + 1));

        ListNode* newNode = new ListNode(); // вызывается конструктор по умолчанию
        newNode->prev = m_tail;
        newNode->next = nullptr;
        newNode->rand = nullptr;
        newNode->data = std::move(data);
        if (m_tail) m_tail->next = newNode;
        else m_head = newNode;
        
        m_tail = newNode;
        nodes.push_back(newNode);
        randIndices.push_back(randIdx);
        m_size++;
    }

    for (size_t i = 0; i < nodes.size(); ++i) {
        if (randIndices[i] >= 0 && randIndices[i] < static_cast<int>(nodes.size())) {
            nodes[i]->rand = nodes[randIndices[i]];
        }
    }
}

int32_t List::GetNodeIndex(ListNode* target, const std::vector<NodeEntry>& lookup) const {
    if (!target) return -1;
    auto it = std::lower_bound(lookup.begin(), lookup.end(), target, 
        [](const NodeEntry& e, ListNode* val) { return e.ptr < val; });
    
    if (it != lookup.end() && it->ptr == target) return static_cast<int32_t>(it->index);
    return -1;
}

std::vector<List::NodeEntry> List::CreateSortedLookup() const {
    std::vector<NodeEntry> lookup;
    lookup.reserve(m_size);
    uint32_t idx = 0;
    for (ListNode* curr = m_head; curr; curr = curr->next) {
        lookup.push_back({curr, idx++});
    }
    std::sort(lookup.begin(), lookup.end(), [](const NodeEntry& a, const NodeEntry& b) {
        return a.ptr < b.ptr;
    });
    return lookup;
}

void List::Serialize(const std::string& path) const {
    std::ofstream os(path, std::ios::binary);
    if (!os) throw std::runtime_error("Cannot write to file");

    uint32_t total = static_cast<uint32_t>(m_size);
    os.write(reinterpret_cast<const char*>(&total), sizeof(total));

    auto lookup = CreateSortedLookup();

    for (ListNode* curr = m_head; curr; curr = curr->next) {
        uint32_t len = static_cast<uint32_t>(curr->data.size());
        os.write(reinterpret_cast<const char*>(&len), sizeof(len));
        os.write(curr->data.data(), len);

        int32_t randIdx = GetNodeIndex(curr->rand, lookup);
        os.write(reinterpret_cast<const char*>(&randIdx), sizeof(randIdx));
    }
}

void List::Deserialize(const std::string& path) {
    std::ifstream is(path, std::ios::binary);
    if (!is) throw std::runtime_error("Failed to open binary file");

    uint32_t count = 0;
    if (!is.read(reinterpret_cast<char*>(&count), sizeof(count))) return;

    Clear();
    if (count == 0) return;

    std::vector<ListNode*> nodes(count, nullptr);
    std::vector<int32_t> randIndices(count);

    try {
        for (uint32_t i = 0; i < count; ++i) {
            nodes[i] = new ListNode();
            
            uint32_t len;
            is.read(reinterpret_cast<char*>(&len), sizeof(len));
            nodes[i]->data.resize(len);
            is.read(&nodes[i]->data[0], len); 

            is.read(reinterpret_cast<char*>(&randIndices[i]), sizeof(int32_t));

            if (i > 0) {
                nodes[i]->prev = nodes[i - 1];
                nodes[i - 1]->next = nodes[i];
            }
        }
    } catch (...) {
        for (auto* n : nodes) delete n; // Чистим при сбое 
        throw;
    }

    for (uint32_t i = 0; i < count; ++i) {
        if (randIndices[i] != -1 && randIndices[i] < static_cast<int>(count)) {
            nodes[i]->rand = nodes[randIndices[i]];
        }
    }

    m_head = nodes.front();
    m_tail = nodes.back();
    m_size = count;
}