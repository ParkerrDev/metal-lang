# Support code of a text task. It is position independent and sits right after the ELF header.
.text
.set HEADER,120
rt_begin:
# A failed check anywhere ends here.
rt_fail:
    mov eax,1
    mov edi,2
    lea rsi,[rip+1f]
    mov edx,2f-1f
    syscall
    mov eax,60
    mov edi,2
    syscall
1:  .ascii "kern: task failed (I/O, range or overflow)\n"
2:

# The program's result is its exit status.
rt_exit:
    cmp rax,255
    ja rt_fail
    mov edi,eax
    mov eax,60
    syscall

# rsi = length of the text at rdi. An aligned block never crosses into another page.
rt_scan:
    mov rsi,rdi
    and rsi,-16
    pxor xmm0,xmm0
    movdqa xmm1,[rsi]
    pcmpeqb xmm1,xmm0
    pmovmskb eax,xmm1
    mov ecx,edi
    and ecx,15
    shr eax,cl
    test eax,eax
    jnz 2f
1:  add rsi,16
    pcmpeqb xmm0,[rsi]
    pmovmskb eax,xmm0
    test eax,eax
    jz 1b
    bsf eax,eax
    add rsi,rax
    sub rsi,rdi
    cmp rsi,131071
    ja rt_fail
    jmp 3f
2:  bsf esi,eax
    # Loops read up to 15 bytes past the zero that ends the text.
3:  lea eax,[rdi+rsi]
    and eax,4095
    cmp eax,4080
    jae 4f
    ret
4:  push rdx
    push r8
    push r9
    push r10
    push r11
    push rdi
    push rsi
    # mincore tells whether the next page exists.
    push rax
    lea rdi,[rdi+rsi+16]
    and rdi,-4096
    push 1
    pop rsi
    mov rdx,rsp
    push 27
    pop rax
    syscall
    pop rcx
    test eax,eax
    jz 5f
    # It does not. Move the text to memory of its own.
    xor edi,edi
    mov rsi,[rsp]
    add rsi,48
    push 3
    pop rdx
    push 34
    pop r10
    push -1
    pop r8
    xor r9d,r9d
    push 9
    pop rax
    syscall
    test rax,rax
    js rt_fail
    mov rcx,[rsp]
    mov rsi,[rsp+8]
    lea rdi,[rax+16]
    mov [rsp+8],rdi
    rep movsb
5:  pop rsi
    pop rdi
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdx
    ret

# rax = the decimal number at rdi: a sign, then 1 to 19 digits, then the end of the text.
rt_parse:
    xor eax,eax
    xor ecx,ecx
    cmp byte ptr [rdi],45
    sete cl
    add rdi,rcx
    mov rsi,rdi
    movzx edx,byte ptr [rdi]
    sub edx,48
    cmp edx,9
    ja rt_fail
1:  lea rax,[rax+rax*4]
    lea rax,[rdx+rax*2]
    inc rdi
    movzx edx,byte ptr [rdi]
    sub edx,48
    cmp edx,9
    jbe 1b
    cmp edx,-48
    jne rt_fail
    sub rdi,rsi
    cmp edi,19
    ja rt_fail
    test rax,rax
    js 3f
    dec ecx
    jnz 2f
    neg rax
2:  ret
3:  neg rax
    jns rt_fail
    dec ecx
    jz 2b
    jmp rt_fail

# Write the number in rax at rdi, where rsi bytes are free. rax = its length.
rt_put:
    push rax
    mov rcx,rax
    neg rcx
    cmovs rcx,rax
    mov r8,rsp
1:  mov rax,rcx
    mul qword ptr [rip+rt_tenth]
    shr rdx,3
    lea eax,[rdx+rdx*4]
    add eax,eax
    sub ecx,eax
    add ecx,48
    dec r8
    mov [r8],cl
    mov rcx,rdx
    test rdx,rdx
    jnz 1b
    pop rax
    test rax,rax
    jns 2f
    dec r8
    mov byte ptr [r8],45
2:  lea rax,[rsp-8]
    sub rax,r8
    cmp rax,rsi
    ja rt_fail
    mov ecx,eax
3:  mov dl,[r8+rcx-1]
    mov [rdi+rcx-1],dl
    dec ecx
    jnz 3b
    ret

# Clear rax bytes, a multiple of 64, from the caller's rsp.
rt_zero:
    pxor xmm0,xmm0
1:  movups [rsp+rax-8],xmm0
    movups [rsp+rax-24],xmm0
    movups [rsp+rax-40],xmm0
    movups [rsp+rax-56],xmm0
    sub eax,64
    jnz 1b
    ret

# Write rdx bytes at rsi to file edi. A closed pipe is an error, not a signal.
rt_write:
    push rdx
    push rsi
    test rdx,rdx
    jz 2f
    mov r9d,0x100
1:  mov rsi,rsp
    mov edx,1
    or r10,-1
    xor r8d,r8d
    mov eax,328
    syscall
3:  test rax,rax
    jle 4f
    add [rsp],rax
    sub [rsp+8],rax
    jnz 1b
2:  pop rsi
    pop rdx
    ret
4:  jz rt_fail
    cmp eax,-4
    je 1b
    test r9d,r9d
    jz rt_fail
    cmp eax,-95
    je 5f
    cmp eax,-22
    jne rt_fail
# An older kernel cannot suppress the signal for one write, so ignore it for the process.
5:  xor r9d,r9d
    push rdi
    xor eax,eax
    push rax
    push rax
    push 0
    push 1
    mov edi,13
    mov rsi,rsp
    xor edx,edx
    mov r10d,8
    mov eax,13
    syscall
    add rsp,32
    pop rdi
    test eax,eax
    jnz rt_fail
    jmp 1b

.balign 8
rt_tenth: .quad 0xcccccccccccccccd
rt_fold: .quad 0,0
# At offset n this has 16-n bytes of ones, then zeros.
rt_mask:
    .fill 16,1,255
    .fill 16,1,0

# The program starts here. Its own checksum comes first: three equal lanes over the image.
rt_start:
    mov eax,1
    cpuid
    lea rsi,[rip+rt_begin-HEADER]
    .byte 0xbf
rt_lane: .long 0
    or eax,-1
    and ecx,0x100002
    cmp ecx,0x100002
    jne 3f
    mov ecx,edi
    xor edx,edx
    xor ebx,ebx
1:  crc32 rax,qword ptr [rsi]
    crc32 rdx,qword ptr [rsi+rdi]
    crc32 rbx,qword ptr [rsi+rdi*2]
    add rsi,8
    sub ecx,8
    jnz 1b
    movd xmm0,eax
    movd xmm1,edx
    movdqu xmm2,[rip+rt_fold]
    pclmulqdq xmm0,xmm2,0x00
    pclmulqdq xmm1,xmm2,0x10
    pxor xmm0,xmm1
    movq rdx,xmm0
    xor eax,eax
    crc32 rax,rdx
    xor eax,ebx
2:  not eax
    cmp eax,[rsi+rdi*2]
    je 6f
    mov eax,60
    mov edi,65
    syscall
3:  lea ecx,[rdi+rdi*2]
4:  xor al,[rsi]
    inc rsi
    mov edx,8
5:  shr eax,1
    sbb ebx,ebx
    and ebx,0x82f63b78
    xor eax,ebx
    dec edx
    jnz 5b
    dec ecx
    jnz 4b
    sub rsi,rdi
    sub rsi,rdi
    jmp 2b
6:
rt_end:
