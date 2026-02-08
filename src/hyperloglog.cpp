#include "hyperloglog.h"
#include <cmath>
#include <algorithm>

HyperLogLog::HyperLogLog(uint8_t B, HashFunc hash_func)
    : B_(B), m_(1u << B), hash_(hash_func) {
    
    registers_.resize(m_, 0);
    
    if (m_ == 16) {
        alpha_ = 0.673;
    } else if (m_ == 32) {
        alpha_ = 0.697;
    } else if (m_ == 64) {
        alpha_ = 0.709;
    } else {
        alpha_ = 0.7213 / (1.0 + 1.079 / m_);
    }
}

void HyperLogLog::add(const std::string& item) {
    uint32_t h = hash_(item);
    
    size_t idx = h >> (32 - B_);
    
    uint32_t w = h << B_;
    
    uint8_t rho = count_leading_zeros(w, 32 - B_) + 1;
    
    registers_[idx] = std::max(registers_[idx], rho);
}

double HyperLogLog::estimate() const {
    double sum = 0.0;
    for (uint8_t reg : registers_) {
        sum += std::pow(2.0, -static_cast<double>(reg));
    }
    
    double raw_estimate = alpha_ * m_ * m_ / sum;
    
    if (raw_estimate <= 2.5 * m_) {
        size_t V = std::count(registers_.begin(), registers_.end(), 0);
        if (V > 0) {
            raw_estimate = m_ * std::log(static_cast<double>(m_) / V);
        }
    }
    
    double two32 = std::pow(2.0, 32);
    if (raw_estimate > two32 / 30.0) {
        raw_estimate = -two32 * std::log(1.0 - raw_estimate / two32);
    }
    
    return raw_estimate;
}

void HyperLogLog::reset() {
    std::fill(registers_.begin(), registers_.end(), 0);
}

uint8_t HyperLogLog::count_leading_zeros(uint32_t x, uint8_t max_bits) {
    if (x == 0) return max_bits;
    
    uint8_t count = 0;
    uint32_t mask = 1u << 31;
    
    while ((x & mask) == 0 && count < max_bits) {
        count++;
        mask >>= 1;
    }
    
    return count;
}

HyperLogLogPlusPlus::HyperLogLogPlusPlus(uint8_t B, HashFunc hash_func)
    : B_(B), m_(1u << B), hash_(hash_func) {
    
    registers_.resize(m_, 0);
    
    if (m_ == 16) {
        alpha_ = 0.673;
    } else if (m_ == 32) {
        alpha_ = 0.697;
    } else if (m_ == 64) {
        alpha_ = 0.709;
    } else {
        alpha_ = 0.7213 / (1.0 + 1.079 / m_);
    }
}

void HyperLogLogPlusPlus::add(const std::string& item) {
    uint32_t h = hash_(item);
    size_t idx = h >> (32 - B_);
    uint32_t w = h << B_;
    uint8_t rho = count_leading_zeros(w, 32 - B_) + 1;
    registers_[idx] = std::max(registers_[idx], rho);
}

double HyperLogLogPlusPlus::linear_counting(size_t num_zeros) const {
    return m_ * std::log(static_cast<double>(m_) / num_zeros);
}

double HyperLogLogPlusPlus::estimate() const {
    double sum = 0.0;
    size_t num_zeros = 0;
    
    for (uint8_t reg : registers_) {
        sum += std::pow(2.0, -static_cast<double>(reg));
        if (reg == 0) num_zeros++;
    }
    
    double raw = alpha_ * m_ * m_ / sum;
    
    double threshold = 5.0 * m_;
    
    if (raw <= threshold && num_zeros > 0) {
        return linear_counting(num_zeros);
    }
    
    return raw;
}

void HyperLogLogPlusPlus::reset() {
    std::fill(registers_.begin(), registers_.end(), 0);
}

uint8_t HyperLogLogPlusPlus::count_leading_zeros(uint32_t x, uint8_t max_bits) {
    if (x == 0) return max_bits;
    
    uint8_t count = 0;
    uint32_t mask = 1u << 31;
    
    while ((x & mask) == 0 && count < max_bits) {
        count++;
        mask >>= 1;
    }
    
    return count;
}

void ExactCounter::add(const std::string& item) {
    seen_.insert(item);
}

size_t ExactCounter::count() const {
    return seen_.size();
}

void ExactCounter::reset() {
    seen_.clear();
}
