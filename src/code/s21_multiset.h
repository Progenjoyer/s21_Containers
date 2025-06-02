#ifndef S21_MULTISET_H
#define S21_MULTISET_H
#include "s21_set.h"
namespace s21 {
template <typename Key>
class multiset : public set<Key> {
    public:
        using key_type = Key;
        using value_type = Key;
        using reference = value_type&;
        using const_reference = const value_type&;
        using iterator = typename set<Key>::iterator;
        using const_iterator = typename set<const Key>::const_iterator;
        
        // конструкторы и деструкторы
        multiset() : set<Key>() {}
        multiset(std::initializer_list<typename set<Key>::value_type> const& items)
            : set<Key>() {
                for (const auto& item : items) {
                    insert(item); // так потому что новый insert для multiset
} 
            }
        multiset(const multiset& s) : set<Key>(s) {}
        multiset(multiset&& s) : set<Key>(std::move(s)) {}
        ~multiset() = default;

        int count(const Key& key)  {
        int sum(0);
        auto it = this->begin();
        while (it != this->end()) {
            if (*it == key) {
                sum++;
            }
            it++;
        }
        return sum;
        }
        
        iterator insert(const_reference value) {
            Tree* inserted = this->insert_node(value, true);  // разрешить дубликаты
            return typename set<Key>::iterator(inserted, this->root_);
        }


};
}
#endif // S21_MULTISET_H