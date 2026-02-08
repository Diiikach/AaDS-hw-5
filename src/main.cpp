#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <numeric>

#include "random_stream.h"
#include "hash_func.h"
#include "hyperloglog.h"

struct Stats {
    double mean;
    double stddev;
};

Stats calculate_stats(const std::vector<double>& values) {
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    double mean = sum / values.size();
    
    double sq_sum = 0.0;
    for (double v : values) {
        sq_sum += (v - mean) * (v - mean);
    }
    double stddev = std::sqrt(sq_sum / values.size());
    
    return {mean, stddev};
}

void test_hash_uniformity() {
    std::cout << "=== Тест равномерности хеш-функций ===\n";
    
    RandomStreamGen gen(100000, 123);
    auto stream = gen.generate();
    
    auto murmur = HashFuncGen::create(HashType::MURMUR3, 42);
    auto fnv = HashFuncGen::create(HashType::FNV1A, 42);
    auto poly = HashFuncGen::create(HashType::POLYNOMIAL, 42);
    
    double chi_murmur = HashFuncGen::test_uniformity(murmur, stream);
    double chi_fnv = HashFuncGen::test_uniformity(fnv, stream);
    double chi_poly = HashFuncGen::test_uniformity(poly, stream);
    
    std::cout << "MurmurHash3:  chi^2/df = " << chi_murmur << "\n";
    std::cout << "FNV-1a:       chi^2/df = " << chi_fnv << "\n";
    std::cout << "Polynomial:   chi^2/df = " << chi_poly << "\n";
    std::cout << "(Ближе к 1 — лучше)\n\n";
}

void test_B_selection() {
    std::cout << "=== Подбор оптимального B ===\n";
    
    RandomStreamGen gen(50000, 42);
    auto stream = gen.generate();
    auto hash = HashFuncGen::create(HashType::MURMUR3, 42);
    
    ExactCounter exact;
    for (const auto& s : stream) {
        exact.add(s);
    }
    size_t true_count = exact.count();
    
    std::cout << "Точное значение: " << true_count << "\n\n";
    std::cout << std::setw(4) << "B" 
              << std::setw(12) << "Регистров"
              << std::setw(12) << "Оценка"
              << std::setw(12) << "Ошибка %"
              << std::setw(12) << "Теор. ошибка\n";
    
    for (uint8_t B = 4; B <= 14; ++B) {
        HyperLogLog hll(B, hash);
        for (const auto& s : stream) {
            hll.add(s);
        }
        
        double estimate = hll.estimate();
        double error = std::abs(estimate - true_count) / true_count * 100.0;
        double theoretical = 1.04 / std::sqrt(1 << B) * 100.0;
        
        std::cout << std::setw(4) << (int)B 
                  << std::setw(12) << hll.num_registers()
                  << std::setw(12) << std::fixed << std::setprecision(0) << estimate
                  << std::setw(11) << std::setprecision(2) << error << "%"
                  << std::setw(11) << theoretical << "%\n";
    }
    std::cout << "\n";
}

void run_experiment(const std::string& output_file) {
    std::cout << "=== Эксперимент: сравнение HLL и точного подсчёта ===\n";
    
    std::ofstream out(output_file);
    out << "stream_id,step,stream_size,exact,hll_estimate,hll_pp_estimate\n";
    
    const int NUM_STREAMS = 10;
    const size_t STREAM_SIZE = 100000;
    const double STEP = 0.1;
    const uint8_t B = 10;  // 1024 регистра
    
    auto hash = HashFuncGen::create(HashType::MURMUR3, 42);
    
    for (int stream_id = 0; stream_id < NUM_STREAMS; ++stream_id) {
        RandomStreamGen gen(STREAM_SIZE, 100 + stream_id);
        auto parts = gen.split(STEP);
        
        int step = 1;
        for (const auto& part : parts) {
            HyperLogLog hll(B, hash);
            HyperLogLogPlusPlus hll_pp(B, hash);
            ExactCounter exact;
            
            for (const auto& s : part) {
                hll.add(s);
                hll_pp.add(s);
                exact.add(s);
            }
            
            out << stream_id << ","
                << step << ","
                << part.size() << ","
                << exact.count() << ","
                << std::fixed << std::setprecision(2) << hll.estimate() << ","
                << hll_pp.estimate() << "\n";
            
            ++step;
        }
        
        std::cout << "Поток " << stream_id + 1 << "/" << NUM_STREAMS << " готов\n";
    }
    
    out.close();
    std::cout << "Результаты записаны в " << output_file << "\n\n";
}

