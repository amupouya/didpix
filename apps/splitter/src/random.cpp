#include <didpix/apps/splitter/random.hpp>
#include <numeric>
#include <random>

namespace didpix::apps::splitter {

std::vector<size_t> permutation(size_t count, data::Id seed, data::Limits limits) {
    limits.check(count);
    limits.emit(count);
    size_t used = 0;
    limits.charge(used, count, sizeof(size_t));
    std::vector<size_t> order(count);
    std::iota(order.begin(), order.end(), size_t{0});
    std::mt19937_64 random(seed);
    for (data::Id n = count; n > 1; --n) {
        limits.check();
        // Reject the short prefix so every residue has the same number
        // of representatives. std::shuffle does not specify this mapping.
        const auto skip = (data::Id{0} - n) % n;
        auto draw = random();
        while (draw < skip) {
            draw = random();
        }
        std::swap(order[n - 1], order[draw % n]);
    }
    return order;
}
} // namespace didpix::apps::splitter
