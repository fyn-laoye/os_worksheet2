global outb

; outb - send a byte to an I/O port
; stack: [esp + 8] data byte
;        [esp + 4] port address
;        [esp    ] return address
outb:
    mov al, [esp + 8]    ; Move data byte into AL register
    mov dx, [esp + 4]    ; Move port address into DX register
    out dx, al           ; Output byte to port
    ret
    