#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <functional>
#include <unordered_set>

class HyperLogLog {
public:
    using HashFunc = std::function<uint32_t(const std::string&)>;
    
    HyperLogLog(uint8_t B, HashFunc hash_func);
    
    void add(const std::string& item);
    
    double estimate() const;
    
    void reset();
    
    uint8_t get_B() const { return B_; }
    size_t num_registers() const { return m_; }
    size_t memory_bytes() const { return registers_.size(); }

private:
    static uint8_t count_leading_zeros(uint32_t x, uint8_t max_bits);
    
    uint8_t B_;
    size_t m_;
    double alpha_;
    HashFunc hash_;
    std::vector<uint8_t> registers_;
};

class HyperLogLogPlusPlus {
public:
    using HashFunc = std::function<uint32_t(const std::string&)>;
    
    HyperLogLogPlusPlus(uint8_t B, HashFunc hash_func);
    
    void add(const std::string& item);
    double estimate() const;
    void reset();
    
    uint8_t get_B() const { return B_; }
    size_t memory_bytes() const { return registers_.size(); }

private:
    static uint8_t count_leading_zeros(uint32_t x, uint8_t max_bits);
    double linear_counting(size_t num_zeros) const;
    
    uint8_t B_;
    size_t m_;
    double alpha_;
    HashFunc hash_;
    std::vector<uint8_t> registers_;
};

class ExactCounter {
public:
    void add(const std::string& item);
    size_t count() const;
    void reset();

private:
    std::unordered_set<std::string> seen_;
};
