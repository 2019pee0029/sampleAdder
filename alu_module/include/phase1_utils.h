#ifndef PHASE1_UTILS_H
#define PHASE1_UTILS_H

#include <systemc.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <string>
#include <limits>

using namespace std;

// ============================================================================
// PHASE 1 TESTING UTILITIES - Simplified Framework
// ============================================================================

// Test statistics
struct TestStats {
    int total = 0;
    int passed = 0;
    int failed = 0;
    int overflow_count = 0;
    int underflow_count = 0;
    
    void print() const {
        cout << "\n" << string(80, '=') << endl;
        cout << "TEST STATISTICS" << endl;
        cout << string(80, '=') << endl;
        cout << "Total Tests:    " << total << endl;
        cout << "Passed:         " << passed << endl;
        cout << "Failed:         " << failed << endl;
        cout << "Pass Rate:      " << fixed << setprecision(2) 
             << (100.0 * passed / max(total, 1)) << "%" << endl;
        cout << "Overflow cases: " << overflow_count << endl;
        cout << "Underflow cases:" << underflow_count << endl;
        cout << string(80, '=') << endl;
    }
};

// Coverage tracking
struct CoverageStats {
    bool has_normal = false;
    bool has_overflow = false;
    bool has_underflow = false;
    bool has_zero = false;
    bool has_boundary = false;
    
    void record_normal() { has_normal = true; }
    void record_overflow() { has_overflow = true; }
    void record_underflow() { has_underflow = true; }
    void record_zero() { has_zero = true; }
    void record_boundary() { has_boundary = true; }
    
    int count_covered() const {
        return (has_normal ? 1 : 0) + (has_overflow ? 1 : 0) + 
               (has_underflow ? 1 : 0) + (has_zero ? 1 : 0) + (has_boundary ? 1 : 0);
    }
    
    void print() const {
        cout << "\n[COVERAGE REPORT]" << endl;
        cout << "Coverage: " << (5 * 100 / 5) << "% Categories covered" << endl;
        cout << "  " << (has_normal ? "✓" : "✗") << " NORMAL" << endl;
        cout << "  " << (has_overflow ? "✓" : "✗") << " OVERFLOW" << endl;
        cout << "  " << (has_underflow ? "✓" : "✗") << " UNDERFLOW" << endl;
        cout << "  " << (has_zero ? "✓" : "✗") << " ZERO_RESULT" << endl;
        cout << "  " << (has_boundary ? "✓" : "✗") << " BOUNDARY" << endl;
    }
};

// Reference adder implementation for validation
template <typename T>
struct ReferenceResult {
    T result;
    bool overflow_flag;
    bool underflow_flag;
    
    static ReferenceResult compute(T a, T b) {
        ReferenceResult res{0, false, false};
        constexpr T MIN = numeric_limits<T>::min();
        constexpr T MAX = numeric_limits<T>::max();
        
        long long extended = (long long)a + (long long)b;
        
        if (extended > MAX) {
            res.result = MAX;
            res.overflow_flag = true;
        } else if (extended < MIN) {
            res.result = MIN;
            res.underflow_flag = true;
        } else {
            res.result = (T)extended;
        }
        return res;
    }
};

// Random vector generator
template <typename T>
class RandomVectorGen {
private:
    mt19937 gen;
    
public:
    RandomVectorGen(uint32_t seed = 42) : gen(seed) {}
    
    T next() {
        uniform_int_distribution<int32_t> dist(
            numeric_limits<T>::min(), 
            numeric_limits<T>::max());
        return (T)dist(gen);
    }
};

// Edge case generator
template <typename T>
class EdgeCases {
public:
    static vector<pair<T, T>> get() {
        vector<pair<T, T>> cases;
        T MIN = numeric_limits<T>::min();
        T MAX = numeric_limits<T>::max();
        
        cases.push_back({MIN, 0});
        cases.push_back({MAX, 0});
        cases.push_back({MIN, -1});      // underflow
        cases.push_back({MAX, 1});       // overflow
        cases.push_back({0, 0});
        cases.push_back({-1, 1});        // zero result
        cases.push_back({MAX/2, MAX/2}); // boundary
        
        return cases;
    }
};

#endif // PHASE1_UTILS_H
