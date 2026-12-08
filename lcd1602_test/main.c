#include <STC89C5XRC.h>

#define LCD_IO P3
#define LCD_BUSYFLAG P37

#define LCD_RS P15
#define LCD_RW P16
#define LCD_EN P17

/*
   EN high duration should be at least 450 ns according to datasheet.
   When clock freq == 12 MHz with 12T mode, one machine cycle is 1us,
   so no extra nops required.
*/

bit lcd_check_busy() {
    bit busy_flag;
    LCD_IO = 0xFF; // Prepare to read from io
    LCD_RS = 0;
    LCD_RW = 1;
    LCD_EN = 1;
    busy_flag = LCD_BUSYFLAG;
    LCD_EN = 0;
    return busy_flag;
}

void lcd_write_command(unsigned char lcd_command) {
    while (lcd_check_busy());
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_IO = lcd_command;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_write_data(unsigned char lcd_data) {
    while (lcd_check_busy());
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_IO = lcd_data;
    LCD_EN = 1;
    LCD_EN = 0;
}

void lcd_init() {
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_EN = 0;
    lcd_write_command(0x38); // 8-bit mode, 2 lines, 5x8 font
    lcd_write_command(0x0C); // Display on, cursor off, blink off
    lcd_write_command(0x06); // Cursor increment mode, display shift off
    lcd_write_command(0x01); // Clear screen
}

unsigned char lcd_buffer[32] = "Hello world!    Test            ";
unsigned int number;
unsigned char numstr[32];
unsigned char numlen;

void display_update() {
    unsigned char i;
    lcd_write_command(0x80); // Change cursor to start of line 1
    for (i = 0; i < 16; i++) lcd_write_data(lcd_buffer[i]);
    lcd_write_command(0xC0); // Change cursor to start of line 2
    for (i = 16; i < 32; i++) lcd_write_data(lcd_buffer[i]);
}

unsigned char uitos(unsigned int num, unsigned char *str) {
    unsigned char tmp[6];
    unsigned char i = 0, j = 0;
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return 1;
    }
    while (num) {
        tmp[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i) str[j++] = tmp[--i];
    str[j] = '\0';
    return j;
}

void main() {
    unsigned char i;
    lcd_init();
    number = 0;
    
    while (1) {
        numlen = uitos(number, numstr);
        for (i = 0; i < 5; i++) {
            lcd_buffer[27 + i] = ' ';
        }
        for (i = 0; i < numlen; i++) {
            if (numstr[i]) lcd_buffer[32 - numlen + i] = numstr[i];
        }
        display_update();
        number++;
    }
}