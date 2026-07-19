#ifndef CPU
#define CPU

#include <stdint.h>

class cpu6502{
    public:
        cpu6502(Bus* bus);
        void reset();
        void fetch();
        void decode();
        void execute();
        void run();



    private:
        uint8_t A, X, Y; // Accumulator, X and Y registers
        uint8_t SP, P; // Stack Pointer and Processor Status Register
        uint16_t PC; // Program Counter
        uint8_t fetched_opcode;
        uint16_t temp_address;
        Bus* bus; // Pointer to the Bus class


        uint8_t readPC();
        //P registor 
        void set_Flag(uint8_t flag, bool value); //checks if the conditon is true or false and sets the flag accordingly
        bool get_Flag(uint8_t flag);
}







#endif