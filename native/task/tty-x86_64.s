# Linux terminal supervisor. Copy this code and its relative table together.
tty_begin:
    .long .Ltty_pass - tty_begin
    .long .Ltty_watch - tty_begin
    .long .Ltty_get - tty_begin
    .long .Ltty_set - tty_begin

.Ltty_invalid:
    mov rax, -22
    ret

# F_DUPFD starts above the standard streams and clears FD_CLOEXEC.
.Ltty_pass:
    cmp rdi, 0x7fffffff
    ja .Ltty_invalid
    xor esi, esi
    mov edx, 3
    mov eax, 72
    syscall
    ret

# Block HUP, INT, QUIT, TERM and TSTP only after obtaining a signalfd.
.Ltty_watch:
    push 0x84007
    mov edi, -1
    mov rsi, rsp
    mov edx, 8
    mov r10d, 0x80800
    mov eax, 289
    syscall
    test rax, rax
    js 2f
    mov r8, rax
    xor edi, edi
    mov rsi, rsp
    xor edx, edx
    mov r10d, 8
    mov eax, 14
    syscall
    test rax, rax
    jns 1f
    mov rdi, r8
    mov r8, rax
    mov eax, 3
    syscall
1:  mov rax, r8
2:  add rsp, 8
    ret

# TCGETS on both streams. Compare st_rdev before returning stdin's mode.
.Ltty_get:
    cmp rsi, 36
    jb .Ltty_invalid
    mov r8, rdi
    sub rsp, 144
    mov edi, 1
    mov esi, 0x5401
    mov rdx, rsp
    mov eax, 16
    syscall
    test rax, rax
    js 1f
    mov rsi, rsp
    mov eax, 5
    syscall
    test rax, rax
    js 1f
    mov r9, [rsp+40]
    xor edi, edi
    mov eax, 5
    syscall
    test rax, rax
    js 1f
    mov rax, -25
    cmp r9, [rsp+40]
    jne 1f
    mov esi, 0x5401
    mov rdx, r8
    mov eax, 16
    syscall
1:  add rsp, 144
    ret

.Ltty_set:
    cmp rsi, 36
    jb .Ltty_invalid
    mov rdx, rdi
    xor edi, edi
    mov esi, 0x5402
1:  mov eax, 16
    syscall
    cmp rax, -4
    je 1b
    ret
tty_end:
