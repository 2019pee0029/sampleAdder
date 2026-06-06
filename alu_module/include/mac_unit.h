// Phase 4: MAC Unit (Multiply-Accumulate)
// Combines: 8-bit multiplier + 16-bit saturating adder
// Operation: result = (a × b) + accumulator with 16-bit saturation
// Inputs: a (8-bit), b (8-bit), accumulator (16-bit)
// Output: result (16-bit) - saturated sum

#ifndef MAC_UNIT_H
#define MAC_UNIT_H

#include <systemc.h>
#include <limits>

SC_MODULE(mac_unit) {
    // 8-bit operands for multiplication
    sc_in<sc_int<8>> a;
    sc_in<sc_int<8>> b;
    
    // 16-bit accumulator input
    sc_in<sc_int<16>> accumulator;
    
    // 16-bit saturated output
    sc_out<sc_int<16>> result;
    
    SC_CTOR(mac_unit) {
        SC_METHOD(compute_mac);
        sensitive << a << b << accumulator;
    }
    
    void compute_mac() {
        sc_int<8> a_val = a.read();
        sc_int<8> b_val = b.read();
        sc_int<16> acc_val = accumulator.read();
        
        // Step 1: Multiply a × b in 16-bit domain to capture full product
        sc_int<16> product = (sc_int<16>)a_val * (sc_int<16>)b_val;
        
        // Step 2: Add accumulator to product, using extended precision
        // Use 32-bit intermediate to detect overflow/underflow
        sc_int<32> extended_sum = (sc_int<32>)product + (sc_int<32>)acc_val;
        
        // Step 3: Saturate to 16-bit range
        sc_int<16> max_val = (1 << 15) - 1;  // 32767 for 16-bit signed
        sc_int<16> min_val = -(1 << 15);     // -32768 for 16-bit signed
        
        sc_int<16> saturated_result;
        
        if (extended_sum > max_val) {
            saturated_result = max_val;
        } else if (extended_sum < min_val) {
            saturated_result = min_val;
        } else {
            saturated_result = (sc_int<16>)extended_sum;
        }
        
        result.write(saturated_result);
    }
};

#endif // MAC_UNIT_H
