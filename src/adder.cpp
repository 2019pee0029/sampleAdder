#include "adder.h"

// This file contains the implementation of the SystemC module defined in adder.h, including method definitions and any necessary logic for the adder functionality.

// Method to compute the sum with saturation support for 4-bit signed integers
void local_Adder::compute_sum() {
    // Compute the sum of a and b
    int temp_sum = (int)a.read() + (int)b.read();
    
    // Apply saturation for 4-bit signed integer range (-8 to 7)
    if (temp_sum > 7) {
        // Saturate to maximum value (7)
        sum.write(7);
    } else if (temp_sum < -8) {
        // Saturate to minimum value (-8)
        sum.write(-8);
    } else {
        // Result fits in 4-bit range, write as is
        sum.write(temp_sum);
    }
}