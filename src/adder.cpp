#include "adder.h"

// This file contains the implementation of the SystemC module defined in adder.h, including method definitions and any necessary logic for the adder functionality.

// Method to compute the sum
void local_Adder::compute_sum() {
    // Compute the sum of a and b and write it to the sum output port
    sum.write(a.read() + b.read());
}