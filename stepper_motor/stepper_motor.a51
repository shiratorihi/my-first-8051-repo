; Using Prechin A2 learning board
; Using 28BYJ-48 5VDC stepper motor
; Driven by ULN2003A

;IN1 equ 90H ; P1.0
;IN2 equ 91H ; P1.1
;IN3 equ 92H ; P1.2
;IN4 equ 93H ; P1.3

SP equ 81H
P1 equ 90H

dseg at 20H
beat_phase: ds 1

cseg
start:
    mov SP, #7FH
    mov beat_phase, #00H
mainloop:
    acall delay
    acall stepper_run
    sjmp mainloop

delay:
    mov r0, #02H
delay_outer:
    mov r1, #0FFH
delay_inner:
    djnz r1, delay_inner
    djnz r0, delay_outer
    ret

stepper_run:
    inc beat_phase
    anl beat_phase, #07H ; Mask to overloop at 8
    mov a, beat_phase
    mov dptr, #beat_table
    movc a, @a+dptr
    mov P1, a
    ret

beat_table:
    db 01H, 03H, 02H, 06H, 04H, 0CH, 08H, 09H ; A-AB-B-BC-C-CD-D-DA, 8 beats

end