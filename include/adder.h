// This file contains the header definition for the SystemC module, including class declarations, method signatures, and any necessary includes.

#ifndef ADDER_H
#define ADDER_H

#include <systemc.h>

SC_MODULE(local_Adder) {
    // Ports
    sc_in<sc_int<4>> a;          // Input port for first operand (4-bit signed)
    sc_in<sc_int<4>> b;          // Input port for second operand (4-bit signed)
    sc_out<sc_int<4>> sum;       // Output port for the sum (4-bit signed)

    // Method declaration
    void compute_sum();

    // Constructor
    SC_CTOR(local_Adder) {
        SC_METHOD(compute_sum);
        sensitive << a << b; // Trigger on changes to a or b
    }
};

#endif // ADDER_H