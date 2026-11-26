#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP
#include <iostream>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
template<class Key, class T, class Compare = std::less<Key>>
class map {
public:
    typedef pair<const Key, T> value_type;
private:
    struct node {
        value_type value;
        node *left = nullptr, *right = nullptr, *parent = nullptr;
        int height = 1;
        node(const value_type &v, node *p) : value(v), parent(p) {}
    };
    node *root = nullptr;
    size_t length = 0;
    Compare compare;
    static int height(node *p) { return p ? p->height : 0; }
    static void update(node *p) {
        int a = height(p->left), b = height(p->right);
        p->height = 1 + (a > b ? a : b);
    }
    static node *minimum(node *p) {
        if (p) while (p->left) p = p->left;
        return p;
    }
    static node *maximum(node *p) {
        if (p) while (p->right) p = p->right;
        return p;
    }
    static node *next(node *p) {
        if (p->right) return minimum(p->right);
        while (p->parent && p == p->parent->right) p = p->parent;
        return p->parent;
    }
    static node *previous(node *p) {
        if (p->left) return maximum(p->left);
        while (p->parent && p == p->parent->left) p = p->parent;
        return p->parent;
    }
    void replace(node *old, node *p) {
        if (!old->parent) root = p;
        else if (old == old->parent->left) old->parent->left = p;
        else old->parent->right = p;
        if (p) p->parent = old->parent;
    }
    node *rotate_left(node *p) {
        node *q = p->right;
        replace(p, q);
        p->right = q->left;
        if (p->right) p->right->parent = p;
        q->left = p; p->parent = q;
        update(p); update(q);
        return q;
    }
    node *rotate_right(node *p) {
        node *q = p->left;
        replace(p, q);
        p->left = q->right;
        if (p->left) p->left->parent = p;
        q->right = p; p->parent = q;
        update(p); update(q);
        return q;
    }
    void rebalance(node *p) {
        while (p) {
            update(p);
            if (height(p->left) - height(p->right) > 1) {
                if (height(p->left->left) < height(p->left->right)) rotate_left(p->left);
                p = rotate_right(p);
            } else if (height(p->right) - height(p->left) > 1) {
                if (height(p->right->right) < height(p->right->left)) rotate_right(p->right);
                p = rotate_left(p);
            }
            p = p->parent;
        }
    }
    node *lookup(const Key &key) const {
        node *p = root;
        while (p) {
            if (compare(key, p->value.first)) p = p->left;
            else if (compare(p->value.first, key)) p = p->right;
            else return p;
        }
        return nullptr;
    }
    static void destroy(node *p) {
        if (!p) return;
        destroy(p->left); destroy(p->right); delete p;
    }
    static node *clone(node *p, node *parent) {
        if (!p) return nullptr;
        node *q = new node(p->value, parent);
        try {
            q->left = clone(p->left, q);
            q->right = clone(p->right, q);
            q->height = p->height;
        } catch (...) { destroy(q); throw; }
        return q;
    }
    template<bool Constant, class V> struct qualification { typedef V type; };
    template<class V> struct qualification<true, V> { typedef const V type; };
    template<bool Enabled, class V = void> struct enable {};
    template<class V> struct enable<true, V> { typedef V type; };
public:
    template<bool Constant> class basic_iterator {
        friend class map;
        template<bool> friend class basic_iterator;
        const map *owner = nullptr;
        node *current = nullptr;
        basic_iterator(const map *m, node *p) : owner(m), current(p) {}
    public:
        basic_iterator() = default;
        basic_iterator(const basic_iterator &) = default;
        basic_iterator &operator=(const basic_iterator &) = default;
        template<bool Other, typename enable<Constant && !Other, int>::type = 0>
        basic_iterator(const basic_iterator<Other> &other) : owner(other.owner), current(other.current) {}
        basic_iterator &operator++() {
            if (!owner || !current) throw invalid_iterator();
            current = next(current); return *this;
        }
        basic_iterator operator++(int) { basic_iterator old = *this; ++*this; return old; }
        basic_iterator &operator--() {
            if (!owner) throw invalid_iterator();
            node *p = current ? previous(current) : maximum(owner->root);
            if (!p) throw invalid_iterator();
            current = p; return *this;
        }
        basic_iterator operator--(int) { basic_iterator old = *this; --*this; return old; }
        typename qualification<Constant, value_type>::type &operator*() const {
            if (!owner || !current) throw invalid_iterator();
            return current->value;
        }
        typename qualification<Constant, value_type>::type *operator->() const noexcept {
            return current ? &current->value : nullptr;
        }
        template<bool Other> bool operator==(const basic_iterator<Other> &rhs) const {
            return owner == rhs.owner && current == rhs.current;
        }
        template<bool Other> bool operator!=(const basic_iterator<Other> &rhs) const { return !(*this == rhs); }
    };
    typedef basic_iterator<false> iterator;
    typedef basic_iterator<true> const_iterator;
    map() : compare() {}
    map(const map &other) : length(other.length), compare(other.compare) { root = clone(other.root, nullptr); }
    map &operator=(const map &other) {
        if (this == &other) return *this;
        map copy(other);
        compare = other.compare;
        node *old = root; root = copy.root; copy.root = old;
        length = other.length;
        return *this;
    }
    ~map() { destroy(root); }
    T &at(const Key &key) {
        node *p = lookup(key); if (!p) throw index_out_of_bound(); return p->value.second;
    }
    const T &at(const Key &key) const {
        node *p = lookup(key); if (!p) throw index_out_of_bound(); return p->value.second;
    }
    T &operator[](const Key &key) {
        node *p = lookup(key);
        return p ? p->value.second : insert(value_type(key, T())).first->second;
    }
    const T &operator[](const Key &key) const { return at(key); }
    iterator begin() { return iterator(this, minimum(root)); }
    const_iterator begin() const { return cbegin(); }
    const_iterator cbegin() const { return const_iterator(this, minimum(root)); }
    iterator end() { return iterator(this, nullptr); }
    const_iterator end() const { return cend(); }
    const_iterator cend() const { return const_iterator(this, nullptr); }
    bool empty() const { return length == 0; }
    size_t size() const { return length; }
    void clear() { destroy(root); root = nullptr; length = 0; }
    pair<iterator, bool> insert(const value_type &value) {
        node *p = root, *parent = nullptr;
        bool left = false;
        while (p) {
            parent = p;
            if (compare(value.first, p->value.first)) { left = true; p = p->left; }
            else if (compare(p->value.first, value.first)) { left = false; p = p->right; }
            else return pair<iterator, bool>(iterator(this, p), false);
        }
        node *q = new node(value, parent);
        if (!parent) root = q;
        else if (left) parent->left = q;
        else parent->right = q;
        ++length; rebalance(parent);
        return pair<iterator, bool>(iterator(this, q), true);
    }
    void erase(iterator pos) {
        if (pos.owner != this || !pos.current) throw invalid_iterator();
        node *p = pos.current, *start;
        if (!p->left || !p->right) {
            start = p->parent;
            replace(p, p->left ? p->left : p->right);
        } else {
            // Transplant the successor to preserve every surviving iterator.
            node *q = minimum(p->right);
            if (q->parent == p) start = q;
            else {
                start = q->parent;
                replace(q, q->right);
                q->right = p->right; q->right->parent = q;
            }
            replace(p, q);
            q->left = p->left; q->left->parent = q;
            update(q);
        }
        delete p; --length; rebalance(start);
    }
    size_t count(const Key &key) const { return lookup(key) ? 1 : 0; }
    iterator find(const Key &key) { return iterator(this, lookup(key)); }
    const_iterator find(const Key &key) const { return const_iterator(this, lookup(key)); }
};
}
#endif
