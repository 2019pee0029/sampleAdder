// Phase 5: Full Arithmetic Logic Unit (ALU)
// Multi-operation ALU with control signals and status flags
// Supports: ADD, SUB, MUL, MAC, AND, OR, XOR, SHL, SHR
// Outputs: result (16-bit) + status flags (overflow, underflow, zero, sign)

#ifndef ALU_H
#define ALU_H

#include <systemc.h>

// Operation Codes
enum AluOpcode {
    ALU_ADD = 0,     // Addition (saturating)
    ALU_SUB = 1,     // Subtraction (saturating)
    ALU_MUL = 2,     // Multiplication (8-bit × 8-bit → 16-bit)
    ALU_MAC = 3,     // Multiply-Accumulate
    ALU_AND = 4,     // Bitwise AND
    ALU_OR  = 5,     // Bitwise OR
    ALU_XOR = 6,     // Bitwise XOR
    ALU_SHL = 7,     // Shift Left (by amount in b[3:0])
    ALU_SHR = 8      // Shift Right (by amount in b[3:0])
};

SC_MODULE(alu_unit) {
    // 16-bit operands
    sc_in<sc_int<16>> a;
    sc_in<sc_int<16>> b;
    
    // Optional 16-bit accumulator for MAC operation
    sc_in<sc_int<16>> accumulator;
    
    // 4-bit opcode to select operation
    sc_in<sc_uint<4>> opcode;
    
    // 16-bit result output
    sc_out<sc_int<16>> result;
    
    // Status flags
    sc_out<bool> overflow;      // Overflow detected (result saturated to max)
    sc_out<bool> underflow;     // Underflow detected (result saturated to min)
    sc_out<bool> zero;          // Result is zero
    sc_out<bool> sign;          // Result is negative
    
    SC_CTOR(alu_unit) {
        SC_METHOD(compute_alu);
        sensitive << a << b << accumulator << opcode;
    }
    
    void compute_alu() {
        sc_int<16> a_val = a.read();
        sc_int<16> b_val = b.read();
        sc_int<16> acc_val = accumulator.read();
        sc_uint<4> op = opcode.read();
        
        sc_int<16> res;
        bool ovf = false;
        bool unf = false;
        
        const sc_int<16> max_16 = 32767;
        const sc_int<16> min_16 = -32768;
        
        switch(op) {
            // ===== ARITHMETIC OPERATIONS (with saturation) =====
            case ALU_ADD: {
                // Addition with saturation
                sc_int<32> sum32 = (sc_int<32>)a_val + (sc_int<32>)b_val;
                if (sum32 > max_16) {
                    res = max_16;
                    ovf = true;
                } else if (sum32 < min_16) {
                    res = min_16;
                    unf = true;
                } else {
                    res = (sc_int<16>)sum32;
                }
                break;
            }
            
            case ALU_SUB: {
                // Subtraction with saturation
                sc_int<32> diff32 = (sc_int<32>)a_val - (sc_int<32>)b_val;
                if (diff32 > max_16) {
                    res = max_16;
                    ovf = true;
                } else if (diff32 < min_16) {
                    res = min_16;
                    unf = true;
                } else {
                    res = (sc_int<16>)diff32;
                }
                break;
            }
            
            case ALU_MUL: {
                // Multiplication: 16-bit × 16-bit → 16-bit (with saturation)
                // This could overflow! We need to detect and saturate
                sc_int<32> prod32 = (sc_int<32>)a_val * (sc_int<32>)b_val;
                if (prod32 > max_16) {
                    res = max_16;
                    ovf = true;
                } else if (prod32 < min_16) {
                    res = min_16;
                    unf = true;
                } else {
                    res = (sc_int<16>)prod32;
                }
                break;
            }
            
            case ALU_MAC: {
                // MAC: (a × b) + accumulator with saturation
                // First multiply (a and b are 16-bit now, so product can be up to 32-bit)
                sc_int<32> prod32 = (sc_int<32>)a_val * (sc_int<32>)b_val;
                
                // Then add accumulator
                sc_int<32> sum32 = prod32 + (sc_int<32>)acc_val;
                
                if (sum32 > max_16) {
                    res = max_16;
                    ovf = true;
                } else if (sum32 < min_16) {
                    res = min_16;
                    unf = true;
                } else {
                    res = (sc_int<16>)sum32;
                }
                break;
            }
            
            // ===== BITWISE OPERATIONS (no saturation) =====
            case ALU_AND: {
                res = a_val & b_val;
                break;
            }
            
            case ALU_OR: {
                res = a_val | b_val;
                break;
            }
            
            case ALU_XOR: {
                res = a_val ^ b_val;
                break;
            }
            
            // ===== SHIFT OPERATIONS =====
            case ALU_SHL: {
                // Shift left by amount in b[3:0] (0-15 positions)
                sc_uint<4> shift_amount = (sc_uint<4>)b_val.range(3, 0).value();
                if (shift_amount == 0) {
                    res = a_val;
                } else {
                    // Check for overflow on left shift
                    sc_int<32> shifted32 = (sc_int<32>)a_val << shift_amount;
                    if (shifted32 > max_16) {
                        res = max_16;
                        ovf = true;
                    } else if (shifted32 < min_16) {
                        res = min_16;
                        unf = true;
                    } else {
                        res = (sc_int<16>)shifted32;
                    }
                }
                break;
            }
            
            case ALU_SHR: {
                // Arithmetic right shift by amount in b[3:0]
                sc_uint<4> shift_amount = (sc_uint<4>)b_val.range(3, 0).value();
                if (shift_amount == 0) {
                    res = a_val;
                } else {
                    res = a_val >> shift_amount;
                }
                break;
            }
            
            default: {
                res = 0;  // Default: output zero
                break;
            }
        }
        
        // Compute status flags
        bool is_zero = (res == 0);
        bool is_negative = (res < 0);
        
        result.write(res);
        overflow.write(ovf);
        underflow.write(unf);
        zero.write(is_zero);
        sign.write(is_negative);
    }
};

#endif // ALU_H
