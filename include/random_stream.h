#pragma once

#include <string>
#include <vector>
#include <random>
#include <cstdint>

class RandomStreamGen {
public:
    RandomStreamGen(size_t stream_size, uint32_t seed = 42);
    
    // Генерирует весь поток
    std::vector<std::string> generate();
    
    // Возвращает часть потока (0.0 - 1.0)
    std::vector<std::string> get_portion(double fraction);
    
    // Разбивает поток на части с заданным шагом (например, 0.1 = 10%)
    std::vector<std::vector<std::string>> split(double step);
    
    size_t size() const { return stream_size_; }

private:
    std::string generate_string();
    
    size_t stream_size_;
    std::mt19937 rng_;
    std::vector<std::string> cached_stream_;
    
    static const std::string ALPHABET;
};
