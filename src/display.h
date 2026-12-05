#ifndef display_h
#define display_h

#include <Arduino.h>

#define S 7
#define PairsC 32
#define PairsN 10
#define Bin2Dec 16

class Display{//A 7 Segments Display class.
    public:
        Display(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g, bool common_cathode);
        Display(uint8_t segments[S], bool common_cathode);
        void display(const int n); //Displays the number `n` between 0 - 9.
        void display(const char* string, unsigned long ms); //Displays the characters (or a hyphen "-" if they are not available) of `string`, with a delay of `ms` between each character.
        void display(const char character); //Displays the char `character` (or a hyphen "-" if they are not available).
        void display(const char* binary); // Displays the number `binary` in a number between 0 - 9 and 10 - 15 (A - F). The binary number must have 4 bits.
        void high(void); //Turns on the display
        void low(void); //Turns off the display
    private:
        uint8_t __a, __b, __c, __d, __e, __f, __g;
        bool __common_cathode;
        bool __state_on, __state_off;
        uint8_t __segments[S];
        struct PairN{
            uint8_t n;
            const uint8_t *Nn;
            uint8_t size;
        };
        struct PairC{
            char c;
            const uint8_t *Cc;
            uint8_t size;
        };
        struct Binary2Decimal{
            const char* binary;
            const short decimal;
        };
        bool __segment_in(uint8_t s, const uint8_t *N, uint8_t size);
};
#endif
