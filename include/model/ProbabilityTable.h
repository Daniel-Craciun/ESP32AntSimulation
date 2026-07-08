#pragma once

#include <vector>
#include <tuple>

template <typename T>
class ProbabilityTable {
    private:
        std::vector<std::tuple<float, T>> distribution;
    public:
        ProbabilityTable(std::vector<std::tuple<float, T>> distribution);
        T sample();
};