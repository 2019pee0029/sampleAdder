// Parametrized Adder Header - Supports configurable bit width and data types
// Template parameter WIDTH allows 8-bit, 16-bit, 32-bit, 64-bit, etc.

#ifndef PARAMETRIZED_ADDER_H
#define PARAMETRIZED_ADDER_H

#include <systemc.h>
#include <limits>

// Template-based Parametrized Adder Module
template<int WIDTH>
SC_MODULE(parametrized_adder) {
    // Type definitions based on WIDTH
    typedef typename sc_dt::sc_int<WIDTH> data_type;
    
    // Input ports
    sc_in<data_type> a;
    sc_in<data_type> b;
    
    // Output ports (same width as inputs)
    sc_out<data_type> sum;
    sc_out<bool> overflow;     // Flag: overflow occurred
    sc_out<bool> underflow;    // Flag: underflow occurred
    
    // Constructor
    SC_CTOR(parametrized_adder) {
        SC_METHOD(compute_sum_with_flags);
        sensitive << a << b;
    }
    
    // Method to compute sum with overflow/underflow detection
    void compute_sum_with_flags() {
        data_type a_val = a.read();
        data_type b_val = b.read();
        
        // Extended computation to detect overflow/underflow
        // Use a wider type to detect when result exceeds range
        long long a_extended = (long long)a_val;
        long long b_extended = (long long)b_val;
        long long sum_extended = a_extended + b_extended;
        
        // Compute min/max values for this WIDTH
        long long max_val = (1LL << (WIDTH - 1)) - 1;  // 2^(WIDTH-1) - 1
        long long min_val = -(1LL << (WIDTH - 1));     // -2^(WIDTH-1)
        
        // Detect overflow/underflow and saturate
        bool ov = false;
        bool uf = false;
        data_type result;
        
        if (sum_extended > max_val) {
            result = (data_type)max_val;
            ov = true;
        } else if (sum_extended < min_val) {
            result = (data_type)min_val;
            uf = true;
        } else {
            result = (data_type)sum_extended;
        }
        
        sum.write(result);
        overflow.write(ov);
        underflow.write(uf);
    }
};

#endif // PARAMETRIZED_ADDER_H
