#include <display.h>
        
Display::Display(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g, bool common_cathode)
    : __a(a), __b(b), __c(c), __d(d), __e(e), __f(f), __g(g), __common_cathode(common_cathode){
        uint8_t temp[] = {__a, __b, __c, __e, __f, __g};
        allocate(temp, __common_cathode);
}

Display::Display(void){}

Display::Display(uint8_t segments[S], bool common_cathode)
    : Display(segments[0], segments[1], segments[2], segments[3], segments[4],
    segments[5], segments[6], common_cathode){
}

Display::~Display(void){}

void Display::init(uint8_t segments[S], bool common_cathode){
    allocate(segments, common_cathode);
}

void Display::display(const int number){
    off();

    bool found = false;
    const uint8_t *arr = nullptr;
    uint8_t size;
    for (short i = 0; i < N; i++){
        if(number == NUMBERS[i].n){
            found = true;
            arr = NUMBERS[i].array;
            size = NUMBERS[i].size;
            break;
        }
    }

    if(found){
        for(uint8_t s = 0; s < size; s++){
            digitalWrite(arr[s], __state_on);
        }
    }
}

void Display::display(const char* string, unsigned long ms){
    
    for(int i = 0; string[i] != '\0'; i++) {
        off();

        if (string[i] == ' ') {
            off();
        }else{
            
            bool found = false;
            const uint8_t *arr = nullptr;
            uint8_t size;
            for(short j = 0; j < C; j++){
                if (string[i] == LETTERS[j].c) {
                    found = true;
                    arr = LETTERS[j].array;
                    size = LETTERS[j].size;
                    break;
                }

            }

            if(found){
                for(uint8_t s = 0; s < size; s++){
                    digitalWrite(arr[s], __state_on);
                }
            }
            else{
                digitalWrite(__g, __state_on);
            }
        }
        delay(ms);
    }
}

void Display::display(const char character){
    off();
    
    bool found = false;
    const uint8_t *arr = nullptr;
    uint8_t size;

    for (short j = 0; j < C; j++) {
        if (character == LETTERS[j].c) {
            arr = LETTERS[j].array;
            size = LETTERS[j].size;
            found = true;
            break;
        }
    }

    if(found){
        for(uint8_t s = 0; s < size; s++){
            digitalWrite(arr[s], __state_on);
        }
    }else{
        digitalWrite(__g, __state_on);
    }
    
}

void Display::display(const char* binary){
    off();

    short number;
    char letter;
    bool is_number = false;
    for(short i = 0; i < B; i++){
        if(bin2dec[i].binary == binary){
            if(bin2dec[i].decimal <= 9){
                is_number = true;
                number = bin2dec[i].decimal;
            }else{
                letter = bin2dec[i].decimal;
            }
            break;
        }
    }

    is_number ? display(number) : display(letter);

}

void Display::on(void){
    for (uint8_t s = 0; s < S; s++){
        digitalWrite(__segments[s], __state_on);
    }
}

void Display::on(const char segment){
    bool found = false;
    uint8_t seg;

    for(short i = 0; i < S; i++){
        if(char2seg[i].ch_segment == segment){
            found = true;
            seg = char2seg[i].segment;
            break;
        }
    }
    if(found) digitalWrite(seg, __state_on);
    
}

void Display::off(void){
    for (uint8_t s = 0; s < S; s++){
        digitalWrite(__segments[s], __state_off);
    }
}

void Display::off(const char segment){
    bool found = false;
    uint8_t seg;

    for(short i = 0; i < S; i++){
        if(char2seg[i].ch_segment == segment){
            found = true;
            seg = char2seg[i].segment;
            break;
        }
    }
    if (found) digitalWrite(seg, __state_off);
}

bool Display::is_common_cathode(void){
    return __common_cathode;
}

