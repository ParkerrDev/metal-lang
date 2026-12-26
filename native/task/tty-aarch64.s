# Linux terminal supervisor. Same entry order as tty-x86_64.s.
tty_begin:
    .long .Ltty_pass - tty_begin
    .long .Ltty_watch - tty_begin
    .long .Ltty_get - tty_begin
    .long .Ltty_set - tty_begin

.Ltty_invalid:
    mov x0, #-22
    ret

.Ltty_pass:
    lsr x1, x0, #31
    cbnz x1, .Ltty_invalid
    mov x1, #0
    mov x2, #3
    mov x8, #25
    svc #0
    ret

.Ltty_watch:
    mov x1, #0x4007
    movk x1, #8, lsl #16
    str x1, [sp, #-16]!
    mov x0, #-1
    mov x1, sp
    mov x2, #8
    mov x3, #0x800
    movk x3, #8, lsl #16
    mov x8, #74
    svc #0
    tbnz x0, #63, 2f
    mov x4, x0
    mov x0, #0
    mov x1, sp
    mov x2, #0
    mov x3, #8
    mov x8, #135
    svc #0
    cbz x0, 1f
    mov x5, x0
    mov x0, x4
    mov x8, #57
    svc #0
    mov x4, x5
1:  mov x0, x4
2:  add sp, sp, #16
    ret

.Ltty_get:
    cmp x1, #36
    b.lo .Ltty_invalid
    mov x4, x0
    sub sp, sp, #128
    mov x0, #1
    mov x1, #0x5401
    mov x2, sp
    mov x8, #29
    svc #0
    cbnz x0, 1f
    mov x0, #1
    mov x1, sp
    mov x8, #80
    svc #0
    cbnz x0, 1f
    ldr x5, [sp, #32]
    mov x0, #0
    mov x1, sp
    mov x8, #80
    svc #0
    cbnz x0, 1f
    ldr x6, [sp, #32]
    cmp x5, x6
    mov x0, #-25
    b.ne 1f
    mov x0, #0
    mov x1, #0x5401
    mov x2, x4
    mov x8, #29
    svc #0
1:  add sp, sp, #128
    ret

.Ltty_set:
    cmp x1, #36
    b.lo .Ltty_invalid
    mov x2, x0
    mov x1, #0x5402
    mov x8, #29
1:  mov x0, #0
    svc #0
    cmn x0, #4
    b.eq 1b
    ret
tty_end:
