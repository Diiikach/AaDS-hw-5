#include "random_stream.h"

const std::string RandomStreamGen::ALPHABET = 
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

RandomStreamGen::RandomStreamGen(size_t stream_size, uint32_t seed)
    : stream_size_(stream_size), rng_(seed) {}

std::string RandomStreamGen::generate_string() {
    std::uniform_int_distribution<size_t> len_dist(1, 30);
    std::uniform_int_distribution<size_t> char_dist(0, ALPHABET.size() - 1);
    
    size_t len = len_dist(rng_);
    std::string result;
    result.reserve(len);
    
    for (size_t i = 0; i < len; ++i) {
        result += ALPHABET[char_dist(rng_)];
    }
    return result;
}

std::vector<std::string> RandomStreamGen::generate() {
    if (!cached_stream_.empty()) {
        return cached_stream_;
    }
    
    cached_stream_.reserve(stream_size_);
    for (size_t i = 0; i < stream_size_; ++i) {
        cached_stream_.push_back(generate_string());
    }
    return cached_stream_;
}

std::vector<std::string> RandomStreamGen::get_portion(double fraction) {
    if (cached_stream_.empty()) {
        generate();
    }
    
    size_t count = static_cast<size_t>(stream_size_ * fraction);
    return std::vector<std::string>(cached_stream_.begin(), 
                                    cached_stream_.begin() + count);
}

std::vector<std::vector<std::string>> RandomStreamGen::split(double step) {
    if (cached_stream_.empty()) {
        generate();
    }
    
    std::vector<std::vector<std::string>> parts;
    
    for (double frac = step; frac <= 1.0 + 1e-9; frac += step) {
        size_t count = static_cast<size_t>(stream_size_ * std::min(frac, 1.0));
        parts.emplace_back(cached_stream_.begin(), cached_stream_.begin() + count);
    }
    
    return parts;
}
