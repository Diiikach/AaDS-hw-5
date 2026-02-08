#pragma once

#include <string>
#include <cstdint>
#include <functional>
#include <random>

enum class HashType {
    MURMUR3,
    FNV1A,
    POLYNOMIAL
};

class HashFuncGen {
public:
    using HashFunc = std::function<uint32_t(const std::string&)>;
    
    static HashFunc create(HashType type, uint32_t seed = 0);
    
    static uint32_t murmur3(const std::string& key, uint32_t seed);
    
    static uint32_t fnv1a(const std::string& key, uint32_t seed);
    
    static uint32_t polynomial(const std::string& key, uint32_t seed);
    
    static double test_uniformity(HashFunc func, 
                                  const std::vector<std::string>& samples,
                                  size_t num_buckets = 256);
};
