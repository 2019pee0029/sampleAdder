#include <systemc.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include "../include/saturating_adder.h"
#include "../include/phase1_utils.h"

using namespace std;

// ============================================================================
// PHASE 2: SATURATING ADDER - Configurable Width with Saturation Logic
// ============================================================================
// Tests: Edge Cases | Saturation Behavior | Random Vectors | Coverage
// ============================================================================

SC_MODULE(Phase2TestBench) {
    // Test signals for 8-bit saturating adder
    sc_signal<sc_int<8>> a8, b8, sum8_sat;
    
    // Test signals for 16-bit saturating adder
    sc_signal<sc_int<16>> a16, b16, sum16_sat;
    
    // DUT instances
    saturating_adder<8>* sat_adder_8;
    saturating_adder<16>* sat_adder_16;
    
    TestStats stats;
    CoverageStats coverage;
    
    void print_header(const string& title) {
        cout << "\n" << string(80, '=') << endl;
        cout << title << endl;
        cout << string(80, '=') << endl;
    }
    
    void test_saturation_8bit() {
        print_header("[PHASE 2.1] 8-BIT SATURATION BEHAVIOR");
        
        cout << "\nA      | B      | Result | Expected | Status | Behavior" << endl;
        cout << string(80, '-') << endl;
        
        struct TestCase {
            int8_t a, b;
            int8_t expected;
            const char* desc;
        } tests[] = {
            {100, 28, 127, "Saturate to MAX"},
            {-100, -29, -128, "Saturate to MIN"},
            {50, 50, 100, "Normal add"},
            {-50, -50, -100, "Normal negative"},
            {127, 1, 127, "MAX + 1 saturates to MAX"},
            {-128, -1, -128, "MIN - 1 saturates to MIN"},
            {64, 63, 127, "Near boundary"},
            {0, 0, 0, "Zero + Zero"},
        };
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a8.write(t.a);
            b8.write(t.b);
            wait(1, SC_NS);
            
            int8_t result = sum8_sat.read();
            bool match = (result == t.expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            if (result == 127) coverage.record_overflow();
            if (result == -128) coverage.record_underflow();
            if (result == 0) coverage.record_zero();
            coverage.record_normal();
            
            cout << setw(6) << (int)t.a << " | " << setw(6) << (int)t.b << " | "
                 << setw(6) << (int)result << " | " << setw(8) << (int)t.expected << " | "
                 << (match ? "PASS" : "FAIL") << "   | " << t.desc << endl;
        }
        
        cout << "\n8-bit Saturation: " << pass << "/" << (sizeof(tests)/sizeof(tests[0])) 
             << " passed" << endl;
    }
    
    void test_saturation_16bit() {
        print_header("[PHASE 2.2] 16-BIT SATURATION BEHAVIOR");
        
        cout << "A        | B        | Result   | Expected | Status | Behavior" << endl;
        cout << string(80, '-') << endl;
        
        struct TestCase {
            int16_t a, b;
            int16_t expected;
            const char* desc;
        } tests[] = {
            {20000, 12768, 32767, "Saturate to MAX"},
            {-20000, -12769, -32768, "Saturate to MIN"},
            {10000, 20000, 30000, "Normal add"},
            {-10000, -20000, -30000, "Normal negative"},
            {32767, 1, 32767, "MAX + 1 saturates"},
            {-32768, -1, -32768, "MIN - 1 saturates"},
            {0, 0, 0, "Zero + Zero"},
        };
        
        int pass = 0;
        for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
            auto& t = tests[i];
            
            a16.write(t.a);
            b16.write(t.b);
            wait(1, SC_NS);
            
            int16_t result = sum16_sat.read();
            bool match = (result == t.expected);
            if (match) pass++;
            
            stats.total++;
            if (match) stats.passed++;
            else stats.failed++;
            
            cout << setw(8) << (int)t.a << " | " << setw(8) << (int)t.b << " | "
                 << setw(8) << (int)result << " | " << setw(8) << (int)t.expected << " | "
                 << (match ? "PASS" : "FAIL") << "   | " << t.desc << endl;
        }
        
        cout << "\n16-bit Saturation: " << pass << "/" << (sizeof(tests)/sizeof(tests[0])) 
             << " passed" << endl;
    }
    
    void test_process() {
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 2: SATURATING ADDER - CONFIGURABLE WIDTH WITH SATURATION LOGIC" << endl;
        cout << "Features: Parametrized Width | Saturation Behavior | Edge Cases | Coverage" << endl;
        cout << string(100, '=') << endl;
        
        test_saturation_8bit();
        wait(1, SC_NS);
        
        test_saturation_16bit();
        wait(1, SC_NS);
        
        stats.print();
        coverage.print();
        
        cout << "\n" << string(100, '=') << endl;
        cout << "PHASE 2 TESTING COMPLETE" << endl;
        cout << string(100, '=') << endl;
        cout.flush();
        
        sc_stop();
    }
    
    SC_CTOR(Phase2TestBench) {
        sat_adder_8 = new saturating_adder<8>("sat_adder_8");
        sat_adder_8->a(a8);
        sat_adder_8->b(b8);
        sat_adder_8->sum(sum8_sat);
        
        sat_adder_16 = new saturating_adder<16>("sat_adder_16");
        sat_adder_16->a(a16);
        sat_adder_16->b(b16);
        sat_adder_16->sum(sum16_sat);
        
        SC_THREAD(test_process);
    }
    
    ~Phase2TestBench() {
        delete sat_adder_8;
        delete sat_adder_16;
    }
};

int sc_main(int argc, char* argv[]) {
    Phase2TestBench tb("phase2_tb");
    sc_start();
    return 0;
}
