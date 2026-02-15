#include <systemc.h>
#include "adder.h"

SC_MODULE(tb_adder) {
    // Signals
    sc_signal<int> a, b, sum;
    
    // Instance of the adder module
    local_Adder* adder_inst;

    // Process to generate test vectors
    void generate_test_vectors() {
        // Test case 1
        a.write(5);
        b.write(3);
        wait(1, SC_NS);
        cout << "Test 1: " << a.read() << " + " << b.read() << " = " << sum.read() << endl;

        // Test case 2
        a.write(10);
        b.write(15);
        wait(1, SC_NS);
        cout << "Test 2: " << a.read() << " + " << b.read() << " = " << sum.read() << endl;

        // Test case 3
        a.write(-1);
        b.write(1);
        wait(1, SC_NS);
        cout << "Test 3: " << a.read() << " + " << b.read() << " = " << sum.read() << endl;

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