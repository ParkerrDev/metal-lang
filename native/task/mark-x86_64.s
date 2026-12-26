# Read-only path and descriptor snapshots. Keep adapters local to users.
mark_begin:
    .long .Lmark_open - mark_begin
    .long .Lmark_path - mark_begin
    .long .Lmark_fd - mark_begin
    .long .Lmark_uid - mark_begin

.Lmark_uid:
    mov eax,102
    syscall
    ret
.Lmark_invalid:
    mov rax,-22
    ret
.Lmark_long:
    mov rax,-36
    ret
.Lmark_badfd:
    mov rax,-9
    ret
.Lmark_fd:
    cmp rdi,0x7fffffff
    ja .Lmark_badfd
    cmp rdx,12
    jb .Lmark_invalid
    mov r9,rsi
    sub rsp,4096
    mov byte ptr [rsp],0
    mov edx,0x1000
    jmp .Lmark_stat
.Lmark_open:
    xor r9d,r9d
    jmp .Lmark_copy
.Lmark_path:
    cmp r8,12
    jb .Lmark_invalid
    mov r9,rcx
.Lmark_copy:
    cmp rdx,rsi
    ja .Lmark_invalid
    test rdx,rdx
    jz .Lmark_invalid
    cmp rdx,4095
    ja .Lmark_long
    sub rsp,4096
    xor ecx,ecx
.Lmark_loop:
    mov al,[rdi+rcx]
    test al,al
    jz .Lmark_nul
    mov [rsp+rcx],al
    inc rcx
    cmp rcx,rdx
    jb .Lmark_loop
    mov byte ptr [rsp+rcx],0
    mov rdi,-100
    mov edx,0x100
    test r9,r9
    jnz .Lmark_stat
    mov rsi,rsp
    mov edx,0xa0900
    xor r10d,r10d
.Lmark_open_again:
    mov eax,257
    syscall
    cmp rax,-4
    je .Lmark_open_again
    jmp .Lmark_done
.Lmark_nul:
    mov rax,-22
    jmp .Lmark_done
.Lmark_stat:
    mov rsi,rsp
    sub rsp,256
    mov r8,rsp
    mov r10d,0x3df
.Lmark_again:
    mov eax,332
    syscall
    cmp rax,-4
    je .Lmark_again
    test rax,rax
    js .Lmark_stat_done
    mov eax,[rsp]
    and eax,r10d
    cmp eax,r10d
    mov rax,-61
    jne .Lmark_stat_done
    movzx eax,word ptr [rsp+28]
    mov [r9],rax
    mov eax,[rsp+16]
    mov [r9+8],rax
    mov eax,[rsp+20]
    mov [r9+16],rax
    mov eax,[rsp+24]
    mov [r9+24],rax
    mov rax,[rsp+40]
    mov [r9+32],rax
    mov rax,[rsp+112]
    mov [r9+40],rax
    mov rax,[rsp+32]
    mov [r9+48],rax
    mov eax,[rsp+136]
    mov [r9+56],rax
    mov eax,[rsp+140]
    mov [r9+64],rax
    mov eax,[rsp+120]
    mov [r9+72],rax
    mov rax,[rsp+96]
    mov [r9+80],rax
    mov eax,[rsp+104]
    mov [r9+88],rax
    xor eax,eax
.Lmark_stat_done:
    add rsp,256
.Lmark_done:
    add rsp,4096
    ret
mark_end:
