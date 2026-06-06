#include <systemc.h>
#include "parametrized_adder.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Testbench Module
SC_MODULE(tb_parametrized_adder) {
    // Test signals for 8-bit
    sc_signal<sc_int<8>> sig_a_8, sig_b_8, sig_sum_8;
    sc_signal<bool> sig_ov_8, sig_uf_8;
    
    // Test signals for 16-bit
    sc_signal<sc_int<16>> sig_a_16, sig_b_16, sig_sum_16;
    sc_signal<bool> sig_ov_16, sig_uf_16;
    
    // Test signals for 32-bit
    sc_signal<sc_int<32>> sig_a_32, sig_b_32, sig_sum_32;
    sc_signal<bool> sig_ov_32, sig_uf_32;
    
    // Adder instances for different bit widths
    parametrized_adder<8>* adder_8bit;
    parametrized_adder<16>* adder_16bit;
    parametrized_adder<32>* adder_32bit;
    
    // Test counter
    int test_count;
    int pass_count;
    
    // Test process
    void testbench_process() {
        test_count = 0;
        pass_count = 0;
        
        cout << "\n" << string(80, '=') << endl;
        cout << "         PARAMETRIZED ADDER - MULTI-WIDTH TEST SUITE" << endl;
        cout << string(80, '=') << "\n" << endl;
        
        // Test 8-bit adder
        test_8bit_adder();
        
        wait(1, SC_NS);
        
        // Test 16-bit adder
        test_16bit_adder();
        
        wait(1, SC_NS);
        
        // Test 32-bit adder
        test_32bit_adder();
        
        // Print summary
        print_summary();
        
        sc_stop();
    }
    
    // Test 8-bit adder with various cases
    void test_8bit_adder() {
        cout << "\n" << string(80, '-') << endl;
        cout << "8-BIT SIGNED ADDER TESTS (Range: -128 to 127)" << endl;
        cout << string(80, '-') << endl;
        cout << "Format: A + B = Result [Expected] {STATUS}\n" << endl;
        
        struct TestCase {
            int a, b, expected;
            const char* description;
        };
        
        TestCase tests[] = {
            {0, 0, 0, "Zero + Zero"},
            {1, 1, 2, "Positive + Positive"},
            {-1, -1, -2, "Negative + Negative"},
            {100, 27, 127, "Overflow boundary (100 + 27 = 127)"},
            {100, 28, 127, "Overflow case (100 + 28 > 127)"},
            {-100, -28, -128, "Underflow boundary (-100 - 28 = -128)"},
            {-100, -29, -128, "Underflow case (-100 - 29 < -128)"},
            {50, -50, 0, "Positive + Negative (cancel)"},
            {127, 1, 127, "Max + 1 (overflow)"},
            {-128, -1, -128, "Min - 1 (underflow)"},
        };
        
        for (const auto& test : tests) {
            sig_a_8.write(test.a);
            sig_b_8.write(test.b);
            wait(1, SC_NS);
            
            int result = sig_sum_8.read();
            bool overflow = sig_ov_8.read();
            bool underflow = sig_uf_8.read();
            
            test_count++;
            bool pass = (result == test.expected);
            if (pass) pass_count++;
            
            cout << setw(4) << test.a << " + " << setw(4) << test.b 
                 << " = " << setw(4) << result 
                 << " [" << setw(4) << test.expected << "] ";
            
            if (overflow) cout << "{OVERFLOW}";
            else if (underflow) cout << "{UNDERFLOW}";
            else cout << "{OK}";
            
            cout << " [" << (pass ? "PASS" : "FAIL") << "] ";
            cout << test.description << endl;
        }
    }
    
    // Test 16-bit adder
    void test_16bit_adder() {
        cout << "\n" << string(80, '-') << endl;
        cout << "16-BIT SIGNED ADDER TESTS (Range: -32768 to 32767)" << endl;
        cout << string(80, '-') << endl;
        cout << "Format: A + B = Result [Expected] {STATUS}\n" << endl;
        
        struct TestCase {
            int a, b, expected;
            const char* description;
        };
        
        TestCase tests[] = {
            {0, 0, 0, "Zero + Zero"},
            {1000, 2000, 3000, "Positive + Positive"},
            {-1000, -2000, -3000, "Negative + Negative"},
            {20000, 12767, 32767, "Overflow boundary"},
            {20000, 12768, 32767, "Overflow case"},
            {-20000, -12768, -32768, "Underflow boundary"},
            {-20000, -12769, -32768, "Underflow case"},
            {32767, 1, 32767, "Max + 1 (overflow)"},
            {-32768, -1, -32768, "Min - 1 (underflow)"},
            {10000, -10000, 0, "Cancel out"},
        };
        
        for (const auto& test : tests) {
            sig_a_16.write(test.a);
            sig_b_16.write(test.b);
            wait(1, SC_NS);
            
            int result = sig_sum_16.read();
            bool overflow = sig_ov_16.read();
            bool underflow = sig_uf_16.read();
            
            test_count++;
            bool pass = (result == test.expected);
            if (pass) pass_count++;
            
            cout << setw(6) << test.a << " + " << setw(6) << test.b 
                 << " = " << setw(6) << result 
                 << " [" << setw(6) << test.expected << "] ";
            
            if (overflow) cout << "{OVERFLOW}";
            else if (underflow) cout << "{UNDERFLOW}";
            else cout << "{OK}";
            
            cout << " [" << (pass ? "PASS" : "FAIL") << "] ";
            cout << test.description << endl;
        }
    }
    
    // Test 32-bit adder
    void test_32bit_adder() {
        cout << "\n" << string(80, '-') << endl;
        cout << "32-BIT SIGNED ADDER TESTS (Range: -2147483648 to 2147483647)" << endl;
        cout << string(80, '-') << endl;
        cout << "Format: A + B = Result [Expected] {STATUS}\n" << endl;
        
        struct TestCase {
            long long a, b, expected;
            const char* description;
        };
        
        TestCase tests[] = {
            {0LL, 0LL, 0LL, "Zero + Zero"},
            {1000000LL, 2000000LL, 3000000LL, "Large positive + large positive"},
            {-1000000LL, -2000000LL, -3000000LL, "Large negative + large negative"},
            {2000000000LL, 147483647LL, 2147483647LL, "Overflow boundary"},
            {2000000000LL, 147483648LL, 2147483647LL, "Overflow case"},
            {-2000000000LL, -147483648LL, -2147483648LL, "Underflow boundary"},
            {-2000000000LL, -147483649LL, -2147483648LL, "Underflow case"},
            {2147483647LL, 1LL, 2147483647LL, "Max + 1 (overflow)"},
            {-2147483648LL, -1LL, -2147483648LL, "Min - 1 (underflow)"},
            {1000000000LL, -1000000000LL, 0LL, "Cancel out"},
        };
        
        for (const auto& test : tests) {
            sig_a_32.write((int)test.a);
            sig_b_32.write((int)test.b);
            wait(1, SC_NS);
            
            long long result = sig_sum_32.read();
            bool overflow = sig_ov_32.read();
            bool underflow = sig_uf_32.read();
            
            test_count++;
            bool pass = (result == test.expected);
            if (pass) pass_count++;
            
            cout << setw(12) << test.a << " + " << setw(12) << test.b 
                 << " = " << setw(12) << result 
                 << " [" << setw(12) << test.expected << "] ";
            
            if (overflow) cout << "{OVERFLOW}";
            else if (underflow) cout << "{UNDERFLOW}";
            else cout << "{OK}";
            
            cout << " [" << (pass ? "PASS" : "FAIL") << "] ";
            cout << test.description << endl;
        }
    }
    
    void print_summary() {
        cout << "\n" << string(80, '=') << endl;
        cout << "TEST SUMMARY" << endl;
        cout << string(80, '=') << endl;
        cout << "Total Tests Run: " << test_count << endl;
        cout << "Tests Passed:    " << pass_count << endl;
        cout << "Tests Failed:    " << (test_count - pass_count) << endl;
        cout << "Success Rate:    " << fixed << setprecision(2) 
             << (100.0 * pass_count / test_count) << "%" << endl;
        cout << string(80, '=') << "\n" << endl;
    }
    
    // Constructor
    SC_CTOR(tb_parametrized_adder) {
        // Instantiate 8-bit adder
        adder_8bit = new parametrized_adder<8>("adder_8bit");
        adder_8bit->a(sig_a_8);
        adder_8bit->b(sig_b_8);
        adder_8bit->sum(sig_sum_8);
        adder_8bit->overflow(sig_ov_8);
        adder_8bit->underflow(sig_uf_8);
        
        // Instantiate 16-bit adder
        adder_16bit = new parametrized_adder<16>("adder_16bit");
        adder_16bit->a(sig_a_16);
        adder_16bit->b(sig_b_16);
        adder_16bit->sum(sig_sum_16);
        adder_16bit->overflow(sig_ov_16);
        adder_16bit->underflow(sig_uf_16);
        
        // Instantiate 32-bit adder
        adder_32bit = new parametrized_adder<32>("adder_32bit");
        adder_32bit->a(sig_a_32);
        adder_32bit->b(sig_b_32);
        adder_32bit->sum(sig_sum_32);
        adder_32bit->overflow(sig_ov_32);
        adder_32bit->underflow(sig_uf_32);
        
        SC_THREAD(testbench_process);
    }
    
    // Destructor
    ~tb_parametrized_adder() {
        delete adder_8bit;
        delete adder_16bit;
        delete adder_32bit;
    }
};

// Main entry point
int sc_main(int argc, char* argv[]) {
    tb_parametrized_adder testbench("tb_parametrized_adder");
    sc_start();
    return 0;
}