void Display::allocate(uint8_t segments[S], bool common_cathode){
    /* Assign states */
    if (common_cathode){
        __state_on = HIGH;
        __state_off = LOW;
    }else{
        __state_on = LOW;
        __state_off = HIGH;
    }
    /* Assign array segments */
    __a = segments[0]; __b = segments[1]; __c = segments[2]; __d = segments[3];
    __e = segments[4]; __f = segments[5]; __g = segments[6];
    __segments[0] = __a; __segments[1] = __b; __segments[2] = __c; __segments[3] = __d;
    __segments[4] = __e; __segments[5] = __f; __segments[6] = __g;
    for(short i = 0; i < S; i++){
        pinMode(__segments[i], OUTPUT);
    }
    /* Assign array char to segment  struct */
    for(short c = 'a', i = 0; c <= 'g'; c++, i++){
        char2seg[i].ch_segment = c;
        char2seg[i].segment = __segments[i];
    }
    /* Assign array binary to decimal struct */
    bin2dec[0].binary = "0000"; bin2dec[0].decimal = 0;
    bin2dec[1].binary = "0001"; bin2dec[1].decimal = 1;
    bin2dec[2].binary = "0010"; bin2dec[2].decimal = 2;
    bin2dec[3].binary = "0011"; bin2dec[3].decimal = 3;
    bin2dec[4].binary = "0100"; bin2dec[4].decimal = 4;
    bin2dec[5].binary = "0101"; bin2dec[5].decimal = 5;
    bin2dec[6].binary = "0110"; bin2dec[6].decimal = 6;
    bin2dec[7].binary = "0111"; bin2dec[7].decimal = 7;
    bin2dec[8].binary = "1000"; bin2dec[8].decimal = 8;
    bin2dec[9].binary = "1001"; bin2dec[9].decimal = 9;
    bin2dec[10].binary = "1010"; bin2dec[10].decimal = 'A';
    bin2dec[11].binary = "1011", bin2dec[11].decimal = 'B';
    bin2dec[12].binary = "1100"; bin2dec[12].decimal = 'C';
    bin2dec[13].binary = "1101"; bin2dec[13].decimal = 'D';
    bin2dec[14].binary = "1110"; bin2dec[14].decimal = 'E';
    bin2dec[15].binary = "1111"; bin2dec[15].decimal = 'F';
    /* Assign arrays numbers */
    N0[0] = __a; N0[1] = __b; N0[2] = __c; N0[3] = __d; N0[4] = __e; N0[5] = __f;
    N1[0] = __b; N1[1] = __c;
    N2[0] = __a; N2[1] = __b; N2[2] = __d; N2[3] = __e; N2[4] = __g;
    N3[0] = __a; N3[1] = __b; N3[2] = __c; N3[3] = __d; N3[4] = __g;
    N4[0] = __b; N4[1] = __c; N4[2] = __f; N4[3] = __g;
    N5[0] = __a; N5[1] = __c; N5[2] = __d; N5[3] = __f; N5[4] = __g;
    N6[0] = __a; N6[1] = __c; N6[2] = __d; N6[3] = __e; N6[4] = __f; N6[5] = __g;
    N7[0] = __a; N7[1] = __b; N7[2] = __c;
    N8[0] = __a; N8[1] = __b; N8[2] = __c; N8[3] = __d; N8[4] = __e; N8[5] = __f; N8[6] = __g;
    N9[0] = __a; N9[1] = __b; N9[2] = __c; N9[3] = __f; N9[4] = __g;
    NUMBERS[0].n = 0; NUMBERS[0].array = N0; NUMBERS[0].size = sizeof(N0) / sizeof(N0[0]);
    NUMBERS[1].n = 1; NUMBERS[1].array = N1; NUMBERS[1].size = sizeof(N1) / sizeof(N1[0]);
    NUMBERS[2].n = 2; NUMBERS[2].array = N2; NUMBERS[2].size = sizeof(N2) / sizeof(N2[0]);
    NUMBERS[3].n = 3; NUMBERS[3].array = N3; NUMBERS[3].size = sizeof(N3) / sizeof(N3[0]);
    NUMBERS[4].n = 4; NUMBERS[4].array = N4; NUMBERS[4].size = sizeof(N4) / sizeof(N4[0]);
    NUMBERS[5].n = 5; NUMBERS[5].array = N5; NUMBERS[5].size = sizeof(N5) / sizeof(N5[0]);
    NUMBERS[6].n = 6; NUMBERS[6].array = N6; NUMBERS[6].size = sizeof(N6) / sizeof(N6[0]);
    NUMBERS[7].n = 7; NUMBERS[7].array = N7; NUMBERS[7].size = sizeof(N7) / sizeof(N7[0]);
    NUMBERS[8].n = 8; NUMBERS[8].array = N8; NUMBERS[8].size = sizeof(N8) / sizeof(N8[0]);
    NUMBERS[9].n = 9; NUMBERS[9].array = N9; NUMBERS[9].size = sizeof(N9) / sizeof(N9[0]);
    /* Assign array characters */
    L_A[0] = __a; L_A[1] = __b; L_A[2] = __c; L_A[3] = __e; L_A[4] = __f; L_A[5] = __g;    
    L_b[0] = __c; L_b[1] = __d; L_b[2] = __e; L_b[3] = __f; L_b[4] = __g;
    L_C[0] = __a; L_C[1] = __d; L_C[2] = __e; L_C[3] = __f;
    L_c[0] = __d; L_c[1] = __e; L_c[2] = __g;
    L_d[0] = __b; L_d[1] = __c; L_d[2] = __d; L_d[3] = __e; L_d[4] = __g;
    L_E[0] = __a; L_E[1] = __d; L_E[2] = __e; L_E[3] = __f; L_E[4] = __g;
    L_F[0] = __a; L_F[1] = __e; L_F[2] = __f; L_F[3] = __g;
    L_g[0] = __a; L_g[1] = __b; L_g[2] = __c; L_g[3] = __d; L_g[4] = __f; L_g[5] = __g;
    L_H[0] = __b; L_H[1] = __c; L_H[2] = __e; L_H[3] = __f; L_H[4] = __g;
    L_h[0] = __c; L_h[1] = __e; L_h[2] = __f; L_h[3] = __g;
    L_I[0] = __e; L_I[1] = __f;
    L_i[0] = __e;
    L_J[0] = __b; L_J[1] = __c; L_J[2] = __d;
    L_j[0] = __c; L_j[1] = __d;
    L_L[0] = __d; L_L[1] = __e; L_L[2] = __f;
    L_o[0] = __c; L_o[1] = __d; L_o[2] = __e; L_o[3] = __g;
    L_P[0] = __a; L_P[1] = __b; L_P[2] = __e; L_P[3] = __f; L_P[4] = __g;
    L_r[0] = __e; L_r[1] = __f; L_r[2] = __g;
    L_S[0] = __a; L_S[1] = __c; L_S[2] = __d; L_S[3] = __f; L_S[4] = __g;
    L_U[0] = __b; L_U[1] = __c; L_U[2] = __d; L_U[3] = __e; L_U[4] = __f;
    L_u[0] = __c; L_u[1] = __d; L_u[2] = __e;
    LETTERS[0].c = 'A'; LETTERS[0].array = L_A; LETTERS[0].size = sizeof(L_A) / sizeof(L_A[0]);
    LETTERS[1].c = 'a'; LETTERS[1].array = L_A; LETTERS[1].size = sizeof(L_A) / sizeof(L_A[0]);
    LETTERS[2].c = 'B'; LETTERS[2].array = L_b; LETTERS[2].size = sizeof(L_b) / sizeof(L_b[0]);
    LETTERS[3].c = 'b'; LETTERS[3].array = L_b; LETTERS[3].size = sizeof(L_b) / sizeof(L_b[0]);
    LETTERS[4].c = 'C'; LETTERS[4].array = L_C; LETTERS[4].size = sizeof(L_C) / sizeof(L_C[0]);
    LETTERS[5].c = 'c'; LETTERS[5].array = L_c; LETTERS[5].size = sizeof(L_c) / sizeof(L_c[0]);
    LETTERS[6].c = 'D'; LETTERS[6].array = L_d; LETTERS[6].size = sizeof(L_d) / sizeof(L_d[0]);
    LETTERS[7].c = 'd'; LETTERS[7].array = L_d; LETTERS[7].size = sizeof(L_d) / sizeof(L_d[0]);
    LETTERS[8].c = 'E'; LETTERS[8].array = L_E; LETTERS[8].size = sizeof(L_E) / sizeof(L_E[0]);
    LETTERS[9].c = 'e'; LETTERS[9].array = L_E; LETTERS[9].size = sizeof(L_E) / sizeof(L_E[0]);
    LETTERS[10].c = 'F'; LETTERS[10].array = L_F; LETTERS[10].size = sizeof(L_F) / sizeof(L_F[0]);
    LETTERS[11].c = 'f'; LETTERS[11].array = L_F; LETTERS[11].size = sizeof(L_F) / sizeof(L_F[0]);
    LETTERS[12].c = 'G'; LETTERS[12].array = L_g; LETTERS[12].size = sizeof(L_g) / sizeof(L_g[0]);
    LETTERS[13].c = 'g'; LETTERS[13].array = L_g; LETTERS[13].size = sizeof(L_g) / sizeof(L_g[0]);
    LETTERS[14].c = 'H'; LETTERS[14].array = L_H; LETTERS[14].size = sizeof(L_H) / sizeof(L_H[0]);
    LETTERS[15].c = 'h'; LETTERS[15].array = L_h; LETTERS[15].size = sizeof(L_h) / sizeof(L_h[0]);
    LETTERS[16].c = 'I'; LETTERS[16].array = L_I; LETTERS[16].size = sizeof(L_I) / sizeof(L_I[0]);
    LETTERS[17].c = 'i'; LETTERS[17].array = L_i; LETTERS[17].size = sizeof(L_i) / sizeof(L_i[0]);
    LETTERS[18].c = 'J'; LETTERS[18].array = L_J; LETTERS[18].size = sizeof(L_J) / sizeof(L_J[0]);
    LETTERS[19].c = 'j'; LETTERS[19].array = L_j; LETTERS[19].size = sizeof(L_j) / sizeof(L_j[0]);
    LETTERS[20].c = 'L'; LETTERS[20].array = L_L; LETTERS[20].size = sizeof(L_L) / sizeof(L_L[0]);
    LETTERS[21].c = 'l'; LETTERS[21].array = L_L; LETTERS[21].size = sizeof(L_L) / sizeof(L_L[0]);
    LETTERS[22].c = 'O'; LETTERS[22].array = L_o; LETTERS[22].size = sizeof(L_o) / sizeof(L_o[0]);
    LETTERS[23].c = 'o'; LETTERS[23].array = L_o; LETTERS[23].size = sizeof(L_o) / sizeof(L_o[0]);
    LETTERS[24].c = 'o'; LETTERS[24].array = L_o; LETTERS[24].size = sizeof(L_o) / sizeof(L_o[0]);
    LETTERS[25].c = 'P'; LETTERS[25].array = L_P; LETTERS[25].size = sizeof(L_P) / sizeof(L_P[0]);
    LETTERS[26].c = 'p'; LETTERS[26].array = L_P; LETTERS[26].size = sizeof(L_P) / sizeof(L_P[0]);
    LETTERS[27].c = 'R'; LETTERS[27].array = L_r; LETTERS[27].size = sizeof(L_r) / sizeof(L_r[0]);
    LETTERS[28].c = 'r'; LETTERS[28].array = L_r; LETTERS[28].size = sizeof(L_r) / sizeof(L_r[0]);
    LETTERS[29].c = 'S'; LETTERS[29].array = L_S; LETTERS[29].size = sizeof(L_S) / sizeof(L_S[0]);
    LETTERS[30].c = 's'; LETTERS[30].array = L_S; LETTERS[30].size = sizeof(L_S) / sizeof(L_S[0]);
    LETTERS[31].c = 'U'; LETTERS[31].array = L_U; LETTERS[31].size = sizeof(L_U) / sizeof(L_U[0]);
    LETTERS[32].c = 'u'; LETTERS[32].array = L_u; LETTERS[32].size = sizeof(L_u) / sizeof(L_u[0]);
}
