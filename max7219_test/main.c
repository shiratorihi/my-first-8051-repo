#include <STC89C5xRC.H>

#define DIN P00
#define CLK P02

#define CS1 P01
#define CS2 P22

#define CHART 0
#define DIGIT 1

bit selected_max7219;

unsigned int testdata;
unsigned char testarray[8];

void delay() {
    unsigned char i, j;
    i = 31;
    while (i) {
        j = 255;
        while (j) {
            j--;
        }
        i--;
    }
}

void max7219_sendbyte(unsigned char dat) {
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        CLK = 0;
        DIN = (dat & 0x80) ? 1 : 0;
        CLK = 1;
        dat <<= 1;
    }
}

void max7219_writereg(unsigned char addr, unsigned char dat) {
    CS1 = selected_max7219;
    CS2 = !selected_max7219;
    
    max7219_sendbyte(addr);
    max7219_sendbyte(dat);

    CS1 = 1;
    CS2 = 1;
}

void max7219_7seg_init() {
    max7219_writereg(0x0C, 0x01); // Shutdown mode off
    max7219_writereg(0x0B, 0x07); // Scan all 8 digits
    max7219_writereg(0x09, 0xFF); // Decode all 8 digits
    max7219_writereg(0x0A, 0x00); // Intensity
    max7219_writereg(0x0F, 0x00); // Display test off
}

void max7219_chart_init() {
    max7219_writereg(0x0C, 0x01); // Shutdown mode off
    max7219_writereg(0x0B, 0x07); // Scan all 8 digits
    max7219_writereg(0x09, 0x00); // Decode no digits
    max7219_writereg(0x0A, 0x00); // Intensity
    max7219_writereg(0x0F, 0x00); // Display test off
}

void max7219_7seg_display(unsigned int dat) {
    unsigned char i, digit;
    digit = 8;
    while (digit) {
        i = dat % 10;
        dat /= 10;
        max7219_writereg(9 - digit, i & 0x0F);
        digit--;
    }
}

void max7219_chart_display(unsigned char *dat) {
    unsigned char i;
    for (i = 0; i < 8; i++) {
        max7219_writereg(i + 1, dat[i]);
    }
}

void array_shift_left(unsigned char *dat, bit fill) {
    unsigned char i;
    bit carry;
    bit high;

    carry = fill;

    for (i = 7; i != 0; i--)
    {
        high = (dat[i] & 0x80) ? 1 : 0;
        dat[i] = (unsigned char)((dat[i] << 1) | carry);
        carry = high;
    }
    dat[0] = (unsigned char)((dat[0] << 1) | carry);
}

void main() {
    selected_max7219 = CHART;
    max7219_chart_init();
    
    selected_max7219 = DIGIT;
    max7219_7seg_init();
    
    testdata = 0;
    
    while (1) {
        selected_max7219 = DIGIT;
        max7219_7seg_display(testdata);
        testdata++;
        
        selected_max7219 = CHART;
        if (testdata % 64) array_shift_left(testarray, 0);
        else array_shift_left(testarray, 1);
        max7219_chart_display(testarray);
        
        delay();
    }
}