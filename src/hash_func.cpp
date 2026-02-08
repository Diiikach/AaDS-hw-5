#include "hash_func.h"
#include <cmath>
#include <vector>

HashFuncGen::HashFunc HashFuncGen::create(HashType type, uint32_t seed) {
    switch (type) {
        case HashType::MURMUR3:
            return [seed](const std::string& key) { return murmur3(key, seed); };
        case HashType::FNV1A:
            return [seed](const std::string& key) { return fnv1a(key, seed); };
        case HashType::POLYNOMIAL:
            return [seed](const std::string& key) { return polynomial(key, seed); };
    }
    return [](const std::string&) { return 0u; };
}

uint32_t HashFuncGen::murmur3(const std::string& key, uint32_t seed) {
    const uint8_t* data = reinterpret_cast<const uint8_t*>(key.data());
    size_t len = key.size();
    
    uint32_t h = seed;
    const uint32_t c1 = 0xcc9e2d51;
    const uint32_t c2 = 0x1b873593;
    
    size_t nblocks = len / 4;
    const uint32_t* blocks = reinterpret_cast<const uint32_t*>(data);
    
    for (size_t i = 0; i < nblocks; ++i) {
        uint32_t k = blocks[i];
        
        k *= c1;
        k = (k << 15) | (k >> 17);
        k *= c2;
        
        h ^= k;
        h = (h << 13) | (h >> 19);
        h = h * 5 + 0xe6546b64;
    }
    
    const uint8_t* tail = data + nblocks * 4;
    uint32_t k = 0;
    
    switch (len & 3) {
        case 3: k ^= tail[2] << 16; [[fallthrough]];
        case 2: k ^= tail[1] << 8;  [[fallthrough]];
        case 1: k ^= tail[0];
                k *= c1;
                k = (k << 15) | (k >> 17);
                k *= c2;
                h ^= k;
    }
    
    h ^= static_cast<uint32_t>(len);
    h ^= h >> 16;
    h *= 0x85ebca6b;
    h ^= h >> 13;
    h *= 0xc2b2ae35;
    h ^= h >> 16;
    
    return h;
}

uint32_t HashFuncGen::fnv1a(const std::string& key, uint32_t seed) {
    uint32_t h = 0x811c9dc5 ^ seed;
    const uint32_t prime = 0x01000193;
    
    for (char c : key) {
        h ^= static_cast<uint8_t>(c);
        h *= prime;
    }
    
    return h;
}

uint32_t HashFuncGen::polynomial(const std::string& key, uint32_t seed) {
    uint32_t h = seed;
    const uint32_t base = 31;
    
    for (char c : key) {
        h = h * base + static_cast<uint8_t>(c);
    }
    
    return h;
}

double HashFuncGen::test_uniformity(HashFunc func, 
                                    const std::vector<std::string>& samples,
                                    size_t num_buckets) {
    std::vector<size_t> buckets(num_buckets, 0);
    
    for (const auto& s : samples) {
        uint32_t h = func(s);
        buckets[h % num_buckets]++;
    }
    
    double expected = static_cast<double>(samples.size()) / num_buckets;
    double chi_sq = 0.0;
    
    for (size_t count : buckets) {
        double diff = count - expected;
        chi_sq += (diff * diff) / expected;
    }
    
    return chi_sq / (num_buckets - 1);
}
