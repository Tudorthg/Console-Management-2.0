#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>

/**
 * @brief Template class for managing a collection of game-like objects.
 *        Uses STL vector internally. Demonstrates template usage.
 * @tparam T Must have getName() and getSize() methods (Game or OwnedGame).
 */
template <typename T>
class GameCollection {
private:
    std::vector<T> items;
    int maxSize;

public:
    explicit GameCollection(int maxSize = 20) : maxSize(maxSize) {}

    /**
     * @brief Add an item if not already present and under max size.
     * @return true if added, false otherwise.
     */
    bool add(const T& item) {
        if (static_cast<int>(items.size()) >= maxSize) return false;
        for (const auto& g : items)
            if (g.getName() == item.getName()) return false;
        items.push_back(item);
        return true;
    }

    /**
     * @brief Remove item by name.
     * @return true if removed, false if not found.
     */
    bool remove(const std::string& name) {
        auto it = std::find_if(items.begin(), items.end(),
            [&name](const T& g) { return g.getName() == name; });
        if (it == items.end()) return false;
        items.erase(it);
        return true;
    }

    /**
     * @brief Find item by name (const).
     * @return pointer to item or nullptr.
     */
    const T* find(const std::string& name) const {
        for (const auto& g : items)
            if (g.getName() == name) return &g;
        return nullptr;
    }

    bool contains(const std::string& name) const {
        return find(name) != nullptr;
    }

    const std::vector<T>& getAll() const { return items; }
    int count() const { return static_cast<int>(items.size()); }
    bool empty() const { return items.empty(); }
    void clear() { items.clear(); }

    // Iterator support for range-based for loops
    auto begin() { return items.begin(); }
    auto end()   { return items.end(); }
    auto begin() const { return items.cbegin(); }
    auto end()   const { return items.cend(); }
};
