; Using Prechin A2 learning board with STC89C52RC

SP equ 81H

start:
    mov SP, #7FH
mainloop:
    sjmp mainloop

end