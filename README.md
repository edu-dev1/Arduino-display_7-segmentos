# Arduino-display_7-segmentos
A simple Arduino library for 7-segments Display.

## Features:
- Easy to use.
- Compatible with Arduino.

## Example of usage:
```c++
#include <Arduino.h>
#include <display.h>

uint8_t segs[7] = {2, 3, 4, 5, 6, 7, 8};
bool is_common_cathode = true;
Display my_display(segs, is_common_cathode);

const char* binarys[] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111",
                         "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111"};

void setup() {}

void loop() {

    /* DISPLAYING BINARY NUMBERS (4 BITS ONLY) */
    for(short b = 0; b < 16; b++){
        my_display.display(binarys[b]);
        delay(500);
    }

    /* DISPLAYING ALL AVAILABLE UPPERCASE LETTERS */
    for(char c = 'A'; c <= 'Z'; c++){
        my_display.display(c);
        delay(500);
    }

    /* DISPLAYING ALL AVAILABLE LOWERCASE LETTERS */
    for(char c = 'a'; c <= 'z'; c++){
        my_display.display(c);
        delay(500);
    }

    /* DISPLAYING THE NUMBERS 0 TO 9 */
    for(short n = 0; n <= 9; n++){
        my_display.display(n);
        delay(500);
    }

    /* DISPLAYING THE CHARACTERS OF "Eduardo", WITH A 500-MILLISECOND DELAY BETWEEN EACH CHARACTER */
    my_display.display("Eduardo", 500);
    my_display.off();

    /* DISPLAYING A BOLT */
    my_display.on('f');
    my_display.on('c');
    my_display.on('g');
    delay(500);
    my_display.off('f');
    my_display.off('c');
    my_display.off('g');
    delay(500);
}
```
## Another example
```C++
#include <Arduino.h>
#include <display.h>

Display my_display;

void setup() {
    uint8_t segs[7] = {2, 3, 4, 5, 6, 7, 8};
    bool is_common_cathode = true;
    my_display.init(segs, is_common_cathode);
}

void loop() {
    my_display.display("Eduardo", 500);
    my_display.off();

    my_display.on('f');
    my_display.on('c');
    my_display.on('g');
    delay(1000);
    my_display.off('f');
    my_display.off('c');
    my_display.off('g');
    delay(1000);
}
```
## Result:

https://github.com/user-attachments/assets/3d129a7b-2f59-48b9-af93-503c9f6f79bf

## Connections
![7-segments Display](media/display.jpg)
