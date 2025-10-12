#pragma once

#include <algorithm>
#include <ranges>

struct BSearchIncludesFunc {
    template <
        std::input_iterator I1, std::sentinel_for<I1> S1, std::input_iterator I2, std::sentinel_for<I2> S2,
        class Proj1 = std::identity, class Proj2 = std::identity,
        std::indirect_strict_weak_order<std::projected<I1, Proj1>, std::projected<I2, Proj2>> Comp = std::ranges::less>
    static constexpr bool operator()(I1 first1, S1 last1, I2 first2, S2 last2, Comp comp = {}, Proj1 proj1 = {},
                                     Proj2 proj2 = {}) {
        for (; first2 != last2; ++first2) {
            first1 =
                std::ranges::lower_bound(first1, last1, std::invoke(proj2, *first2), std::ref(comp), std::ref(proj1));
            if (first1 == last1) {
                return false;
            }
            if (std::invoke(comp, std::invoke(proj2, *first2), std::invoke(proj1, *first1))) {
                return false;
            }
        }
        return true;
    }

    template <std::ranges::input_range R1, std::ranges::input_range R2, class Proj1 = std::identity,
              class Proj2 = std::identity,
              std::indirect_strict_weak_order<std::projected<std::ranges::iterator_t<R1>, Proj1>,
                                              std::projected<std::ranges::iterator_t<R2>, Proj2>>
                  Comp = std::ranges::less>
    static constexpr bool operator()(
        R1&& r1, // NOLINT(cppcoreguidelines-missing-std-forward) It is intended behavior to decay range
        R2&& r2, // NOLINT(cppcoreguidelines-missing-std-forward) rvalues to mutable lvalues
        Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {}) {
        return BSearchIncludesFunc{}(std::ranges::begin(r1), std::ranges::end(r1), std::ranges::begin(r2),
                                     std::ranges::end(r2), std::ref(comp), std::ref(proj1), std::ref(proj2));
    }
};

inline constexpr BSearchIncludesFunc bsearchIncludes;