void run_statistics(const std::string& output_file) {
    std::cout << "=== Статистика по нескольким запускам ===\n";
    
    std::ofstream out(output_file);
    out << "step,stream_size,mean_exact,mean_hll,stddev_hll,mean_hll_pp,stddev_hll_pp\n";
    
    const int NUM_STREAMS = 50;
    const size_t STREAM_SIZE = 100000;
    const double STEP = 0.1;
    const uint8_t B = 10;
    
    auto hash = HashFuncGen::create(HashType::MURMUR3, 42);
    
    // Собираем данные по шагам
    std::vector<std::vector<double>> exact_by_step(10);
    std::vector<std::vector<double>> hll_by_step(10);
    std::vector<std::vector<double>> hll_pp_by_step(10);
    
    for (int stream_id = 0; stream_id < NUM_STREAMS; ++stream_id) {
        RandomStreamGen gen(STREAM_SIZE, 1000 + stream_id);
        auto parts = gen.split(STEP);
        
        for (size_t step = 0; step < parts.size(); ++step) {
            const auto& part = parts[step];
            
            HyperLogLog hll(B, hash);
            HyperLogLogPlusPlus hll_pp(B, hash);
            ExactCounter exact;
            
            for (const auto& s : part) {
                hll.add(s);
                hll_pp.add(s);
                exact.add(s);
            }
            
            exact_by_step[step].push_back(exact.count());
            hll_by_step[step].push_back(hll.estimate());
            hll_pp_by_step[step].push_back(hll_pp.estimate());
        }
        
        if ((stream_id + 1) % 10 == 0) {
            std::cout << "Обработано " << stream_id + 1 << "/" << NUM_STREAMS << " потоков\n";
        }
    }
    
    // Записываем статистику
    for (size_t step = 0; step < 10; ++step) {
        auto exact_stats = calculate_stats(exact_by_step[step]);
        auto hll_stats = calculate_stats(hll_by_step[step]);
        auto hll_pp_stats = calculate_stats(hll_pp_by_step[step]);
        
        size_t stream_size = static_cast<size_t>(STREAM_SIZE * (step + 1) * STEP);
        
        out << step + 1 << ","
            << stream_size << ","
            << std::fixed << std::setprecision(2)
            << exact_stats.mean << ","
            << hll_stats.mean << ","
            << hll_stats.stddev << ","
            << hll_pp_stats.mean << ","
            << hll_pp_stats.stddev << "\n";
    }
    
    out.close();
    std::cout << "Статистика записана в " << output_file << "\n\n";
}

void theoretical_analysis() {
    std::cout << "=== Теоретические оценки ===\n";
    
    const uint8_t B = 10;
    size_t m = 1 << B;
    
    double err_104 = 1.04 / std::sqrt(m);
    double err_132 = 1.30 / std::sqrt(m);
    
    std::cout << "B = " << (int)B << ", m = " << m << " регистров\n";
    std::cout << "Память: " << m << " байт (" << m / 1024.0 << " KB)\n";
    std::cout << "Теоретическая ошибка 1.04/sqrt(m): " << err_104 * 100 << "%\n";
    std::cout << "Теоретическая ошибка 1.30/sqrt(m): " << err_132 * 100 << "%\n\n";
}

int main() {
    std::cout << "HyperLogLog Analysis\n";
    std::cout << "====================\n\n";
    
    test_hash_uniformity();
    test_B_selection();
    theoretical_analysis();
    
    run_experiment("../data/experiment.csv");
    run_statistics("../data/statistics.csv");
    
    std::cout << "Готово!\n";
    return 0;
}
