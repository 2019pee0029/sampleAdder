// This file contains the header definition for the SystemC module, including class declarations, method signatures, and any necessary includes.

#ifndef ADDER_H
#define ADDER_H

#include <systemc.h>

SC_MODULE(local_Adder) {
    // Ports
    sc_in<int> a;          // Input port for first operand
    sc_in<int> b;          // Input port for second operand
    sc_out<int> sum;       // Output port for the sum

    // Constructor
    SC_CTOR(local_Adder) {
        SC_METHOD(compute_sum);
        sensitive << a << b; // Trigger on changes to a or b
    }

    // Method to compute the sum
    void compute_sum() {
        sum.write(a.read() + b.read());
    }
};

#endif // ADDER_H