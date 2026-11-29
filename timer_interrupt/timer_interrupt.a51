; Using Prechin A2 learning board with STC89C52RC

ET0 equ 0A9H
EA  equ 0AFH
TR0 equ 08CH

BUZZ equ 0A5H ; P2.5

TH0  equ 8CH
TL0  equ 8AH 
TMOD equ 89H
SP   equ 81H

dseg at 20H
reload_value: ds 2

cseg
org 0000H
    sjmp start
    
org 000BH
    sjmp timer0_isr

start:
    mov SP, #7FH
    acall timer0_init
    mov reload_value, #00H
    mov reload_value + 1, #00H
    mov TH0, #00H
mainloop:
    acall delay
    mov a, TH0
    add a, #5
    mov TH0, a
    sjmp mainloop
    
delay:
    mov r0, #08H
delay_outer:
    mov r1, #0FFH
delay_mid:
    mov r2, #0FFH
delay_inner:
    djnz r2, delay_inner
    djnz r1, delay_mid
    djnz r0, delay_outer
    ret

timer0_init:
    mov TMOD, #02H ; 8-bit, timer, GATE disabled for Timer0
    setb ET0
    setb EA
    setb TR0
    ret
    
timer0_isr:
    cpl BUZZ
    reti

end