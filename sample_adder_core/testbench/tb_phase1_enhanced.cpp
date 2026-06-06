#include <systemc.h>
#include <iostream>
#include <iomanip>
#include "../include/parametrized_adder.h"
#include "../include/phase1_utils.h"

using namespace std;

// ============================================================================
// PHASE 1: ENHANCED TESTING FRAMEWORK FOR PARAMETRIZED ADDER
// ============================================================================
// Tests: Edge Cases | Random Vectors | Reference Comparison | Coverage Metrics
// ============================================================================

SC_MODULE(Phase1TestBench) {
    // 8-bit adder signals
    sc_signal<sc_int<8>> a8, b8, sum8;
    sc_signal<bool> ov8, uf8;
    
    // Adder instance
    parametrized_adder<8>* dut;
    
    // Test statistics
    TestStats stats;
    CoverageStats coverage;
    
    void print_header(const string& title) {
        cout << "\n" << string(80, '=') << endl;
        cout << title << endl;
        cout << string(80, '=') << endl;
    }
    
    void test_edge_cases() {
        print_header("[PHASE 1.1] EDGE CASE TESTING");
        
        cout << "\nA      | B      | Result | Expected | OV | UF | Status | Coverage" << endl;
        cout << string(80, '-') << endl;
        
        int pass = 0;
        auto cases = EdgeCases<int8_t>::get();
        
        for (const auto& [a, b] : cases) {
            a8.write(a);
            b8.write(b);
            wait(1, SC_NS);
            
            int8_t result = sum8.read();
            bool ov = ov8.read();
            bool uf = uf8.read();
            
            auto ref = ReferenceResult<int8_t>::compute(a, b);
            
            bool match = (result == ref.result && ov == ref.overflow_flag && uf == ref.underflow_flag);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            // Track coverage
            if (!ov && !uf) coverage.record_normal();
            if (ov) { coverage.record_overflow(); stats.overflow_count++; }
            if (uf) { coverage.record_underflow(); stats.underflow_count++; }
            if (result == 0) coverage.record_zero();
            if (a == numeric_limits<int8_t>::min() || a == numeric_limits<int8_t>::max() ||
                b == numeric_limits<int8_t>::min() || b == numeric_limits<int8_t>::max()) 
                coverage.record_boundary();
            
            string cov = "";
            if (ov && uf) cov = "BOTH";
            else if (ov) cov = "OV";
            else if (uf) cov = "UF";
            else if (result == 0) cov = "ZERO";
            else cov = "NORMAL";
            
            cout << setw(6) << (int)a << " | " << setw(6) << (int)b << " | "
                 << setw(6) << (int)result << " | " << setw(8) << (int)ref.result << " | "
                 << (ov ? "1" : "0") << "  | " << (uf ? "1" : "0") << "  | "
                 << (match ? "PASS" : "FAIL") << "   | " << cov << endl;
        }
        
        cout << "\nEdge Cases: " << pass << "/" << cases.size() << " passed" << endl;
    }
    
    void test_random_vectors() {
        print_header("[PHASE 1.2] RANDOM TEST VECTOR GENERATION");
        
        cout << "Generating 100 random test vectors..." << endl;
        cout << "Test # | A      | B      | Result | Expected | Status" << endl;
        cout << string(80, '-') << endl;
        
        RandomVectorGen<int8_t> gen_a(12345);
        RandomVectorGen<int8_t> gen_b(54321);
        
        int pass = 0;
        for (int i = 0; i < 100; i++) {
            int8_t a = gen_a.next();
            int8_t b = gen_b.next();
            
            a8.write(a);
            b8.write(b);
            wait(1, SC_NS);
            
            int8_t result = sum8.read();
            auto ref = ReferenceResult<int8_t>::compute(a, b);
            
            bool match = (result == ref.result);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (i < 10) {
                cout << setw(6) << i << " | " << setw(6) << (int)a << " | "
                     << setw(6) << (int)b << " | " << setw(6) << (int)result << " | "
                     << setw(8) << (int)ref.result << " | " 
                     << (match ? "PASS" : "FAIL") << endl;
            } else if (i == 10) {
                cout << "... (90 more tests) ..." << endl;
            }
        }
        
        cout << "\nRandom Vectors: " << pass << "/100 passed (" 
             << (100.0 * pass / 100) << "%)" << endl;
    }
    
    void test_reference_compare() {
        print_header("[PHASE 1.3] REFERENCE COMPARISON FRAMEWORK");
        
        struct TestCase {
            int8_t a, b;
            const char* desc;
        } tests[] = {
            {127, 1, "Overflow: MAX+1"},
            {-128, -1, "Underflow: MIN-1"},
            {100, 50, "Normal: positive add"},
            {-50, -30, "Normal: negative add"},
            {50, -50, "Zero result"},
            {0, 0, "Zero + Zero"},
            {-1, 1, "-1 + 1 = 0"},
            {64, 63, "Boundary case"},
        };
        
        cout << "Test | A      | B      | Result | Expected | Flags OK | Status | Description" << endl;
        cout << string(80, '-') << endl;
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a8.write(t.a);
            b8.write(t.b);
            wait(1, SC_NS);
            
            int8_t result = sum8.read();
            bool ov = ov8.read();
            bool uf = uf8.read();
            auto ref = ReferenceResult<int8_t>::compute(t.a, t.b);
            
            bool match = (result == ref.result && ov == ref.overflow_flag && uf == ref.underflow_flag);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            cout << setw(4) << i << " | " << setw(6) << (int)t.a << " | "
                 << setw(6) << (int)t.b << " | " << setw(6) << (int)result << " | "
                 << setw(8) << (int)ref.result << " | "
                 << (match ? "YES" : "NO") << "       | "
                 << (match ? "PASS" : "FAIL") << " | " << t.desc << endl;
        }
        
        cout << "\nReference Compare: " << pass << "/" << (sizeof(tests)/sizeof(tests[0])) 
             << " passed" << endl;
    }
    
    void test_process() {
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 1: ENHANCED ADDER TESTING FRAMEWORK" << endl;
        cout << "Features: Edge Cases | Random Vectors | Reference Comparison | Coverage Metrics" << endl;
        cout << string(100, '=') << endl;
        
        test_edge_cases();
        wait(1, SC_NS);
        
        test_random_vectors();
        wait(1, SC_NS);
        
        test_reference_compare();
        wait(1, SC_NS);
        
        // Print final statistics
        stats.print();
        coverage.print();
        
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 1 TESTING COMPLETE" << endl;
        cout << string(100, '=') << endl;
        cout.flush();
        
        sc_stop();
    }
    
    SC_CTOR(Phase1TestBench) {
        dut = new parametrized_adder<8>("adder_8bit");
        dut->a(a8);
        dut->b(b8);
        dut->sum(sum8);
        dut->overflow(ov8);
        dut->underflow(uf8);
        
        SC_THREAD(test_process);
    }
    
    ~Phase1TestBench() {
        delete dut;
    }
};

// ============================================================================
// MAIN
// ============================================================================

int sc_main(int argc, char* argv[]) {
    Phase1TestBench tb("phase1_tb");
    sc_start();
    return 0;
}
