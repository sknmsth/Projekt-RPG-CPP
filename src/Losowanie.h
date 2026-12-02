#pragma once
#include <random>

inline int losujLiczbe(int minVal, int maxVal) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(gen);
}