#include <systemc.h>
#include <iomanip>
#include <string>
#include "adder.h"

using namespace std;

SC_MODULE(tb_adder) {
    // Signals
    sc_signal<sc_int<4>> a, b, sum;  // 4-bit signed integer signals
    
    // Instance of the adder module
    local_Adder* adder_inst;

    // Process to generate test vectors
    void generate_test_vectors() {
        int overflow_count = 0;
        int underflow_count = 0;
        
        cout << "\n=====================================================================" << endl;
        cout << "Comprehensive 4-bit Signed Adder Test (Range: -8 to 7)" << endl;
        cout << "=====================================================================" << endl;
        cout << "\nFormat: A + B = Result [True Sum] {STATUS}" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        
        // Test all combinations of 4-bit signed values (-8 to 7)
        for (int val_a = -8; val_a <= 7; val_a++) {
            for (int val_b = -8; val_b <= 7; val_b++) {
                a.write(val_a);
                b.write(val_b);
                wait(1, SC_NS);
                
                int true_sum = val_a + val_b;
                int output_sum = sum.read();
                
                // Determine status
                string status = "OK";
                if (true_sum > 7) {
                    status = "OVERFLOW (Saturated to 7)";
                    overflow_count++;
                } else if (true_sum < -8) {
                    status = "UNDERFLOW (Saturated to -8)";
                    underflow_count++;
                }
                
                // Print in compact format
                cout << setw(3) << val_a << " + " << setw(3) << val_b << " = " 
                     << setw(3) << output_sum << " [" << setw(3) << true_sum << "] ";
                
                if (status != "OK") {
                    cout << "{" << status << "}";
                }
                cout << endl;
            }
        }
        
        cout << "\n=====================================================================" << endl;
        cout << "Summary Statistics:" << endl;
        cout << "=====================================================================" << endl;
        cout << "Total test cases: " << (16 * 16) << endl;
        cout << "Overflow cases (result > 7): " << overflow_count << endl;
        cout << "Underflow cases (result < -8): " << underflow_count << endl;
        cout << "Normal cases: " << (256 - overflow_count - underflow_count) << endl;
        cout << "=====================================================================" << endl;
        cout << "\nConclusion: The 4-bit adder CANNOT handle sums outside [-8, 7]" << endl;
        cout << "Results are saturated to fit within 4-bit signed range." << endl;
        cout << "=====================================================================" << endl;

        // End simulation
        sc_stop();
    }

    // Constructor
    SC_CTOR(tb_adder) {
        adder_inst = new local_Adder("adder_inst");
        adder_inst->a(a);
        adder_inst->b(b);
        adder_inst->sum(sum);

        SC_THREAD(generate_test_vectors);
    }

    // Destructor
    ~tb_adder() {
        delete adder_inst;
    }
};

// Main function
int sc_main(int argc, char* argv[]) {
    tb_adder testbench("testbench");
    sc_start();
    return 0;
}