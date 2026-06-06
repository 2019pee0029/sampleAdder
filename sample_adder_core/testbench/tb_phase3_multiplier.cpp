#include <systemc.h>
#include <iostream>
#include <iomanip>
#include "../include/multiplier.h"
#include "../include/phase1_utils.h"

using namespace std;

// ============================================================================
// PHASE 3: 8-BIT MULTIPLIER - Combinational Logic
// ============================================================================
// Tests: Basic Multiplication | Edge Cases | Random Vectors | Zero/Boundary
// ============================================================================

SC_MODULE(Phase3TestBench) {
    // 8-bit multiplier signals
    sc_signal<sc_int<8>> a, b;
    sc_signal<sc_int<16>> product;
    
    // DUT instance
    multiplier_8bit* mult;
    
    TestStats stats;
    CoverageStats coverage;
    
    void print_header(const string& title) {
        cout << "\n" << string(80, '=') << endl;
        cout << title << endl;
        cout << string(80, '=') << endl;
    }
    
    void test_basic_multiplication() {
        print_header("[PHASE 3.1] BASIC MULTIPLICATION");
        
        cout << "\nA     | B     | Product | Expected | Status | Type" << endl;
        cout << string(80, '-') << endl;
        
        struct TestCase {
            int8_t a, b;
            int16_t expected;
            const char* type;
        } tests[] = {
            {0, 0, 0, "Zero × Zero"},
            {1, 1, 1, "One × One"},
            {5, 3, 15, "Positive × Positive"},
            {-5, 3, -15, "Negative × Positive"},
            {5, -3, -15, "Positive × Negative"},
            {-5, -3, 15, "Negative × Negative"},
            {10, 10, 100, "Medium values"},
            {127, 1, 127, "MAX × 1"},
            {127, 127, 16129, "MAX × MAX (no overflow)"},
            {-128, -1, 128, "MIN × -1"},
        };
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            wait(1, SC_NS);
            
            int16_t result = product.read();
            bool match = (result == t.expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (result == 0) coverage.record_zero();
            if ((t.a == 127 || t.a == -128) || (t.b == 127 || t.b == -128))
                coverage.record_boundary();
            coverage.record_normal();
            
            cout << setw(5) << (int)t.a << " | " << setw(5) << (int)t.b << " | "
                 << setw(7) << (int)result << " | " << setw(8) << (int)t.expected << " | "
                 << (match ? "PASS" : "FAIL") << "   | " << t.type << endl;
        }
        
        cout << "\nBasic Multiplication: " << pass << "/" << (sizeof(tests)/sizeof(tests[0])) 
             << " passed" << endl;
    }
    
    void test_random_multiplications() {
        print_header("[PHASE 3.2] RANDOM MULTIPLICATION VECTORS");
        
        cout << "Generating 50 random test vectors..." << endl;
        cout << "Test # | A     | B     | Product | Correct | Status" << endl;
        cout << string(80, '-') << endl;
        
        RandomVectorGen<int8_t> gen_a(11111);
        RandomVectorGen<int8_t> gen_b(22222);
        
        int pass = 0;
        for (int i = 0; i < 50; i++) {
            int8_t a_val = gen_a.next();
            int8_t b_val = gen_b.next();
            
            a.write(a_val);
            b.write(b_val);
            wait(1, SC_NS);
            
            int16_t result = product.read();
            int16_t expected = (int16_t)a_val * (int16_t)b_val;
            
            bool match = (result == expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (i < 15) {
                cout << setw(6) << i << " | " << setw(5) << (int)a_val << " | "
                     << setw(5) << (int)b_val << " | " << setw(7) << (int)result << " | "
                     << setw(7) << (int)expected << " | "
                     << (match ? "PASS" : "FAIL") << endl;
            } else if (i == 15) {
                cout << "... (35 more tests) ..." << endl;
            }
        }
        
        cout << "\nRandom Multiplications: " << pass << "/50 passed (" 
             << (100.0 * pass / 50) << "%)" << endl;
    }
    
    void test_edge_cases() {
        print_header("[PHASE 3.3] EDGE CASE MULTIPLICATION");
        
        cout << "A      | B      | Product | Expected | Status | Description" << endl;
        cout << string(80, '-') << endl;
        
        struct TestCase {
            int8_t a, b;
            int16_t expected;
            const char* desc;
        } tests[] = {
            {127, 127, 16129, "MAX × MAX"},
            {127, -128, -16256, "MAX × MIN"},
            {-128, -128, 16384, "MIN × MIN"},
            {2, 64, 128, "Small × Medium"},
            {-2, 64, -128, "Negative × Medium"},
            {1, 0, 0, "One × Zero"},
            {0, -128, 0, "Zero × MIN"},
        };
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a.write(t.a);
            b.write(t.b);
            wait(1, SC_NS);
            
            int16_t result = product.read();
            bool match = (result == t.expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            cout << setw(6) << (int)t.a << " | " << setw(6) << (int)t.b << " | "
                 << setw(7) << (int)result << " | " << setw(8) << (int)t.expected << " | "
                 << (match ? "PASS" : "FAIL") << "   | " << t.desc << endl;
        }
        
        cout << "\nEdge Cases: " << pass << "/" << (sizeof(tests)/sizeof(tests[0])) 
             << " passed" << endl;
    }
    
    void test_process() {
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 3: 8-BIT MULTIPLIER - COMBINATIONAL LOGIC" << endl;
        cout << "Features: Basic Multiplication | Edge Cases | Random Vectors | Coverage" << endl;
        cout << string(100, '=') << endl;
        
        test_basic_multiplication();
        wait(1, SC_NS);
        
        test_random_multiplications();
        wait(1, SC_NS);
        
        test_edge_cases();
        wait(1, SC_NS);
        
        stats.print();
        coverage.print();
        
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 3 TESTING COMPLETE" << endl;
        cout << string(100, '=') << endl;
        cout.flush();
        
        sc_stop();
    }
    
    SC_CTOR(Phase3TestBench) {
        mult = new multiplier_8bit("multiplier");
        mult->a(a);
        mult->b(b);
        mult->product(product);
        
        SC_THREAD(test_process);
    }
    
    ~Phase3TestBench() {
        delete mult;
    }
};

int sc_main(int argc, char* argv[]) {
    Phase3TestBench tb("phase3_tb");
    sc_start();
    return 0;
}
