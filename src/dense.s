# Dense short blocks. A task whose block opens with `short s {` or
# `short s, t[257] {` is compiled whole by the code in src/dense, a compiler
# written in a small part of Python and translated to src/dense.inc by
# tools/dense.py. It finds the range of every value, drops the checks that
# range rules out, keeps variables in registers and writes the finished
# program: ELF header, support code, procedures, trailer and checksum.
.include "src/dense.inc"
.text
.balign 64
.include "native/task/dense.s"
.set RT_START, rt_start-rt_begin
.set RT_LANE, rt_lane-rt_begin
.set RT_FOLD, rt_fold-rt_begin
str dense_large, "E07 source is too large"
str dense_nested, "E09 procedure nests too deeply"
str dense_limit, "E07 task exceeds a compiler table"
.data
# Room that deep recursion leaves on the stack.
dense_floor: .quad 0
dense_sp: .quad 0
.text
# Compile RSI bytes of source at RDI. RAX is the program and RDX its size.
# After an error RAX is 0, RDI holds the message and dv_eline the line.
dense_compile:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub rsp,8
    mov [dense_sp],rsp
    lea rax,[rsp-6*1024*1024]
    mov [dense_floor],rax
    mov r12,rdi
    mov r13,rsi
    mov edi,offset dense_large
    cmp rsi,1048576-256
    ja dense_stop
    # The keywords are lexed first so that they take the lowest names.
    mov esi,offset dn_text_KEYS
    mov edi,offset da_src
1:  lodsb
    stosb
    test al,al
    jnz 1b
    mov byte ptr [rdi-1],10
    mov r14,rdi
    sub r14,offset da_src
    xor edi,edi
    mov rsi,r14
    call dn_lex
    mov qword ptr [dv_tn],0
    lea rdi,[da_src+r14]
    mov rsi,r12
    mov rcx,r13
    rep movsb
    mov rdi,r14
    lea rsi,[r14+r13]
    call dn_lex
    call dn_program
    call dn_image
    mov eax,offset da_img
    mov rdx,[dv_imn]
dense_leave:
    mov rsp,[dense_sp]
    add rsp,8
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
dense_deep:
    mov qword ptr [dense_floor],0
    mov edi,offset dense_nested
    jmp dense_stop
dense_bounds:
    mov edi,offset dense_limit
dense_stop:
    xor eax,eax
    jmp dense_leave

# Sums and products that stay within plus and minus 2^62.
dn_satadd:
    lea rax,[rdi+rsi]
    mov rcx,1<<62
    mov rdx,-1<<62
    cmp rdi,rdx
    jle 1f
    cmp rsi,rdx
    jle 1f
    cmp rdi,rcx
    jge 2f
    cmp rsi,rcx
    jge 2f
    jmp 3f
1:  cmp rdi,rcx
    jge 4f
    cmp rsi,rcx
    jge 4f
    mov rax,rdx
    ret
2:  mov rax,rcx
    ret
3:  cmp rax,rcx
    cmovg rax,rcx
    cmp rax,rdx
    cmovl rax,rdx
4:  ret
dn_satmul:
    mov rax,rdi
    imul rsi
    mov rcx,1<<62
    jno 1f
    mov rax,rcx
    neg rcx
    test rdx,rdx
    cmovs rax,rcx
    ret
1:  cmp rax,rcx
    cmovg rax,rcx
    neg rcx
    cmp rax,rcx
    cmovl rax,rcx
    ret
# A quotient rounded to zero.
dn_quot:
    mov rax,rdi
    cqo
    idiv rsi
    ret

.macro dense_entry label,name
    mov qword ptr [da_lat+8*\label],120+rt_\name-rt_begin
    mov qword ptr [da_lbn+8*\label],0
.endm
# Copy the support code behind the header and jump from its start check to main.
dn_place_support:
    mov esi,offset rt_begin
    mov edi,offset da_code+120
    mov ecx,offset rt_end-rt_begin
    rep movsb
    mov qword ptr [dv_cn],120+rt_end-rt_begin
    dense_entry 0,fail
    dense_entry 1,scan
    dense_entry 2,parse
    dense_entry 3,put
    dense_entry 4,write
    dense_entry 5,zero
    dense_entry 6,exit
    dense_entry 8,mask
    mov edi,16
    mov esi,7
    jmp dn_branch_to

.bss
.balign 8
dense_mode: .quad 0
.text
# ZF is set if the line at RSI opens a dense block: short s {, or short s, t[257] {.
sp_dense:
    mov rax,rsi
    call sp_gap
    cmp dword ptr [rax],0x726f6873      # short
    jne 9f
    cmp byte ptr [rax+4],116
    jne 9f
    add rax,5
    mov dl,[rax]
    cmp dl,32
    je 1f
    cmp dl,9
    jne 9f
1:  call sp_name
    jne 9f
    cmp dl,44
    jne 3f
    inc rax
    call sp_name
    jne 9f
    cmp dl,91
    jne 9f
2:  inc rax
    mov dl,[rax]
    cmp dl,93
    je 4f
    cmp dl,32
    je 2b
    sub dl,48
    cmp dl,9
    jbe 2b
    jmp 9f
4:  inc rax
    call sp_gap
3:  cmp dl,123
9:  ret
# Skip blanks. DL is the next byte.
sp_gap:
1:  mov dl,[rax]
    cmp dl,32
    je 2f
    cmp dl,9
    jne 3f
2:  inc rax
    jmp 1b
3:  ret
# Skip blanks, a name of small letters and blanks. ZF is clear without a name.
sp_name:
    call sp_gap
    push rax
1:  sub dl,97
    cmp dl,25
    ja 2f
    inc rax
    mov dl,[rax]
    jmp 1b
2:  pop rdx
    cmp rax,rdx
    je 3f
    call sp_gap
    cmp al,al
    ret
3:  or edx,1
    ret

str dense_target, "E09 dense short block needs --io and the x86_64 executable target without --map, --net, --module, --stream or a session"
# The policies of an ordinary task hold. The whole file is this task.
dense_task:
    mov edi,offset dense_target
    mov rax,[arm_target]
    or rax,[wasm_target]
    or rax,[stream_mode]
    or rax,[module_mode]
    or rax,[allow_net]
    or rax,[allow_workers]
    or rax,[allow_parallel]
    or rax,[allow_spawn]
    or rax,[allow_files]
    or rax,[mapping]
    or rax,[session_page]
    or rax,[symbols_base]
    or rax,[show_assumptions]
    or rax,[policy_path]
    jnz fail
    mov qword ptr [task_mode],1
    mov edi,offset source
    mov rsi,rdi
1:  cmp byte ptr [rsi],0
    je 2f
    inc rsi
    jmp 1b
2:  sub rsi,rdi
    call dense_compile
    test rax,rax
    jnz 3f
    mov rax,[dv_eline]
    mov [here],rax
    jmp fail
3:  mov rsi,rax
    mov edi,offset image
    mov rcx,rdx
    rep movsb
    mov [code_end],rdi
    ret
