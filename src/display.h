#ifndef display_h
#define display_h

#include <Arduino.h>

#define S 7
#define C 33
#define N 10
#define B 16

class Display{//A 7 Segments Display class.
    public:
        Display(void);
        Display(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g, bool common_cathode);
        Display(uint8_t segments[S], bool common_cathode);
        ~Display(void);
        void init(uint8_t segments[S], bool common_cathode); //Use this if you do not initialized the display yet.
        void display(const int n); //Displays the number `n` between 0 - 9.
        void display(const char* string, unsigned long ms); //Displays the characters (or a hyphen "-" if they are not available) of `string`, with a delay of `ms` between each character.
        void display(const char character); //Displays the char `character` (or a hyphen "-" if they are not available).
        void display(const char* binary); //Displays the number `binary` in a number between 0 - 9 and 10 - 15 (A - F). The binary number must have 4 bits.
        void on(void); //Turns on the display
        void on(const char segment); //Turns on the `segment`.
        void off(void); //Turns off the display
        void off(const char segment); //Tunrs off the `segment`.
        bool is_common_cathode(void); //Returs `true` if the display is common cathode, `false` otherwise.
    private:
        void allocate(uint8_t segments[S], bool common_cathode);// Allocator
        uint8_t __a, __b, __c, __d, __e, __f, __g;
        bool __common_cathode;
        bool __state_on, __state_off;
        uint8_t __segments[S];
        struct NumSegments{
            uint8_t n;
            const uint8_t *array;
            uint8_t size;
        }NUMBERS[N];
        struct CharSegments{
            char c;
            const uint8_t *array;
            uint8_t size;
        }LETTERS[C];
        struct Binary2Decimal{
            const char* binary;
            short decimal;
        }bin2dec[B];
        struct Char2Seg{
            char ch_segment;
            uint8_t segment;
        }char2seg[S];
        /* number segments */
        uint8_t N0[6];
        uint8_t N1[2];
        uint8_t N2[5];
        uint8_t N3[5];
        uint8_t N4[4];
        uint8_t N5[5];
        uint8_t N6[6];
        uint8_t N7[3];
        uint8_t N8[7];
        uint8_t N9[5];
        /* chars segments */
        uint8_t L_A[6];
        uint8_t L_b[6];
        uint8_t L_C[4];
        uint8_t L_c[3];
        uint8_t L_d[5];
        uint8_t L_E[5];
        uint8_t L_F[4];
        uint8_t L_g[6];
        uint8_t L_H[5];
        uint8_t L_h[4];
        uint8_t L_I[2];
        uint8_t L_i[1];
        uint8_t L_j[2];
        uint8_t L_J[3];
        uint8_t L_L[3];
        uint8_t L_o[4];
        uint8_t L_P[5];
        uint8_t L_r[3];
        uint8_t L_S[5];
        uint8_t L_U[5];
        uint8_t L_u[3];
};
#endif
