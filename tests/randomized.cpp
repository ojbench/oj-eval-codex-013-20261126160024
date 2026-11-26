#include "map.hpp"
#include <map>
#include <random>
#include <cassert>

int main() {
    sjtu::map<int, int> actual;
    std::map<int, int> expected;
    std::mt19937 random(42);
    for (int step = 0; step < 200000; ++step) {
        int key = random() % 1000;
        if (random() % 2) {
            actual[key] = step;
            expected[key] = step;
        } else if (expected.count(key)) {
            actual.erase(actual.find(key));
            expected.erase(key);
        }
        assert(actual.size() == expected.size());
        if (step % 100 == 0) {
            auto a = actual.begin();
            for (const auto &e : expected) {
                assert(a != actual.end() && a->first == e.first && a->second == e.second);
                ++a;
            }
            assert(a == actual.end());
            for (auto e = expected.rbegin(); e != expected.rend(); ++e) {
                --a;
                assert(a->first == e->first);
            }
            sjtu::map<int, int> copy(actual);
            copy = copy;
            copy = actual;
            assert(copy.size() == actual.size());
        }
    }
    auto saved_end = actual.end();
    actual[2000] = 1;
    assert((--saved_end)->first == 2000);
    sjtu::map<int, int> other;
    bool caught = false;
    try { other.erase(actual.begin()); } catch (const sjtu::invalid_iterator &) { caught = true; }
    assert(caught);
    caught = false;
    try { --actual.begin(); } catch (const sjtu::invalid_iterator &) { caught = true; }
    assert(caught);
}
