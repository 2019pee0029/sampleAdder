// 8-bit Multiplier Module
// Inputs: Two 8-bit signed integers
// Output: 16-bit signed product (no overflow possible with 16-bit output)

#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include <systemc.h>

SC_MODULE(multiplier_8bit) {
    // 8-bit signed inputs
    sc_in<sc_int<8>> a;
    sc_in<sc_int<8>> b;
    
    // 16-bit signed output (product always fits)
    sc_out<sc_int<16>> product;
    
    SC_CTOR(multiplier_8bit) {
        SC_METHOD(compute_product);
        sensitive << a << b;
    }
    
    void compute_product() {
        sc_int<8> a_val = a.read();
        sc_int<8> b_val = b.read();
        
        // Compute product in 16-bit to avoid overflow
        sc_int<16> prod = (sc_int<16>)a_val * (sc_int<16>)b_val;
        
        product.write(prod);
    }
};

#endif // MULTIPLIER_H
