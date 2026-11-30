; Using Prechin A2 learning board with STC89C52RC

SP equ 81H

;                   7     6   5  4  3 2  1   0
PCON equ 87H ;  | SMOD |SMOD0|-| - |-|-| - | - |
TMOD equ 89H ;  | GATE | C/T |M1/0 |-|-| - | - |
TL1  equ 8BH
TH1  equ 8DH
SCON equ 98H ;  |SM0/FE| SM1 |-|REN|-|-|TI |RI |
SBUF equ 99H
IE   equ 0A8H ; |  EA  |  -  |-|ES |-|-| - | - |

ES  equ 0ACH
EA  equ 0AFH
TR1 equ 8EH
RI  equ 98H
TI  equ 99H

dseg at 20H
tx_index: ds 1

cseg
org 0000H
    sjmp start

org 0023H
    sjmp uart_isr

start:
    mov SP, #7FH
    mov tx_index, #00H
    acall uart_init
    setb TI ; Starts transmitting
mainloop:
    sjmp mainloop

uart_init:
    orl PCON, #80H ; Sets SMOD bit to enable double baudrate
    mov SCON, #50H ; Uart mode 1, RX enabled
    orl TMOD, #20H ; Timer 1 mode 2 (Baudrate generator)
    mov TH1, #0FFH ; 57600 baudrate @ 11.0592 MHz, double baudrate enabled
    setb ES
    setb EA
    setb TR1
    ret

uart_isr:
    jbc TI, tx_handler
    jbc RI, rx_handler
tx_handler:
    mov a, tx_index
    mov dptr, #tx_senddata
    movc a, @a+dptr
    jz end_data ; '\0'
    mov SBUF, a
    inc tx_index
    clr TI
rx_handler:
    clr RI
    reti
end_data:
    clr TI
    clr RI
    reti

tx_senddata:
    db "Hello world!", 00H

end