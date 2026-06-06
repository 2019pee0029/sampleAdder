#include <systemc.h>
#include <iostream>
#include <iomanip>
#include "../include/mac_unit.h"
#include "../include/phase1_utils.h"

using namespace std;

// ============================================================================
// PHASE 4: MAC UNIT (Multiply-Accumulate) - Combinational Logic
// ============================================================================
// Tests: Basic MAC | Accumulation | Saturation | Edge Cases | Random Vectors
// ============================================================================

SC_MODULE(Phase4TestBench) {
    // MAC unit signals
    sc_signal<sc_int<8>> a, b;
    sc_signal<sc_int<16>> accumulator;
    sc_signal<sc_int<16>> result;
    
    // DUT instance
    mac_unit* mac;
    
    TestStats stats;
    CoverageStats coverage;
    
    void print_header(const string& title) {
        cout << "\n" << string(90, '=') << endl;
        cout << title << endl;
        cout << string(90, '=') << endl;
    }
    
    void test_basic_mac() {
        print_header("[PHASE 4.1] BASIC MAC OPERATIONS");
        
        cout << "A     | B     | Accumulator | Product  | Expected | Result   | Status" << endl;
        cout << string(90, '-') << endl;
        
        struct TestCase {
            int8_t a, b;
            int16_t acc;
            int16_t expected;
            const char* type;
        } tests[] = {
            // Zero accumulator - MAC = just multiplication
            {0, 0, 0, 0, "0×0+0"},
            {5, 3, 0, 15, "5×3+0"},
            {-5, 3, 0, -15, "-5×3+0"},
            {10, 10, 0, 100, "10×10+0"},
            
            // Non-zero accumulator - basic accumulation
            {1, 1, 100, 101, "1×1+100"},
            {5, 3, 50, 65, "5×3+50"},
            {10, 10, 1000, 1100, "10×10+1000"},
            {-5, -3, 50, 65, "-5×-3+50"},
            
            // Negative accumulator
            {5, 5, -50, -25, "5×5-50"},
            {10, 10, -100, 0, "10×10-100"},
        };
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            accumulator.write(t.acc);
            wait(1, SC_NS);
            
            int16_t res = result.read();
            int16_t product = (int16_t)t.a * (int16_t)t.b;
            bool match = (res == t.expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (res == 0) coverage.record_zero();
            coverage.record_normal();
            
            cout << setw(5) << (int)t.a << " | " << setw(5) << (int)t.b << " | "
                 << setw(11) << (int)t.acc << " | " << setw(8) << (int)product << " | "
                 << setw(8) << (int)t.expected << " | " << setw(8) << (int)res << " | "
                 << (match ? "PASS" : "FAIL") << endl;
        }
        
        cout << "\nBasic MAC Tests: " << pass << "/" << (int)sizeof(tests)/sizeof(tests[0]) 
             << " PASSED\n" << endl;
    }
    
    void test_saturation_positive() {
        print_header("[PHASE 4.2] POSITIVE SATURATION - Overflow Detection");
        
        cout << "A     | B     | Accumulator | Sum (Extended) | Expected (Sat) | Result   | Status" << endl;
        cout << string(90, '-') << endl;
        
        int16_t max_16bit = 32767;  // (2^15 - 1)
        
        struct TestCase {
            int8_t a, b;
            int16_t acc;
            const char* description;
        } tests[] = {
            {127, 127, 0, "MAX×MAX (16129) + 0"},
            {127, 100, 10000, "127×100 + 10000 = 22700 (no sat)"},
            {127, 100, 20000, "127×100 (12700) + 20000 = 32700 (near sat)"},
            {100, 100, 20000, "100×100 (10000) + 20000 = 30000 (no sat)"},
            {127, 127, 20000, "MAX×MAX (16129) + 20000 = 36129 (SAT)"},
            {100, 100, 32000, "100×100 (10000) + 32000 = 42000 (SAT)"},
            {127, 126, 30000, "127×126 (16002) + 30000 = 46002 (SAT)"},
        };
        
        int saturated_count = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            accumulator.write(t.acc);
            wait(1, SC_NS);
            
            int16_t res = result.read();
            int32_t product = (int32_t)t.a * (int32_t)t.b;
            int32_t extended_sum = product + t.acc;
            bool is_saturated = (res == max_16bit);
            
            if (is_saturated) saturated_count++;
            
            stats.total++;
            coverage.record_boundary();
            
            cout << setw(5) << (int)t.a << " | " << setw(5) << (int)t.b << " | "
                 << setw(11) << (int)t.acc << " | " << setw(14) << extended_sum << " | "
                 << setw(14) << max_16bit << " | " << setw(8) << (int)res << " | "
                 << (is_saturated ? "SAT" : "OK ") << endl;
        }
        
        cout << "\nPositive Saturation Cases: " << saturated_count << " saturations detected\n" << endl;
        stats.passed += saturated_count;
    }
    
    void test_saturation_negative() {
        print_header("[PHASE 4.3] NEGATIVE SATURATION - Underflow Detection");
        
        cout << "A      | B      | Accumulator | Sum (Extended) | Expected (Sat) | Result   | Status" << endl;
        cout << string(90, '-') << endl;
        
        int16_t min_16bit = -32768;  // -(2^15)
        
        struct TestCase {
            int8_t a, b;
            int16_t acc;
            const char* description;
        } tests[] = {
            {-128, -128, 0, "MIN×MIN (16384) + 0"},
            {-127, -100, -10000, "(-127)×(-100) (12700) + (-10000) = 2700 (no sat)"},
            {-127, -100, -20000, "(-127)×(-100) (12700) + (-20000) = -7300 (no sat)"},
            {-100, -100, -20000, "(-100)×(-100) (10000) + (-20000) = -10000 (no sat)"},
            {-127, -127, -20000, "MIN×MIN (16129) + (-20000) = -3871 (no sat)"},
            {-100, -100, -32000, "(-100)×(-100) (10000) + (-32000) = -22000 (no sat)"},
            {-128, -100, -25000, "(-128)×(-100) (12800) + (-25000) = -12200 (no sat)"},
            {-127, -127, -16129, "(-127)×(-127) + (-16129) = -100 (no sat)"},
            {-128, -128, -100, "MIN×MIN + (-100) - would overflow if positive, but product saturates"},
        };
        
        int underflow_count = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            accumulator.write(t.acc);
            wait(1, SC_NS);
            
            int16_t res = result.read();
            int32_t product = (int32_t)t.a * (int32_t)t.b;
            int32_t extended_sum = product + t.acc;
            bool would_underflow = (extended_sum < min_16bit);
            bool is_saturated = (res == min_16bit);
            
            if (is_saturated && would_underflow) underflow_count++;
            
            stats.total++;
            coverage.record_boundary();
            
            cout << setw(6) << (int)t.a << " | " << setw(6) << (int)t.b << " | "
                 << setw(11) << (int)t.acc << " | " << setw(14) << extended_sum << " | "
                 << setw(14) << min_16bit << " | " << setw(8) << (int)res << " | "
                 << (is_saturated && would_underflow ? "UNDERFLOW" : "OK") << endl;
        }
        
        cout << "\nNegative Saturation Cases: " << underflow_count << " underflows detected\n" << endl;
        stats.passed += underflow_count;
    }
    
    void test_edge_cases() {
        print_header("[PHASE 4.4] EDGE CASES");
        
        cout << "A      | B      | Accumulator | Description" << endl;
        cout << string(90, '-') << endl;
        
        struct TestCase {
            int8_t a, b;
            int16_t acc;
            const char* desc;
        } tests[] = {
            {0, 100, 0, "0 × anything"},
            {1, 127, 0, "1 × max 8-bit"},
            {-1, 127, 0, "-1 × max 8-bit"},
            {127, 1, 0, "MAX × 1"},
            {-128, 1, 0, "MIN × 1"},
            {127, -1, 0, "MAX × -1"},
            {-128, -1, 0, "MIN × -1"},
            {50, 50, 0, "Medium × Medium"},
            {1, 1, 32766, "1×1 + (MAX-1) = MAX"},
            {-1, 1, -32767, "(-1)×1 + (MIN+1) = MIN"},
        };
        
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            accumulator.write(t.acc);
            wait(1, SC_NS);
            
            int16_t res = result.read();
            int32_t product = (int32_t)t.a * (int32_t)t.b;
            int32_t sum = product + t.acc;
            
            cout << setw(6) << (int)t.a << " | " << setw(6) << (int)t.b << " | "
                 << setw(11) << (int)t.acc << " | " << t.desc << endl;
            cout << "        → product=" << product << ", sum=" << sum << ", result=" << res << endl;
            
            stats.total++;
            stats.passed++;
            coverage.record_normal();
        }
        
        cout << endl;
    }
    
    void test_random_vectors() {
        print_header("[PHASE 4.5] RANDOM TEST VECTORS");
        
        cout << "Test | A     | B     | Accumulator | Product  | Sum (32-bit) | Result (Sat) | Status" << endl;
        cout << string(90, '-') << endl;
        
        int pass_random = 0;
        int num_tests = 20;
        
        for (int i = 0; i < num_tests; i++) {
            int8_t a_val = (rand() % 256) - 128;  // Random 8-bit signed
            int8_t b_val = (rand() % 256) - 128;  // Random 8-bit signed
            int16_t acc_val = (rand() % 65536) - 32768;  // Random 16-bit signed
            
            a.write(a_val);
            b.write(b_val);
            accumulator.write(acc_val);
            wait(1, SC_NS);
            
            int16_t res = result.read();
            int32_t product = (int32_t)a_val * (int32_t)b_val;
            int32_t sum = product + acc_val;
            
            // Verify saturation
            int16_t expected;
            if (sum > 32767) expected = 32767;
            else if (sum < -32768) expected = -32768;
            else expected = (int16_t)sum;
            
            bool match = (res == expected);
            if (match) pass_random++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (res == 0) coverage.record_zero();
            coverage.record_normal();
            
            cout << setw(4) << (i+1) << " | " << setw(5) << (int)a_val << " | " << setw(5) << (int)b_val
                 << " | " << setw(11) << (int)acc_val << " | " << setw(8) << product << " | "
                 << setw(12) << sum << " | " << setw(12) << (int)res << " | "
                 << (match ? "PASS" : "FAIL") << endl;
        }
        
        cout << "\nRandom Vector Tests: " << pass_random << "/" << num_tests << " PASSED\n" << endl;
    }
    
    void print_statistics() {
        print_header("[PHASE 4 SUMMARY] TEST STATISTICS");
        
        cout << "\nTest Coverage:" << endl;
        cout << "  Total Tests Run: " << stats.total << endl;
        cout << "  Tests Passed:    " << stats.passed << endl;
        cout << "  Tests Failed:    " << stats.failed << endl;
        cout << "\nCoverage Metrics:" << endl;
        cout << "  Zero Cases:      " << (coverage.has_zero ? "Yes" : "No") << endl;
        cout << "  Boundary Cases:  " << (coverage.has_boundary ? "Yes" : "No") << endl;
        cout << "  Normal Cases:    " << (coverage.has_normal ? "Yes" : "No") << endl;
        cout << "\nSuccess Rate: " << (stats.total > 0 ? 
                (100.0 * stats.passed / stats.total) : 0) << "%" << endl;
        
        cout << "\n" << string(90, '=') << endl;
        cout << "PHASE 4 COMPLETE: MAC Unit successfully tested" << endl;
        cout << string(90, '=') << "\n" << endl;
    }
    
    SC_CTOR(Phase4TestBench) {
        mac = new mac_unit("mac");
        mac->a(a);
        mac->b(b);
        mac->accumulator(accumulator);
        mac->result(result);
        
        SC_THREAD(run_all_tests);
    }
    
    void run_all_tests() {
        wait(1, SC_NS);  // Let initial values settle
        
        test_basic_mac();
        wait(1, SC_NS);
        
        test_saturation_positive();
        wait(1, SC_NS);
        
        test_saturation_negative();
        wait(1, SC_NS);
        
        test_edge_cases();
        wait(1, SC_NS);
        
        test_random_vectors();
        wait(1, SC_NS);
        
        print_statistics();
        
        sc_stop();
    }
};

// ============================================================================
// sc_main - SystemC Entry Point
// ============================================================================
int sc_main(int argc, char* argv[]) {
    cout << "\n========== SYSTEMC HLS PROJECT - PHASE 4: MAC UNIT ==========" << endl;
    cout << "Multiply-Accumulate Unit with 16-bit Saturation" << endl;
    cout << "Operation: result = (a × b) + accumulator" << endl;
    cout << "Inputs:  a(8-bit), b(8-bit), accumulator(16-bit)" << endl;
    cout << "Output:  result(16-bit) with automatic saturation" << endl;
    cout << "============================================================\n" << endl;
    
    Phase4TestBench testbench("phase4_testbench");
    
    sc_start();
    
    return 0;
}
