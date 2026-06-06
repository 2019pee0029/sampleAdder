// Saturating Adder Header - Parametrized with saturation instead of flags
// Template parameter WIDTH allows 8-bit, 16-bit, 32-bit, etc.
// Key difference from parametrized_adder: Result saturates instead of setting flags

#ifndef SATURATING_ADDER_H
#define SATURATING_ADDER_H

#include <systemc.h>
#include <limits>

template<int WIDTH>
SC_MODULE(saturating_adder) {
    typedef typename sc_dt::sc_int<WIDTH> data_type;
    
    sc_in<data_type> a;
    sc_in<data_type> b;
    sc_out<data_type> sum;  // Saturated result only (no overflow/underflow flags)
    
    SC_CTOR(saturating_adder) {
        SC_METHOD(compute_saturated_sum);
        sensitive << a << b;
    }
    
    void compute_saturated_sum() {
        data_type a_val = a.read();
        data_type b_val = b.read();
        
        long long a_extended = (long long)a_val;
        long long b_extended = (long long)b_val;
        long long sum_extended = a_extended + b_extended;
        
        long long max_val = (1LL << (WIDTH - 1)) - 1;
        long long min_val = -(1LL << (WIDTH - 1));
        
        data_type result;
        
        if (sum_extended > max_val) {
            result = (data_type)max_val;
        } else if (sum_extended < min_val) {
            result = (data_type)min_val;
        } else {
            result = (data_type)sum_extended;
        }
        
        sum.write(result);
    }
};

#endif // SATURATING_ADDER_H
