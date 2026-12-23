# Written by tools/dense.py from src/dense. Do not edit.
.data
.balign 8
dv_tn: .quad 0
dv_nmn: .quad 0
dv_eline: .quad 0
dv_nn: .quad 1
dv_pn: .quad 0
dv_cur: .quad 0
dv_bclear: .quad 0
dv_gn: .quad 0
dv_at: .quad 0
dv_lim: .quad 0
dv_dense: .quad 0
dv_txname: .quad -1
dv_tbname: .quad -1
dv_tbsize: .quad 0
dv_txslot: .quad -1
dv_opened: .quad 0
dv_result: .quad 0
dv_lastreg: .quad -1
dv_lsp: .quad 0
dv_rbase: .quad 0
dv_fr: .quad 1
dv_rec: .quad 1
dv_rl: .quad 0
dv_rh: .quad 0
dv_rs: .quad 0
dv_qframe: .quad 0
dv_nvars: .quad 0
dv_lenslot: .quad -1
dv_lm: .quad 0
dv_ll: .quad 0
dv_lh: .quad 0
dv_bl: .quad 0
dv_bh: .quad 0
dv_gm: .quad 0
dv_gdl: .quad 0
dv_gdh: .quad 0
dv_gbl: .quad 0
dv_gbh: .quad 0
dv_pace: .quad 0
dv_npv: .quad 0
dv_depth: .quad 0
dv_qout: .quad 0
dv_lbase: .quad 0
dv_lindex: .quad 0
dv_lscale: .quad 0
dv_ldisp: .quad 0
dv_gterm: .quad 0
dv_gdisp: .quad 0
dv_mmul: .quad 0
dv_mshift: .quad 0
dv_entry: .quad 0
dv_changed: .quad 0
dv_reach: .quad 0
dv_stage: .quad 0
dv_swapped: .quad 0
dv_cn: .quad 0
dv_bn: .quad 0
dv_ln: .quad 9
dv_busy: .quad 0
dv_starved: .quad 0
dv_frame: .quad 0
dv_slots: .quad 0
dv_spills: .quad 0
dv_spilled: .quad 0
dv_mbase: .quad 0
dv_mindex: .quad 0
dv_mscale: .quad 0
dv_mdisp: .quad 0
dv_simm: .quad 0
dv_px: .quad 0
dv_py: .quad 0
dv_tail: .quad 0
dv_used: .quad 0
dv_turn: .quad 0
dv_qhit: .quad 0
dv_flagr: .quad -1
dv_flagn: .quad 0
dv_flagw: .quad 0
dv_rcn: .quad 0
dv_dqp: .quad -1
dv_dqx: .quad 0
dv_dqy: .quad 0
dv_dqo: .quad -1
dv_mvn: .quad 0
dv_tabn: .quad 0
dv_imn: .quad 0
dv_cmpn: .quad 0
dv_barred: .quad 0
dv_xinv: .quad 0
dv_xfree: .quad 0
dv_xkeep: .quad 0
dv_hbyte: .quad -1
dv_hnode: .quad 0
dv_xcount: .quad 0
dv_xfirst: .quad 0
dv_xuses: .quad 0
dv_lindexr: .quad 0
dv_xplus: .quad 0
dv_xeach: .quad 0
.bss
.balign 16
da_src: .skip 1048580
da_tk: .skip 524288
da_tv: .skip 524288
da_tl: .skip 524288
da_nmat: .skip 65536
da_nmlen: .skip 65536
da_hsh: .skip 131072
da_nk: .skip 524288
da_na: .skip 524288
da_nb: .skip 524288
da_nc: .skip 524288
da_nd: .skip 524288
da_nv: .skip 524288
da_nx: .skip 524288
da_nl: .skip 524288
da_ty: .skip 524288
da_pname: .skip 8192
da_pbody: .skip 8192
da_pvars: .skip 8192
da_pargs: .skip 8192
da_psites: .skip 8192
da_psite: .skip 8192
da_ptab: .skip 8192
da_vname: .skip 524288
da_vty: .skip 524288
da_vmut: .skip 524288
da_gname: .skip 512
da_gsize: .skip 512
da_goff: .skip 512
da_lopen: .skip 2048
da_st: .skip 846400
da_nlo: .skip 524288
da_nhi: .skip 524288
da_nsy: .skip 524288
da_nm: .skip 524288
da_vl: .skip 524288
da_vh: .skip 524288
da_prl: .skip 8192
da_prh: .skip 8192
da_since: .skip 512
da_still: .skip 524288
da_aft: .skip 524288
da_ig: .skip 512
da_noreg: .skip 512
da_wt: .skip 512
da_vreg: .skip 524288
da_forced: .skip 512
da_pref: .skip 8192
da_pva: .skip 32768
da_pvb: .skip 32768
da_pvw: .skip 32768
da_clob: .skip 8192
da_esz: .skip 8192
da_code: .skip 1048576
da_bat: .skip 524288
da_bkind: .skip 524288
da_blab: .skip 524288
da_lat: .skip 524288
da_lbn: .skip 524288
da_pbase: .skip 8192
da_psink: .skip 8192
da_rcv: .skip 512
da_rcl: .skip 512
da_mvd: .skip 256
da_mvs: .skip 256
da_tab: .skip 65536
da_bext: .skip 524288
da_img: .skip 1048576
da_bsz: .skip 524288
da_bpos: .skip 524288
da_cmps: .skip 32
da_xreg: .skip 524288
.section .rodata
dn_text_KEYS: .asciz "if else while for return count sum max min any all by abs task short proc let var buf match len argc arg parse64 putnum write main text i64 fail words a"
dn_text_m1: .asciz "E02 too many names"
dn_text_m2: .asciz "E02 source has too many tokens"
dn_text_m3: .asciz "E13 integer literal out of range"
dn_text_m4: .asciz "E02 malformed number"
dn_text_m5: .asciz "E02 unexpected byte in source"
dn_text_m6: .asciz "E02 procedure is too large"
dn_text_m7: .asciz "E02 unexpected token"
dn_text_m8: .asciz "E09 procedure has too many variables"
dn_text_m9: .asciz "E02 short procedure expects a register from a to z"
dn_text_m10: .asciz "E02 short procedure must bind the lowest free register"
dn_text_m11: .asciz "E09 loops nest too deeply"
dn_text_m12: .asciz "E02 a loop needs a register of its own"
dn_text_m13: .asciz "E02 a loop register has no value outside its loop"
dn_text_m14: .asciz "E02 a loop register is read-only"
dn_text_m15: .asciz "E12 expected a condition"
dn_text_m16: .asciz "E12 expected an integer"
dn_text_m17: .asciz "E02 expected an expression"
dn_text_m18: .asciz "E17 unknown name"
dn_text_m19: .asciz "E12 expected a text"
dn_text_m20: .asciz "E17 unknown procedure"
dn_text_m21: .asciz "E12 argument has the wrong type"
dn_text_m22: .asciz "E17 unknown buffer"
dn_text_m23: .asciz "E02 match expects a number or _"
dn_text_m24: .asciz "E02 match has two default arms"
dn_text_m25: .asciz "E09 match arms count up from 0"
dn_text_m26: .asciz "E02 match needs a numbered arm and a default arm"
dn_text_m27: .asciz "E02 a loop needs two different registers"
dn_text_m28: .asciz "E02 a pair of registers walks a text"
dn_text_m29: .asciz "E02 a loop step is a number from 1 to 1000000"
dn_text_m30: .asciz "E02 a reduction ends in a value"
dn_text_m31: .asciz "E77 unreachable statement"
dn_text_m32: .asciz "E02 expected a statement"
dn_text_m33: .asciz "E02 short procedure must list its text"
dn_text_m34: .asciz "E02 unexpected token in a short procedure"
dn_text_m35: .asciz "E72 short procedure has no result"
dn_text_m36: .asciz "E15 duplicate name or shadowing"
dn_text_m37: .asciz "E09 too many procedures"
dn_text_m38: .asciz "E08 reserved procedure name"
dn_text_m39: .asciz "E02 unexpected end of source"
dn_text_m40: .asciz "E09 a text name binds arg(i) with let"
dn_text_m41: .asciz "E12 a call used as a statement returns no value"
dn_text_m42: .asciz "E65 name is immutable"
dn_text_m43: .asciz "E02 expected an assignment"
dn_text_m44: .asciz "E12 unknown parameter type"
dn_text_m45: .asciz "E72 procedure can end without a result"
dn_text_m46: .asciz "E09 a text task holds only one task block"
dn_text_m47: .asciz "E09 too many buffers"
dn_text_m48: .asciz "E09 a text task buffer holds 1 to 65536 bytes"
dn_text_m49: .asciz "E09 a scratch table holds 1 to 65536 words"
dn_text_m50: .asciz "E02 expected buf, short or proc"
dn_text_m51: .asciz "E09 a text task ends the source"
dn_text_m52: .asciz "E05 a task ends with proc main()"
dn_text_m53: .asciz "E09 procedure nests too deeply"
dn_text_m54: .asciz "E99 unknown expression"
dn_text_m55: .asciz "E99 range analysis did not settle"
dn_text_m56: .asciz "E99 unknown statement"
dn_text_m57: .asciz "E09 a text task procedure takes at most six words"
dn_text_m58: .asciz "E07 image is too large"
dn_text_m59: .asciz "E99 variable has no place"
dn_text_m60: .asciz "E99 no code for expression"
dn_text_m61: .asciz "E99 no code for condition"
dn_text_m62: .asciz "E99 no code for statement"
dn_text_m63: .asciz "E09 a table word takes = += -= *= max= and min="
dn_text_m64: .asciz "E09 procedure returns too many constants"
dn_text_m65: .asciz "E09 match has too many arms"
dn_text_m66: .asciz "E09 write takes a number for the file and the start"
dn_text_m67: .asciz "E09 procedure needs too many registers"
.text
dn_letter:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,97; setge al; movzx eax,al
    test rax,rax; jz .Ldn3; cmp rbx,122; setle al; movzx eax,al
.Ldn3:
    test rax,rax; jnz .Ldn2; cmp rbx,65; setge al; movzx eax,al; test rax,rax; jz .Ldn4; cmp rbx,90; setle al
    movzx eax,al
.Ldn4:
    test rax,rax; jnz .Ldn2; cmp rbx,95; sete al; movzx eax,al
.Ldn2:
    jmp .Ldn1
.Ldn1:
    pop rbx; ret
dn_intern:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r13,rdi
    mov rbp,rsi; xor r14d,r14d; xor ebx,ebx; jmp .Ldn7
.Ldn6:
    mov rax,r14; imul rax,31; push rax; mov rax,r13; add rax,rbx; mov rcx,rax; cmp rcx,1048580; jae dense_bounds
    movzx eax,byte ptr [da_src+rcx]; mov rcx,rax; pop rax; add rax,rcx; and rax,16383; mov r14,rax; add rbx,1
.Ldn7:
    cmp rbx,rbp; jl .Ldn6
.Ldn8:
    jmp .Ldn10
.Ldn9:
    cmp r14,16384; jae dense_bounds; mov rax,[da_hsh+r14*8]; sub rax,1; mov r12,rax; cmp r12,8192
    jae dense_bounds; mov rax,[da_nmlen+r12*8]; cmp rax,rbp; jne .Ldn12; xor ebx,ebx; jmp .Ldn14
.Ldn13:
    add rbx,1
.Ldn14:
    cmp rbx,rbp; jge .Ldn16; cmp r12,8192; jae dense_bounds; mov rax,[da_nmat+r12*8]; add rax,rbx; mov rcx,rax
    cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]; push rax; mov rax,r13; add rax,rbx
    mov rcx,rax; cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]; mov rcx,rax; pop rax
    cmp rax,rcx; je .Ldn13
.Ldn16:
.Ldn15:
    cmp rbx,rbp; jne .Ldn17; mov rax,r12; jmp .Ldn5
.Ldn17:
.Ldn12:
    mov rax,r14; add rax,1; and rax,16383; mov r14,rax
.Ldn10:
    cmp r14,16384; jae dense_bounds; mov rax,[da_hsh+r14*8]; test rax,rax; jnz .Ldn9
.Ldn11:
    cmp qword ptr [dv_nmn],8192; jl .Ldn18; mov edi,offset dn_text_m1; jmp dense_stop
.Ldn18:
    mov rax,qword ptr [dv_nmn]; add rax,1; cmp r14,16384; jae dense_bounds; mov [da_hsh+r14*8],rax; mov rax,r13
    mov rcx,qword ptr [dv_nmn]; cmp rcx,8192; jae dense_bounds; mov [da_nmat+rcx*8],rax; mov rax,rbp
    mov rcx,qword ptr [dv_nmn]; cmp rcx,8192; jae dense_bounds; mov [da_nmlen+rcx*8],rax
    add qword ptr [dv_nmn],1; mov rax,qword ptr [dv_nmn]; sub rax,1; jmp .Ldn5
.Ldn5:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_lex:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,40
    mov rbx,rdi; mov r13,rsi; mov qword ptr [rsp+16],1; mov qword ptr [rsp+24],0; xor r14d,r14d
    mov qword ptr [rsp+0],1; jmp .Ldn21
.Ldn20:
    cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; mov r12,rax; cmp r12,10; jne .Ldn23
    add qword ptr [rsp+16],1; add rbx,1; mov qword ptr [rsp+0],1; cmp r14,2; jne .Ldn24
    mov qword ptr [rsp+24],1; xor r14d,r14d
.Ldn24:
    jmp .Ldn21
.Ldn23:
    cmp r12,32; je .Ldn26; cmp r12,9; je .Ldn26; cmp r12,13; jne .Ldn25
.Ldn26:
    add rbx,1; jmp .Ldn21
.Ldn25:
    mov rax,rbx; add rax,1; mov rcx,rax; cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]
    mov r15,rax; cmp r12,47; jne .Ldn29; cmp r15,47; je .Ldn28
.Ldn29:
    cmp r12,35; jne .Ldn27; mov rax,qword ptr [rsp+24]; test rax,rax; jnz .Ldn27
.Ldn28:
    jmp .Ldn31
.Ldn30:
    add rbx,1
.Ldn31:
    cmp rbx,r13; jge .Ldn33; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,10
    jne .Ldn30
.Ldn33:
.Ldn32:
    jmp .Ldn21
.Ldn27:
    mov rax,qword ptr [rsp+16]; mov qword ptr [dv_eline],rax; cmp qword ptr [dv_tn],65534; jl .Ldn34
    mov edi,offset dn_text_m2; jmp dense_stop
.Ldn34:
    mov rax,qword ptr [rsp+16]; mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds
    mov [da_tl+rcx*8],rax; cmp r12,48; jl .Ldn35; cmp r12,57; jg .Ldn35; xor ebp,ebp; jmp .Ldn37
.Ldn36:
    movabs rax,922337203685477580; cmp rax,rbp; jl .Ldn40; movabs rax,922337203685477580; cmp rax,rbp
    jne .Ldn39; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,55; jle .Ldn39
.Ldn40:
    mov edi,offset dn_text_m3; jmp dense_stop
.Ldn39:
    mov rax,rbp; imul rax,10; push rax; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]
    mov rcx,rax; pop rax; add rax,rcx; sub rax,48; mov rbp,rax; add rbx,1
.Ldn37:
    cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,48; jl .Ldn41; cmp rbx,1048580
    jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,57; jle .Ldn36
.Ldn41:
.Ldn38:
    cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; push rax; pop rdi; call dn_letter
    test rax,rax; jz .Ldn42; mov edi,offset dn_text_m4; jmp dense_stop
.Ldn42:
    mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_tk+rcx*8],1; mov rax,rbp
    mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov [da_tv+rcx*8],rax; jmp .Ldn43
.Ldn35:
    mov rdi,r12; call dn_letter; test rax,rax; jz .Ldn44; mov rax,rbx; mov qword ptr [rsp+32],rax; jmp .Ldn46
.Ldn45:
    add rbx,1
.Ldn46:
    cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; push rax; pop rdi; call dn_letter
    test rax,rax; jnz .Ldn45; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,48
    jl .Ldn48; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,57; jle .Ldn45
.Ldn48:
.Ldn47:
    mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_tk+rcx*8],2; mov rax,rbx
    sub rax,qword ptr [rsp+32]; push rax; pop rsi; mov rdi,qword ptr [rsp+32]; call dn_intern
    mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov [da_tv+rcx*8],rax; mov rax,qword ptr [rsp+0]
    test rax,rax; jz .Ldn49; mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]
    cmp rax,14; jne .Ldn49; mov r14d,1
.Ldn49:
    jmp .Ldn50
.Ldn44:
    cmp r12,33; jl .Ldn52; cmp r12,126; jle .Ldn51
.Ldn52:
    mov edi,offset dn_text_m5; jmp dense_stop
.Ldn51:
    cmp r12,125; jne .Ldn53; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn53; mov qword ptr [rsp+24],0
.Ldn53:
    cmp r12,123; jne .Ldn54; cmp r14,1; jne .Ldn54; mov r14d,2
.Ldn54:
    mov qword ptr [rsp+8],0; cmp r15,61; jne .Ldn55; cmp r12,61; je .Ldn56; cmp r12,33; je .Ldn56; cmp r12,60
    je .Ldn56; cmp r12,62; je .Ldn56; cmp r12,43; je .Ldn56; cmp r12,45; je .Ldn56; cmp r12,42; je .Ldn56
    cmp r12,47; je .Ldn56; cmp r12,37; jne .Ldn55
.Ldn56:
    mov qword ptr [rsp+8],1
.Ldn55:
    cmp r12,r15; jne .Ldn57; cmp r12,38; je .Ldn58; cmp r12,124; je .Ldn58; cmp r12,43; je .Ldn58; cmp r12,45
    je .Ldn58; cmp r12,46; jne .Ldn57
.Ldn58:
    mov qword ptr [rsp+8],1
.Ldn57:
    add rbx,1; mov rax,qword ptr [rsp+8]; test rax,rax; jz .Ldn59; mov rax,r15; shl rax,8; or r12,rax; add rbx,1
    cmp r12,11822; jne .Ldn60; cmp rbx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rbx]; cmp rax,61
    jne .Ldn60; mov r12d,4009518; add rbx,1
.Ldn60:
.Ldn59:
    mov rax,r12; mov rcx,qword ptr [dv_tn]; cmp rcx,65536; jae dense_bounds; mov [da_tk+rcx*8],rax
.Ldn50:
.Ldn43:
    add qword ptr [dv_tn],1; mov qword ptr [rsp+0],0
.Ldn21:
    cmp rbx,r13; jl .Ldn20
.Ldn22:
.Ldn19:
    add rsp,40; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_node:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbp,rdi; mov r12,rsi; mov r13,rdx; mov r14,rcx; mov r15,r8; cmp qword ptr [dv_nn],65536; jl .Ldn62
    mov edi,offset dn_text_m6; jmp dense_stop
.Ldn62:
    mov rbx,qword ptr [dv_nn]; add qword ptr [dv_nn],1; mov rax,rbp; cmp rbx,65536; jae dense_bounds
    mov [da_nk+rbx*8],rax; mov rax,r12; cmp rbx,65536; jae dense_bounds; mov [da_na+rbx*8],rax; mov rax,r13
    cmp rbx,65536; jae dense_bounds; mov [da_nb+rbx*8],rax; mov rax,r14; cmp rbx,65536; jae dense_bounds
    mov [da_nc+rbx*8],rax; mov rax,r15; cmp rbx,65536; jae dense_bounds; mov [da_nv+rbx*8],rax
    mov rax,qword ptr [dv_eline]; cmp rbx,65536; jae dense_bounds; mov [da_nl+rbx*8],rax; cmp rbp,10; je .Ldn64
    cmp rbp,11; je .Ldn64; cmp rbp,12; je .Ldn64; cmp rbp,13; je .Ldn64; cmp rbp,19; jne .Ldn63
.Ldn64:
    cmp rbx,65536; jae dense_bounds; mov qword ptr [da_ty+rbx*8],1
.Ldn63:
    mov rax,rbx; jmp .Ldn61
.Ldn61:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_num:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov edi,1; xor esi,esi; xor edx,edx
    xor ecx,ecx; mov r8,rbx; call dn_node; jmp .Ldn65
.Ldn65:
    pop rbx; ret
dn_peek:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_at]; add rax,rbx
    cmp rax,qword ptr [dv_lim]; jl .Ldn67; xor eax,eax; jmp .Ldn66
.Ldn67:
    mov rax,rbx; test rax,rax; jnz .Ldn68; mov rcx,qword ptr [dv_at]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_tl+rcx*8]; mov qword ptr [dv_eline],rax
.Ldn68:
    mov rax,qword ptr [dv_at]; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_tk+rcx*8]
    jmp .Ldn66
.Ldn66:
    pop rbx; ret
dn_word:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_at]; add rax,rbx
    cmp rax,qword ptr [dv_lim]; jge .Ldn70; mov rax,qword ptr [dv_at]; add rax,rbx; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tk+rcx*8]; cmp rax,2; jne .Ldn70; mov rax,qword ptr [dv_at]; add rax,rbx
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; jmp .Ldn69
.Ldn70:
    mov rax,-1; jmp .Ldn69
.Ldn69:
    pop rbx; ret
dn_take:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; xor edi,edi; call dn_peek; cmp rax,rbx
    je .Ldn72; mov edi,offset dn_text_m7; jmp dense_stop
.Ldn72:
    add qword ptr [dv_at],1
.Ldn71:
    pop rbx; ret
dn_got:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; xor edi,edi; call dn_peek; cmp rax,rbx
    jne .Ldn74; add qword ptr [dv_at],1; mov eax,1; jmp .Ldn73
.Ldn74:
    xor eax,eax; jmp .Ldn73
.Ldn73:
    pop rbx; ret
dn_key:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; xor edi,edi; call dn_peek; test rax,rax
    jz .Ldn76; xor edi,edi; call dn_word; cmp rax,rbx; jne .Ldn76; add qword ptr [dv_at],1; mov eax,1
    jmp .Ldn75
.Ldn76:
    xor eax,eax; jmp .Ldn75
.Ldn75:
    pop rbx; ret
dn_newvar:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; mov r12,rsi
    mov r13,rdx; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]
    mov rbx,rax; cmp rbx,61; jl .Ldn78; mov edi,offset dn_text_m8; jmp dense_stop
.Ldn78:
    mov rax,rbx; add rax,1; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_pvars+rcx*8],rax
    mov rax,rbp; push rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,65536; jae dense_bounds; mov [da_vname+rcx*8],rax; mov rax,r12; push rax; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds; mov [da_vty+rcx*8],rax
    mov rax,r13; push rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,65536; jae dense_bounds; mov [da_vmut+rcx*8],rax; mov rax,rbx; jmp .Ldn77
.Ldn77:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_find:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; mov rcx,qword ptr [dv_cur]
    cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; sub rax,1; mov rbx,rax; jmp .Ldn81
.Ldn80:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vname+rcx*8]; cmp rax,rbp; jne .Ldn83; mov rax,rbx; jmp .Ldn79
.Ldn83:
    sub rbx,1
.Ldn81:
    test rbx,rbx; jge .Ldn80
.Ldn82:
    mov rax,-1; jmp .Ldn79
.Ldn79:
    pop rbp; pop rbx; ret
dn_one:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; test rbx,rbx; jl .Ldn85; cmp rbx,8192
    jae dense_bounds; mov rax,[da_nmlen+rbx*8]; cmp rax,1; jne .Ldn85; cmp rbx,8192; jae dense_bounds
    mov rax,[da_nmat+rbx*8]; mov rcx,rax; cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]
    mov rbp,rax; cmp rbp,97; jl .Ldn86; cmp rbp,122; jg .Ldn86; cmp rbx,qword ptr [dv_txname]; je .Ldn86
    cmp rbx,qword ptr [dv_tbname]; je .Ldn86; mov rax,rbp; jmp .Ldn84
.Ldn86:
.Ldn85:
    xor eax,eax; jmp .Ldn84
.Ldn84:
    pop rbp; pop rbx; ret
dn_reg:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r13,rdi; mov rdi,r13
    call dn_one; mov r12,rax; mov rax,r12; test rax,rax; jnz .Ldn88; mov edi,offset dn_text_m9; jmp dense_stop
.Ldn88:
    mov rdi,r13; call dn_find; mov rbx,rax; test rbx,rbx; jl .Ldn89; mov rax,rbx; jmp .Ldn87
.Ldn89:
    mov ebp,97; jmp .Ldn91
.Ldn90:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; sub rax,1; mov rbx,rax
    jmp .Ldn94
.Ldn93:
    sub rbx,1
.Ldn94:
    test rbx,rbx; jl .Ldn96; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_vname+rcx*8]; test rax,rax; jl .Ldn93; mov rax,qword ptr [dv_cur]; imul rax,64
    add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vname+rcx*8]; mov rcx,rax
    cmp rcx,8192; jae dense_bounds; mov rax,[da_nmlen+rcx*8]; cmp rax,1; jne .Ldn93; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vname+rcx*8]
    mov rcx,rax; cmp rcx,8192; jae dense_bounds; mov rax,[da_nmat+rcx*8]; mov rcx,rax; cmp rcx,1048580
    jae dense_bounds; movzx eax,byte ptr [da_src+rcx]; cmp rax,rbp; jne .Ldn93
.Ldn96:
.Ldn95:
    test rbx,rbx; jge .Ldn97; cmp qword ptr [dv_txname],0; jl .Ldn98; mov rcx,qword ptr [dv_txname]
    cmp rcx,8192; jae dense_bounds; mov rax,[da_nmat+rcx*8]; mov rcx,rax; cmp rcx,1048580; jae dense_bounds
    movzx eax,byte ptr [da_src+rcx]; cmp rax,rbp; jne .Ldn98; mov rcx,qword ptr [dv_txname]; cmp rcx,8192
    jae dense_bounds; mov rax,[da_nmlen+rcx*8]; cmp rax,1; je .Ldn97
.Ldn98:
    cmp qword ptr [dv_tbname],0; jl .Ldn99; mov rcx,qword ptr [dv_tbname]; cmp rcx,8192; jae dense_bounds
    mov rax,[da_nmat+rcx*8]; mov rcx,rax; cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]
    cmp rax,rbp; jne .Ldn99; mov rcx,qword ptr [dv_tbname]; cmp rcx,8192; jae dense_bounds
    mov rax,[da_nmlen+rcx*8]; cmp rax,1; je .Ldn97
.Ldn99:
    mov edi,offset dn_text_m10; jmp dense_stop
.Ldn97:
    add rbp,1
.Ldn91:
    cmp rbp,r12; jl .Ldn90
.Ldn92:
    mov rdi,r13; xor esi,esi; mov edx,1; call dn_newvar; jmp .Ldn87
.Ldn87:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_enter:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp qword ptr [dv_lsp],250; jle .Ldn101
    mov edi,offset dn_text_m11; jmp dense_stop
.Ldn101:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,qword ptr [dv_lsp]; cmp rcx,256
    jae dense_bounds; mov [da_lopen+rcx*8],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]
    test rax,rax; jz .Ldn102; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; jmp .Ldn103
.Ldn102:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
.Ldn103:
    push rax; mov rax,qword ptr [dv_lsp]; add rax,1; mov rcx,rax; pop rax; cmp rcx,256; jae dense_bounds
    mov [da_lopen+rcx*8],rax; add qword ptr [dv_lsp],2
.Ldn100:
    pop rbx; ret
dn_closing:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,qword ptr [dv_rbase]; jmp .Ldn106
.Ldn105:
    mov rax,qword ptr [dv_cur]; imul rax,64; push rax; cmp rbx,256; jae dense_bounds; mov rax,[da_lopen+rbx*8]
    mov rcx,rax; pop rax; add rax,rcx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov qword ptr [da_vmut+rcx*8],3; add rbx,1
.Ldn106:
    cmp rbx,qword ptr [dv_lsp]; jl .Ldn105
.Ldn107:
.Ldn104:
    pop rbx; ret
dn_counter:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov rcx,qword ptr [dv_cur]
    cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; mov r12,rax; mov rdi,rbp; call dn_reg; mov rbx,rax
    cmp rbx,r12; jge .Ldn109; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_vmut+rcx*8]; cmp rax,3; je .Ldn109; mov edi,offset dn_text_m12; jmp dense_stop
.Ldn109:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov qword ptr [da_vmut+rcx*8],3; mov rax,rbx; jmp .Ldn108
.Ldn108:
    pop r12; pop rbp; pop rbx; ret
dn_readable:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_cur]; imul rax,64
    add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vmut+rcx*8]; cmp rax,3; jne .Ldn111
    mov edi,offset dn_text_m13; jmp dense_stop
.Ldn111:
    mov rax,rbx; jmp .Ldn110
.Ldn110:
    pop rbx; ret
dn_writable:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_cur]; imul rax,64
    add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vmut+rcx*8]; cmp rax,2; jl .Ldn113
    mov edi,offset dn_text_m14; jmp dense_stop
.Ldn113:
    mov rax,rbx; jmp .Ldn112
.Ldn112:
    pop rbx; ret
dn_need:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_ty+rbx*8]; cmp rax,rbp; je .Ldn115; cmp rbp,1; jne .Ldn116
    mov edi,offset dn_text_m15; jmp dense_stop
.Ldn116:
    mov edi,offset dn_text_m16; jmp dense_stop
.Ldn115:
    mov rax,rbx; jmp .Ldn114
.Ldn114:
    pop rbp; pop rbx; ret
dn_cat:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; mov rax,rbp
    test rax,rax; jnz .Ldn118; mov rax,r12; jmp .Ldn117
.Ldn118:
    mov rbx,rbp; jmp .Ldn120
.Ldn119:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn120:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax; jnz .Ldn119
.Ldn121:
    mov rax,r12; cmp rbx,65536; jae dense_bounds; mov [da_nx+rbx*8],rax; mov rax,rbp; jmp .Ldn117
.Ldn117:
    pop r12; pop rbp; pop rbx; ret
dn_small:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,-2147483648; setg al; movzx eax,al
    test rax,rax; jz .Ldn123; mov eax,2147483648; cmp rax,rbx; setg al; movzx eax,al
.Ldn123:
    jmp .Ldn122
.Ldn122:
    pop rbx; ret
dn_binary:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbp,rdi; mov r12,rsi; mov rbx,rdx; mov rdi,r12; xor esi,esi; call dn_need; mov rdi,rbx; xor esi,esi
    call dn_need; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,1; jne .Ldn125; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn125; cmp r12,65536; jae dense_bounds
    mov rax,[da_nv+r12*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn125; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn125
    cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nv+rbx*8]; mov r14,rax; cmp rbp,3; jne .Ldn126; mov rax,r13; add rax,r14; push rax; pop rdi
    call dn_num; jmp .Ldn124
.Ldn126:
    cmp rbp,4; jne .Ldn127; mov rax,r13; sub rax,r14; push rax; pop rdi; call dn_num; jmp .Ldn124
.Ldn127:
    cmp rbp,5; jne .Ldn128; mov rax,r13; imul rax,r14; push rax; pop rdi; call dn_num; jmp .Ldn124
.Ldn128:
.Ldn125:
    cmp rbp,4; jne .Ldn129; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn129
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov rcx,rax; xor eax,eax; sub rax,rcx; cmp rbx,65536
    jae dense_bounds; mov [da_nv+rbx*8],rax; mov ebp,3
.Ldn129:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,1; jne .Ldn130; cmp rbp,3; je .Ldn131
    cmp rbp,5; jne .Ldn130
.Ldn131:
    mov r15,r12; mov r12,rbx; mov rbx,r15
.Ldn130:
    mov rdi,rbp; mov rsi,r12; mov rdx,rbx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn124
.Ldn124:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_expr:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; call dn_either; mov r12,rax; xor edi,edi
    call dn_peek; cmp rax,63; jne .Ldn133; mov edi,63; call dn_take; mov rdi,r12; mov esi,1; call dn_need
    call dn_expr; mov rbx,rax; mov edi,58; call dn_take; call dn_expr; mov rbp,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_ty+rbx*8]; cmp rax,1; jne .Ldn134; mov rdi,rbx; call dn_truth; mov rbx,rax
.Ldn134:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]; cmp rax,1; jne .Ldn135; mov rdi,rbp; call dn_truth
    mov rbp,rax
.Ldn135:
    mov rdi,rbx; xor esi,esi; call dn_need; mov rdi,rbp; xor esi,esi; call dn_need; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn136; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; cmp rax,1; jne .Ldn136; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]
    cmp rax,1; jne .Ldn136; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; test rax,rax; jne .Ldn136
    mov rdi,r12; call dn_truth; jmp .Ldn132
.Ldn136:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn137; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1; jne .Ldn137; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nv+rbx*8]; test rax,rax; jne .Ldn137; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]
    cmp rax,1; jne .Ldn137; mov edi,13; mov rsi,r12; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node
    push rax; pop rdi; call dn_truth; jmp .Ldn132
.Ldn137:
    mov edi,14; mov rsi,r12; mov rdx,rbx; mov rcx,rbp; xor r8d,r8d; call dn_node; jmp .Ldn132
.Ldn133:
    mov rax,r12; jmp .Ldn132
.Ldn132:
    pop r12; pop rbp; pop rbx; ret
dn_truth:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov edi,25; mov rsi,rbx; xor edx,edx
    xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn138
.Ldn138:
    pop rbx; ret
dn_either:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; call dn_both; mov rbx,rax; jmp .Ldn141
.Ldn140:
    mov edi,31868; call dn_take; mov rdi,rbx; mov esi,1; call dn_need; call dn_both; push rax; pop rdi
    mov esi,1; call dn_need; push rax; pop rdx; mov edi,12; mov rsi,rbx; xor ecx,ecx; xor r8d,r8d; call dn_node
    mov rbx,rax
.Ldn141:
    xor edi,edi; call dn_peek; cmp rax,31868; je .Ldn140
.Ldn142:
    mov rax,rbx; jmp .Ldn139
.Ldn139:
    pop rbx; ret
dn_both:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; call dn_compare; mov rbx,rax; jmp .Ldn145
.Ldn144:
    mov edi,9766; call dn_take; mov rdi,rbx; mov esi,1; call dn_need; call dn_compare; push rax; pop rdi
    mov esi,1; call dn_need; push rax; pop rdx; mov edi,11; mov rsi,rbx; xor ecx,ecx; xor r8d,r8d; call dn_node
    mov rbx,rax
.Ldn145:
    xor edi,edi; call dn_peek; cmp rax,9766; je .Ldn144
.Ldn146:
    mov rax,rbx; jmp .Ldn143
.Ldn143:
    pop rbx; ret
dn_compare:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; call dn_total
    mov rbp,rax; xor edi,edi; call dn_peek; mov r12,rax; xor ebx,ebx; cmp r12,15677; jne .Ldn148; mov ebx,4
    jmp .Ldn149
.Ldn148:
    cmp r12,15649; jne .Ldn150; mov ebx,5; jmp .Ldn151
.Ldn150:
    cmp r12,60; jne .Ldn152; mov ebx,12; jmp .Ldn153
.Ldn152:
    cmp r12,62; jne .Ldn154; mov ebx,15; jmp .Ldn155
.Ldn154:
    cmp r12,15676; jne .Ldn156; mov ebx,14; jmp .Ldn157
.Ldn156:
    cmp r12,15678; jne .Ldn158; mov ebx,13
.Ldn158:
.Ldn157:
.Ldn155:
.Ldn153:
.Ldn151:
.Ldn149:
    mov rax,rbx; test rax,rax; jnz .Ldn159; mov rax,rbp; jmp .Ldn147
.Ldn159:
    add qword ptr [dv_at],1; mov rdi,rbp; xor esi,esi; call dn_need; call dn_total; push rax; pop rdi
    xor esi,esi; call dn_need; mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1
    jne .Ldn160; mov r14,rbp; mov rbp,r13; mov r13,r14; mov rdi,rbx; call dn_mirror; mov rbx,rax
.Ldn160:
    mov edi,10; mov rsi,rbp; mov rdx,r13; xor ecx,ecx; mov r8,rbx; call dn_node; jmp .Ldn147
.Ldn147:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_mirror:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,12; jne .Ldn162; mov eax,15
    jmp .Ldn161
.Ldn162:
    cmp rbx,15; jne .Ldn163; mov eax,12; jmp .Ldn161
.Ldn163:
    cmp rbx,14; jne .Ldn164; mov eax,13; jmp .Ldn161
.Ldn164:
    cmp rbx,13; jne .Ldn165; mov eax,14; jmp .Ldn161
.Ldn165:
    mov rax,rbx; jmp .Ldn161
.Ldn161:
    pop rbx; ret
dn_total:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; call dn_product; mov rbp,rax; jmp .Ldn168
.Ldn167:
    mov edi,43; call dn_got; test rax,rax; jz .Ldn170; mov eax,3; jmp .Ldn171
.Ldn170:
    mov eax,4
.Ldn171:
    mov rbx,rax; cmp rbx,4; jne .Ldn172; mov edi,45; call dn_take
.Ldn172:
    call dn_product; push rax; pop rdx; mov rdi,rbx; mov rsi,rbp; call dn_binary; mov rbp,rax
.Ldn168:
    xor edi,edi; call dn_peek; cmp rax,43; je .Ldn167; xor edi,edi; call dn_peek; cmp rax,45; je .Ldn167
.Ldn169:
    mov rax,rbp; jmp .Ldn166
.Ldn166:
    pop rbp; pop rbx; ret
dn_product:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; call dn_unary; mov rbp,rax; jmp .Ldn175
.Ldn174:
    mov edi,42; call dn_got; test rax,rax; jz .Ldn177; mov ebx,5; jmp .Ldn178
.Ldn177:
    mov edi,47; call dn_got; test rax,rax; jz .Ldn179; mov ebx,6; jmp .Ldn180
.Ldn179:
    mov edi,37; call dn_got; test rax,rax; jz .Ldn181; mov ebx,7; jmp .Ldn182
.Ldn181:
    mov rax,rbp; jmp .Ldn173
.Ldn182:
.Ldn180:
.Ldn178:
    call dn_unary; push rax; pop rdx; mov rdi,rbx; mov rsi,rbp; call dn_binary; mov rbp,rax
.Ldn175:
    mov eax,1; test rax,rax; jnz .Ldn174
.Ldn176:
.Ldn173:
    pop rbp; pop rbx; ret
dn_unary:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov edi,45; call dn_got; test rax,rax; jz .Ldn184
    call dn_unary; push rax; pop rdi; xor esi,esi; call dn_need; mov rbx,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn185; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]
    mov rcx,rax; xor eax,eax; sub rax,rcx; cmp rbx,65536; jae dense_bounds; mov [da_nv+rbx*8],rax; mov rax,rbx
    jmp .Ldn183
.Ldn185:
    mov edi,8; mov rsi,rbx; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn183
.Ldn184:
    mov edi,33; call dn_got; test rax,rax; jz .Ldn186; call dn_unary; push rax; pop rdi; mov esi,1; call dn_need
    push rax; pop rsi; mov edi,13; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn183
.Ldn186:
    call dn_atom; jmp .Ldn183
.Ldn183:
    pop rbx; ret
dn_variable:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov edi,2; mov rsi,rbx; xor edx,edx
    xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbp,rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vty+rcx*8]; cmp rbp,65536; jae dense_bounds
    mov [da_ty+rbp*8],rax; mov rax,rbp; jmp .Ldn187
.Ldn187:
    pop rbp; pop rbx; ret
dn_index:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rax,qword ptr [dv_dense]; test rax,rax
    jz .Ldn189; mov edi,46; call dn_got; test rax,rax; jz .Ldn189; xor edi,edi; call dn_peek; cmp rax,1
    jne .Ldn190; call dn_atom; jmp .Ldn188
.Ldn190:
    xor edi,edi; call dn_word; mov rbx,rax; mov edi,2; call dn_take; mov rdi,rbx; call dn_reg; push rax; pop rdi
    call dn_readable; push rax; pop rdi; call dn_variable; jmp .Ldn188
.Ldn189:
    mov edi,91; call dn_take; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; mov rbp,rax
    mov edi,93; call dn_take; mov rax,rbp; jmp .Ldn188
.Ldn188:
    pop rbp; pop rbx; ret
dn_table:
    cmp rsp,[dense_floor]; jb dense_deep; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov rax,[da_ptab+rcx*8]; test rax,rax; jge .Ldn192; mov rdi,-1; mov esi,3; xor edx,edx; call dn_newvar
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_ptab+rcx*8],rax
.Ldn192:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_ptab+rcx*8]; jmp .Ldn191
.Ldn191:
    ret
dn_atom:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; xor edi,edi
    call dn_peek; mov r13,rax; cmp r13,1; jne .Ldn194; add qword ptr [dv_at],1; mov rax,qword ptr [dv_at]
    sub rax,1; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; push rax; pop rdi
    call dn_num; jmp .Ldn193
.Ldn194:
    mov edi,40; call dn_got; test rax,rax; jz .Ldn195; call dn_expr; mov r14,rax; mov edi,41; call dn_take
    mov rax,r14; jmp .Ldn193
.Ldn195:
    cmp r13,35; jne .Ldn196; mov rax,qword ptr [dv_dense]; test rax,rax; jz .Ldn196; add qword ptr [dv_at],1
    mov rax,qword ptr [dv_txslot]; add rax,1; push rax; pop rdi; call dn_variable; jmp .Ldn193
.Ldn196:
    cmp r13,2; je .Ldn197; mov edi,offset dn_text_m17; jmp dense_stop
.Ldn197:
    mov rcx,qword ptr [dv_at]; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; mov rbp,rax; cmp rbp,12
    jne .Ldn198; mov edi,1; call dn_peek; cmp rax,40; jne .Ldn198; add qword ptr [dv_at],2; call dn_expr
    push rax; pop rdi; xor esi,esi; call dn_need; mov r14,rax; mov edi,41; call dn_take; mov edi,9; mov rsi,r14
    xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn193
.Ldn198:
    cmp rbp,19; jne .Ldn199; call dn_choice; jmp .Ldn193
.Ldn199:
    mov rax,qword ptr [dv_dense]; test rax,rax; jz .Ldn200; cmp rbp,5; jl .Ldn201; cmp rbp,10; jg .Ldn201
    cmp rbp,8; je .Ldn201; call dn_reduction; jmp .Ldn193
.Ldn201:
    cmp rbp,qword ptr [dv_txname]; jne .Ldn202; add qword ptr [dv_at],1; mov rax,qword ptr [dv_txslot]; push rax
    call dn_index; push rax; pop rdx; pop rsi; mov edi,15; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn193
.Ldn202:
    cmp rbp,qword ptr [dv_tbname]; jne .Ldn203; add qword ptr [dv_at],1; call dn_table; mov r12,rax
    call dn_index; push rax; pop rdx; mov edi,16; mov rsi,r12; xor ecx,ecx; xor r8d,r8d; call dn_node
    jmp .Ldn193
.Ldn203:
.Ldn200:
    mov edi,1; call dn_peek; cmp rax,40; jne .Ldn204; call dn_call; jmp .Ldn193
.Ldn204:
    mov rax,qword ptr [dv_dense]; test rax,rax; jz .Ldn205; add qword ptr [dv_at],1; mov rdi,rbp; call dn_reg
    push rax; pop rdi; call dn_readable; push rax; pop rdi; call dn_variable; jmp .Ldn193
.Ldn205:
    add qword ptr [dv_at],1; mov rdi,rbp; call dn_find; mov r12,rax; test r12,r12; jl .Ldn206
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,r12; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,2; jne .Ldn207; xor edi,edi; call dn_peek; cmp rax,91; jne .Ldn207
    call dn_index; push rax; pop rdx; mov edi,15; mov rsi,r12; xor ecx,ecx; xor r8d,r8d; call dn_node
    jmp .Ldn193
.Ldn207:
    mov rdi,r12; call dn_variable; jmp .Ldn193
.Ldn206:
    xor ebx,ebx; jmp .Ldn209
.Ldn208:
    cmp rbx,64; jae dense_bounds; mov rax,[da_gname+rbx*8]; cmp rax,rbp; jne .Ldn211; call dn_index; push rax
    pop rdx; mov edi,17; mov rsi,rbx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn193
.Ldn211:
    add rbx,1
.Ldn209:
    cmp rbx,qword ptr [dv_gn]; jl .Ldn208
.Ldn210:
    mov edi,offset dn_text_m18; jmp dense_stop
.Ldn193:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_call:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov rcx,qword ptr [dv_at]; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; mov r15,rax
    add qword ptr [dv_at],2; xor r14d,r14d; cmp r15,20; jne .Ldn213; xor r13d,r13d; jmp .Ldn215
.Ldn214:
    xor edi,edi; call dn_word; push rax; cmp r13,64; jae dense_bounds; mov rax,[da_gname+r13*8]; mov rcx,rax
    pop rax; cmp rax,rcx; jne .Ldn217; mov edi,1; call dn_peek; cmp rax,41; jne .Ldn217; add qword ptr [dv_at],2
    cmp r13,64; jae dense_bounds; mov rax,[da_gsize+r13*8]; push rax; pop rdi; call dn_num; jmp .Ldn212
.Ldn217:
    add r13,1
.Ldn215:
    cmp r13,qword ptr [dv_gn]; jl .Ldn214
.Ldn216:
    call dn_expr; mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]; cmp rax,2; jne .Ldn219
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; je .Ldn218
.Ldn219:
    mov edi,offset dn_text_m19; jmp dense_stop
.Ldn218:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; add rax,1; push rax; pop rdi; call dn_variable
    mov r14,rax; jmp .Ldn220
.Ldn213:
    cmp r15,21; jne .Ldn221; mov edi,23; xor esi,esi; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node
    mov r14,rax; jmp .Ldn222
.Ldn221:
    cmp r15,22; jne .Ldn223; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; mov rbp,rax; mov rdi,-1
    mov esi,2; xor edx,edx; call dn_newvar; mov qword ptr [rsp+16],rax; mov rdi,-1; xor esi,esi; xor edx,edx
    call dn_newvar; mov edi,43; mov rsi,qword ptr [rsp+16]; mov rdx,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node
    push rax; mov rdi,qword ptr [rsp+24]; call dn_variable; push rax; pop rdx; pop rsi; mov edi,18; xor ecx,ecx
    xor r8d,r8d; call dn_node; mov r14,rax; cmp r14,65536; jae dense_bounds; mov qword ptr [da_ty+r14*8],2
    jmp .Ldn224
.Ldn223:
    cmp r15,23; jne .Ldn225; call dn_expr; mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]
    cmp rax,2; je .Ldn226; mov edi,offset dn_text_m19; jmp dense_stop
.Ldn226:
    mov edi,21; mov rsi,rbp; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; mov r14,rax; jmp .Ldn227
.Ldn225:
    cmp r15,24; jne .Ldn228; call dn_storage; mov r13,rax; mov edi,44; call dn_take; call dn_expr; push rax
    pop rdi; xor esi,esi; call dn_need; mov qword ptr [rsp+0],rax; mov edi,44; call dn_take; call dn_expr
    push rax; pop rdi; xor esi,esi; call dn_need; mov qword ptr [rsp+8],rax; mov edi,22
    mov rsi,qword ptr [rsp+0]; mov rdx,qword ptr [rsp+8]; xor ecx,ecx; mov r8,r13; call dn_node; mov r14,rax
    jmp .Ldn229
.Ldn228:
    cmp r15,25; jne .Ldn230; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need
    mov qword ptr [rsp+0],rax; mov edi,44; call dn_take; call dn_storage; mov r13,rax; mov edi,44; call dn_take
    call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; mov qword ptr [rsp+8],rax; mov edi,44
    call dn_take; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; mov qword ptr [rsp+24],rax
    mov edi,44; mov rsi,qword ptr [rsp+0]; mov rdx,qword ptr [rsp+8]; mov rcx,qword ptr [rsp+24]; mov r8,r13
    call dn_node; mov r14,rax; cmp r14,65536; jae dense_bounds; mov qword ptr [da_ty+r14*8],3; jmp .Ldn231
.Ldn230:
    xor ebx,ebx; jmp .Ldn233
.Ldn232:
    add rbx,1
.Ldn233:
    cmp rbx,qword ptr [dv_pn]; jge .Ldn235; cmp rbx,1024; jae dense_bounds; mov rax,[da_pname+rbx*8]
    cmp rax,r15; jne .Ldn232
.Ldn235:
.Ldn234:
    cmp rbx,qword ptr [dv_pn]; jge .Ldn237; cmp rbx,qword ptr [dv_cur]; jne .Ldn236
.Ldn237:
    mov edi,offset dn_text_m20; jmp dense_stop
.Ldn236:
    mov edi,20; xor esi,esi; xor edx,edx; xor ecx,ecx; mov r8,rbx; call dn_node; mov r14,rax; xor r12d,r12d
    jmp .Ldn239
.Ldn238:
    mov rax,r12; test rax,rax; jz .Ldn241; mov edi,44; call dn_take
.Ldn241:
    call dn_expr; mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]; push rax; mov rax,rbx
    imul rax,64; add rax,r12; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vty+rcx*8]; mov rcx,rax
    pop rax; cmp rax,rcx; je .Ldn242; mov edi,offset dn_text_m21; jmp dense_stop
.Ldn242:
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; push rax; mov edi,45; mov rsi,rbp; xor edx,edx
    xor ecx,ecx; mov r8,r12; call dn_node; push rax; pop rsi; pop rdi; call dn_cat; cmp r14,65536
    jae dense_bounds; mov [da_na+r14*8],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]; cmp rax,2
    jne .Ldn243; mov eax,2; jmp .Ldn244
.Ldn243:
    mov eax,1
.Ldn244:
    add r12,rax
.Ldn239:
    cmp rbx,1024; jae dense_bounds; mov rax,[da_pargs+rbx*8]; cmp rax,r12; jg .Ldn238
.Ldn240:
    cmp rbx,1024; jae dense_bounds; add qword ptr [da_psites+rbx*8],1; mov rax,r14; cmp rbx,1024
    jae dense_bounds; mov [da_psite+rbx*8],rax
.Ldn231:
.Ldn229:
.Ldn227:
.Ldn224:
.Ldn222:
.Ldn220:
    mov edi,41; call dn_take; mov rax,r14; jmp .Ldn212
.Ldn212:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_storage:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; xor ebx,ebx; jmp .Ldn247
.Ldn246:
    xor edi,edi; call dn_word; push rax; cmp rbx,64; jae dense_bounds; mov rax,[da_gname+rbx*8]; mov rcx,rax
    pop rax; cmp rax,rcx; jne .Ldn249; add qword ptr [dv_at],1; mov rax,rbx; jmp .Ldn245
.Ldn249:
    add rbx,1
.Ldn247:
    cmp rbx,qword ptr [dv_gn]; jl .Ldn246
.Ldn248:
    mov edi,offset dn_text_m22; jmp dense_stop
.Ldn245:
    pop rbx; ret
dn_choice:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14
    add qword ptr [dv_at],1; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; mov r14,rax; mov edi,24
    mov rsi,r14; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbx,rax; xor r13d,r13d; mov edi,123
    call dn_take; jmp .Ldn252
.Ldn251:
    mov rbp,-1; xor edi,edi; call dn_peek; cmp rax,1; jne .Ldn254; mov rcx,qword ptr [dv_at]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tv+rcx*8]; mov rbp,rax; add qword ptr [dv_at],1; jmp .Ldn255
.Ldn254:
    xor edi,edi; call dn_peek; cmp rax,2; jne .Ldn257; mov rcx,qword ptr [dv_at]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tv+rcx*8]; mov rcx,rax; cmp rcx,8192; jae dense_bounds
    mov rax,[da_nmlen+rcx*8]; cmp rax,1; jne .Ldn257; mov rcx,qword ptr [dv_at]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_tv+rcx*8]; mov rcx,rax; cmp rcx,8192; jae dense_bounds; mov rax,[da_nmat+rcx*8]; mov rcx,rax
    cmp rcx,1048580; jae dense_bounds; movzx eax,byte ptr [da_src+rcx]; cmp rax,95; je .Ldn256
.Ldn257:
    mov edi,offset dn_text_m23; jmp dense_stop
.Ldn256:
    add qword ptr [dv_at],1
.Ldn255:
    mov edi,58; call dn_take; call dn_expr; push rax; pop rdi; xor esi,esi; call dn_need; push rax; pop rsi
    mov edi,45; xor edx,edx; xor ecx,ecx; mov r8,rbp; call dn_node; mov r12,rax; test rbp,rbp; jge .Ldn258
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; jz .Ldn259; mov edi,offset dn_text_m24
    jmp dense_stop
.Ldn259:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; cmp rbx,65536; jae dense_bounds
    mov [da_nc+rbx*8],rax; jmp .Ldn260
.Ldn258:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,rbp; je .Ldn261; mov edi,offset dn_text_m25
    jmp dense_stop
.Ldn261:
    cmp rbx,65536; jae dense_bounds; add qword ptr [da_nv+rbx*8],1; mov rax,r13; test rax,rax; jz .Ldn262
    mov rax,r12; cmp r13,65536; jae dense_bounds; mov [da_nx+r13*8],rax; jmp .Ldn263
.Ldn262:
    mov rax,r12; cmp rbx,65536; jae dense_bounds; mov [da_nb+rbx*8],rax
.Ldn263:
    mov r13,r12
.Ldn260:
    mov edi,44; call dn_got; test rax,rax; jnz .Ldn264; mov edi,125; call dn_take; jmp .Ldn253
.Ldn264:
.Ldn252:
    mov edi,125; call dn_got; test rax,rax; jz .Ldn251
.Ldn253:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; jz .Ldn266; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; test rax,rax; jnz .Ldn265
.Ldn266:
    mov edi,offset dn_text_m26; jmp dense_stop
.Ldn265:
    mov rax,rbx; jmp .Ldn250
.Ldn250:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_header:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    xor edi,edi; call dn_word; mov r14,rax; mov edi,2; call dn_take; mov rdi,r14; call dn_counter; mov r12,rax
    mov rbp,-1; mov edi,44; call dn_got; test rax,rax; jz .Ldn268; xor edi,edi; call dn_word; mov r14,rax
    mov edi,2; call dn_take; mov rdi,r14; call dn_counter; mov rbp,rax; cmp rbp,r12; jne .Ldn269
    mov edi,offset dn_text_m27; jmp dense_stop
.Ldn269:
.Ldn268:
    mov edi,61; call dn_take; mov edi,39; mov rsi,r12; xor edx,edx; xor ecx,ecx; mov r8d,2; call dn_node
    mov rbx,rax; cmp qword ptr [dv_txname],0; jl .Ldn270; xor edi,edi; call dn_word
    cmp rax,qword ptr [dv_txname]; jne .Ldn270; mov edi,1; call dn_peek; cmp rax,46; je .Ldn270; mov edi,1
    call dn_peek; cmp rax,91; je .Ldn270; add qword ptr [dv_at],1; mov r15,r12; test rbp,rbp; jge .Ldn271
    mov rbp,r12; mov rdi,-1; xor esi,esi; xor edx,edx; call dn_newvar; mov r15,rax
.Ldn271:
    mov rax,r15; cmp rbx,65536; jae dense_bounds; mov [da_na+rbx*8],rax; xor edi,edi; call dn_num; cmp rbx,65536
    jae dense_bounds; mov [da_nb+rbx*8],rax; mov rax,qword ptr [dv_txslot]; add rax,1; push rax; pop rdi
    call dn_variable; cmp rbx,65536; jae dense_bounds; mov [da_nc+rbx*8],rax; mov rax,qword ptr [dv_txslot]
    push rax; mov rdi,r15; call dn_variable; push rax; pop rdx; pop rsi; mov edi,15; xor ecx,ecx; xor r8d,r8d
    call dn_node; push rax; pop rdx; mov edi,32; mov rsi,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node
    cmp rbx,65536; jae dense_bounds; mov [da_nd+rbx*8],rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,r12
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_vmut+rcx*8],2; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,rbp; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_vmut+rcx*8],2
    mov rax,rbx; jmp .Ldn267
.Ldn270:
    test rbp,rbp; jl .Ldn272; mov edi,offset dn_text_m28; jmp dense_stop
.Ldn272:
    call dn_total; push rax; pop rdi; xor esi,esi; call dn_need; mov qword ptr [rsp+0],rax
    mov qword ptr [rsp+8],0; xor edi,edi; call dn_peek; cmp rax,11822; je .Ldn274; xor edi,edi; call dn_peek
    cmp rax,4009518; jne .Ldn273
.Ldn274:
    xor edi,edi; call dn_peek; cmp rax,4009518; sete al; movzx eax,al; mov qword ptr [rsp+8],rax
    add qword ptr [dv_at],1; call dn_total; push rax; pop rdi; xor esi,esi; call dn_need
    mov qword ptr [rsp+16],rax; jmp .Ldn275
.Ldn273:
    mov rax,qword ptr [rsp+0]; mov qword ptr [rsp+16],rax; xor edi,edi; call dn_num; mov qword ptr [rsp+0],rax
.Ldn275:
    mov r13d,1; mov edi,11; call dn_key; test rax,rax; jz .Ldn276; mov rcx,qword ptr [dv_at]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tv+rcx*8]; mov r13,rax; mov edi,1; call dn_take; cmp r13,1; jl .Ldn278
    cmp r13,1000000; jle .Ldn277
.Ldn278:
    mov edi,offset dn_text_m29; jmp dense_stop
.Ldn277:
.Ldn276:
    mov rax,qword ptr [rsp+0]; cmp rbx,65536; jae dense_bounds; mov [da_nb+rbx*8],rax
    mov rax,qword ptr [rsp+16]; cmp rbx,65536; jae dense_bounds; mov [da_nc+rbx*8],rax; mov rax,r13; imul rax,2
    add rax,qword ptr [rsp+8]; cmp rbx,65536; jae dense_bounds; mov [da_nv+rbx*8],rax
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,r12; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov qword ptr [da_vmut+rcx*8],2; mov rax,rbx; jmp .Ldn267
.Ldn267:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_loop:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r13,rsi
    mov rax,qword ptr [dv_cur]; imul rax,64; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rcx,rax; pop rax; add rax,rcx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov qword ptr [da_vmut+rcx*8],3; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]; test rax,rax
    jz .Ldn280; mov rax,qword ptr [dv_cur]; imul rax,64; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nd+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax
    pop rax; add rax,rcx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_vmut+rcx*8],3
.Ldn280:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]; push rax; pop rdi; mov rsi,r13; call dn_cat
    cmp rbx,65536; jae dense_bounds; mov [da_nd+rbx*8],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nc+rbx*8]; mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1
    je .Ldn282; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn281; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nd+rbx*8]; push rax; pop rdi; call dn_changes; push rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; pop rax; sar rax,cl; and rax,1; test rax,rax
    jnz .Ldn281; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; cmp rax,rcx; je .Ldn281
.Ldn282:
    mov rax,rbx; jmp .Ldn279
.Ldn281:
    mov rdi,-1; xor esi,esi; xor edx,edx; call dn_newvar; mov r12,rax; mov rdi,r12; call dn_variable
    cmp rbx,65536; jae dense_bounds; mov [da_nc+rbx*8],rax; mov edi,32; mov rsi,r12; mov rdx,rbp; xor ecx,ecx
    xor r8d,r8d; call dn_node; push rax; pop rdi; mov rsi,rbx; call dn_cat; jmp .Ldn279
.Ldn279:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_changes:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; xor r12d,r12d; jmp .Ldn285
.Ldn284:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,32; je .Ldn288; cmp rbx,33
    je .Ldn288; cmp rbx,34; je .Ldn288; cmp rbx,35; jne .Ldn287
.Ldn288:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; mov eax,1; shl rax,cl; or r12,rax
.Ldn287:
    cmp rbx,43; jne .Ldn289; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; mov eax,3
    shl rax,cl; or r12,rax
.Ldn289:
    cmp rbx,32; je .Ldn291; cmp rbx,33; je .Ldn291; cmp rbx,34; je .Ldn291; cmp rbx,40; je .Ldn291; cmp rbx,42
    je .Ldn291; cmp rbx,41; je .Ldn291; cmp rbx,48; jne .Ldn290
.Ldn291:
    cmp rbx,32; je .Ldn294; cmp rbx,33; je .Ldn294; cmp rbx,34; jne .Ldn292
.Ldn294:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; jmp .Ldn293
.Ldn292:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
.Ldn293:
    push rax; pop rdi; call dn_inside; or rax,r12; mov r12,rax
.Ldn290:
    cmp rbx,35; je .Ldn296; cmp rbx,36; jne .Ldn295
.Ldn296:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_inside; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi; call dn_inside; mov rcx,rax
    pop rax; or rax,rcx; or rax,r12; mov r12,rax
.Ldn295:
    cmp rbx,37; jne .Ldn297; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_inside; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_changes; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; pop rdi; call dn_changes; mov rcx,rax; pop rax; or rax,rcx; or rax,r12
    mov r12,rax
.Ldn297:
    cmp rbx,38; jne .Ldn298; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_inside; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_changes; mov rcx,rax; pop rax; or rax,rcx; or rax,r12; mov r12,rax
.Ldn298:
    cmp rbx,39; jne .Ldn299; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; mov eax,1
    shl rax,cl; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_inside; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nd+rbp*8]; push rax; pop rdi; call dn_changes; mov rcx,rax; pop rax; or rax,rcx; or rax,r12
    mov r12,rax
.Ldn299:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nx+rbp*8]; mov rbp,rax
.Ldn285:
    mov rax,rbp; test rax,rax; jnz .Ldn284
.Ldn286:
    mov rax,r12; jmp .Ldn283
.Ldn283:
    pop r12; pop rbp; pop rbx; ret
dn_inside:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r13,rdi; cmp r13,65536
    jae dense_bounds; mov rax,[da_nk+r13*8]; mov rbp,rax; cmp rbp,18; je .Ldn302; cmp rbp,19; jne .Ldn301
.Ldn302:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; call dn_changes; push rax
    cmp rbp,18; jne .Ldn303; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    call dn_inside; jmp .Ldn304
.Ldn303:
    xor eax,eax
.Ldn304:
    mov rcx,rax; pop rax; or rax,rcx; jmp .Ldn300
.Ldn301:
    cmp rbp,1; je .Ldn306; cmp rbp,2; je .Ldn306; cmp rbp,23; jne .Ldn305
.Ldn306:
    xor eax,eax; jmp .Ldn300
.Ldn305:
    cmp rbp,15; je .Ldn308; cmp rbp,16; je .Ldn308; cmp rbp,17; jne .Ldn307
.Ldn308:
    cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi; call dn_inside; jmp .Ldn300
.Ldn307:
    xor r12d,r12d; cmp rbp,20; jne .Ldn309; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rbx,rax
    jmp .Ldn311
.Ldn310:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_inside; or rax,r12
    mov r12,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn311:
    mov rax,rbx; test rax,rax; jnz .Ldn310
.Ldn312:
    mov rax,r12; jmp .Ldn300
.Ldn309:
    cmp rbp,24; jne .Ldn313; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; mov rbx,rax; jmp .Ldn315
.Ldn314:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_inside; or rax,r12
    mov r12,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn315:
    mov rax,rbx; test rax,rax; jnz .Ldn314
.Ldn316:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; call dn_inside; or rax,r12
    push rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nc+r13*8]; push rax; pop rdi; call dn_inside
    mov rcx,rax; pop rax; or rax,rcx; jmp .Ldn300
.Ldn313:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; call dn_inside; mov r12,rax
    cmp rbp,3; je .Ldn318; cmp rbp,4; je .Ldn318; cmp rbp,5; je .Ldn318; cmp rbp,6; je .Ldn318; cmp rbp,7
    je .Ldn318; cmp rbp,10; je .Ldn318; cmp rbp,11; je .Ldn318; cmp rbp,12; je .Ldn318; cmp rbp,14; je .Ldn318
    cmp rbp,22; je .Ldn318; cmp rbp,44; jne .Ldn317
.Ldn318:
    cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi; call dn_inside; or rax,r12
    mov r12,rax
.Ldn317:
    cmp rbp,14; je .Ldn320; cmp rbp,44; jne .Ldn319
.Ldn320:
    cmp r13,65536; jae dense_bounds; mov rax,[da_nc+r13*8]; push rax; pop rdi; call dn_inside; or rax,r12
    mov r12,rax
.Ldn319:
    mov rax,r12; jmp .Ldn300
.Ldn300:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_reduction:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rcx,qword ptr [dv_at]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; mov rbx,rax; add qword ptr [dv_at],1; mov rbp,-1
    cmp rbx,5; je .Ldn323; cmp rbx,6; je .Ldn323; cmp rbx,7; jne .Ldn322
.Ldn323:
    mov rdi,-1; xor esi,esi; xor edx,edx; call dn_newvar; mov rbp,rax
.Ldn322:
    call dn_header; mov r13,rax; mov rdi,rbx; mov rsi,rbp; call dn_links; mov r12,rax; mov rdi,r13; mov rsi,r12
    call dn_loop; mov r12,rax; test rbp,rbp; jge .Ldn324; cmp rbx,10; sete al; movzx eax,al; push rax; pop r8
    mov edi,19; mov rsi,r12; xor edx,edx; xor ecx,ecx; call dn_node; jmp .Ldn321
.Ldn324:
    xor edi,edi; call dn_num; push rax; pop rdx; mov edi,32; mov rsi,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node
    push rax; pop rdi; mov rsi,r12; call dn_cat; push rax; mov rdi,rbp; call dn_variable; push rax; pop rdx
    pop rsi; mov edi,18; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn321
.Ldn321:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_links:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov rbx,rdi; mov rbp,rsi; mov edi,3; call dn_key; test rax,rax; jz .Ldn326; call dn_header; mov r14,rax
    mov rdi,rbx; mov rsi,rbp; call dn_links; push rax; pop rsi; mov rdi,r14; call dn_loop; jmp .Ldn325
.Ldn326:
    xor edi,edi; call dn_key; test rax,rax; jz .Ldn327; call dn_expr; push rax; pop rdi; mov esi,1; call dn_need
    mov r15,rax; mov rdi,rbx; mov rsi,rbp; call dn_links; push rax; pop rdx; mov edi,37; mov rsi,r15
    xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn325
.Ldn327:
    mov edi,58; call dn_take; mov rax,qword ptr [dv_rbase]; mov qword ptr [rsp+0],rax
    mov rax,qword ptr [dv_lsp]; mov qword ptr [dv_rbase],rax; mov edi,1; call dn_rows; mov r13,rax
    mov rax,qword ptr [rsp+0]; mov qword ptr [dv_rbase],rax; mov r12,qword ptr [dv_result]
    mov qword ptr [dv_result],0; mov rax,r12; test rax,rax; jnz .Ldn328; mov edi,offset dn_text_m30
    jmp dense_stop
.Ldn328:
    cmp rbx,5; jne .Ldn329; mov rdi,r12; mov esi,1; call dn_need; push rax; pop rdx; mov edi,34; mov rsi,rbp
    xor ecx,ecx; xor r8d,r8d; call dn_node; push rax; pop rsi; mov rdi,r13; call dn_cat; jmp .Ldn325
.Ldn329:
    cmp rbx,6; jne .Ldn330; mov rdi,r12; xor esi,esi; call dn_need; push rax; pop rdx; mov edi,33; mov rsi,rbp
    xor ecx,ecx; mov r8d,3; call dn_node; push rax; pop rsi; mov rdi,r13; call dn_cat; jmp .Ldn325
.Ldn330:
    cmp rbx,7; jne .Ldn331; mov rdi,r12; xor esi,esi; call dn_need; push rax; pop rdx; mov edi,33; mov rsi,rbp
    xor ecx,ecx; mov r8d,46; call dn_node; push rax; pop rsi; mov rdi,r13; call dn_cat; jmp .Ldn325
.Ldn331:
    mov rdi,r12; mov esi,1; call dn_need; push rax; cmp rbx,10; sete al; movzx eax,al; push rax; pop r8; pop rsi
    mov edi,41; xor edx,edx; xor ecx,ecx; call dn_node; push rax; pop rsi; mov rdi,r13; call dn_cat; jmp .Ldn325
.Ldn325:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_rows:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; xor ebx,ebx
    add qword ptr [dv_opened],rbp; jmp .Ldn334
.Ldn333:
    xor edi,edi; call dn_peek; cmp rax,59; jne .Ldn336; mov rax,qword ptr [dv_opened]; test rax,rax; jz .Ldn337
    jmp .Ldn335
.Ldn337:
    mov edi,59; call dn_take; jmp .Ldn334
.Ldn336:
    mov rax,rbx; test rax,rax; jz .Ldn338; mov rdi,rbx; call dn_ends; test rax,rax; jz .Ldn338
    mov edi,offset dn_text_m31; jmp dense_stop
.Ldn338:
    call dn_dstatement; push rax; pop rsi; mov rdi,rbx; call dn_cat; mov rbx,rax
.Ldn334:
    mov rax,qword ptr [dv_result]; test rax,rax; jnz .Ldn339; xor edi,edi; call dn_peek; test rax,rax
    jz .Ldn339; xor edi,edi; call dn_peek; cmp rax,125; je .Ldn339; xor edi,edi; call dn_peek; cmp rax,41
    je .Ldn339; xor edi,edi; call dn_word; cmp rax,1; jne .Ldn333
.Ldn339:
.Ldn335:
    sub qword ptr [dv_opened],rbp; mov rax,rbx; jmp .Ldn332
.Ldn332:
    pop rbp; pop rbx; ret
dn_body:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov edi,58; call dn_got; test rax,rax; jz .Ldn341
    mov edi,1; call dn_rows; mov rbx,rax; mov rax,qword ptr [dv_result]; test rax,rax; jnz .Ldn342; mov edi,59
    call dn_got
.Ldn342:
    mov rax,rbx; jmp .Ldn340
.Ldn341:
    mov edi,123; call dn_got; test rax,rax; jz .Ldn343; mov rbp,qword ptr [dv_opened]
    mov qword ptr [dv_opened],0; xor edi,edi; call dn_rows; mov rbx,rax; mov rax,rbp
    mov qword ptr [dv_opened],rax; mov edi,125; call dn_take; mov rax,rbx; jmp .Ldn340
.Ldn343:
    call dn_dstatement; mov rbx,rax; mov rax,rbx; test rax,rax; jnz .Ldn344; mov edi,offset dn_text_m32
    jmp dense_stop
.Ldn344:
    mov rax,rbx; jmp .Ldn340
.Ldn340:
    pop rbp; pop rbx; ret
dn_update:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; xor edi,edi; call dn_peek; mov rbx,rax; cmp rbx,61
    jne .Ldn346; mov eax,1; jmp .Ldn345
.Ldn346:
    cmp rbx,15659; jne .Ldn347; mov eax,3; jmp .Ldn345
.Ldn347:
    cmp rbx,15661; jne .Ldn348; mov eax,4; jmp .Ldn345
.Ldn348:
    cmp rbx,15658; jne .Ldn349; mov eax,5; jmp .Ldn345
.Ldn349:
    cmp rbx,15663; jne .Ldn350; mov eax,6; jmp .Ldn345
.Ldn350:
    cmp rbx,15653; jne .Ldn351; mov eax,7; jmp .Ldn345
.Ldn351:
    cmp rbx,11051; jne .Ldn352; mov rax,-3; jmp .Ldn345
.Ldn352:
    cmp rbx,11565; jne .Ldn353; mov rax,-4; jmp .Ldn345
.Ldn353:
    cmp rbx,2; jne .Ldn354; mov edi,1; call dn_peek; cmp rax,61; jne .Ldn354; mov rcx,qword ptr [dv_at]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; cmp rax,7; jne .Ldn355; mov eax,46; jmp .Ldn345
.Ldn355:
    mov rcx,qword ptr [dv_at]; cmp rcx,65536; jae dense_bounds; mov rax,[da_tv+rcx*8]; cmp rax,8; jne .Ldn356
    mov eax,47; jmp .Ldn345
.Ldn356:
.Ldn354:
    xor eax,eax; jmp .Ldn345
.Ldn345:
    pop rbx; ret
dn_store:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov r14,rdi; mov r13,rsi; mov r15,rdx; mov rbp,rcx; add qword ptr [dv_at],1; cmp rbp,46; je .Ldn359
    cmp rbp,47; jne .Ldn358
.Ldn359:
    mov edi,61; call dn_take
.Ldn358:
    test rbp,rbp; jge .Ldn360; xor eax,eax; sub rax,rbp; mov rbp,rax; mov edi,1; call dn_num; mov rbx,rax
    jmp .Ldn361
.Ldn360:
    call dn_expr; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_ty+rbx*8]; cmp rax,1; jne .Ldn362
    mov rax,qword ptr [dv_dense]; test rax,rax; jz .Ldn362; mov rdi,rbx; call dn_truth; mov rbx,rax
.Ldn362:
    mov rdi,rbx; xor esi,esi; call dn_need
.Ldn361:
    cmp rbp,4; jne .Ldn363; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn363
    mov ebp,3; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov rcx,rax; xor eax,eax; sub rax,rcx
    cmp rbx,65536; jae dense_bounds; mov [da_nv+rbx*8],rax
.Ldn363:
    cmp rbp,1; jne .Ldn364; xor ebp,ebp
.Ldn364:
    cmp r14,32; je .Ldn365; mov rdi,r14; mov rsi,r13; mov rdx,r15; mov rcx,rbx; mov r8,rbp; call dn_node
    jmp .Ldn357
.Ldn365:
    mov rax,rbp; test rax,rax; jz .Ldn366; mov edi,33; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; mov r8,rbp
    call dn_node; jmp .Ldn357
.Ldn366:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r12,rax; cmp r12,3; je .Ldn368; cmp r12,4
    je .Ldn368; cmp r12,5; je .Ldn368; cmp r12,6; je .Ldn368; cmp r12,7; jne .Ldn367
.Ldn368:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn367; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,r13; jne .Ldn367; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdx; mov edi,33; mov rsi,r13; xor ecx,ecx; mov r8,r12
    call dn_node; jmp .Ldn357
.Ldn367:
    mov edi,32; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn357
.Ldn357:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_dstatement:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,48
    xor edi,edi; call dn_word; mov r13,rax; mov edi,4; call dn_key; test rax,rax; jz .Ldn370; call dn_expr
    mov r14,rax; cmp r14,65536; jae dense_bounds; mov rax,[da_ty+r14*8]; cmp rax,1; jne .Ldn371; mov rdi,r14
    call dn_truth; mov r14,rax
.Ldn371:
    mov rdi,r14; xor esi,esi; call dn_need; push rax; pop rsi; mov edi,40; xor edx,edx; xor ecx,ecx; xor r8d,r8d
    call dn_node; jmp .Ldn369
.Ldn370:
    mov edi,2; call dn_key; test rax,rax; jz .Ldn372; call dn_expr; push rax; pop rdi; mov esi,1; call dn_need
    mov qword ptr [rsp+0],rax; call dn_body; push rax; pop rdx; mov edi,38; mov rsi,qword ptr [rsp+0]
    xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn369
.Ldn372:
    mov edi,3; call dn_key; test rax,rax; jz .Ldn373; call dn_header; mov rbx,rax; mov rdi,rbx; call dn_enter
    call dn_body; mov r15,rax; sub qword ptr [dv_lsp],2; mov rdi,rbx; mov rsi,r15; call dn_loop; jmp .Ldn369
.Ldn373:
    xor edi,edi; call dn_key; test rax,rax; jz .Ldn374; call dn_expr; push rax; pop rdi; mov esi,1; call dn_need
    mov qword ptr [rsp+0],rax; call dn_body; mov qword ptr [rsp+8],rax; xor r15d,r15d
    mov rax,qword ptr [dv_result]; test rax,rax; jnz .Ldn375; mov edi,1; call dn_key; test rax,rax; jz .Ldn375
    call dn_body; mov r15,rax
.Ldn375:
    mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+8]; mov rdx,r15; call dn_branch; jmp .Ldn369
.Ldn374:
    test r13,r13; jl .Ldn376; cmp r13,qword ptr [dv_tbname]; jne .Ldn376; mov rax,qword ptr [dv_at]
    mov qword ptr [rsp+16],rax; mov rax,qword ptr [dv_nn]; mov qword ptr [rsp+24],rax; add qword ptr [dv_at],1
    call dn_table; mov rbp,rax; call dn_index; mov qword ptr [rsp+32],rax; call dn_update; mov r12,rax
    mov rax,r12; test rax,rax; jz .Ldn377; mov edi,35; mov rsi,rbp; mov rdx,qword ptr [rsp+32]; mov rcx,r12
    call dn_store; jmp .Ldn369
.Ldn377:
    mov rax,qword ptr [rsp+16]; mov qword ptr [dv_at],rax; mov rax,qword ptr [rsp+24]; mov qword ptr [dv_nn],rax
    jmp .Ldn378
.Ldn376:
    mov rdi,r13; call dn_one; test rax,rax; jz .Ldn379; add qword ptr [dv_at],1; call dn_update; mov r12,rax
    mov rax,r12; test rax,rax; jz .Ldn380; mov rdi,r13; call dn_reg; push rax; pop rdi; call dn_writable
    mov rbp,rax; cmp r12,1; jne .Ldn381; mov edi,1; call dn_word; push rax; pop rdi; call dn_one; test rax,rax
    jz .Ldn381; mov edi,2; call dn_peek; cmp rax,61; jne .Ldn381; add qword ptr [dv_at],1; call dn_dstatement
    mov rbx,rax; mov rax,qword ptr [dv_lastreg]; mov qword ptr [rsp+40],rax; mov rax,rbp
    mov qword ptr [dv_lastreg],rax; mov rdi,qword ptr [rsp+40]; call dn_variable; push rax; pop rdx; mov edi,32
    mov rsi,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node; push rax; pop rsi; mov rdi,rbx; call dn_cat
    jmp .Ldn369
.Ldn381:
    mov edi,32; mov rsi,rbp; xor edx,edx; mov rcx,r12; call dn_store; mov rbx,rax; mov rax,rbp
    mov qword ptr [dv_lastreg],rax; mov rax,rbx; jmp .Ldn369
.Ldn380:
    sub qword ptr [dv_at],1
.Ldn379:
.Ldn378:
    call dn_closing; call dn_expr; mov qword ptr [dv_result],rax; mov rcx,qword ptr [dv_result]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_ty+rcx*8]; cmp rax,3; jne .Ldn382; mov edi,42; mov rsi,qword ptr [dv_result]
    xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbx,rax; mov qword ptr [dv_result],0; mov rax,rbx
    jmp .Ldn369
.Ldn382:
    xor eax,eax; jmp .Ldn369
.Ldn369:
    add rsp,48; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_branch:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov rbx,rsi; mov r12,rdx
    mov rax,rbx; test rax,rax; jz .Ldn384; mov rax,r12; test rax,rax; jnz .Ldn384; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax; jnz .Ldn384; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn385; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]
    cmp rax,3; jne .Ldn385; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn385; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,1
    jne .Ldn385; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rsi; mov edi,34
    mov rdx,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn383
.Ldn385:
.Ldn384:
    mov edi,37; mov rsi,rbp; mov rdx,rbx; mov rcx,r12; xor r8d,r8d; call dn_node; jmp .Ldn383
.Ldn383:
    pop r12; pop rbp; pop rbx; ret
dn_dproc:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov qword ptr [dv_lsp],0; mov qword ptr [dv_rbase],0; xor edi,edi; call dn_word; mov qword ptr [rsp+0],rax
    mov r12,qword ptr [dv_at]; mov rbx,qword ptr [dv_at]; xor r13d,r13d; jmp .Ldn388
.Ldn387:
    cmp qword ptr [dv_txname],0; jl .Ldn390; cmp rbx,r12; jle .Ldn390; cmp rbx,65536; jae dense_bounds
    mov rax,[da_tk+rbx*8]; cmp rax,35; je .Ldn391; cmp rbx,65536; jae dense_bounds; mov rax,[da_tk+rbx*8]
    cmp rax,2; jne .Ldn390; cmp rbx,65536; jae dense_bounds; mov rax,[da_tv+rbx*8]
    cmp rax,qword ptr [dv_txname]; jne .Ldn390
.Ldn391:
    mov r13d,1
.Ldn390:
    add rbx,1
.Ldn388:
    cmp rbx,qword ptr [dv_tn]; jge .Ldn392; cmp rbx,65536; jae dense_bounds; mov rax,[da_tl+rbx*8]; push rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_tl+r12*8]; mov rcx,rax; pop rax; cmp rax,rcx; je .Ldn387
.Ldn392:
.Ldn389:
    mov edi,2; call dn_take; mov rdi,qword ptr [rsp+0]; call dn_proc; mov rax,rbx; mov qword ptr [dv_lim],rax
    mov qword ptr [dv_opened],0; mov qword ptr [dv_result],0; mov qword ptr [dv_lastreg],-1
    mov qword ptr [dv_txslot],-1; xor edi,edi; call dn_peek; cmp rax,40; jne .Ldn393; mov rcx,qword ptr [dv_at]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_tl+rcx*8]; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_tl+r12*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn393; call dn_named; test rax,rax
    jz .Ldn393; mov edi,40; call dn_take; jmp .Ldn395
.Ldn394:
    xor edi,edi; call dn_word; mov rbp,rax; mov edi,2; call dn_take; cmp rbp,qword ptr [dv_txname]; jne .Ldn397
    mov rdi,rbp; mov esi,2; xor edx,edx; call dn_newvar; mov qword ptr [dv_txslot],rax; mov rdi,-1; xor esi,esi
    xor edx,edx; call dn_newvar; jmp .Ldn398
.Ldn397:
    mov rdi,rbp; call dn_reg; mov r14,rax
.Ldn398:
    mov edi,44; call dn_got; test rax,rax; jnz .Ldn399; mov edi,41; call dn_take; jmp .Ldn396
.Ldn399:
.Ldn395:
    mov edi,41; call dn_got; test rax,rax; jz .Ldn394
.Ldn396:
    jmp .Ldn400
.Ldn393:
    mov rax,r13; test rax,rax; jz .Ldn401; mov rdi,qword ptr [dv_txname]; mov esi,2; xor edx,edx; call dn_newvar
    mov qword ptr [dv_txslot],rax; mov rdi,-1; xor esi,esi; xor edx,edx; call dn_newvar; jmp .Ldn402
.Ldn401:
    call dn_letter_a; push rax; pop rdi; call dn_reg
.Ldn402:
.Ldn400:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_pargs+rcx*8],rax; mov rax,r13
    test rax,rax; jz .Ldn403; cmp qword ptr [dv_txslot],0; jge .Ldn403; mov edi,offset dn_text_m33
    jmp dense_stop
.Ldn403:
    xor edi,edi; call dn_rows; mov r15,rax; mov rax,qword ptr [dv_at]; cmp rax,qword ptr [dv_lim]; jge .Ldn404
    mov edi,offset dn_text_m34; jmp dense_stop
.Ldn404:
    mov rax,qword ptr [dv_result]; test rax,rax; jz .Ldn405; mov rcx,qword ptr [dv_result]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_ty+rcx*8]; cmp rax,1; jne .Ldn406; mov rdi,qword ptr [dv_result]
    call dn_truth; mov qword ptr [dv_result],rax
.Ldn406:
    mov rdi,qword ptr [dv_result]; xor esi,esi; call dn_need; push rax; pop rsi; mov edi,40; xor edx,edx
    xor ecx,ecx; xor r8d,r8d; call dn_node; push rax; pop rsi; mov rdi,r15; call dn_cat; mov r15,rax
    jmp .Ldn407
.Ldn405:
    mov rdi,r15; call dn_ends; test rax,rax; jnz .Ldn408; cmp qword ptr [dv_lastreg],0; jge .Ldn409
    mov edi,offset dn_text_m35; jmp dense_stop
.Ldn409:
    mov rdi,qword ptr [dv_lastreg]; call dn_variable; push rax; pop rsi; mov edi,40; xor edx,edx; xor ecx,ecx
    xor r8d,r8d; call dn_node; push rax; pop rsi; mov rdi,r15; call dn_cat; mov r15,rax
.Ldn408:
.Ldn407:
    mov rax,r15; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_pbody+rcx*8],rax
    mov rax,qword ptr [dv_tn]; mov qword ptr [dv_lim],rax
.Ldn386:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_named:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov ebx,1; jmp .Ldn412
.Ldn411:
    add rbx,1; mov rdi,rbx; call dn_peek; cmp rax,44; jne .Ldn414; add rbx,1
.Ldn414:
.Ldn412:
    mov rdi,rbx; call dn_peek; cmp rax,2; jne .Ldn415; mov rdi,rbx; call dn_word; push rax; pop rdi; call dn_one
    test rax,rax; jnz .Ldn411; mov rdi,rbx; call dn_word; cmp rax,qword ptr [dv_txname]; je .Ldn411
.Ldn415:
.Ldn413:
    mov rdi,rbx; call dn_peek; cmp rax,41; sete al; movzx eax,al; test rax,rax; jz .Ldn416; cmp rbx,1; setg al
    movzx eax,al
.Ldn416:
    jmp .Ldn410
.Ldn410:
    pop rbx; ret
dn_letter_a:
    cmp rsp,[dense_floor]; jb dense_deep; mov eax,31; jmp .Ldn417
.Ldn417:
    ret
dn_ends:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; jmp .Ldn420
.Ldn419:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,40; jne .Ldn422; mov eax,1; jmp .Ldn418
.Ldn422:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,37; jne .Ldn423; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_ends; test rax,rax; jz .Ldn423
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; jz .Ldn423; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_ends; test rax,rax; jz .Ldn423
    mov eax,1; jmp .Ldn418
.Ldn423:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn420:
    mov rax,rbx; test rax,rax; jnz .Ldn419
.Ldn421:
    xor eax,eax; jmp .Ldn418
.Ldn418:
    pop rbx; ret
dn_proc:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; xor ebx,ebx; jmp .Ldn426
.Ldn425:
    cmp rbx,1024; jae dense_bounds; mov rax,[da_pname+rbx*8]; cmp rax,rbp; jne .Ldn428
    mov edi,offset dn_text_m36; jmp dense_stop
.Ldn428:
    add rbx,1
.Ldn426:
    cmp rbx,qword ptr [dv_pn]; jl .Ldn425
.Ldn427:
    cmp qword ptr [dv_pn],1024; jl .Ldn429; mov edi,offset dn_text_m37; jmp dense_stop
.Ldn429:
    cmp rbp,31; jge .Ldn430; cmp rbp,26; je .Ldn430; mov edi,offset dn_text_m38; jmp dense_stop
.Ldn430:
    mov rax,qword ptr [dv_pn]; mov qword ptr [dv_cur],rax; add qword ptr [dv_pn],1; mov rax,rbp
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_pname+rcx*8],rax
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov qword ptr [da_ptab+rcx*8],-1
.Ldn424:
    pop rbp; pop rbx; ret
dn_block:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov edi,123; call dn_take
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; mov r12,rax
    xor ebx,ebx; jmp .Ldn433
.Ldn432:
    xor edi,edi; call dn_peek; test rax,rax; jnz .Ldn435; mov edi,offset dn_text_m39; jmp dense_stop
.Ldn435:
    mov rax,rbx; test rax,rax; jz .Ldn436; mov rdi,rbx; call dn_ends; test rax,rax; jz .Ldn436
    mov edi,offset dn_text_m31; jmp dense_stop
.Ldn436:
    call dn_statement; push rax; pop rsi; mov rdi,rbx; call dn_cat; mov rbx,rax
.Ldn433:
    mov edi,125; call dn_got; test rax,rax; jz .Ldn432
.Ldn434:
    mov rbp,r12; jmp .Ldn438
.Ldn437:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbp; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov qword ptr [da_vname+rcx*8],-1; add rbp,1
.Ldn438:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbp
    jg .Ldn437
.Ldn439:
    mov rax,rbx; jmp .Ldn431
.Ldn431:
    pop r12; pop rbp; pop rbx; ret
dn_statement:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    xor edi,edi; call dn_word; mov r13,rax; mov edi,4; call dn_key; test rax,rax; jz .Ldn441; call dn_expr
    push rax; pop rdi; xor esi,esi; call dn_need; mov r14,rax; mov edi,59; call dn_take; mov edi,40; mov rsi,r14
    xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn440
.Ldn441:
    mov edi,2; call dn_key; test rax,rax; jz .Ldn442; call dn_expr; push rax; pop rdi; mov esi,1; call dn_need
    mov qword ptr [rsp+8],rax; call dn_block; push rax; pop rdx; mov edi,38; mov rsi,qword ptr [rsp+8]
    xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn440
.Ldn442:
    xor edi,edi; call dn_key; test rax,rax; jz .Ldn443; call dn_expr; push rax; pop rdi; mov esi,1; call dn_need
    mov qword ptr [rsp+8],rax; call dn_block; mov qword ptr [rsp+24],rax; mov qword ptr [rsp+16],0; mov edi,1
    call dn_key; test rax,rax; jz .Ldn444; xor edi,edi; call dn_word; test rax,rax; jne .Ldn445
    call dn_statement; jmp .Ldn446
.Ldn445:
    call dn_block
.Ldn446:
    mov qword ptr [rsp+16],rax
.Ldn444:
    mov rdi,qword ptr [rsp+8]; mov rsi,qword ptr [rsp+24]; mov rdx,qword ptr [rsp+16]; call dn_branch
    jmp .Ldn440
.Ldn443:
    cmp r13,16; je .Ldn448; cmp r13,17; jne .Ldn447
.Ldn448:
    add qword ptr [dv_at],1; xor edi,edi; call dn_word; mov rbp,rax; mov edi,2; call dn_take; mov rdi,rbp
    call dn_find; test rax,rax; jl .Ldn449; mov edi,offset dn_text_m36; jmp dense_stop
.Ldn449:
    mov edi,61; call dn_take; call dn_expr; mov r14,rax; mov edi,59; call dn_take; cmp r14,65536
    jae dense_bounds; mov rax,[da_ty+r14*8]; cmp rax,2; jne .Ldn450; cmp r14,65536; jae dense_bounds
    mov rax,[da_nk+r14*8]; cmp rax,18; jne .Ldn452; cmp r13,17; jne .Ldn451
.Ldn452:
    mov edi,offset dn_text_m40; jmp dense_stop
.Ldn451:
    mov rdi,rbp; mov esi,2; xor edx,edx; call dn_newvar; mov r15,rax; mov rdi,-1; xor esi,esi; xor edx,edx
    call dn_newvar; mov rax,r15; push rax; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov rcx,rax
    pop rax; cmp rcx,65536; jae dense_bounds; mov [da_na+rcx*8],rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_na+r14*8]; jmp .Ldn440
.Ldn450:
    mov rdi,r14; xor esi,esi; call dn_need; cmp r13,17; sete al; movzx eax,al; push rax; pop rdx; mov rdi,rbp
    xor esi,esi; call dn_newvar; mov r15,rax; mov edi,32; mov rsi,r15; mov rdx,r14; xor ecx,ecx; xor r8d,r8d
    call dn_node; jmp .Ldn440
.Ldn447:
    xor edi,edi; call dn_peek; cmp rax,2; je .Ldn453; mov edi,offset dn_text_m32; jmp dense_stop
.Ldn453:
    mov edi,1; call dn_peek; cmp rax,40; jne .Ldn454; call dn_expr; mov r14,rax; mov edi,59; call dn_take
    cmp r14,65536; jae dense_bounds; mov rax,[da_ty+r14*8]; cmp rax,3; je .Ldn455; mov edi,offset dn_text_m41
    jmp dense_stop
.Ldn455:
    mov edi,42; mov rsi,r14; xor edx,edx; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn440
.Ldn454:
    add qword ptr [dv_at],1; mov rdi,r13; call dn_find; mov r15,rax; test r15,r15; jl .Ldn456
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,r15; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vmut+rcx*8]; test rax,rax; jnz .Ldn457; mov edi,offset dn_text_m42; jmp dense_stop
.Ldn457:
    call dn_update; mov qword ptr [rsp+0],rax; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn459
    cmp qword ptr [rsp+0],46; je .Ldn459; cmp qword ptr [rsp+0],47; je .Ldn459; cmp qword ptr [rsp+0],0
    jge .Ldn458
.Ldn459:
    mov edi,offset dn_text_m43; jmp dense_stop
.Ldn458:
    mov edi,32; mov rsi,r15; xor edx,edx; mov rcx,qword ptr [rsp+0]; call dn_store; mov rbp,rax; mov edi,59
    call dn_take; mov rax,rbp; jmp .Ldn440
.Ldn456:
    xor ebx,ebx; jmp .Ldn461
.Ldn460:
    cmp rbx,64; jae dense_bounds; mov rax,[da_gname+rbx*8]; cmp rax,r13; jne .Ldn463; call dn_index; mov r12,rax
    xor edi,edi; call dn_peek; cmp rax,61; je .Ldn464; mov edi,offset dn_text_m43; jmp dense_stop
.Ldn464:
    mov edi,36; mov rsi,rbx; mov rdx,r12; mov ecx,1; call dn_store; mov rbp,rax; mov edi,59; call dn_take
    mov rax,rbp; jmp .Ldn440
.Ldn463:
    add rbx,1
.Ldn461:
    cmp rbx,qword ptr [dv_gn]; jl .Ldn460
.Ldn462:
    mov edi,offset dn_text_m18; jmp dense_stop
.Ldn440:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_oproc:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; xor edi,edi; call dn_word; mov r12,rax
    mov edi,2; call dn_take; mov rdi,r12; call dn_proc; mov edi,40; call dn_take; jmp .Ldn467
.Ldn466:
    xor edi,edi; call dn_word; mov rbx,rax; mov edi,2; call dn_take; mov rdi,rbx; call dn_find; test rax,rax
    jl .Ldn469; mov edi,offset dn_text_m36; jmp dense_stop
.Ldn469:
    mov edi,58; call dn_got; test rax,rax; jz .Ldn470; mov edi,27; call dn_key; test rax,rax; jz .Ldn471
    mov rdi,rbx; mov esi,2; xor edx,edx; call dn_newvar; mov rbx,-1; jmp .Ldn472
.Ldn471:
    mov edi,28; call dn_key; test rax,rax; jnz .Ldn473; mov edi,offset dn_text_m44; jmp dense_stop
.Ldn473:
.Ldn472:
.Ldn470:
    mov rdi,rbx; xor esi,esi; xor edx,edx; call dn_newvar; mov edi,44; call dn_got; test rax,rax; jnz .Ldn474
    mov edi,41; call dn_take; jmp .Ldn468
.Ldn474:
.Ldn467:
    mov edi,41; call dn_got; test rax,rax; jz .Ldn466
.Ldn468:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_pargs+rcx*8],rax
    mov rbp,qword ptr [dv_nn]; call dn_block; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov [da_pbody+rcx*8],rax; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov rax,[da_pbody+rcx*8]; push rax; pop rdi; call dn_ends; test rax,rax; jnz .Ldn475
    mov edi,offset dn_text_m45; jmp dense_stop
.Ldn475:
    mov qword ptr [dv_bclear],0; xor ebx,ebx; jmp .Ldn477
.Ldn476:
    mov rdi,rbx; mov rsi,rbp; call dn_filled; test rax,rax; jnz .Ldn479; mov qword ptr [dv_bclear],1
.Ldn479:
    add rbx,1
.Ldn477:
    cmp rbx,qword ptr [dv_gn]; jl .Ldn476
.Ldn478:
.Ldn465:
    pop r12; pop rbp; pop rbx; ret
dn_filled:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov r13,rdi; mov rbx,rsi; mov qword ptr [rsp+0],-1; mov qword ptr [rsp+8],0; mov qword ptr [rsp+16],0
    mov rax,rbx; mov qword ptr [rsp+24],rax; jmp .Ldn482
.Ldn481:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r14,rax; mov rbp,-1; cmp r14,17; jne .Ldn484
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,r13; jne .Ldn484; xor eax,eax; jmp .Ldn480
.Ldn484:
    cmp r14,22; jne .Ldn485; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,r13; jne .Ldn485
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbp,rax; add qword ptr [rsp+8],1; jmp .Ldn486
.Ldn485:
    cmp r14,36; jne .Ldn487; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,r13; jne .Ldn487
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nx+rbx*8]; mov r12,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax
    jnz .Ldn489; mov rax,r12; test rax,rax; jz .Ldn489; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]
    cmp rax,33; jne .Ldn489; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; cmp rax,3; jne .Ldn489
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn489; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,1; jne .Ldn489; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn489; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax
    pop rax; cmp rax,rcx; je .Ldn488
.Ldn489:
    xor eax,eax; jmp .Ldn480
.Ldn488:
    add qword ptr [rsp+16],1; jmp .Ldn490
.Ldn487:
    cmp r14,44; jne .Ldn491; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,r13; jne .Ldn491
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    jne .Ldn493; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; test rax,rax; jz .Ldn492
.Ldn493:
    xor eax,eax; jmp .Ldn480
.Ldn492:
.Ldn491:
.Ldn490:
.Ldn486:
    test rbp,rbp; jl .Ldn494; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn496
    cmp qword ptr [rsp+0],0; jl .Ldn495; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    cmp rax,qword ptr [rsp+0]; je .Ldn495
.Ldn496:
    xor eax,eax; jmp .Ldn480
.Ldn495:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov qword ptr [rsp+0],rax
.Ldn494:
    add rbx,1
.Ldn482:
    cmp rbx,qword ptr [dv_nn]; jl .Ldn481
.Ldn483:
    mov rbx,qword ptr [rsp+24]; jmp .Ldn498
.Ldn497:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; je .Ldn501; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn500
.Ldn501:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,qword ptr [rsp+0]; jne .Ldn500
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r15,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn502; sub qword ptr [rsp+16],1; jmp .Ldn503
.Ldn502:
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,22; jne .Ldn504; cmp r15,65536
    jae dense_bounds; mov rax,[da_nv+r15*8]; cmp rax,r13; jne .Ldn504; sub qword ptr [rsp+8],1; jmp .Ldn505
.Ldn504:
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,1; jne .Ldn507; cmp r15,65536
    jae dense_bounds; mov rax,[da_nv+r15*8]; test rax,rax; jz .Ldn506
.Ldn507:
    xor eax,eax; jmp .Ldn480
.Ldn506:
.Ldn505:
.Ldn503:
.Ldn500:
    add rbx,1
.Ldn498:
    cmp rbx,qword ptr [dv_nn]; jl .Ldn497
.Ldn499:
    mov rax,qword ptr [rsp+8]; test rax,rax; jnz .Ldn509; mov eax,1; jmp .Ldn510
.Ldn509:
    xor eax,eax
.Ldn510:
    test rax,rax; jz .Ldn508; mov rax,qword ptr [rsp+16]; test rax,rax; jnz .Ldn511; mov eax,1; jmp .Ldn512
.Ldn511:
    xor eax,eax
.Ldn512:
.Ldn508:
    jmp .Ldn480
.Ldn480:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_program:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rax,qword ptr [dv_tn]; mov qword ptr [dv_lim],rax
    mov edi,13; call dn_key; test rax,rax; jnz .Ldn514; mov edi,offset dn_text_m46; jmp dense_stop
.Ldn514:
    mov edi,123; call dn_take; jmp .Ldn516
.Ldn515:
    mov edi,18; call dn_key; test rax,rax; jz .Ldn518; cmp qword ptr [dv_gn],64; jl .Ldn519
    mov edi,offset dn_text_m47; jmp dense_stop
.Ldn519:
    xor edi,edi; call dn_word; mov rcx,qword ptr [dv_gn]; cmp rcx,64; jae dense_bounds; mov [da_gname+rcx*8],rax
    mov edi,2; call dn_take; mov edi,91; call dn_take; mov rcx,qword ptr [dv_at]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tv+rcx*8]; mov rcx,qword ptr [dv_gn]; cmp rcx,64; jae dense_bounds
    mov [da_gsize+rcx*8],rax; mov edi,1; call dn_take; mov edi,93; call dn_take; mov edi,59; call dn_take
    mov rcx,qword ptr [dv_gn]; cmp rcx,64; jae dense_bounds; mov rax,[da_gsize+rcx*8]; cmp rax,1; jl .Ldn521
    mov rcx,qword ptr [dv_gn]; cmp rcx,64; jae dense_bounds; mov rax,[da_gsize+rcx*8]; cmp rax,65536
    jle .Ldn520
.Ldn521:
    mov edi,offset dn_text_m48; jmp dense_stop
.Ldn520:
    add qword ptr [dv_gn],1; jmp .Ldn522
.Ldn518:
    mov edi,14; call dn_key; test rax,rax; jz .Ldn523; mov qword ptr [dv_txname],-1
    mov qword ptr [dv_tbname],-1; jmp .Ldn525
.Ldn524:
    xor edi,edi; call dn_word; mov rbx,rax; mov edi,2; call dn_take; mov edi,91; call dn_got; test rax,rax
    jz .Ldn527; mov rax,rbx; mov qword ptr [dv_tbname],rax; mov rcx,qword ptr [dv_at]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_tv+rcx*8]; mov qword ptr [dv_tbsize],rax; mov edi,1; call dn_take; mov edi,93
    call dn_take; cmp qword ptr [dv_tbsize],1; jl .Ldn529; cmp qword ptr [dv_tbsize],65536; jle .Ldn528
.Ldn529:
    mov edi,offset dn_text_m49; jmp dense_stop
.Ldn528:
    jmp .Ldn530
.Ldn527:
    mov rax,rbx; mov qword ptr [dv_txname],rax
.Ldn530:
    mov edi,44; call dn_got
.Ldn525:
    mov edi,123; call dn_got; test rax,rax; jz .Ldn524
.Ldn526:
    mov qword ptr [dv_dense],1; jmp .Ldn532
.Ldn531:
    call dn_dproc
.Ldn532:
    xor edi,edi; call dn_peek; test rax,rax; jz .Ldn534; xor edi,edi; call dn_peek; cmp rax,125; jne .Ldn531
.Ldn534:
.Ldn533:
    mov qword ptr [dv_dense],0; mov edi,125; call dn_take; jmp .Ldn535
.Ldn523:
    mov edi,15; call dn_key; test rax,rax; jz .Ldn536; call dn_oproc; jmp .Ldn537
.Ldn536:
    mov edi,offset dn_text_m50; jmp dense_stop
.Ldn537:
.Ldn535:
.Ldn522:
.Ldn516:
    mov edi,125; call dn_got; test rax,rax; jz .Ldn515
.Ldn517:
    mov rax,qword ptr [dv_at]; cmp rax,qword ptr [dv_tn]; jge .Ldn538; mov edi,offset dn_text_m51
    jmp dense_stop
.Ldn538:
    mov rax,qword ptr [dv_pn]; test rax,rax; jz .Ldn540; mov rax,qword ptr [dv_pn]; sub rax,1; mov rcx,rax
    cmp rcx,1024; jae dense_bounds; mov rax,[da_pname+rcx*8]; cmp rax,26; jne .Ldn540; mov rax,qword ptr [dv_pn]
    sub rax,1; mov rcx,rax; cmp rcx,1024; jae dense_bounds; mov rax,[da_pargs+rcx*8]; test rax,rax; jz .Ldn539
.Ldn540:
    mov edi,offset dn_text_m52; jmp dense_stop
.Ldn539:
.Ldn513:
    pop rbx; ret
dn_push:
    cmp rsp,[dense_floor]; jb dense_deep; cmp qword ptr [dv_fr],200; jl .Ldn542; mov edi,offset dn_text_m53
    jmp dense_stop
.Ldn542:
    add qword ptr [dv_fr],1; mov rax,qword ptr [dv_fr]; sub rax,1; jmp .Ldn541
.Ldn541:
    ret
dn_copy:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; mov r13,rsi
    mov rax,r12; imul rax,529; mov r12,rax; mov rax,r13; imul rax,529; mov r13,rax; xor ebp,ebp; jmp .Ldn545
.Ldn544:
    xor ebx,ebx; jmp .Ldn548
.Ldn547:
    mov rax,r13; add rax,rbp; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r12; add rax,rbp; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; add rbx,1
.Ldn548:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn547
.Ldn549:
    add rbp,64
.Ldn545:
    cmp rbp,512; jl .Ldn544
.Ldn546:
    jmp .Ldn551
.Ldn550:
    mov rax,r13; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r12; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    add rbp,1
.Ldn551:
    cmp rbp,529; jl .Ldn550
.Ldn552:
.Ldn543:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_swap:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov rax,rbp; imul rax,529
    mov rbp,rax; xor ebx,ebx; jmp .Ldn555
.Ldn554:
    cmp rbx,105800; jae dense_bounds; mov rax,[da_st+rbx*8]; mov r12,rax; mov rax,rbp; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rbx,105800; jae dense_bounds
    mov [da_st+rbx*8],rax; mov rax,r12; push rax; mov rax,rbp; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; add rbx,1
.Ldn555:
    cmp rbx,529; jl .Ldn554
.Ldn556:
.Ldn553:
    pop r12; pop rbp; pop rbx; ret
dn_least:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,rbp; jge .Ldn558
    mov rax,rbx; jmp .Ldn559
.Ldn558:
    mov rax,rbp
.Ldn559:
    jmp .Ldn557
.Ldn557:
    pop rbp; pop rbx; ret
dn_most:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,rbp; jle .Ldn561
    mov rax,rbx; jmp .Ldn562
.Ldn561:
    mov rax,rbp
.Ldn562:
    jmp .Ldn560
.Ldn560:
    pop rbp; pop rbx; ret
dn_caplow:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; movabs rax,4611686018427387904; cmp rax,rbx
    jg .Ldn564; movabs rax,4611686018427387903; jmp .Ldn565
.Ldn564:
    movabs rax,-4611686018427387904; cmp rax,rbx; jl .Ldn566; movabs rax,-4611686018427387904; jmp .Ldn567
.Ldn566:
    mov rax,rbx
.Ldn567:
.Ldn565:
    jmp .Ldn563
.Ldn563:
    pop rbx; ret
dn_caphigh:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; movabs rax,4611686018427387904; cmp rax,rbx
    jg .Ldn569; movabs rax,4611686018427387904; jmp .Ldn570
.Ldn569:
    movabs rax,-4611686018427387904; cmp rax,rbx; jl .Ldn571; movabs rax,-4611686018427387903; jmp .Ldn572
.Ldn571:
    mov rax,rbx
.Ldn572:
.Ldn570:
    jmp .Ldn568
.Ldn568:
    pop rbx; ret
dn_addlow:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi
    movabs rax,-4611686018427387904; cmp rax,rbx; jge .Ldn575; movabs rax,-4611686018427387904; cmp rax,rbp
    jl .Ldn574
.Ldn575:
    movabs rax,-4611686018427387904; jmp .Ldn573
.Ldn574:
    mov rdi,rbx; movabs rsi,4611686018427387903; call dn_least; push rax; mov rdi,rbp
    movabs rsi,4611686018427387903; call dn_least; mov rcx,rax; pop rax; add rax,rcx; push rax; pop rdi
    call dn_caplow; jmp .Ldn573
.Ldn573:
    pop rbp; pop rbx; ret
dn_addhigh:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi
    movabs rax,4611686018427387904; cmp rax,rbx; jle .Ldn578; movabs rax,4611686018427387904; cmp rax,rbp
    jg .Ldn577
.Ldn578:
    movabs rax,4611686018427387904; jmp .Ldn576
.Ldn577:
    mov rdi,rbx; movabs rsi,-4611686018427387903; call dn_most; push rax; mov rdi,rbp
    movabs rsi,-4611686018427387903; call dn_most; mov rcx,rax; pop rax; add rax,rcx; push rax; pop rdi
    call dn_caphigh; jmp .Ldn576
.Ldn576:
    pop rbp; pop rbx; ret
dn_join:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; mov rax,rbp
    imul rax,529; mov rbp,rax; mov rax,r12; imul rax,529; mov r12,rax; mov rax,r12; add rax,528; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; test rax,rax; jz .Ldn580; jmp .Ldn579
.Ldn580:
    mov rax,rbp; add rax,528; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; test rax,rax
    jz .Ldn581; mov rax,rbp; mov rcx,529; cqo; idiv rcx; push rax; mov rax,r12; mov rcx,529; cqo; idiv rcx
    push rax; pop rsi; pop rdi; call dn_copy; jmp .Ldn579
.Ldn581:
    xor ebx,ebx; jmp .Ldn583
.Ldn582:
    mov rax,rbp; add rax,0; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r12; add rax,0; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax; mov rax,rbp; add rax,0
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp
    add rax,64; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r12; add rax,64; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp; add rax,64; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp; add rax,128; add rax,rbx
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,r12; add rax,128
    add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi
    pop rdi; call dn_most; push rax; mov rax,rbp; add rax,128; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp; add rax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,r12; add rax,192; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax
    mov rax,rbp; add rax,192; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,rbp; add rax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; mov rax,r12; add rax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp
    add rax,256; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    mov rax,rbp; add rax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r12; add rax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax; mov rax,rbp; add rax,320
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp
    add rax,384; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r12; add rax,384; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp; add rax,384; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,r12; add rax,448; add rax,rbx
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,rbp; add rax,448
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; or [da_st+rcx*8],rax; add rbx,1
.Ldn583:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn582
.Ldn584:
    xor ebx,ebx; jmp .Ldn586
.Ldn585:
    mov rax,rbp; add rax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r12; add rax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn589; mov rax,rbp; add rax,516; add rax,rbx
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,r12; add rax,516
    add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov rcx,rax; pop rax
    cmp rax,rcx; je .Ldn588
.Ldn589:
    mov rax,rbp; add rax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov qword ptr [da_st+rcx*8],-1
.Ldn588:
    mov rax,rbp; add rax,520; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r12; add rax,520; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp; add rax,520
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp
    add rax,524; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r12; add rax,524; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp; add rax,524; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; add rbx,1
.Ldn586:
    cmp rbx,4; jl .Ldn585
.Ldn587:
.Ldn579:
    pop r12; pop rbp; pop rbx; ret
dn_forget:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; xor ebx,ebx; jmp .Ldn592
.Ldn591:
    mov eax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,rbp
    je .Ldn595; mov eax,516; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    cmp rax,rbp; jne .Ldn594
.Ldn595:
    mov eax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],-1
.Ldn594:
    add rbx,1
.Ldn592:
    cmp rbx,4; jl .Ldn591
.Ldn593:
.Ldn590:
    pop rbp; pop rbx; ret
dn_assign:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r12,rdx; mov r13,rcx; mov rdi,rbp; call dn_caplow; mov rbp,rax; mov rdi,r12; call dn_caphigh
    mov r12,rax; mov rdi,rbx; call dn_forget; mov rax,rbp; push rax; xor eax,eax; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,r12; push rax; mov eax,64
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rdi,r13
    call dn_caphigh; push rax; mov eax,128; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rbx,rax; mov rax,qword ptr [dv_rec]
    test rax,rax; jz .Ldn597; cmp rbx,65536; jae dense_bounds; mov rax,[da_vl+rbx*8]; push rax; pop rdi
    mov rsi,rbp; call dn_least; cmp rbx,65536; jae dense_bounds; mov [da_vl+rbx*8],rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_vh+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_most; cmp rbx,65536
    jae dense_bounds; mov [da_vh+rbx*8],rax
.Ldn597:
.Ldn596:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_moved:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    mov eax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rdi; mov rsi,rbp; call dn_addlow; push rax; mov eax,192; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,256; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r12; call dn_addhigh
    push rax; mov eax,256; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax
.Ldn598:
    pop r12; pop rbp; pop rbx; ret
dn_reset:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    mov eax,448; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],0
    mov eax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],0
    mov eax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],0
    mov rdi,rbp; call dn_caplow; push rax; mov eax,320; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; mov rdi,r12; call dn_caphigh; push rax; mov eax,384; add rax,rbx
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn599:
    pop r12; pop rbp; pop rbx; ret
dn_lineage:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r12,rax; cmp r12,18; jne .Ldn601; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_lineage; jmp .Ldn602
.Ldn601:
    cmp r12,2; je .Ldn604; cmp r12,16; jne .Ldn603
.Ldn604:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbp,rax; mov eax,448; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_lm],rax; mov eax,192; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_ll],rax; mov eax,256
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_lh],rax
    mov eax,320; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    mov qword ptr [dv_bl],rax; mov eax,384; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov qword ptr [dv_bh],rax; jmp .Ldn605
.Ldn603:
    cmp r12,3; jne .Ldn606; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_lineage; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nlo+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_ll]; call dn_addlow
    mov qword ptr [dv_ll],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_lh]
    call dn_addhigh; mov qword ptr [dv_lh],rax; jmp .Ldn607
.Ldn606:
    mov qword ptr [dv_lm],0; mov qword ptr [dv_ll],0; mov qword ptr [dv_lh],0; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; mov qword ptr [dv_bl],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]
    mov qword ptr [dv_bh],rax
.Ldn607:
.Ldn605:
.Ldn602:
.Ldn600:
    pop r12; pop rbp; pop rbx; ret
dn_inherit:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_lm]; push rax
    mov eax,448; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    mov rax,qword ptr [dv_ll]; push rax; mov eax,192; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,qword ptr [dv_lh]; push rax; mov eax,256; add rax,rbx
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,qword ptr [dv_bl]
    push rax; mov eax,320; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,qword ptr [dv_bh]; push rax; mov eax,384; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn608:
    pop rbx; ret
dn_blend:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_lm]; push rax
    mov eax,448; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; or [da_st+rcx*8],rax
    mov eax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rdi; mov rsi,qword ptr [dv_ll]; call dn_least; push rax; mov eax,192; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,256; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_lh]
    call dn_most; push rax; mov eax,256; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov eax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_bl]; call dn_least; push rax; mov eax,320
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,384
    add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi
    mov rsi,qword ptr [dv_bh]; call dn_most; push rax; mov eax,384; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn609:
    pop rbx; ret
dn_moves:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; mov rbx,rdx
    mov rax,r12; add rax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,rbp; add rax,192; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,r12; add rax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; mov rax,rbp; add rax,256; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,r12; add rax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,rbp; add rax,320; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,r12; add rax,384; add rax,rbx
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,rbp; add rax,384
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,r12
    add rax,448; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,rbp; add rax,448; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax
.Ldn610:
    pop r12; pop rbp; pop rbx; ret
dn_arith:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov r14,rdi; mov rbp,rsi; mov rbx,rdx; mov r15,rcx; mov r12,r8; mov r13,r9; mov qword ptr [rsp+0],r10
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; cmp r14,3; jne .Ldn612; mov rdi,rbp; mov rsi,r12
    call dn_addlow; mov qword ptr [dv_rl],rax; mov rdi,rbx; mov rsi,r13; call dn_addhigh
    mov qword ptr [dv_rh],rax; mov rdi,r15; mov rsi,r13; call dn_addhigh; push rax; mov rdi,qword ptr [rsp+8]
    mov rsi,rbx; call dn_addhigh; push rax; pop rsi; pop rdi; call dn_least; mov qword ptr [dv_rs],rax
    jmp .Ldn613
.Ldn612:
    cmp r14,4; jne .Ldn614; xor eax,eax; sub rax,r13; push rax; pop rsi; mov rdi,rbp; call dn_addlow
    mov qword ptr [dv_rl],rax; xor eax,eax; sub rax,r12; push rax; pop rsi; mov rdi,rbx; call dn_addhigh
    mov qword ptr [dv_rh],rax; xor eax,eax; sub rax,r12; push rax; pop rsi; mov rdi,r15; call dn_addhigh
    mov qword ptr [dv_rs],rax; jmp .Ldn615
.Ldn614:
    cmp r14,5; jne .Ldn616; mov rdi,rbp; mov rsi,r12; call dn_satmul; mov qword ptr [rsp+16],rax; mov rdi,rbp
    mov rsi,r13; call dn_satmul; mov qword ptr [rsp+24],rax; mov rdi,rbx; mov rsi,r12; call dn_satmul
    mov qword ptr [rsp+32],rax; mov rdi,rbx; mov rsi,r13; call dn_satmul; mov qword ptr [rsp+40],rax
    mov rdi,qword ptr [rsp+16]; mov rsi,qword ptr [rsp+24]; call dn_least; push rax; mov rdi,qword ptr [rsp+40]
    mov rsi,qword ptr [rsp+48]; call dn_least; push rax; pop rsi; pop rdi; call dn_least
    mov qword ptr [dv_rl],rax; mov rdi,qword ptr [rsp+16]; mov rsi,qword ptr [rsp+24]; call dn_most; push rax
    mov rdi,qword ptr [rsp+40]; mov rsi,qword ptr [rsp+48]; call dn_most; push rax; pop rsi; pop rdi
    call dn_most; mov qword ptr [dv_rh],rax; jmp .Ldn617
.Ldn616:
    cmp r14,6; jne .Ldn618; xor eax,eax; sub rax,rbx; push rax; pop rsi; mov rdi,rbp; call dn_least; push rax
    pop rdi; xor esi,esi; call dn_least; mov qword ptr [dv_rl],rax; xor eax,eax; sub rax,rbp; push rax; pop rsi
    mov rdi,rbx; call dn_most; push rax; pop rdi; xor esi,esi; call dn_most; mov qword ptr [dv_rh],rax
    test rbp,rbp; jl .Ldn619; test r12,r12; jl .Ldn619; mov rdi,r12; mov esi,1; call dn_most
    mov qword ptr [rsp+48],rax; mov qword ptr [dv_rl],0; movabs rax,4611686018427387904; cmp rax,rbx; jg .Ldn620
    mov rax,rbx; jmp .Ldn621
.Ldn620:
    test rbx,rbx; jle .Ldn622; mov rax,rbx; mov rcx,qword ptr [rsp+48]; cqo; idiv rcx; jmp .Ldn623
.Ldn622:
    xor eax,eax
.Ldn623:
.Ldn621:
    mov qword ptr [dv_rh],rax; mov rax,r15; mov qword ptr [dv_rs],rax; movabs rax,4611686018427387904
    cmp rax,r13; jle .Ldn624; movabs rax,4611686018427387904; cmp rax,rbp; jle .Ldn624; test r13,r13
    jle .Ldn624; mov rax,rbp; mov rcx,r13; cqo; idiv rcx; mov qword ptr [dv_rl],rax
.Ldn624:
    jmp .Ldn625
.Ldn619:
    cmp r12,1; jl .Ldn626; movabs rax,-4611686018427387904; cmp rax,rbp; jl .Ldn627; mov rax,rbp; jmp .Ldn628
.Ldn627:
    test rbp,rbp; jge .Ldn629; mov rdi,rbp; mov rsi,r12; call dn_quot; jmp .Ldn630
.Ldn629:
    xor eax,eax
.Ldn630:
.Ldn628:
    mov qword ptr [dv_rl],rax; movabs rax,4611686018427387904; cmp rax,rbx; jg .Ldn631; mov rax,rbx; jmp .Ldn632
.Ldn631:
    test rbx,rbx; jle .Ldn633; mov rdi,rbx; mov rsi,r12; call dn_quot; jmp .Ldn634
.Ldn633:
    xor eax,eax
.Ldn634:
.Ldn632:
    mov qword ptr [dv_rh],rax
.Ldn626:
.Ldn625:
    jmp .Ldn635
.Ldn618:
    cmp r14,7; jne .Ldn636; xor eax,eax; sub rax,r12; push rax; pop rsi; mov rdi,r13; call dn_most
    mov qword ptr [rsp+8],rax; movabs rax,4611686018427387904; cmp rax,qword ptr [rsp+8]; jle .Ldn637
    sub qword ptr [rsp+8],1
.Ldn637:
    test rbp,rbp; jl .Ldn638; xor eax,eax; jmp .Ldn639
.Ldn638:
    xor eax,eax; sub rax,qword ptr [rsp+8]; push rax; pop rsi; mov rdi,rbp; call dn_most
.Ldn639:
    mov qword ptr [dv_rl],rax; test rbx,rbx; jg .Ldn640; xor eax,eax; jmp .Ldn641
.Ldn640:
    mov rdi,rbx; mov rsi,qword ptr [rsp+8]; call dn_least
.Ldn641:
    mov qword ptr [dv_rh],rax; test rbp,rbp; jl .Ldn642; mov rax,r15; mov qword ptr [dv_rs],rax; test r12,r12
    jl .Ldn643; mov rax,qword ptr [dv_rs]; push rax; mov rdi,qword ptr [rsp+8]; mov rsi,-1; call dn_addhigh
    push rax; pop rsi; pop rdi; call dn_least; mov qword ptr [dv_rs],rax
.Ldn643:
.Ldn642:
    jmp .Ldn644
.Ldn636:
    cmp r14,46; jne .Ldn645; mov rdi,rbp; mov rsi,r12; call dn_most; mov qword ptr [dv_rl],rax; mov rdi,rbx
    mov rsi,r13; call dn_most; mov qword ptr [dv_rh],rax; mov rdi,r15; mov rsi,qword ptr [rsp+0]; call dn_most
    mov qword ptr [dv_rs],rax; jmp .Ldn646
.Ldn645:
    cmp r14,47; jne .Ldn647; mov rdi,rbp; mov rsi,r12; call dn_least; mov qword ptr [dv_rl],rax; mov rdi,rbx
    mov rsi,r13; call dn_least; mov qword ptr [dv_rh],rax; mov rdi,r15; mov rsi,qword ptr [rsp+0]; call dn_least
    mov qword ptr [dv_rs],rax
.Ldn647:
.Ldn646:
.Ldn644:
.Ldn635:
.Ldn617:
.Ldn615:
.Ldn613:
.Ldn611:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_note:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,qword ptr [dv_rl]; call dn_caplow
    mov qword ptr [dv_rl],rax; mov rdi,qword ptr [dv_rh]; call dn_caphigh; mov qword ptr [dv_rh],rax
    mov rdi,qword ptr [dv_rs]; call dn_caphigh; mov qword ptr [dv_rs],rax; mov rax,qword ptr [dv_rl]
    cmp rbx,65536; jae dense_bounds; mov [da_nlo+rbx*8],rax; mov rax,qword ptr [dv_rh]; cmp rbx,65536
    jae dense_bounds; mov [da_nhi+rbx*8],rax; mov rax,qword ptr [dv_rs]; cmp rbx,65536; jae dense_bounds
    mov [da_nsy+rbx*8],rax
.Ldn648:
    pop rbx; ret
dn_bounds:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbp
    test rax,rax; jz .Ldn650; mov rax,rbp; sub rax,1; push rax; pop rdx; mov rdi,rbx; xor esi,esi
    movabs rcx,4611686018427387904; call dn_refine; jmp .Ldn651
.Ldn650:
    mov rdi,rbx; xor esi,esi; movabs rdx,4611686018427387904; mov rcx,-1; call dn_refine
.Ldn651:
.Ldn649:
    pop rbp; pop rbx; ret
dn_rng:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov r13,rdi; cmp r13,65536; jae dense_bounds; mov rax,[da_nk+r13*8]; mov r14,rax; cmp r14,1; jne .Ldn653
    cmp r13,65536; jae dense_bounds; mov rax,[da_nv+r13*8]; mov qword ptr [dv_rl],rax; mov rax,qword ptr [dv_rl]
    mov qword ptr [dv_rh],rax; mov rax,qword ptr [dv_rl]; mov qword ptr [dv_rs],rax; jmp .Ldn654
.Ldn653:
    cmp r14,2; jne .Ldn655; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rbp,rax; xor eax,eax
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_rl],rax
    mov eax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    mov qword ptr [dv_rh],rax; mov eax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_rh]; call dn_least
    mov qword ptr [dv_rs],rax; jmp .Ldn656
.Ldn655:
    cmp r14,3; je .Ldn658; cmp r14,4; je .Ldn658; cmp r14,5; je .Ldn658; cmp r14,6; je .Ldn658; cmp r14,7
    jne .Ldn657
.Ldn658:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rbx,rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_nb+r13*8]; mov r15,rax; mov rdi,rbx; call dn_rng; mov rdi,r15; call dn_rng; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]
    push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nsy+rbx*8]; push rax; cmp r15,65536; jae dense_bounds
    mov rax,[da_nlo+r15*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_nhi+r15*8]; push rax
    cmp r15,65536; jae dense_bounds; mov rax,[da_nsy+r15*8]; push rax; pop r10; pop r9; pop r8; pop rcx; pop rdx
    pop rsi; mov rdi,r14; call dn_arith; cmp r14,4; jne .Ldn659; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn659; cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]
    cmp rax,2; jne .Ldn659; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,64
    jae dense_bounds; mov rax,[da_since+rcx*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]
    add rax,1; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn659; mov rdi,qword ptr [dv_rl]; xor esi,esi
    call dn_most; mov qword ptr [dv_rl],rax
.Ldn659:
    cmp r14,3; jne .Ldn660; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn660
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; jne .Ldn660; xor r12d,r12d; jmp .Ldn662
.Ldn661:
    mov eax,512; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn666
    mov eax,516; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]; mov rcx,rax; pop rax; cmp rax,rcx; je .Ldn665
.Ldn666:
    mov eax,512; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn664
    mov eax,516; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn664
.Ldn665:
    mov eax,520; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rsi; mov rdi,qword ptr [dv_rs]; call dn_least; mov qword ptr [dv_rs],rax; mov eax,524; add rax,r12
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi
    mov rdi,qword ptr [dv_rh]; call dn_least; mov qword ptr [dv_rh],rax
.Ldn664:
    add r12,1
.Ldn662:
    cmp r12,4; jl .Ldn661
.Ldn663:
.Ldn660:
    cmp r14,5; jne .Ldn667; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn667
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; jne .Ldn667; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]
    mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn667; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rbp,rax; cmp qword ptr [dv_rl],0; jge .Ldn668; xor eax,eax; jmp .Ldn669
.Ldn668:
    mov rax,qword ptr [dv_rl]
.Ldn669:
    mov qword ptr [dv_rl],rax; movabs rax,4611686018427387904; cmp rax,qword ptr [dv_rh]; jg .Ldn670
    xor eax,eax; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rdi; movabs rsi,-3037000499; call dn_most; push rax; xor eax,eax; add rax,rbp; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,64; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov esi,3037000499
    call dn_least; push rax; mov eax,64; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax
.Ldn670:
.Ldn667:
    jmp .Ldn671
.Ldn657:
    cmp r14,8; jne .Ldn672; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; mov rax,qword ptr [dv_rl]; mov qword ptr [rsp+48],rax; xor eax,eax; sub rax,qword ptr [dv_rh]
    mov qword ptr [dv_rl],rax; xor eax,eax; sub rax,qword ptr [rsp+48]; mov qword ptr [dv_rh],rax
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn673
.Ldn672:
    cmp r14,9; jne .Ldn674; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; xor eax,eax; sub rax,qword ptr [dv_rl]; push rax; pop rsi; mov rdi,qword ptr [dv_rh]
    call dn_most; mov qword ptr [dv_rh],rax; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; test rax,rax; jge .Ldn675; xor eax,eax; jmp .Ldn676
.Ldn675:
    mov rax,qword ptr [dv_rl]
.Ldn676:
    mov qword ptr [dv_rl],rax; movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn677
.Ldn674:
    cmp r14,14; jne .Ldn678; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_cond; mov qword ptr [rsp+16],rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax
    pop rdi; call dn_rng; mov rdi,qword ptr [rsp+16]; call dn_swap; cmp r13,65536; jae dense_bounds
    mov rax,[da_nc+r13*8]; push rax; pop rdi; call dn_rng; xor edi,edi; mov rsi,qword ptr [rsp+16]; call dn_join
    call dn_pop; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; mov rbx,rax; cmp r13,65536
    jae dense_bounds; mov rax,[da_nc+r13*8]; mov r15,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_nlo+r15*8]; push rax; pop rsi
    pop rdi; call dn_least; mov qword ptr [dv_rl],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]
    push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_nhi+r15*8]; push rax; pop rsi; pop rdi; call dn_most
    mov qword ptr [dv_rh],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nsy+rbx*8]; push rax; cmp r15,65536
    jae dense_bounds; mov rax,[da_nsy+r15*8]; push rax; pop rsi; pop rdi; call dn_most
    mov qword ptr [dv_rs],rax; jmp .Ldn679
.Ldn678:
    cmp r14,25; je .Ldn681; cmp r14,10; je .Ldn681; cmp r14,11; je .Ldn681; cmp r14,12; je .Ldn681; cmp r14,13
    jne .Ldn680
.Ldn681:
    cmp r14,25; jne .Ldn682; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; jmp .Ldn683
.Ldn682:
    mov rax,r13
.Ldn683:
    push rax; pop rdi; call dn_cond; mov qword ptr [rsp+16],rax; xor edi,edi; mov rsi,qword ptr [rsp+16]
    call dn_join; call dn_pop; mov qword ptr [dv_rl],0; mov qword ptr [dv_rh],1; movabs rax,4611686018427387904
    mov qword ptr [dv_rs],rax; jmp .Ldn684
.Ldn680:
    cmp r14,15; jne .Ldn685; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    call dn_rng; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; cmp r13,65536
    jae dense_bounds; mov rax,[da_na+r13*8]; add rax,1; cmp rax,qword ptr [dv_lenslot]; jne .Ldn686; xor eax,eax
    jmp .Ldn687
.Ldn686:
    mov eax,131071
.Ldn687:
    push rax; pop rsi; pop rdi; call dn_bounds; mov qword ptr [dv_rl],1; mov qword ptr [dv_rh],255
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn688
.Ldn685:
    cmp r14,16; jne .Ldn689; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    call dn_rng; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    mov rsi,qword ptr [dv_tbsize]; call dn_bounds; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]
    add rax,0; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_rl],rax
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; add rax,64; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_rh],rax; movabs rax,4611686018427387904
    mov qword ptr [dv_rs],rax; jmp .Ldn690
.Ldn689:
    cmp r14,17; jne .Ldn691; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    call dn_rng; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; cmp r13,65536
    jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax; cmp rcx,64; jae dense_bounds; mov rax,[da_gsize+rcx*8]
    push rax; pop rsi; pop rdi; call dn_bounds; mov qword ptr [dv_rl],0; mov qword ptr [dv_rh],255
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn692
.Ldn691:
    cmp r14,18; jne .Ldn693; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_listed; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi; call dn_rng
    jmp .Ldn694
.Ldn693:
    cmp r14,19; jne .Ldn695; mov rax,qword ptr [dv_qframe]; mov qword ptr [rsp+56],rax; call dn_push
    mov qword ptr [rsp+32],rax; mov rdi,qword ptr [rsp+32]; xor esi,esi; call dn_copy; call dn_push
    mov qword ptr [dv_qframe],rax; mov rax,qword ptr [dv_qframe]; imul rax,529; add rax,528; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],1; cmp r13,65536; jae dense_bounds
    mov rax,[da_na+r13*8]; push rax; pop rdi; call dn_listed; xor edi,edi; mov rsi,qword ptr [dv_qframe]
    call dn_join; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; call dn_changes
    mov qword ptr [rsp+40],rax; xor ebp,ebp; jmp .Ldn697
.Ldn696:
    mov rax,qword ptr [rsp+32]; imul rax,529; push rax; pop rsi; xor edi,edi; mov rdx,rbp; call dn_moves
    mov rax,qword ptr [rsp+40]; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax; jz .Ldn699; xor eax,eax
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdx
    pop rsi; mov rdi,rbp; call dn_reset
.Ldn699:
    add rbp,1
.Ldn697:
    cmp rbp,qword ptr [dv_nvars]; jl .Ldn696
.Ldn698:
    call dn_pop; call dn_pop; mov rax,qword ptr [rsp+56]; mov qword ptr [dv_qframe],rax; mov qword ptr [dv_rl],0
    mov qword ptr [dv_rh],1; movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn700
.Ldn695:
    cmp r14,20; jne .Ldn701; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rbx,rax; jmp .Ldn703
.Ldn702:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_rng; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn703:
    mov rax,rbx; test rax,rax; jnz .Ldn702
.Ldn704:
    cmp r13,65536; jae dense_bounds; mov rax,[da_nv+r13*8]; mov rcx,rax; cmp rcx,1024; jae dense_bounds
    mov rax,[da_prl+rcx*8]; mov qword ptr [dv_rl],rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nv+r13*8]
    mov rcx,rax; cmp rcx,1024; jae dense_bounds; mov rax,[da_prh+rcx*8]; mov qword ptr [dv_rh],rax
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn705
.Ldn701:
    cmp r14,21; jne .Ldn706; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; movabs rax,-4611686018427387904; mov qword ptr [dv_rl],rax; movabs rax,4611686018427387904
    mov qword ptr [dv_rh],rax; movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn707
.Ldn706:
    cmp r14,22; jne .Ldn708; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi; call dn_rng
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_nv+r13*8]; mov rcx,rax; cmp rcx,64; jae dense_bounds; mov rax,[da_gsize+rcx*8]; push rax
    pop rsi; pop rdi; call dn_bounds; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_most
    add rax,1; mov qword ptr [dv_rl],rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nv+r13*8]; mov rcx,rax
    cmp rcx,64; jae dense_bounds; mov rax,[da_gsize+rcx*8]; push rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_na+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]; push rax
    pop rdi; mov esi,20; call dn_addhigh; push rax; pop rsi; pop rdi; call dn_least; mov qword ptr [dv_rh],rax
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn709
.Ldn708:
    cmp r14,23; jne .Ldn710; mov qword ptr [dv_rl],0; mov qword ptr [dv_rh],2147483647
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn711
.Ldn710:
    cmp r14,24; jne .Ldn712; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; call dn_push; mov qword ptr [rsp+16],rax; mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_copy
    call dn_push; mov qword ptr [rsp+24],rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nc+r13*8]; push rax
    pop rdi; call dn_rng; mov rdi,qword ptr [rsp+24]; xor esi,esi; call dn_copy; mov rax,qword ptr [dv_rl]
    mov qword ptr [rsp+0],rax; mov rax,qword ptr [dv_rh]; mov qword ptr [rsp+8],rax; cmp r13,65536
    jae dense_bounds; mov rax,[da_nb+r13*8]; mov rbx,rax; jmp .Ldn714
.Ldn713:
    xor edi,edi; mov rsi,qword ptr [rsp+16]; call dn_copy; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_rng; mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [dv_rl]
    call dn_least; mov qword ptr [rsp+0],rax; mov rdi,qword ptr [rsp+8]; mov rsi,qword ptr [dv_rh]; call dn_most
    mov qword ptr [rsp+8],rax; mov rdi,qword ptr [rsp+24]; xor esi,esi; call dn_join; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn714:
    mov rax,rbx; test rax,rax; jnz .Ldn713
.Ldn715:
    xor edi,edi; mov rsi,qword ptr [rsp+24]; call dn_copy; call dn_pop; call dn_pop; mov rax,qword ptr [rsp+0]
    mov qword ptr [dv_rl],rax; mov rax,qword ptr [rsp+8]; mov qword ptr [dv_rh],rax
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; jmp .Ldn716
.Ldn712:
    cmp r14,44; jne .Ldn717; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi
    call dn_rng; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi; call dn_rng
    cmp r13,65536; jae dense_bounds; mov rax,[da_nc+r13*8]; push rax; pop rdi; call dn_rng
    mov qword ptr [dv_rl],0; mov qword ptr [dv_rh],0; jmp .Ldn718
.Ldn717:
    mov edi,offset dn_text_m54; jmp dense_stop
.Ldn718:
.Ldn716:
.Ldn711:
.Ldn709:
.Ldn707:
.Ldn705:
.Ldn700:
.Ldn694:
.Ldn692:
.Ldn690:
.Ldn688:
.Ldn684:
.Ldn679:
.Ldn677:
.Ldn673:
.Ldn671:
.Ldn656:
.Ldn654:
    mov rdi,r13; call dn_note
.Ldn652:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_pop:
    cmp rsp,[dense_floor]; jb dense_deep; sub qword ptr [dv_fr],1
.Ldn719:
    ret
dn_refine:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov rbx,rdi; mov r14,rsi; mov r12,rdx; mov r13,rcx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    mov r15,rax; cmp r15,3; jne .Ldn721; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn721; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn721; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rcx,rax; xor eax,eax; sub rax,rcx; mov qword ptr [rsp+0],rax
    mov rdi,r14; mov rsi,qword ptr [rsp+0]; call dn_addlow; mov r14,rax; mov rdi,r12; mov rsi,qword ptr [rsp+0]
    call dn_addhigh; mov r12,rax; mov rdi,r13; mov rsi,qword ptr [rsp+0]; call dn_addhigh; mov r13,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax; mov r15d,2
.Ldn721:
    mov rdi,r14; call dn_caplow; mov r14,rax; mov rdi,r12; call dn_caphigh; mov r12,rax; mov rdi,r13
    call dn_caphigh; mov r13,rax; cmp r15,2; jne .Ldn722; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rbp,rax; xor eax,eax; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rdi; mov rsi,r14; call dn_most; push rax; xor eax,eax; add rax,rbp; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,64; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r12; call dn_least
    push rax; mov eax,64; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov eax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r13; call dn_least; push rax; mov eax,128; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; xor eax,eax; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx
    jle .Ldn723; mov qword ptr [da_st+4224],1
.Ldn723:
.Ldn722:
    cmp r15,3; jne .Ldn724; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn724; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2
    jne .Ldn724; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rsi; pop rdi; mov rdx,r13
    mov rcx,r12; call dn_fact
.Ldn724:
.Ldn720:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_fact:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbp,rdi
    mov r12,rsi; mov r13,rdx; mov r14,rcx; xor ebx,ebx; jmp .Ldn727
.Ldn726:
    add rbx,1
.Ldn727:
    cmp rbx,3; jge .Ldn729; mov eax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; test rax,rax; jl .Ldn729; mov eax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,rbp; jne .Ldn726; mov eax,516; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,r12; jne .Ldn726
.Ldn729:
.Ldn728:
    mov eax,512; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,rbp
    jne .Ldn731; mov eax,516; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    cmp rax,r12; je .Ldn730
.Ldn731:
    mov rax,rbp; push rax; mov eax,512; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,r12; push rax; mov eax,516; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; movabs rax,4611686018427387904; push rax; mov eax,520; add rax,rbx
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    movabs rax,4611686018427387904; push rax; mov eax,524; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn730:
    mov eax,520; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rdi; mov rsi,r13; call dn_least; push rax; mov eax,520; add rax,rbx; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,524; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r14; call dn_least
    push rax; mov eax,524; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax
.Ldn725:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_relate:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r14,rdi
    mov r12,rsi; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov rbx,rax; cmp r14,65536
    jae dense_bounds; mov rax,[da_nb+r14*8]; mov rbp,rax; cmp r12,12; je .Ldn734; cmp r12,14; jne .Ldn733
.Ldn734:
    cmp r12,12; jne .Ldn735; mov rax,-1; jmp .Ldn736
.Ldn735:
    xor eax,eax
.Ldn736:
    mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nhi+rbp*8]; push rax; pop rdi; mov rsi,r13
    call dn_addhigh; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nsy+rbp*8]; push rax; pop rdi
    mov rsi,r13; call dn_addhigh; push rax; pop rcx; pop rdx; mov rdi,rbx; movabs rsi,-4611686018427387904
    call dn_refine; cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; xor eax,eax; sub rax,r13
    push rax; pop rsi; pop rdi; call dn_addlow; push rax; pop rsi; mov rdi,rbp; movabs rdx,4611686018427387904
    movabs rcx,4611686018427387904; call dn_refine; jmp .Ldn737
.Ldn733:
    cmp r12,15; je .Ldn739; cmp r12,13; jne .Ldn738
.Ldn739:
    cmp r12,15; jne .Ldn740; mov rax,-1; jmp .Ldn741
.Ldn740:
    xor eax,eax
.Ldn741:
    mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax; pop rdi; mov rsi,r13
    call dn_addhigh; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nsy+rbx*8]; push rax; pop rdi
    mov rsi,r13; call dn_addhigh; push rax; pop rcx; pop rdx; mov rdi,rbp; movabs rsi,-4611686018427387904
    call dn_refine; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; push rax; xor eax,eax; sub rax,r13
    push rax; pop rsi; pop rdi; call dn_addlow; push rax; pop rsi; mov rdi,rbx; movabs rdx,4611686018427387904
    movabs rcx,4611686018427387904; call dn_refine; jmp .Ldn742
.Ldn738:
    cmp r12,4; jne .Ldn743; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; push rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nhi+rbp*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nsy+rbp*8]
    push rax; pop rcx; pop rdx; pop rsi; mov rdi,rbx; call dn_refine; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nsy+rbx*8]; push rax; pop rcx; pop rdx; pop rsi; mov rdi,rbp
    call dn_refine; jmp .Ldn744
.Ldn743:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1; jne .Ldn745; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]
    mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn746; cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]
    add rax,1; push rax; pop rsi; mov rdi,rbx; movabs rdx,4611686018427387904; movabs rcx,4611686018427387904
    call dn_refine
.Ldn746:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn747; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nhi+rbx*8]; sub rax,1; push rax; pop rdx; mov rdi,rbx; movabs rsi,-4611686018427387904
    movabs rcx,4611686018427387904; call dn_refine
.Ldn747:
.Ldn745:
.Ldn744:
.Ldn742:
.Ldn737:
.Ldn732:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_cond:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; mov r12,rax; cmp r12,10; jne .Ldn749; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_rng; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_rng; call dn_push; mov rbx,rax; mov rdi,rbx; xor esi,esi
    call dn_copy; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; pop rsi; mov rdi,rbp
    call dn_relate; mov rdi,rbx; call dn_swap; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; xor rax,1
    push rax; pop rsi; mov rdi,rbp; call dn_relate; mov rdi,rbx; call dn_swap; mov rax,rbx; jmp .Ldn748
.Ldn749:
    cmp r12,11; jne .Ldn750; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_cond; mov rbx,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_cond; mov r13,rax; mov rdi,rbx; mov rsi,r13; call dn_join; call dn_pop; mov rax,rbx; jmp .Ldn748
.Ldn750:
    cmp r12,12; jne .Ldn751; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_cond; mov rbx,rax; mov rdi,rbx; call dn_swap; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]
    push rax; pop rdi; call dn_cond; mov r13,rax; xor edi,edi; mov rsi,rbx; call dn_join; mov rdi,rbx
    mov rsi,r13; call dn_copy; call dn_pop; mov rax,rbx; jmp .Ldn748
.Ldn751:
    cmp r12,13; jne .Ldn752; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_cond; mov rbx,rax; mov rdi,rbx; call dn_swap; mov rax,rbx; jmp .Ldn748
.Ldn752:
    mov rdi,rbp; call dn_rng; call dn_push; mov rbx,rax; mov rdi,rbx; xor esi,esi; call dn_copy; mov rax,rbx
    jmp .Ldn748
.Ldn748:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_trips:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov qword ptr [rsp+0],rdi; mov qword ptr [rsp+8],rsi; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; mov r14,rax; cmp r14,11; jne .Ldn754; mov rcx,qword ptr [rsp+0]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+8]
    call dn_trips; push rax; mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]
    push rax; pop rdi; mov rsi,qword ptr [rsp+16]; call dn_trips; push rax; pop rsi; pop rdi; call dn_least
    jmp .Ldn753
.Ldn754:
    cmp r14,10; je .Ldn755; movabs rax,4611686018427387904; jmp .Ldn753
.Ldn755:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rbx,rax
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]
    mov qword ptr [rsp+16],rax; mov qword ptr [rsp+24],0; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    cmp rax,3; jne .Ldn756; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn756; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    mov qword ptr [rsp+24],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax
.Ldn756:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn757; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn757; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn757; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov r15,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov rbp,rax; jmp .Ldn758
.Ldn757:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn759; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov r15,rax; mov rbp,-1; jmp .Ldn760
.Ldn759:
    movabs rax,4611686018427387904; jmp .Ldn753
.Ldn760:
.Ldn758:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov r14,rax; cmp r14,12
    je .Ldn762; cmp r14,14; jne .Ldn761
.Ldn762:
    mov rax,qword ptr [rsp+8]; add rax,0; add rax,r15; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov r12,rax; mov eax,192; add rax,r15; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov r13,rax; test rbp,rbp; jl .Ldn763; mov rax,qword ptr [rsp+8]; add rax,0
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi
    mov rdi,r12; call dn_addlow; mov r12,rax; mov eax,192; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,r13; call dn_addlow; mov r13,rax
.Ldn763:
    cmp r13,1; jl .Ldn764; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]
    movabs rcx,4611686018427387904; cmp rax,rcx; jge .Ldn764; movabs rax,-4611686018427387904; cmp rax,r12
    jge .Ldn764; mov rdi,r15; call dn_unset; test rax,rax; jz .Ldn764; test rbp,rbp; jl .Ldn765; mov rdi,rbp
    call dn_unset; test rax,rax; jz .Ldn764
.Ldn765:
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]; sub rax,r12; push rax
    xor eax,eax; sub rax,qword ptr [rsp+32]; push rax; pop rsi; pop rdi; call dn_addhigh; push rax; pop rsi
    xor edi,edi; call dn_most; mov rcx,r13; cqo; idiv rcx; push rax; pop rdi; mov esi,2; call dn_addhigh
    jmp .Ldn753
.Ldn764:
.Ldn761:
    cmp r14,15; je .Ldn767; cmp r14,13; jne .Ldn766
.Ldn767:
    mov rax,qword ptr [rsp+8]; add rax,64; add rax,r15; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov r12,rax; mov eax,256; add rax,r15; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov r13,rax; test rbp,rbp; jl .Ldn768; mov rax,qword ptr [rsp+8]; add rax,64
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi
    mov rdi,r12; call dn_addhigh; mov r12,rax; mov eax,256; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,r13; call dn_addhigh; mov r13,rax
.Ldn768:
    cmp r13,-1; jg .Ldn769; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]
    movabs rcx,-4611686018427387904; cmp rax,rcx; jle .Ldn769; movabs rax,4611686018427387904; cmp rax,r12
    jle .Ldn769; mov rdi,r15; call dn_unset; test rax,rax; jz .Ldn769; test rbp,rbp; jl .Ldn770; mov rdi,rbp
    call dn_unset; test rax,rax; jz .Ldn769
.Ldn770:
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; mov rcx,rax
    mov rax,r12; sub rax,rcx; push rax; pop rdi; mov rsi,qword ptr [rsp+24]; call dn_addhigh; push rax; pop rsi
    xor edi,edi; call dn_most; push rax; xor eax,eax; sub rax,r13; mov rcx,rax; pop rax; cqo; idiv rcx; push rax
    pop rdi; mov esi,2; call dn_addhigh; jmp .Ldn753
.Ldn769:
.Ldn766:
    movabs rax,4611686018427387904; jmp .Ldn753
.Ldn753:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_unset:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov eax,320; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,384; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx; setg al
    movzx eax,al; test rax,rax; jz .Ldn772; mov eax,448; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,1; mov rcx,rbx; shl rax,cl; mov rcx,rax; pop rax
    cmp rax,rcx; sete al; movzx eax,al
.Ldn772:
    jmp .Ldn771
.Ldn771:
    pop rbx; ret
dn_halves:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r13,rdi
    mov rbx,rsi; cmp r13,65536; jae dense_bounds; mov rax,[da_nk+r13*8]; mov r14,rax; cmp r14,11; jne .Ldn774
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; mov rsi,rbx; call dn_halves
    test rax,rax; jnz .Ldn775; cmp r13,65536; jae dense_bounds; mov rax,[da_nb+r13*8]; push rax; pop rdi
    mov rsi,rbx; call dn_halves
.Ldn775:
    jmp .Ldn773
.Ldn774:
    cmp r14,10; jne .Ldn777; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn777; cmp r13,65536; jae dense_bounds
    mov rax,[da_nb+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; test rax,rax
    jl .Ldn777; cmp r13,65536; jae dense_bounds; mov rax,[da_nv+r13*8]; cmp rax,15; je .Ldn776
.Ldn777:
    xor eax,eax; jmp .Ldn773
.Ldn776:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov r12,rax; xor ebp,ebp; jmp .Ldn779
.Ldn778:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn781; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,r12; jne .Ldn781; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nv+rbx*8]; cmp rax,6; jne .Ldn781; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn781; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    cmp rax,2; jl .Ldn781; mov rax,rbp; test rax,rax; jnz .Ldn781; mov ebp,1; jmp .Ldn782
.Ldn781:
    mov rdi,rbx; call dn_changes_of; mov rcx,r12; sar rax,cl; and rax,1; test rax,rax; jz .Ldn783; xor eax,eax
    jmp .Ldn773
.Ldn783:
.Ldn782:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn779:
    mov rax,rbx; test rax,rax; jnz .Ldn778
.Ldn780:
    mov rax,rbp; jmp .Ldn773
.Ldn773:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_lap:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov r14,rdi; mov qword ptr [rsp+8],rsi; mov qword ptr [rsp+0],0; xor edi,edi; mov rsi,qword ptr [rsp+8]
    call dn_copy; xor ebx,ebx; jmp .Ldn786
.Ldn785:
    mov eax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],0
    mov eax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],0
    movabs rax,4611686018427387904; push rax; mov eax,320; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; movabs rax,-4611686018427387904; push rax; mov eax,384; add rax,rbx
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,1; mov rcx,rbx
    shl rax,cl; push rax; mov eax,448; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; add rbx,1
.Ldn786:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn785
.Ldn787:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,39; jne .Ldn788; cmp r14,65536
    jae dense_bounds; mov rax,[da_na+r14*8]; mov rbx,rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nlo+r14*8]; push rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nhi+r14*8]; push rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_nsy+r14*8]; push rax; pop rcx; pop rdx; pop rsi; mov rdi,rbx
    call dn_assign; cmp r14,65536; jae dense_bounds; mov rax,[da_nlo+r14*8]; push rax; cmp r14,65536
    jae dense_bounds; mov rax,[da_nhi+r14*8]; mov rcx,rax; pop rax; cmp rax,rcx; jle .Ldn789
    mov qword ptr [da_st+4224],1
.Ldn789:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nc+r14*8]; mov r13,rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nb+r14*8]; mov r15,rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nk+r13*8]; cmp rax,2
    jne .Ldn790; xor ebp,ebp; jmp .Ldn792
.Ldn791:
    mov r12,-1; mov eax,512; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax; pop rax; cmp rax,rcx
    jne .Ldn794; mov eax,516; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    mov r12,rax; jmp .Ldn795
.Ldn794:
    mov eax,516; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn796
    mov eax,512; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov r12,rax
.Ldn796:
.Ldn795:
    test r12,r12; jl .Ldn797; cmp r12,rbx; je .Ldn797; cmp r14,65536; jae dense_bounds; mov rax,[da_nv+r14*8]
    and rax,1; sub rax,1; mov r13,rax; mov eax,520; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r13; call dn_addhigh; push rax; mov eax,524; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,r13
    call dn_addhigh; push rax; pop rcx; pop rdx; mov rdi,r12; mov rsi,rbx; call dn_fact; jmp .Ldn793
.Ldn797:
    add rbp,1
.Ldn792:
    cmp rbp,4; jl .Ldn791
.Ldn793:
.Ldn790:
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; jne .Ldn798; cmp r14,65536
    jae dense_bounds; mov rax,[da_nm+r14*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]
    mov rcx,rax; pop rax; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn798; cmp r15,65536; jae dense_bounds
    mov rax,[da_na+r15*8]; add rax,1; jmp .Ldn799
.Ldn798:
    xor eax,eax
.Ldn799:
    cmp rbx,64; jae dense_bounds; mov [da_since+rbx*8],rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nd+r14*8]; push rax; pop rdi; call dn_listed; cmp rbx,64; jae dense_bounds
    mov qword ptr [da_since+rbx*8],0; jmp .Ldn800
.Ldn788:
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; push rax; pop rdi; call dn_cond
    mov qword ptr [rsp+0],rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nb+r14*8]; push rax; pop rdi
    call dn_listed
.Ldn800:
    mov rax,qword ptr [rsp+0]; jmp .Ldn784
.Ldn784:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_family:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov r12,rdi; mov qword ptr [dv_gm],0
    mov eax,192; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    mov qword ptr [dv_gdl],rax; mov eax,256; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; mov qword ptr [dv_gdh],rax; mov eax,320; add rax,r12; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_gbl],rax; mov eax,384; add rax,r12; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_gbh],rax; mov eax,448
    add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov rbp,rax; jmp .Ldn803
.Ldn802:
    xor ebx,ebx; jmp .Ldn806
.Ldn805:
    add rbx,1
.Ldn806:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn805
.Ldn807:
    mov eax,1; mov rcx,rbx; shl rax,cl; or qword ptr [dv_gm],rax; mov eax,192; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_gdl]
    call dn_least; mov qword ptr [dv_gdl],rax; mov eax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_gdh]; call dn_most
    mov qword ptr [dv_gdh],rax; mov eax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_gbl]; call dn_least
    mov qword ptr [dv_gbl],rax; mov eax,384; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,qword ptr [dv_gbh]; call dn_most
    mov qword ptr [dv_gbh],rax; mov eax,448; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; or rax,rbp; push rax; mov rax,qword ptr [dv_gm]; not rax; mov rcx,rax; pop rax
    and rax,rcx; mov rbp,rax
.Ldn803:
    mov rax,rbp; test rax,rax; jnz .Ldn802
.Ldn804:
.Ldn801:
    pop r12; pop rbp; pop rbx; ret
dn_settle:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,48
    mov qword ptr [rsp+24],rdi; mov qword ptr [rsp+8],rsi; mov r12,rdx; mov qword ptr [rsp+0],rcx
    mov qword ptr [rsp+32],r8; cmp qword ptr [rsp+8],2; setne al; movzx eax,al; mov qword ptr [rsp+16],rax
    mov rax,[da_st+4224]; test rax,rax; jz .Ldn809; mov rax,qword ptr [rsp+16]; jmp .Ldn808
.Ldn809:
    mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nm+rcx*8]
    mov qword ptr [rsp+40],rax; xor ebp,ebp; jmp .Ldn811
.Ldn810:
    mov rax,qword ptr [rsp+40]; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax; jz .Ldn813
    mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,39; jne .Ldn814
    mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,rbp; je .Ldn813
.Ldn814:
    mov rdi,rbp; call dn_family; mov rax,r12; add rax,0; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_gbl]; call dn_least
    mov r13,rax; mov rax,r12; add rax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_gbh]; call dn_most; mov r14,rax; xor ebx,ebx
    jmp .Ldn816
.Ldn815:
    mov rax,qword ptr [dv_gm]; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn818; mov rax,r12
    add rax,0; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rsi; mov rdi,r13; call dn_least; mov r13,rax; mov rax,r12; add rax,64; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; mov rdi,r14; call dn_most
    mov r14,rax
.Ldn818:
    add rbx,1
.Ldn816:
    mov rax,qword ptr [dv_gm]; mov rcx,rbx; sar rax,cl; test rax,rax; jnz .Ldn815
.Ldn817:
    mov rdi,qword ptr [dv_gdl]; xor esi,esi; call dn_least; push rax; pop rsi; mov rdi,qword ptr [rsp+32]
    call dn_satmul; push rax; pop rsi; mov rdi,r13; call dn_addlow; mov r13,rax; mov rdi,qword ptr [dv_gdh]
    xor esi,esi; call dn_most; push rax; pop rsi; mov rdi,qword ptr [rsp+32]; call dn_satmul; push rax; pop rsi
    mov rdi,r14; call dn_addhigh; mov r14,rax; mov rax,r12; add rax,0; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; xor eax,eax; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax; pop rdi
    mov rsi,r13; call dn_most; mov r15,rax; mov rax,qword ptr [rsp+0]; add rax,0; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,r15; jle .Ldn819; cmp qword ptr [rsp+8],2
    je .Ldn819; mov qword ptr [rsp+16],0; mov rax,qword ptr [rsp+8]; test rax,rax; jnz .Ldn820
    cmp qword ptr [dv_pace],3; jge .Ldn821; mov rax,r15; jmp .Ldn822
.Ldn821:
    cmp qword ptr [dv_pace],6; jle .Ldn823; movabs rax,-4611686018427387904; jmp .Ldn824
.Ldn823:
    mov rax,r13
.Ldn824:
.Ldn822:
    push rax; mov rax,qword ptr [rsp+8]; add rax,0; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn820:
.Ldn819:
    mov rax,qword ptr [rsp+0]; add rax,0; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; cmp rax,r15; jge .Ldn825; cmp qword ptr [rsp+8],2; jne .Ldn825
    mov qword ptr [rsp+16],1; mov rax,r15; push rax; mov rax,qword ptr [rsp+8]; add rax,0; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn825:
    mov rax,r12; add rax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov eax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_most; push rax; pop rdi; mov rsi,r14; call dn_least; mov r15,rax
    mov rax,qword ptr [rsp+0]; add rax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; cmp rax,r15; jge .Ldn826; cmp qword ptr [rsp+8],2; je .Ldn826
    mov qword ptr [rsp+16],0; mov rax,qword ptr [rsp+8]; test rax,rax; jnz .Ldn827; cmp qword ptr [dv_pace],3
    jge .Ldn828; mov rax,r15; jmp .Ldn829
.Ldn828:
    cmp qword ptr [dv_pace],6; jle .Ldn830; movabs rax,4611686018427387904; jmp .Ldn831
.Ldn830:
    mov rax,r14
.Ldn831:
.Ldn829:
    push rax; mov rax,qword ptr [rsp+8]; add rax,64; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn827:
.Ldn826:
    mov rax,qword ptr [rsp+0]; add rax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; cmp rax,r15; jle .Ldn832; cmp qword ptr [rsp+8],2; jne .Ldn832
    mov qword ptr [rsp+16],1; mov rax,r15; push rax; mov rax,qword ptr [rsp+8]; add rax,64; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn832:
    mov rax,r12; add rax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov eax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_most; mov r15,rax; mov rax,qword ptr [rsp+0]; add rax,128; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rax,r15; jge .Ldn833
    cmp qword ptr [rsp+8],2; je .Ldn833; mov qword ptr [rsp+16],0; mov rax,qword ptr [rsp+8]; test rax,rax
    jnz .Ldn834; cmp qword ptr [dv_pace],3; jge .Ldn835; mov rax,r15; jmp .Ldn836
.Ldn835:
    movabs rax,4611686018427387904
.Ldn836:
    push rax; mov rax,qword ptr [rsp+8]; add rax,128; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn834:
.Ldn833:
    mov rax,qword ptr [rsp+0]; add rax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; cmp rax,r15; jle .Ldn837; cmp qword ptr [rsp+8],2; jne .Ldn837
    mov qword ptr [rsp+16],1; mov rax,r15; push rax; mov rax,qword ptr [rsp+8]; add rax,128; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn837:
.Ldn813:
    add rbp,1
.Ldn811:
    cmp rbp,qword ptr [dv_nvars]; jl .Ldn810
.Ldn812:
    mov rax,qword ptr [rsp+16]; jmp .Ldn808
.Ldn808:
    add rsp,48; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_turned:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; mov r13,rsi
    mov r12,rdx; mov rbx,rcx; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,39; jne .Ldn839
    mov rax,rbx; jmp .Ldn838
.Ldn839:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; mov rsi,r12; call dn_trips
    mov rbx,rax; cmp rbx,64; jle .Ldn840; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rsi; pop rdi; call dn_halves
    test rax,rax; jz .Ldn840; mov ebx,64
.Ldn840:
    call dn_pop; mov rax,rbx; jmp .Ldn838
.Ldn838:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_around:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    sub rsp,112; mov r14,rdi; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; mov qword ptr [rsp+56],rax
    movabs rax,4611686018427387904; mov r15,rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nv+r14*8]
    sar rax,1; mov qword ptr [rsp+88],rax; cmp qword ptr [rsp+56],39; jne .Ldn842; cmp r14,65536
    jae dense_bounds; mov rax,[da_nb+r14*8]; push rax; pop rdi; call dn_rng; mov rax,qword ptr [dv_rl]
    mov qword ptr [rsp+72],rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nc+r14*8]; push rax; pop rdi
    call dn_rng; mov rax,qword ptr [rsp+72]; cmp r14,65536; jae dense_bounds; mov [da_nlo+r14*8],rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_nv+r14*8]; and rax,1; test rax,rax; jz .Ldn843
    mov rax,qword ptr [dv_rh]; jmp .Ldn844
.Ldn843:
    mov rdi,qword ptr [dv_rh]; mov rsi,-1; call dn_addhigh
.Ldn844:
    cmp r14,65536; jae dense_bounds; mov [da_nhi+r14*8],rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nv+r14*8]; and rax,1; test rax,rax; jz .Ldn845; mov rax,qword ptr [dv_rs]; jmp .Ldn846
.Ldn845:
    mov rdi,qword ptr [dv_rs]; mov rsi,-1; call dn_addhigh
.Ldn846:
    cmp r14,65536; jae dense_bounds; mov [da_nsy+r14*8],rax; movabs rax,-4611686018427387904
    cmp rax,qword ptr [rsp+72]; jge .Ldn847; cmp r14,65536; jae dense_bounds; mov rax,[da_nhi+r14*8]
    movabs rcx,4611686018427387904; cmp rax,rcx; jge .Ldn847; cmp r14,65536; jae dense_bounds
    mov rax,[da_nhi+r14*8]; sub rax,qword ptr [rsp+72]; push rax; pop rsi; xor edi,edi; call dn_most
    mov rcx,qword ptr [rsp+88]; cqo; idiv rcx; add rax,1; mov r15,rax
.Ldn847:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nd+r14*8]; mov qword ptr [rsp+48],rax; cmp r14,65536
    jae dense_bounds; mov qword ptr [da_still+r14*8],0; mov rax,qword ptr [rsp+48]; test rax,rax; jz .Ldn848
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,32; jne .Ldn848
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,15; jne .Ldn848; mov rcx,qword ptr [rsp+48]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nx+rcx*8]; mov qword ptr [rsp+48],rax
.Ldn848:
    mov rax,qword ptr [rsp+48]; test rax,rax; jz .Ldn849; mov rcx,qword ptr [rsp+48]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nx+rcx*8]; test rax,rax; jnz .Ldn849; mov rcx,qword ptr [rsp+48]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,34; je .Ldn850; mov rcx,qword ptr [rsp+48]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,37; je .Ldn850; mov rcx,qword ptr [rsp+48]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,41; je .Ldn850; mov rcx,qword ptr [rsp+48]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,33; jne .Ldn849
.Ldn850:
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,37; je .Ldn853
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,41; jne .Ldn851
.Ldn853:
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; jmp .Ldn852
.Ldn851:
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]
.Ldn852:
    push rax; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; push rax; pop rsi; pop rdi; call dn_fixed
    cmp r14,65536; jae dense_bounds; mov [da_still+r14*8],rax
.Ldn849:
    mov rdi,r14; call dn_after
.Ldn842:
    mov rdi,r14; call dn_changes_of; cmp r14,65536; jae dense_bounds; mov [da_nm+r14*8],rax; call dn_push
    mov qword ptr [rsp+80],rax; call dn_push; mov qword ptr [rsp+24],rax; call dn_push
    mov qword ptr [rsp+32],rax; mov rdi,qword ptr [rsp+80]; xor esi,esi; call dn_copy; xor ebx,ebx; jmp .Ldn855
.Ldn854:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nm+r14*8]; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax
    jz .Ldn857; mov rdi,rbx; call dn_forget
.Ldn857:
    add rbx,1
.Ldn855:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn854
.Ldn856:
    mov rdi,qword ptr [rsp+24]; xor esi,esi; call dn_copy; mov rax,qword ptr [rsp+80]; imul rax,529; mov r13,rax
    mov rax,qword ptr [rsp+24]; imul rax,529; mov qword ptr [rsp+8],rax; mov rax,qword ptr [dv_rec]
    mov qword ptr [rsp+96],rax; mov qword ptr [dv_rec],0; mov qword ptr [rsp+0],0; mov qword ptr [rsp+40],0
    jmp .Ldn859
.Ldn858:
    mov rdi,r14; mov rsi,qword ptr [rsp+24]; call dn_lap; push rax; pop rsi; mov rdi,r14; mov rdx,r13
    mov rcx,r15; call dn_turned; mov r15,rax; mov rax,qword ptr [rsp+0]; mov qword ptr [dv_pace],rax
    mov rdi,r14; xor esi,esi; mov rdx,r13; mov rcx,qword ptr [rsp+8]; mov r8,r15; call dn_settle
    mov qword ptr [rsp+40],rax; add qword ptr [rsp+0],1; cmp qword ptr [rsp+0],80; jle .Ldn861
    mov edi,offset dn_text_m55; jmp dense_stop
.Ldn861:
.Ldn859:
    mov rax,qword ptr [rsp+40]; test rax,rax; jz .Ldn858
.Ldn860:
    mov qword ptr [rsp+0],0; jmp .Ldn863
.Ldn862:
    mov rdi,qword ptr [rsp+32]; mov rsi,qword ptr [rsp+24]; call dn_copy; mov rdi,r14; mov esi,2; mov rdx,r13
    mov rcx,qword ptr [rsp+8]; mov r8,r15; call dn_settle; test rax,rax; jnz .Ldn865; jmp .Ldn864
.Ldn865:
    mov rdi,r14; mov rsi,qword ptr [rsp+24]; call dn_lap; push rax; pop rsi; mov rdi,r14; mov rdx,r13
    mov rcx,r15; call dn_turned; mov r15,rax; add qword ptr [rsp+0],1; mov rdi,r14; mov esi,1; mov rdx,r13
    mov rcx,qword ptr [rsp+8]; mov r8,r15; call dn_settle; test rax,rax; jnz .Ldn866; mov rdi,qword ptr [rsp+24]
    mov rsi,qword ptr [rsp+32]; call dn_copy; jmp .Ldn864
.Ldn866:
.Ldn863:
    cmp qword ptr [rsp+0],4; jl .Ldn862
.Ldn864:
    mov rax,qword ptr [rsp+96]; mov qword ptr [dv_rec],rax; mov rdi,r14; mov rsi,qword ptr [rsp+24]; call dn_lap
    mov qword ptr [rsp+104],rax; cmp qword ptr [rsp+56],38; jne .Ldn867; cmp r14,65536; jae dense_bounds
    mov rax,[da_na+r14*8]; push rax; pop rdi; mov rsi,r13; call dn_trips; mov r15,rax; cmp r15,64; jle .Ldn868
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; push rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nb+r14*8]; push rax; pop rsi; pop rdi; call dn_halves; test rax,rax; jz .Ldn868; mov r15d,64
.Ldn868:
    movabs rax,4611686018427387904; cmp rax,r15; setg al; movzx eax,al; cmp r14,65536; jae dense_bounds
    mov [da_nv+r14*8],rax
.Ldn867:
    mov rax,[da_st+4224]; mov qword ptr [rsp+64],rax; mov rax,qword ptr [rsp+32]; imul rax,529; mov rbp,rax
    xor ebx,ebx; jmp .Ldn870
.Ldn869:
    mov rdi,rbp; mov rsi,r13; mov rdx,rbx; call dn_moves; cmp r14,65536; jae dense_bounds; mov rax,[da_nm+r14*8]
    mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn872; mov rax,qword ptr [dv_cur]; imul rax,64
    add rax,rbx; mov qword ptr [rsp+16],rax; mov rax,qword ptr [dv_rec]; test rax,rax; jz .Ldn873
    cmp qword ptr [rsp+56],39; jne .Ldn874; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; cmp rax,rbx
    je .Ldn873
.Ldn874:
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_vl+rcx*8]; push rax
    mov rax,qword ptr [rsp+16]; add rax,0; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; mov rcx,qword ptr [rsp+16]; cmp rcx,65536
    jae dense_bounds; mov [da_vl+rcx*8],rax; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vh+rcx*8]; push rax; mov rax,qword ptr [rsp+16]; add rax,64; add rax,rbx; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_most
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov [da_vh+rcx*8],rax
.Ldn873:
    mov rax,qword ptr [rsp+64]; test rax,rax; jnz .Ldn875; mov rdi,rbx; call dn_family; xor r12d,r12d
    jmp .Ldn877
.Ldn876:
    mov rax,qword ptr [dv_gm]; mov rcx,r12; sar rax,cl; and rax,1; test rax,rax; jz .Ldn879; mov rax,r13
    add rax,448; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,rbp; add rax,448; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    or [da_st+rcx*8],rax; mov rax,rbp; add rax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; mov rax,r13; add rax,192; add rax,r12; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax; mov rax,rbp
    add rax,192; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    mov rax,rbp; add rax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; mov rax,r13; add rax,256; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_most; push rax; mov rax,rbp; add rax,256
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp
    add rax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r13; add rax,320; add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rsi; pop rdi; call dn_least; push rax; mov rax,rbp; add rax,320; add rax,rbx; mov rcx,rax
    pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp; add rax,384; add rax,rbx
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov rax,r13; add rax,384
    add rax,r12; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi
    pop rdi; call dn_most; push rax; mov rax,rbp; add rax,384; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax
.Ldn879:
    add r12,1
.Ldn877:
    mov rax,qword ptr [dv_gm]; mov rcx,r12; sar rax,cl; test rax,rax; jnz .Ldn876
.Ldn878:
    mov rax,rbp; add rax,320; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rdi; mov rsi,qword ptr [dv_gbl]; call dn_least; push rax; mov rax,rbp; add rax,320
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp
    add rax,384; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    pop rdi; mov rsi,qword ptr [dv_gbh]; call dn_most; push rax; mov rax,rbp; add rax,384; add rax,rbx
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov rax,rbp; add rax,192
    add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi
    xor esi,esi; call dn_least; push rax; mov rdi,qword ptr [dv_gdl]; xor esi,esi; call dn_least; push rax
    pop rsi; mov rdi,r15; call dn_satmul; push rax; pop rsi; pop rdi; call dn_addlow; push rax; mov rax,rbp
    add rax,192; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    mov rax,rbp; add rax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    push rax; pop rdi; xor esi,esi; call dn_most; push rax; mov rdi,qword ptr [dv_gdh]; xor esi,esi
    call dn_most; push rax; pop rsi; mov rdi,r15; call dn_satmul; push rax; pop rsi; pop rdi; call dn_addhigh
    push rax; mov rax,rbp; add rax,256; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax
.Ldn875:
.Ldn872:
    add rbx,1
.Ldn870:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn869
.Ldn871:
    xor edi,edi; mov rsi,qword ptr [rsp+24]; call dn_copy; cmp qword ptr [rsp+56],38; jne .Ldn880; xor edi,edi
    mov rsi,qword ptr [rsp+104]; call dn_copy; call dn_pop
.Ldn880:
    xor ebx,ebx; jmp .Ldn882
.Ldn881:
    xor edi,edi; mov rsi,rbp; mov rdx,rbx; call dn_moves; add rbx,1
.Ldn882:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn881
.Ldn883:
    cmp qword ptr [rsp+56],39; jne .Ldn884; mov rdi,r14; call dn_after
.Ldn884:
    call dn_pop; call dn_pop; call dn_pop
.Ldn841:
    add rsp,112; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_after:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nv+rbx*8]; sar rax,1; push rax; pop rsi; pop rdi; call dn_addhigh; push rax; pop rdx; pop rsi
    mov rdi,rbp; movabs rcx,4611686018427387904; call dn_assign; xor eax,eax; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdx; pop rsi; mov rdi,rbp
    call dn_reset
.Ldn885:
    pop rbp; pop rbx; ret
dn_dry:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; mov rbp,rax; cmp rbp,1; je .Ldn888; cmp rbp,2; jne .Ldn887
.Ldn888:
    mov eax,1; jmp .Ldn886
.Ldn887:
    cmp rbp,15; je .Ldn890; cmp rbp,16; jne .Ldn889
.Ldn890:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rbx,rax; xor r13d,r13d; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn891; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    jne .Ldn891; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rbx,rax
.Ldn891:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn892; cmp rbp,16; sete al
    movzx eax,al; test rax,rax; jz .Ldn893; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax
    setge al; movzx eax,al; test rax,rax; jz .Ldn893; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]
    cmp rax,qword ptr [dv_tbsize]; setl al; movzx eax,al
.Ldn893:
    jmp .Ldn886
.Ldn892:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn895; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; add rax,0; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; test rax,rax; jl .Ldn895; mov rax,qword ptr [dv_cur]; imul rax,64; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; add rax,rcx; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_vh+rcx*8]; cmp rax,2147483647; jg .Ldn895
    mov rax,qword ptr [dv_cur]; imul rax,64; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rcx,rax; pop rax; add rax,rcx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vl+rcx*8]
    test rax,rax; jge .Ldn894
.Ldn895:
    xor eax,eax; jmp .Ldn886
.Ldn894:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax; cmp rbp,16; jne .Ldn896; xor eax,eax
    add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; add rax,r13; test rax,rax
    setge al; movzx eax,al; test rax,rax; jz .Ldn897; mov eax,64; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; add rax,r13; cmp rax,qword ptr [dv_tbsize]; setl al; movzx eax,al
.Ldn897:
    jmp .Ldn886
.Ldn896:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; add rax,1; cmp rax,qword ptr [dv_lenslot]; sete al
    movzx eax,al; test rax,rax; jz .Ldn898; xor eax,eax; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; add rax,r13; cmp rax,-16; setge al; movzx eax,al; test rax,rax
    jz .Ldn898; mov eax,128; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    add rax,r13; cmp rax,15; setle al; movzx eax,al
.Ldn898:
    jmp .Ldn886
.Ldn889:
    cmp rbp,3; je .Ldn900; cmp rbp,4; je .Ldn900; cmp rbp,5; je .Ldn900; cmp rbp,6; je .Ldn900; cmp rbp,7
    je .Ldn900; cmp rbp,10; je .Ldn900; cmp rbp,11; je .Ldn900; cmp rbp,12; jne .Ldn899
.Ldn900:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; call dn_dry; test rax,rax
    jz .Ldn901; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; call dn_dry
.Ldn901:
    jmp .Ldn886
.Ldn899:
    cmp rbp,8; je .Ldn903; cmp rbp,9; je .Ldn903; cmp rbp,13; jne .Ldn902
.Ldn903:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; call dn_dry; jmp .Ldn886
.Ldn902:
    xor eax,eax; jmp .Ldn886
.Ldn886:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_dry_list:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; jmp .Ldn906
.Ldn905:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,32; je .Ldn909; cmp rbp,33
    jne .Ldn908
.Ldn909:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_dry; test rax,rax
    jnz .Ldn910; xor eax,eax; jmp .Ldn904
.Ldn910:
    jmp .Ldn911
.Ldn908:
    cmp rbp,35; jne .Ldn912; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r12,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2; jne .Ldn914; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_dry; test rax,rax; jz .Ldn914; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; add rax,0; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; test rax,rax; jl .Ldn914; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    add rax,64; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    cmp rax,qword ptr [dv_tbsize]; jl .Ldn913
.Ldn914:
    xor eax,eax; jmp .Ldn904
.Ldn913:
    jmp .Ldn915
.Ldn912:
    xor eax,eax; jmp .Ldn904
.Ldn915:
.Ldn911:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn906:
    mov rax,rbx; test rax,rax; jnz .Ldn905
.Ldn907:
    mov eax,1; jmp .Ldn904
.Ldn904:
    pop r12; pop rbp; pop rbx; ret
dn_fixed:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,15; jne .Ldn917; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_uses; mov rcx,r12; sar rax,cl; and rax,1
    test rax,rax; jnz .Ldn917; mov rdi,rbp; call dn_dry; jmp .Ldn916
.Ldn917:
    cmp rbx,10; je .Ldn919; cmp rbx,11; je .Ldn919; cmp rbx,12; je .Ldn919; cmp rbx,3; je .Ldn919; cmp rbx,4
    jne .Ldn918
.Ldn919:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; mov rsi,r12; call dn_fixed
    test rax,rax; jz .Ldn920; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    mov rsi,r12; call dn_fixed
.Ldn920:
    jmp .Ldn916
.Ldn918:
    cmp rbx,13; setne al; movzx eax,al; test rax,rax; jz .Ldn922; cmp rbx,9; setne al; movzx eax,al
.Ldn922:
    test rax,rax; jnz .Ldn921; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    mov rsi,r12; call dn_fixed
.Ldn921:
    jmp .Ldn916
.Ldn916:
    pop r12; pop rbp; pop rbx; ret
dn_late_index:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3
    jne .Ldn924; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn924; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rbx,rax
.Ldn924:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; sete al; movzx eax,al; test rax,rax
    jnz .Ldn925; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; sete al; movzx eax,al
    test rax,rax; jz .Ldn926; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi
    call dn_inside; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax
    sar rax,cl; and rax,1; test rax,rax; jnz .Ldn927; mov eax,1; jmp .Ldn928
.Ldn927:
    xor eax,eax
.Ldn928:
.Ldn926:
.Ldn925:
    jmp .Ldn923
.Ldn923:
    pop rbp; pop rbx; ret
dn_changes_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov qword ptr [da_nx+rbx*8],0; mov rdi,rbx; call dn_changes; mov r12,rax; mov rax,rbp; cmp rbx,65536
    jae dense_bounds; mov [da_nx+rbx*8],rax; mov rax,r12; jmp .Ldn929
.Ldn929:
    pop r12; pop rbp; pop rbx; ret
dn_listed:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov rbx,rdi; jmp .Ldn932
.Ldn931:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rbp,rax; cmp r13,32; jne .Ldn934; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov r12,rax; mov rdi,r12; call dn_rng; mov rdi,rbx; call dn_note; mov rdi,r12
    call dn_lineage; cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nsy+rbx*8]
    push rax; pop rcx; pop rdx; pop rsi; mov rdi,rbp; call dn_assign; mov rdi,rbp; call dn_inherit
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,4; jne .Ldn935; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn935; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,qword ptr [dv_lenslot]; jne .Ldn935; cmp r12,65536
    jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn935; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,rbp; je .Ldn935; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax
    pop rdi; mov rsi,rbp; xor edx,edx; mov ecx,131071; call dn_fact
.Ldn935:
    jmp .Ldn936
.Ldn934:
    cmp r13,33; jne .Ldn937; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r12,rax; mov rdi,r12
    call dn_rng; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; xor eax,eax; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,128; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi
    call dn_least; push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nlo+r12*8]; push rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nhi+r12*8]; push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nsy+r12*8]
    push rax; pop r10; pop r9; pop r8; pop rcx; pop rdx; pop rsi; pop rdi; call dn_arith; mov rdi,rbx
    call dn_note; xor eax,eax; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]
    cmp rbx,65536; jae dense_bounds; mov [da_nc+rbx*8],rax; mov eax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; cmp rbx,65536; jae dense_bounds; mov [da_nd+rbx*8],rax; mov rdi,rbp
    mov rsi,qword ptr [dv_rl]; mov rdx,qword ptr [dv_rh]; mov rcx,qword ptr [dv_rs]; call dn_assign
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,3; jne .Ldn938; cmp r12,65536
    jae dense_bounds; mov rax,[da_nlo+r12*8]; push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nhi+r12*8]
    push rax; pop rdx; pop rsi; mov rdi,rbp; call dn_moved; jmp .Ldn939
.Ldn938:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,4; jne .Ldn940; cmp r12,65536
    jae dense_bounds; mov rax,[da_nhi+r12*8]; mov rcx,rax; xor eax,eax; sub rax,rcx; push rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nlo+r12*8]; mov rcx,rax; xor eax,eax; sub rax,rcx; push rax; pop rdx; pop rsi
    mov rdi,rbp; call dn_moved; jmp .Ldn941
.Ldn940:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,46; je .Ldn943; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,47; jne .Ldn942
.Ldn943:
    mov rdi,r12; call dn_lineage; mov rdi,rbp; call dn_blend; jmp .Ldn944
.Ldn942:
    mov rdi,rbp; mov rsi,qword ptr [dv_rl]; mov rdx,qword ptr [dv_rh]; call dn_reset
.Ldn944:
.Ldn941:
.Ldn939:
    jmp .Ldn945
.Ldn937:
    cmp r13,34; jne .Ldn946; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_cond; mov r14,rax; xor edi,edi; mov rsi,r14; call dn_join; call dn_pop; xor eax,eax; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [dv_rl],rax; mov eax,64
    add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi
    mov esi,1; call dn_addhigh; mov qword ptr [dv_rh],rax; mov eax,128; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; mov eax,64; add rax,rbp; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rsi; pop rdi; call dn_least; push rax; pop rdi
    mov esi,1; call dn_addhigh; mov qword ptr [dv_rs],rax; mov rdi,rbx; call dn_note; mov rdi,rbp
    mov rsi,qword ptr [dv_rl]; mov rdx,qword ptr [dv_rh]; mov rcx,qword ptr [dv_rs]; call dn_assign; mov rdi,rbp
    xor esi,esi; mov edx,1; call dn_moved; jmp .Ldn947
.Ldn946:
    cmp r13,35; jne .Ldn948; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r15,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; mov r12,rax; mov rdi,rbx; call dn_late_index; test rax,rax
    jz .Ldn949; mov rdi,r12; call dn_rng; mov rdi,r15; call dn_rng; jmp .Ldn950
.Ldn949:
    mov rdi,r15; call dn_rng; mov rdi,r12; call dn_rng
.Ldn950:
    mov rdi,r15; mov rsi,qword ptr [dv_tbsize]; call dn_bounds; xor eax,eax; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [rsp+0],rax; mov eax,64; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; mov qword ptr [rsp+8],rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jz .Ldn951; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nlo+r12*8]
    push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nhi+r12*8]; push rax; pop r9; pop r8; pop rdi
    mov rsi,qword ptr [rsp+0]; mov rdx,qword ptr [rsp+8]; movabs rcx,4611686018427387904
    movabs r10,4611686018427387904; call dn_arith; jmp .Ldn952
.Ldn951:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nlo+r12*8]; mov qword ptr [dv_rl],rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nhi+r12*8]; mov qword ptr [dv_rh],rax
.Ldn952:
    movabs rax,4611686018427387904; mov qword ptr [dv_rs],rax; mov rdi,rbx; call dn_note; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,3; jne .Ldn953; cmp r12,65536; jae dense_bounds
    mov rax,[da_nlo+r12*8]; push rax; pop rdi; xor esi,esi; call dn_least; push rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nhi+r12*8]; push rax; pop rdi; xor esi,esi; call dn_most; push rax; pop rdx
    pop rsi; mov rdi,rbp; call dn_moved; jmp .Ldn954
.Ldn953:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jz .Ldn955; mov rdi,qword ptr [dv_rl]
    movabs rsi,-4611686018427387904; call dn_most; mov qword ptr [dv_rl],rax; mov eax,320; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi
    mov rsi,qword ptr [dv_rl]; call dn_least; push rax; mov eax,320; add rax,rbp; mov rcx,rax; pop rax
    cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,384; add rax,rbp; mov rcx,rax
    cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_rh]
    call dn_most; push rax; mov eax,384; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov eax,192; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_least; push rax; mov eax,192; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,256; add rax,rbp
    mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax; pop rdi; xor esi,esi
    call dn_most; push rax; mov eax,256; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; jmp .Ldn956
.Ldn955:
    mov rdi,r12; call dn_lineage; mov rdi,rbp; call dn_blend
.Ldn956:
.Ldn954:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; pop rsi; mov rdi,qword ptr [rsp+0]
    call dn_least; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax; pop rsi
    mov rdi,qword ptr [rsp+16]; call dn_most; push rax; pop rdx; pop rsi; mov rdi,rbp
    movabs rcx,4611686018427387904; call dn_assign; jmp .Ldn957
.Ldn948:
    cmp r13,36; jne .Ldn958; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_rng; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_rng
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; cmp rbp,64; jae dense_bounds
    mov rax,[da_gsize+rbp*8]; push rax; pop rsi; pop rdi; call dn_bounds; jmp .Ldn959
.Ldn958:
    cmp r13,37; jne .Ldn960; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_dry; test rax,rax; jz .Ldn961; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax
    pop rdi; call dn_dry_list; test rax,rax; jz .Ldn961; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    push rax; pop rdi; call dn_dry_list
.Ldn961:
    cmp rbx,65536; jae dense_bounds; mov [da_nv+rbx*8],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_cond; mov r14,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_listed; mov rdi,r14; call dn_swap; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_listed; xor edi,edi; mov rsi,r14
    call dn_join; call dn_pop; jmp .Ldn962
.Ldn960:
    cmp r13,38; je .Ldn964; cmp r13,39; jne .Ldn963
.Ldn964:
    mov rdi,rbx; call dn_around; jmp .Ldn965
.Ldn963:
    cmp r13,40; jne .Ldn966; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_rng; mov rax,[da_st+4224]; test rax,rax; jnz .Ldn967; mov rcx,qword ptr [dv_cur]; cmp rcx,1024
    jae dense_bounds; mov rax,[da_prl+rcx*8]; push rax; pop rdi; mov rsi,qword ptr [dv_rl]; call dn_least
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_prl+rcx*8],rax
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_prh+rcx*8]; push rax; pop rdi
    mov rsi,qword ptr [dv_rh]; call dn_most; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov [da_prh+rcx*8],rax
.Ldn967:
    mov qword ptr [da_st+4224],1; jmp .Ldn968
.Ldn966:
    cmp r13,41; jne .Ldn969; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_cond; mov r14,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jnz .Ldn970
    mov rdi,r14; call dn_swap
.Ldn970:
    mov rdi,qword ptr [dv_qframe]; mov rsi,r14; call dn_join; call dn_pop; jmp .Ldn971
.Ldn969:
    cmp r13,42; jne .Ldn972; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_rng; jmp .Ldn973
.Ldn972:
    cmp r13,48; jne .Ldn974; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_cond; call dn_pop; jmp .Ldn975
.Ldn974:
    cmp r13,43; jne .Ldn976; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_rng; mov rax,rbp; add rax,1; push rax; pop rdi; xor esi,esi; mov edx,131071
    movabs rcx,4611686018427387904; call dn_assign; mov rax,rbp; add rax,1; push rax; pop rdi; xor esi,esi
    mov edx,131071; call dn_reset; jmp .Ldn977
.Ldn976:
    mov edi,offset dn_text_m56; jmp dense_stop
.Ldn977:
.Ldn975:
.Ldn973:
.Ldn971:
.Ldn968:
.Ldn965:
.Ldn962:
.Ldn959:
.Ldn957:
.Ldn947:
.Ldn945:
.Ldn936:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn932:
    mov rax,rbx; test rax,rax; jnz .Ldn931
.Ldn933:
.Ldn930:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_ranges:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; mov rax,r12
    mov qword ptr [dv_cur],rax; cmp r12,1024; jae dense_bounds; mov rax,[da_pvars+r12*8]
    mov qword ptr [dv_nvars],rax; mov qword ptr [dv_fr],1; movabs rax,4611686018427387904; cmp r12,1024
    jae dense_bounds; mov [da_prl+r12*8],rax; movabs rax,-4611686018427387904; cmp r12,1024; jae dense_bounds
    mov [da_prh+r12*8],rax; mov qword ptr [dv_lenslot],-1; xor ebx,ebx; jmp .Ldn980
.Ldn979:
    cmp r12,1024; jae dense_bounds; mov rax,[da_pargs+r12*8]; cmp rax,rbx; setg al; movzx eax,al; mov r13,rax
    mov rax,r13; test rax,rax; jz .Ldn982; movabs rax,-4611686018427387904; jmp .Ldn983
.Ldn982:
    xor eax,eax
.Ldn983:
    push rax; xor eax,eax; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,r13; test rax,rax; jz .Ldn984; movabs rax,4611686018427387904; jmp .Ldn985
.Ldn984:
    xor eax,eax
.Ldn985:
    push rax; mov eax,64; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,r13; test rax,rax; jz .Ldn986; movabs rax,4611686018427387904; jmp .Ldn987
.Ldn986:
    xor eax,eax
.Ldn987:
    push rax; mov eax,128; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; mov rax,r13; test rax,rax; jz .Ldn988; mov rax,rbx; test rax,rax; jz .Ldn988
    mov rax,r12; imul rax,64; add rax,rbx; sub rax,1; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,2; jne .Ldn988; xor eax,eax; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov qword ptr [da_st+rcx*8],0; mov eax,64; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov qword ptr [da_st+rcx*8],131071; cmp qword ptr [dv_lenslot],0; jl .Ldn989
    movabs rax,4611686018427387904; jmp .Ldn990
.Ldn989:
    xor eax,eax
.Ldn990:
    push rax; mov eax,128; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds
    mov [da_st+rcx*8],rax; cmp qword ptr [dv_lenslot],0; jge .Ldn991; mov rax,rbx; jmp .Ldn992
.Ldn991:
    mov rax,qword ptr [dv_lenslot]
.Ldn992:
    mov qword ptr [dv_lenslot],rax
.Ldn988:
    xor eax,eax; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov rax,[da_st+rcx*8]; push rax
    mov rax,r12; imul rax,64; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds
    mov [da_vl+rcx*8],rax; mov eax,64; add rax,rbx; mov rcx,rax; cmp rcx,105800; jae dense_bounds
    mov rax,[da_st+rcx*8]; push rax; mov rax,r12; imul rax,64; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,65536
    jae dense_bounds; mov [da_vh+rcx*8],rax; mov eax,192; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov qword ptr [da_st+rcx*8],0; mov eax,256; add rax,rbx; mov rcx,rax; cmp rcx,105800
    jae dense_bounds; mov qword ptr [da_st+rcx*8],0; movabs rax,4611686018427387904; push rax; mov eax,320
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax
    movabs rax,-4611686018427387904; push rax; mov eax,384; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; mov eax,1; mov rcx,rbx; shl rax,cl; push rax; mov eax,448
    add rax,rbx; mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; cmp rbx,64
    jae dense_bounds; mov qword ptr [da_since+rbx*8],0; add rbx,1
.Ldn980:
    cmp rbx,qword ptr [dv_nvars]; jl .Ldn979
.Ldn981:
    xor ebp,ebp; jmp .Ldn994
.Ldn993:
    mov eax,512; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],-1
    mov eax,516; add rax,rbp; mov rcx,rax; cmp rcx,105800; jae dense_bounds; mov qword ptr [da_st+rcx*8],-1
    movabs rax,4611686018427387904; push rax; mov eax,520; add rax,rbp; mov rcx,rax; pop rax; cmp rcx,105800
    jae dense_bounds; mov [da_st+rcx*8],rax; movabs rax,4611686018427387904; push rax; mov eax,524; add rax,rbp
    mov rcx,rax; pop rax; cmp rcx,105800; jae dense_bounds; mov [da_st+rcx*8],rax; add rbp,1
.Ldn994:
    cmp rbp,4; jl .Ldn993
.Ldn995:
    mov qword ptr [da_st+4224],0; cmp r12,1024; jae dense_bounds; mov rax,[da_pbody+r12*8]; push rax; pop rdi
    call dn_listed; cmp r12,1024; jae dense_bounds; mov rax,[da_prl+r12*8]; push rax; cmp r12,1024
    jae dense_bounds; mov rax,[da_prh+r12*8]; mov rcx,rax; pop rax; cmp rax,rcx; jle .Ldn996; cmp r12,1024
    jae dense_bounds; mov qword ptr [da_prl+r12*8],0; cmp r12,1024; jae dense_bounds
    mov qword ptr [da_prh+r12*8],0
.Ldn996:
.Ldn978:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_wide:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; cmp rax,-2147483648; setl al; movzx eax,al; test rax,rax; jnz .Ldn998; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nhi+rbx*8]; cmp rax,2147483647; setg al; movzx eax,al
.Ldn998:
    jmp .Ldn997
.Ldn997:
    pop rbx; ret
dn_noov:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; movabs rcx,-4611686018427387904; cmp rax,rcx; setg al; movzx eax,al; test rax,rax
    jz .Ldn1000; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; movabs rcx,4611686018427387904
    cmp rax,rcx; setl al; movzx eax,al
.Ldn1000:
    jmp .Ldn999
.Ldn999:
    pop rbx; ret
dn_cls:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_cur]; imul rax,64
    add rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_vl+rbx*8]; test rax,rax; jl .Ldn1002
    cmp rbx,65536; jae dense_bounds; mov rax,[da_vh+rbx*8]; cmp rax,2147483647; jg .Ldn1002; xor eax,eax
    jmp .Ldn1001
.Ldn1002:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_vl+rbx*8]; cmp rax,-2147483648; jl .Ldn1003; cmp rbx,65536
    jae dense_bounds; mov rax,[da_vh+rbx*8]; cmp rax,2147483647; jg .Ldn1003; mov eax,1; jmp .Ldn1004
.Ldn1003:
    mov eax,2
.Ldn1004:
    jmp .Ldn1001
.Ldn1001:
    pop rbx; ret
dn_leaf:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,2; sete al; movzx eax,al; test rax,rax; jnz .Ldn1006; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; sete al; movzx eax,al; test rax,rax; jnz .Ldn1006
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,23; sete al; movzx eax,al
.Ldn1006:
    jmp .Ldn1005
.Ldn1005:
    pop rbx; ret
dn_lv:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1008; cmp rbx,65536; jae dense_bounds; mov rax,[da_ty+rbx*8]
    cmp rax,2; jne .Ldn1009; mov eax,3; jmp .Ldn1010
.Ldn1009:
    mov eax,1
.Ldn1010:
    push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; shl rax,cl
    jmp .Ldn1007
.Ldn1008:
    xor eax,eax; jmp .Ldn1007
.Ldn1007:
    pop rbx; ret
dn_linear:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r13,rax; cmp r13,1; jne .Ldn1012; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; imul rax,rbp; add qword ptr [dv_ldisp],rax
    mov rdi,qword ptr [dv_ldisp]; call dn_small; jmp .Ldn1011
.Ldn1012:
    cmp r13,3; jne .Ldn1013; mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn1013; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_linear; test rax,rax
    jz .Ldn1014; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp
    call dn_linear
.Ldn1014:
    jmp .Ldn1011
.Ldn1013:
    cmp r13,5; jne .Ldn1015; mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn1015; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,1; jne .Ldn1015; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; test rax,rax; jle .Ldn1015; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; imul rax,rbp
    mov r12,rax; cmp r12,2; je .Ldn1017; cmp r12,4; je .Ldn1017; cmp r12,8; jne .Ldn1016
.Ldn1017:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_linear
    jmp .Ldn1011
.Ldn1016:
.Ldn1015:
    cmp rbp,1; jne .Ldn1018; mov rax,qword ptr [dv_lbase]; test rax,rax; jnz .Ldn1018; mov rax,rbx
    mov qword ptr [dv_lbase],rax; mov eax,1; jmp .Ldn1011
.Ldn1018:
    mov rax,qword ptr [dv_lindex]; test rax,rax; jz .Ldn1019; xor eax,eax; jmp .Ldn1011
.Ldn1019:
    mov rax,rbx; mov qword ptr [dv_lindex],rax; cmp rbp,1; jne .Ldn1020; xor eax,eax; jmp .Ldn1021
.Ldn1020:
    cmp rbp,2; jne .Ldn1022; mov eax,1; jmp .Ldn1023
.Ldn1022:
    cmp rbp,4; jne .Ldn1024; mov eax,2; jmp .Ldn1025
.Ldn1024:
    mov eax,3
.Ldn1025:
.Ldn1023:
.Ldn1021:
    mov qword ptr [dv_lscale],rax; mov eax,1; jmp .Ldn1011
.Ldn1011:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_lea:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov qword ptr [dv_lbase],0
    mov qword ptr [dv_lindex],0; mov qword ptr [dv_lscale],0; mov qword ptr [dv_ldisp],0; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn1028; mov rdi,rbx; call dn_noov; test rax,rax
    jz .Ldn1028; mov rdi,rbx; mov esi,1; call dn_linear; test rax,rax; jnz .Ldn1027
.Ldn1028:
    xor eax,eax; jmp .Ldn1026
.Ldn1027:
    mov rax,qword ptr [dv_lbase]; test rax,rax; jnz .Ldn1029; cmp qword ptr [dv_lscale],1; jne .Ldn1029
    mov rcx,qword ptr [dv_lindex]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2
    jne .Ldn1029; mov rax,qword ptr [dv_lindex]; mov qword ptr [dv_lbase],rax; mov qword ptr [dv_lscale],0
.Ldn1029:
    mov rax,qword ptr [dv_lbase]; jmp .Ldn1026
.Ldn1026:
    pop rbx; ret
dn_lea2:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov qword ptr [dv_lbase],1
    mov qword ptr [dv_lindex],0; mov qword ptr [dv_lscale],0; mov qword ptr [dv_ldisp],0; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,3; sete al; movzx eax,al; test rax,rax; jz .Ldn1031
    mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn1031; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; call dn_leaf; test rax,rax; jnz .Ldn1032; mov eax,1; jmp .Ldn1033
.Ldn1032:
    xor eax,eax
.Ldn1033:
    test rax,rax; jz .Ldn1031; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    mov esi,1; call dn_linear; test rax,rax; jz .Ldn1031; mov rax,qword ptr [dv_lindex]; test rax,rax
    jz .Ldn1031; mov rax,qword ptr [dv_lscale]; test rax,rax; jnz .Ldn1034; mov rax,qword ptr [dv_ldisp]
.Ldn1034:
.Ldn1031:
    jmp .Ldn1030
.Ldn1030:
    pop rbx; ret
dn_split:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbx
    mov qword ptr [dv_gterm],rax; mov qword ptr [dv_gdisp],0; mov rax,rbp; test rax,rax; jnz .Ldn1036
    jmp .Ldn1035
.Ldn1036:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn1037; mov qword ptr [dv_gterm],0
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov qword ptr [dv_gdisp],rax; jmp .Ldn1038
.Ldn1037:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn1039; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,1; jne .Ldn1039; mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn1039; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nlo+rcx*8]; test rax,rax; jl .Ldn1039; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_small
    test rax,rax; jz .Ldn1039; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov qword ptr [dv_gterm],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov qword ptr [dv_gdisp],rax
.Ldn1039:
.Ldn1038:
.Ldn1035:
    pop rbp; pop rbx; ret
dn_sure:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    mov r12,rax; cmp r12,15; jne .Ldn1041; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax
    setge al; movzx eax,al; test rax,rax; jz .Ldn1042; cmp rbp,65536; jae dense_bounds; mov rax,[da_nsy+rbp*8]
    cmp rax,-1; setle al; movzx eax,al; test rax,rax; jz .Ldn1042; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; add rax,1; cmp rax,qword ptr [dv_lenslot]; sete al; movzx eax,al
.Ldn1042:
    jmp .Ldn1040
.Ldn1041:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setge al; movzx eax,al; test rax,rax
    jz .Ldn1043; cmp rbp,65536; jae dense_bounds; mov rax,[da_nhi+rbp*8]; push rax; cmp r12,16; je .Ldn1046
    cmp r12,35; jne .Ldn1044
.Ldn1046:
    mov rax,qword ptr [dv_tbsize]; jmp .Ldn1045
.Ldn1044:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,64; jae dense_bounds
    mov rax,[da_gsize+rcx*8]
.Ldn1045:
    mov rcx,rax; pop rax; cmp rax,rcx; setl al; movzx eax,al
.Ldn1043:
    jmp .Ldn1040
.Ldn1040:
    pop r12; pop rbp; pop rbx; ret
dn_plan:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov qword ptr [rsp+8],rdi; mov r14,rsi; mov qword ptr [rsp+16],rdx; mov r15,rcx; mov qword ptr [rsp+0],r8
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,1; jne .Ldn1048; cmp r15,65536
    jae dense_bounds; mov rax,[da_nv+r15*8]; cmp rax,1; jle .Ldn1048; cmp r15,65536; jae dense_bounds
    mov rax,[da_nv+r15*8]; mov rbp,rax; test r14,r14; jl .Ldn1049; mov rax,rbp; sub rax,1; and rax,rbp
    test rax,rax; jnz .Ldn1049; cmp qword ptr [rsp+8],7; jne .Ldn1050; mov eax,1; jmp .Ldn1051
.Ldn1050:
    mov eax,2
.Ldn1051:
    jmp .Ldn1047
.Ldn1049:
    cmp qword ptr [rsp+8],7; jne .Ldn1052; test r14,r14; jl .Ldn1052; mov eax,2; imul rax,rbp
    cmp rax,qword ptr [rsp+16]; jle .Ldn1052; cmp rbp,1073741824; jge .Ldn1052; mov eax,6; jmp .Ldn1047
.Ldn1052:
    xor eax,eax; sub rax,r14; push rax; pop rsi; mov rdi,qword ptr [rsp+16]; call dn_most; mov r13,rax
    mov eax,2147483648; cmp rax,rbp; jle .Ldn1053; movabs rax,4611686018427387904; mov rcx,rbp; cqo; idiv rcx
    shr rax,1; cmp rax,r13; jle .Ldn1053; mov ebx,1; jmp .Ldn1055
.Ldn1054:
    mov eax,1; mov rcx,rbx; shl rax,cl; mov rcx,rbp; cqo; idiv rcx; add rax,1; mov r12,rax; mov rax,r12
    imul rax,rbp; push rax; mov eax,1; mov rcx,rbx; shl rax,cl; mov rcx,rax; pop rax; sub rax,rcx; imul rax,r13
    push rax; mov eax,1; mov rcx,rbx; shl rax,cl; mov rcx,rax; pop rax; cmp rax,rcx; jge .Ldn1057; mov eax,1
    mov rcx,rbx; shl rax,cl; cmp rax,rbp; jle .Ldn1057; mov rdi,r12; mov rsi,r13; call dn_satmul
    movabs rcx,4611686018427387904; cmp rax,rcx; jge .Ldn1058; mov rax,r12; mov qword ptr [dv_mmul],rax
    mov rax,rbx; mov qword ptr [dv_mshift],rax; mov eax,3; jmp .Ldn1047
.Ldn1058:
    jmp .Ldn1056
.Ldn1057:
    add rbx,1
.Ldn1055:
    cmp rbx,62; jl .Ldn1054
.Ldn1056:
.Ldn1053:
    mov eax,2147483648; cmp rax,rbp; jle .Ldn1059; test r14,r14; jge .Ldn1059; mov rax,rbp; sub rax,1
    and rax,rbp; test rax,rax; jnz .Ldn1059; mov eax,7; jmp .Ldn1047
.Ldn1059:
    mov eax,2147483648; cmp rax,rbp; jle .Ldn1060; mov rdi,rbp; call dn_high; test r14,r14; jl .Ldn1061
    mov eax,4; jmp .Ldn1062
.Ldn1061:
    mov eax,8
.Ldn1062:
    jmp .Ldn1047
.Ldn1060:
.Ldn1048:
    cmp qword ptr [rsp+8],7; jne .Ldn1063; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn1063
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,3; jne .Ldn1063
    test r14,r14; jl .Ldn1063; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nsy+rcx*8]; cmp rax,-1; jg .Ldn1063
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nsy+rcx*8]; cmp rax,-1; jg .Ldn1063; cmp r15,65536
    jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; jne .Ldn1063; cmp r15,65536; jae dense_bounds
    mov rax,[da_na+r15*8]; cmp rax,qword ptr [dv_lenslot]; jne .Ldn1063; mov eax,6; jmp .Ldn1047
.Ldn1063:
    mov eax,5; jmp .Ldn1047
.Ldn1047:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_high:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r12,rdi
    xor ebx,ebx; jmp .Ldn1066
.Ldn1065:
    add rbx,1
.Ldn1066:
    mov eax,2; mov rcx,rbx; shl rax,cl; cmp rax,r12; jl .Ldn1065
.Ldn1067:
    xor ebp,ebp; mov r13d,1; xor r14d,r14d; jmp .Ldn1069
.Ldn1068:
    mov rax,rbp; shl rax,1; mov rbp,rax; mov rax,r13; imul rax,2; mov r13,rax; cmp r13,r12; jl .Ldn1071
    add rbp,1; sub r13,r12
.Ldn1071:
    add r14,1
.Ldn1069:
    mov eax,64; add rax,rbx; cmp rax,r14; jg .Ldn1068
.Ldn1070:
    mov rax,rbp; add rax,1; mov qword ptr [dv_mmul],rax; mov rax,rbx; mov qword ptr [dv_mshift],rax
.Ldn1064:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_mention:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1073; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rbp,rax; cmp rbp,64; jae dense_bounds; mov rax,[da_wt+rbp*8]; push rax; mov rdi,qword ptr [dv_depth]
    mov esi,6; call dn_least; imul rax,3; mov rcx,rax; mov eax,1; shl rax,cl; mov rcx,rax; pop rax; add rax,rcx
    cmp rbp,64; jae dense_bounds; mov [da_wt+rbp*8],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_ty+rbx*8]
    cmp rax,2; jne .Ldn1074; mov rax,rbp; add rax,1; mov rcx,rax; cmp rcx,64; jae dense_bounds
    mov rax,[da_wt+rcx*8]; push rax; mov rdi,qword ptr [dv_depth]; mov esi,6; call dn_least; imul rax,3
    mov rcx,rax; mov eax,1; shl rax,cl; mov rcx,rax; pop rax; add rax,rcx; push rax; mov rax,rbp; add rax,1
    mov rcx,rax; pop rax; cmp rcx,64; jae dense_bounds; mov [da_wt+rcx*8],rax
.Ldn1074:
.Ldn1073:
.Ldn1072:
    pop rbp; pop rbx; ret
dn_like:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    cmp qword ptr [dv_npv],4096; jge .Ldn1076; mov rax,rbx; mov rcx,qword ptr [dv_npv]; cmp rcx,4096
    jae dense_bounds; mov [da_pva+rcx*8],rax; mov rax,rbp; mov rcx,qword ptr [dv_npv]; cmp rcx,4096
    jae dense_bounds; mov [da_pvb+rcx*8],rax; mov rdi,qword ptr [dv_depth]; mov esi,6; call dn_least; imul rax,3
    mov rcx,rax; mov rax,r12; shl rax,cl; mov rcx,qword ptr [dv_npv]; cmp rcx,4096; jae dense_bounds
    mov [da_pvw+rcx*8],rax; add qword ptr [dv_npv],1
.Ldn1076:
.Ldn1075:
    pop r12; pop rbp; pop rbx; ret
dn_define:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r12,rdi
    mov r14,rsi; mov r13,rdx; mov eax,1; mov rcx,r12; shl rax,cl; not rax; and rax,r14; mov rbp,rax
    test r13,r13; jl .Ldn1078; mov eax,1; mov rcx,r13; shl rax,cl; not rax; and rbp,rax
.Ldn1078:
    mov rax,rbp; cmp r12,64; jae dense_bounds; or [da_ig+r12*8],rax; xor ebx,ebx; jmp .Ldn1080
.Ldn1079:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1082; mov eax,1; mov rcx,r12
    shl rax,cl; cmp rbx,64; jae dense_bounds; or [da_ig+rbx*8],rax
.Ldn1082:
    add rbx,1
.Ldn1080:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; test rax,rax; jnz .Ldn1079
.Ldn1081:
.Ldn1077:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_bar:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; xor ebx,ebx
    jmp .Ldn1085
.Ldn1084:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1087; mov rax,r12; cmp rbx,64
    jae dense_bounds; or [da_noreg+rbx*8],rax
.Ldn1087:
    add rbx,1
.Ldn1085:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; test rax,rax; jnz .Ldn1084
.Ldn1086:
.Ldn1083:
    pop r12; pop rbp; pop rbx; ret
dn_two:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r13,rdx; mov r12,r13; mov rax,rbx; test rax,rax; jz .Ldn1089; mov rdi,rbx; call dn_leaf; test rax,rax
    jz .Ldn1089; mov rdi,rbx; call dn_lv; or rax,r12; mov r12,rax; mov rdi,rbx; call dn_mention
.Ldn1089:
    mov rax,rbp; test rax,rax; jz .Ldn1090; mov rdi,rbp; call dn_leaf; test rax,rax; jz .Ldn1090; mov rdi,rbp
    call dn_lv; or rax,r12; mov r12,rax; mov rdi,rbp; call dn_mention
.Ldn1090:
    mov rax,rbx; test rax,rax; jz .Ldn1091; mov rdi,rbx; call dn_leaf; test rax,rax; jz .Ldn1091; mov rax,r12
    cmp rbx,65536; jae dense_bounds; mov [da_aft+rbx*8],rax
.Ldn1091:
    mov rax,rbp; test rax,rax; jz .Ldn1092; mov rdi,rbp; call dn_leaf; test rax,rax; jz .Ldn1092; mov rax,r12
    cmp rbp,65536; jae dense_bounds; mov [da_aft+rbp*8],rax
.Ldn1092:
    mov rax,rbp; test rax,rax; jz .Ldn1093; mov rdi,rbp; call dn_leaf; test rax,rax; jnz .Ldn1093; mov rdi,rbp
    mov rsi,r12; call dn_lx; mov r12,rax
.Ldn1093:
    mov rax,rbx; test rax,rax; jz .Ldn1094; mov rdi,rbx; call dn_leaf; test rax,rax; jnz .Ldn1094; mov rdi,rbx
    mov rsi,r12; call dn_lx; mov r12,rax
.Ldn1094:
    mov rax,r12; jmp .Ldn1088
.Ldn1088:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_spoils:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,4; sete al; movzx eax,al; test rax,rax
    jnz .Ldn1096; cmp rbx,8; sete al; movzx eax,al; test rax,rax; jnz .Ldn1096; cmp rbx,5; sete al; movzx eax,al
.Ldn1096:
    jmp .Ldn1095
.Ldn1095:
    pop rbx; ret
dn_divides:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov r12,rdi; mov r14,rsi; mov r15,rdx; mov rbp,rcx; mov r13,r8; mov qword ptr [rsp+0],r9; mov rdi,r12
    mov rsi,r14; mov rdx,r15; mov rcx,r13; mov r8,rbp; call dn_plan; mov rbx,rax; mov rdi,rbx; call dn_spoils
    test rax,rax; jz .Ldn1098; mov rdi,qword ptr [rsp+0]; mov esi,5; call dn_bar
.Ldn1098:
    cmp rbx,5; jne .Ldn1099; mov rdi,r13; call dn_lv; push rax; pop rdi; mov esi,5; call dn_bar
.Ldn1099:
    cmp rbx,4; jne .Ldn1102; cmp r12,7; je .Ldn1101
.Ldn1102:
    cmp rbx,8; jne .Ldn1100
.Ldn1101:
    mov rax,rbp; test rax,rax; jz .Ldn1100; mov rdi,rbp; call dn_lv; push rax; pop rdi; mov esi,5; call dn_bar
.Ldn1100:
.Ldn1097:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_args:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; mov r13,rsi
    mov rbp,r13; mov rbx,r12; jmp .Ldn1105
.Ldn1104:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_leaf; test rax,rax
    jz .Ldn1107; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_lv
    or rax,rbp; mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_mention
.Ldn1107:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1105:
    mov rax,rbx; test rax,rax; jnz .Ldn1104
.Ldn1106:
    mov rdi,r12; mov rsi,rbp; call dn_args2; jmp .Ldn1103
.Ldn1103:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_args2:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r13,rsi
    mov rax,rbx; test rax,rax; jnz .Ldn1109; mov rax,r13; jmp .Ldn1108
.Ldn1109:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nx+rbx*8]; push rax; pop rdi; mov rsi,r13; call dn_args2; mov r12,rax; mov rdi,rbp; call dn_leaf
    test rax,rax; jz .Ldn1110; mov rax,r12; cmp rbp,65536; jae dense_bounds; mov [da_aft+rbp*8],rax; mov rax,r12
    jmp .Ldn1108
.Ldn1110:
    mov rdi,rbp; mov rsi,r12; call dn_lx; jmp .Ldn1108
.Ldn1108:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_uniform:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov r15,rdi; cmp r15,65536; jae dense_bounds; mov rax,[da_nb+r15*8]; mov r12,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; mov r14,rax; jmp .Ldn1113
.Ldn1112:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov r13,rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_nk+r13*8]; cmp rax,20; je .Ldn1115; xor eax,eax; jmp .Ldn1111
.Ldn1115:
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov rbx,rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_na+r14*8]; mov rbp,rax; jmp .Ldn1117
.Ldn1116:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1120; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1120; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn1120; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_ty+rcx*8]
    push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_ty+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx; je .Ldn1119
.Ldn1120:
    xor eax,eax; jmp .Ldn1111
.Ldn1119:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nx+rbp*8]; mov rbp,rax
.Ldn1117:
    mov rax,rbx; test rax,rax; jz .Ldn1121; mov rax,rbp; test rax,rax; jnz .Ldn1116
.Ldn1121:
.Ldn1118:
    mov rax,rbx; test rax,rax; jnz .Ldn1123; mov rax,rbp; test rax,rax; jz .Ldn1122
.Ldn1123:
    xor eax,eax; jmp .Ldn1111
.Ldn1122:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nx+r12*8]; mov r12,rax
.Ldn1113:
    mov rax,r12; test rax,rax; jnz .Ldn1112
.Ldn1114:
    mov eax,1; jmp .Ldn1111
.Ldn1111:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_lx:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov r12,rdi; mov rbp,rsi; mov rax,rbp; cmp r12,65536; jae dense_bounds; mov [da_aft+r12*8],rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; mov r14,rax; mov rdi,r12; call dn_leaf; test rax,rax
    jz .Ldn1125; mov rdi,r12; call dn_mention; mov rdi,r12; call dn_lv; or rax,rbp; jmp .Ldn1124
.Ldn1125:
    cmp r14,3; jne .Ldn1126; mov rdi,r12; call dn_lea; test rax,rax; jz .Ldn1126; mov rax,qword ptr [dv_lbase]
    mov qword ptr [rsp+0],rax; mov rax,qword ptr [dv_lindex]; mov qword ptr [rsp+16],rax
    mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+16]; mov rdx,rbp; call dn_two; jmp .Ldn1124
.Ldn1126:
    cmp r14,6; je .Ldn1128; cmp r14,7; jne .Ldn1127
.Ldn1128:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rbx,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]; push rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop r8; pop rdx; pop rsi; mov rdi,r14
    mov rcx,rbx; mov r9,rbp; call dn_divides; mov rdi,rbx; call dn_leaf; test rax,rax; jz .Ldn1129
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1129; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nhi+rbx*8]
    push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rcx; pop rdx; pop rsi
    mov rdi,r14; mov r8,rbx; call dn_plan; cmp rax,5; jne .Ldn1129; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; imul rax,16; mov rcx,rax; cmp rcx,1024; jae dense_bounds
    add qword ptr [da_pref+rcx*8],2
.Ldn1129:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rsi; mov rdi,rbx; mov rdx,rbp
    call dn_two; jmp .Ldn1124
.Ldn1127:
    cmp r14,3; je .Ldn1131; cmp r14,4; je .Ldn1131; cmp r14,5; je .Ldn1131; cmp r14,10; jne .Ldn1130
.Ldn1131:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; push rax; pop rsi; pop rdi; mov rdx,rbp; call dn_two; jmp .Ldn1124
.Ldn1130:
    cmp r14,8; je .Ldn1133; cmp r14,9; jne .Ldn1132
.Ldn1133:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; xor esi,esi; mov rdx,rbp
    call dn_two; jmp .Ldn1124
.Ldn1132:
    cmp r14,11; je .Ldn1135; cmp r14,12; jne .Ldn1134
.Ldn1135:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; mov rsi,rbp; call dn_lx
    mov r13,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; mov rax,rbp; or rax,r13
    push rax; pop rsi; pop rdi; call dn_lx; jmp .Ldn1124
.Ldn1134:
    cmp r14,13; je .Ldn1137; cmp r14,25; jne .Ldn1136
.Ldn1137:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; mov rsi,rbp; call dn_lx
    jmp .Ldn1124
.Ldn1136:
    cmp r14,14; jne .Ldn1138; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi
    mov rsi,rbp; call dn_arm; mov r13,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax
    pop rdi; mov rsi,rbp; call dn_arm; or rax,r13; mov r13,rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; push rax; pop rdi; mov rsi,r13; call dn_lx; jmp .Ldn1124
.Ldn1138:
    cmp r14,15; jne .Ldn1139; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; mov rdi,r12
    call dn_sure; push rax; pop rsi; pop rdi; call dn_split; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; mov r15,rax; mov rdi,qword ptr [dv_depth]; mov esi,6; call dn_least; imul rax,3
    mov rcx,rax; mov eax,1; shl rax,cl; mov qword ptr [rsp+0],rax; mov rax,qword ptr [rsp+0]; cmp r15,64
    jae dense_bounds; add [da_wt+r15*8],rax; mov eax,1; mov rcx,r15; shl rax,cl; mov r13,rax; mov rdi,r12
    call dn_sure; test rax,rax; jnz .Ldn1140; mov eax,2; mov rcx,r15; shl rax,cl; or r13,rax
    mov rax,qword ptr [rsp+0]; push rax; mov rax,r15; add rax,1; mov rcx,rax; pop rax; cmp rcx,64
    jae dense_bounds; add [da_wt+rcx*8],rax
.Ldn1140:
    mov rax,rbp; or rax,r13; push rax; pop rdx; mov rdi,qword ptr [dv_gterm]; xor esi,esi; call dn_two
    jmp .Ldn1124
.Ldn1139:
    cmp r14,16; je .Ldn1142; cmp r14,17; jne .Ldn1141
.Ldn1142:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; mov rdi,r12; call dn_sure; push rax
    pop rsi; pop rdi; call dn_split; mov rdi,qword ptr [dv_gterm]; xor esi,esi; mov rdx,rbp; call dn_two
    jmp .Ldn1124
.Ldn1141:
    cmp r14,18; jne .Ldn1143; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi
    call dn_lv; or rax,rbp; mov r13,rax; mov rax,r13; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds; mov [da_aft+rcx*8],rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; call dn_mention; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; mov rsi,r13; call dn_ls; jmp .Ldn1124
.Ldn1143:
    cmp r14,19; jne .Ldn1144; mov rax,qword ptr [dv_qout]; mov qword ptr [rsp+24],rax; mov rax,rbp
    mov qword ptr [dv_qout],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi
    mov rsi,rbp; call dn_ls; mov r13,rax; mov rax,qword ptr [rsp+24]; mov qword ptr [dv_qout],rax; mov rax,r13
    jmp .Ldn1124
.Ldn1144:
    cmp r14,20; jne .Ldn1145; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; mov rcx,rax; cmp rcx,1024
    jae dense_bounds; mov rax,[da_clob+rcx*8]; push rax; pop rsi; mov rdi,rbp; call dn_bar; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; mov rsi,rbp; call dn_args; jmp .Ldn1124
.Ldn1145:
    cmp r14,21; jne .Ldn1146; mov rdi,rbp; mov esi,199; call dn_bar; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; mov qword ptr [rsp+8],rax; mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1147; mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov r15,rax; mov eax,1; mov rcx,r15; shl rax,cl; or rax,rbp; mov r13,rax; cmp r15,64
    jae dense_bounds; add qword ptr [da_wt+r15*8],1; mov rax,r15; imul rax,16; add rax,7; mov rcx,rax
    cmp rcx,1024; jae dense_bounds; add qword ptr [da_pref+rcx*8],4; jmp .Ldn1148
.Ldn1147:
    mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov r15,rax; cmp r15,64; jae dense_bounds
    add qword ptr [da_wt+r15*8],1; mov rax,r15; imul rax,16; add rax,7; mov rcx,rax; cmp rcx,1024
    jae dense_bounds; add qword ptr [da_pref+rcx*8],4; mov rcx,qword ptr [rsp+8]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; mov eax,1; mov rcx,r15; shl rax,cl; or rax,rbp; push rax
    pop rsi; pop rdi; call dn_ls; mov r13,rax
.Ldn1148:
    mov rax,r13; jmp .Ldn1124
.Ldn1146:
    cmp r14,22; jne .Ldn1149; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov qword ptr [rsp+0],rax
    mov rdi,qword ptr [rsp+0]; call dn_lv; or rax,rbp; mov r13,rax; mov rdi,qword ptr [rsp+0]; call dn_leaf
    test rax,rax; jz .Ldn1150; mov rdi,qword ptr [rsp+0]; call dn_lv; push rax; pop rdi; mov esi,455
    call dn_bar
.Ldn1150:
    mov rdi,rbp; mov esi,455; call dn_bar; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax
    pop rdi; mov rsi,qword ptr [rsp+0]; mov rdx,rbp; call dn_two; jmp .Ldn1124
.Ldn1149:
    cmp r14,24; jne .Ldn1151; mov rdi,rbp; mov esi,1; call dn_bar; cmp r12,65536; jae dense_bounds
    mov rax,[da_nc+r12*8]; push rax; pop rdi; mov rsi,rbp; call dn_arm; mov r13,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nb+r12*8]; mov rbx,rax; mov rdi,r12; call dn_uniform; test rax,rax
    jz .Ldn1152; jmp .Ldn1154
.Ldn1153:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; mov rcx,rax; cmp rcx,1024; jae dense_bounds; mov rax,[da_clob+rcx*8]; push rax
    pop rsi; mov rdi,rbp; call dn_bar; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1154:
    mov rax,rbx; test rax,rax; jnz .Ldn1153
.Ldn1155:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax
    pop rdi; mov rsi,rbp; call dn_args; or rax,r13; mov r13,rax; jmp .Ldn1156
.Ldn1152:
    jmp .Ldn1158
.Ldn1157:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_arm
    or rax,r13; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1158:
    mov rax,rbx; test rax,rax; jnz .Ldn1157
.Ldn1159:
.Ldn1156:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; xor esi,esi; mov rdx,r13
    call dn_two; jmp .Ldn1124
.Ldn1151:
    cmp r14,44; jne .Ldn1160; mov rdi,rbp; mov esi,4039; call dn_bar; cmp r12,65536; jae dense_bounds
    mov rax,[da_nc+r12*8]; push rax; pop rdi; xor esi,esi; mov rdx,rbp; call dn_two; mov r13,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; xor esi,esi; mov rdx,r13; call dn_two
    mov r13,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; xor esi,esi
    mov rdx,r13; call dn_two; jmp .Ldn1124
.Ldn1160:
    mov edi,offset dn_text_m54; jmp dense_stop
.Ldn1124:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_arm:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rdi,rbx
    call dn_leaf; test rax,rax; jz .Ldn1162; mov rdi,rbx; call dn_lv; or rax,rbp; cmp rbx,65536
    jae dense_bounds; mov [da_aft+rbx*8],rax; mov rdi,rbx; call dn_mention; cmp rbx,65536; jae dense_bounds
    mov rax,[da_aft+rbx*8]; jmp .Ldn1161
.Ldn1162:
    mov rdi,rbx; mov rsi,rbp; call dn_lx; jmp .Ldn1161
.Ldn1161:
    pop rbp; pop rbx; ret
dn_ls:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbx
    test rax,rax; jnz .Ldn1164; mov rax,rbp; jmp .Ldn1163
.Ldn1164:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_ls; push rax
    pop rsi; mov rdi,rbx; call dn_lstatement; jmp .Ldn1163
.Ldn1163:
    pop rbp; pop rbx; ret
dn_lstatement:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov rbp,rdi; mov r14,rsi; mov rax,r14; cmp rbp,65536; jae dense_bounds; mov [da_aft+rbp*8],rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; mov r15,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; mov rbx,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov r12,rax
    cmp r15,32; jne .Ldn1166; mov qword ptr [rsp+0],-1; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]
    cmp rax,2; jne .Ldn1167; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov qword ptr [rsp+0],rax
    mov rdi,rbx; mov rsi,qword ptr [rsp+0]; mov edx,4; call dn_like; jmp .Ldn1168
.Ldn1167:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,21; je .Ldn1170; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,20; jne .Ldn1169
.Ldn1170:
    mov rax,rbx; imul rax,16; mov rcx,rax; cmp rcx,1024; jae dense_bounds; add qword ptr [da_pref+rcx*8],4
    jmp .Ldn1171
.Ldn1169:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,3; je .Ldn1173; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,4; je .Ldn1173; cmp r12,65536; jae dense_bounds
    mov rax,[da_nk+r12*8]; cmp rax,5; jne .Ldn1172
.Ldn1173:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1172; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rsi; mov rdi,rbx
    mov edx,1; call dn_like; jmp .Ldn1174
.Ldn1172:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,6; je .Ldn1176; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,7; jne .Ldn1175
.Ldn1176:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1175; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rsi; mov rdi,rbx
    mov edx,1; call dn_like
.Ldn1175:
.Ldn1174:
.Ldn1171:
.Ldn1168:
    mov rdi,rbx; mov rsi,r14; mov rdx,qword ptr [rsp+0]; call dn_define; cmp rbx,64; jae dense_bounds
    mov rax,[da_wt+rbx*8]; push rax; mov rdi,qword ptr [dv_depth]; mov esi,6; call dn_least; imul rax,3
    mov rcx,rax; mov eax,1; shl rax,cl; mov rcx,rax; pop rax; add rax,rcx; cmp rbx,64; jae dense_bounds
    mov [da_wt+rbx*8],rax; mov eax,1; mov rcx,rbx; shl rax,cl; not rax; and rax,r14; push rax; pop rsi
    mov rdi,r12; call dn_arm; jmp .Ldn1165
.Ldn1166:
    cmp r15,33; je .Ldn1178; cmp r15,34; jne .Ldn1177
.Ldn1178:
    mov rdi,rbx; mov rsi,r14; mov rdx,-1; call dn_define; cmp rbx,64; jae dense_bounds; mov rax,[da_wt+rbx*8]
    push rax; mov rdi,qword ptr [dv_depth]; mov esi,6; call dn_least; imul rax,3; mov rcx,rax; mov eax,2
    shl rax,cl; mov rcx,rax; pop rax; add rax,rcx; cmp rbx,64; jae dense_bounds; mov [da_wt+rbx*8],rax
    mov eax,1; mov rcx,rbx; shl rax,cl; or rax,r14; mov r13,rax; cmp r15,34; jne .Ldn1179; mov rdi,r12
    mov rsi,r13; call dn_lx; jmp .Ldn1165
.Ldn1179:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,6; je .Ldn1181; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,7; jne .Ldn1180
.Ldn1181:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]; push rax; pop rdx
    pop rsi; pop rdi; mov rcx,r12; xor r8d,r8d; call dn_plan; mov qword ptr [rsp+8],rax
    mov rdi,qword ptr [rsp+8]; call dn_spoils; test rax,rax; jz .Ldn1182; mov eax,1; mov rcx,rbx; shl rax,cl
    not rax; and rax,r13; push rax; pop rdi; mov esi,5; call dn_bar; mov rdi,r12; call dn_lv; push rax; pop rdi
    mov esi,5; call dn_bar; cmp qword ptr [rsp+8],4; jne .Ldn1185; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; cmp rax,7; je .Ldn1184
.Ldn1185:
    cmp qword ptr [rsp+8],8; jne .Ldn1183
.Ldn1184:
    cmp rbx,64; jae dense_bounds; or qword ptr [da_noreg+rbx*8],5
.Ldn1183:
.Ldn1182:
.Ldn1180:
    mov rdi,rbp; call dn_lea2; test rax,rax; jz .Ldn1186; mov rdi,qword ptr [dv_lindex]; xor esi,esi
    mov rdx,r13; call dn_two; jmp .Ldn1165
.Ldn1186:
    mov rdi,r12; mov rsi,r13; call dn_arm; jmp .Ldn1165
.Ldn1177:
    cmp r15,35; je .Ldn1188; cmp r15,36; jne .Ldn1187
.Ldn1188:
    mov rdi,rbp; call dn_sure; push rax; pop rsi; mov rdi,r12; call dn_split; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; pop rsi; mov rdi,qword ptr [dv_gterm]; mov rdx,r14; call dn_two
    jmp .Ldn1165
.Ldn1187:
    cmp r15,37; jne .Ldn1189; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    mov rsi,r14; call dn_ls; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi
    mov rsi,r14; call dn_ls; mov rcx,rax; pop rax; or rax,rcx; mov r13,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; push rax; pop rdi; mov rsi,r13; call dn_lx; jmp .Ldn1165
.Ldn1189:
    cmp r15,38; jne .Ldn1190; add qword ptr [dv_depth],1; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    push rax; pop rdi; mov rsi,r14; call dn_lx; mov r13,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    mov rsi,r13; call dn_ls; or rax,r14; push rax; pop rsi; pop rdi; call dn_lx; mov r13,rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; mov rsi,r13; call dn_ls
    sub qword ptr [dv_depth],1; mov rax,r13; jmp .Ldn1165
.Ldn1190:
    cmp r15,39; jne .Ldn1191; add qword ptr [dv_depth],1; mov eax,1; mov rcx,rbx; shl rax,cl; or rax,r14
    push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi; call dn_lv; mov rcx,rax
    pop rax; or rax,rcx; mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]; push rax; pop rdi
    mov rsi,r13; call dn_ls; or rax,r13; mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]
    push rax; pop rdi; mov rsi,r13; call dn_ls; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax
    pop rdi; call dn_mention; mov rax,r13; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]
    mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds; mov [da_aft+rcx*8],rax; mov rax,r13; cmp rbp,65536
    jae dense_bounds; mov [da_aft+rbp*8],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2
    jne .Ldn1192; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; jmp .Ldn1193
.Ldn1192:
    mov rax,-1
.Ldn1193:
    push rax; pop rdx; mov rdi,rbx; mov rsi,r13; call dn_define; mov rdi,rbx; mov rsi,r13; mov rdx,-1
    call dn_define; cmp rbx,64; jae dense_bounds; mov rax,[da_wt+rbx*8]; push rax; mov rdi,qword ptr [dv_depth]
    mov esi,6; call dn_least; imul rax,3; mov rcx,rax; mov eax,2; shl rax,cl; mov rcx,rax; pop rax; add rax,rcx
    cmp rbx,64; jae dense_bounds; mov [da_wt+rbx*8],rax; sub qword ptr [dv_depth],1; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2; jne .Ldn1194; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; push rax; pop rsi; mov rdi,rbx; mov edx,1; call dn_like
.Ldn1194:
    mov eax,1; mov rcx,rbx; shl rax,cl; not rax; and rax,r13; push rax; pop rsi; mov rdi,r12; call dn_arm
    jmp .Ldn1165
.Ldn1191:
    cmp r15,40; jne .Ldn1195; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1196
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; imul rax,16; mov rcx,rax; cmp rcx,1024
    jae dense_bounds; add qword ptr [da_pref+rcx*8],2
.Ldn1196:
    mov rdi,rbx; xor esi,esi; call dn_arm; jmp .Ldn1165
.Ldn1195:
    cmp r15,41; jne .Ldn1197; mov rax,r14; or rax,qword ptr [dv_qout]; push rax; pop rsi; mov rdi,rbx
    call dn_lx; jmp .Ldn1165
.Ldn1197:
    cmp r15,42; je .Ldn1199; cmp r15,48; jne .Ldn1198
.Ldn1199:
    mov rdi,rbx; mov rsi,r14; call dn_lx; jmp .Ldn1165
.Ldn1198:
    cmp r15,43; jne .Ldn1200; mov eax,2; mov rcx,rbx; shl rax,cl; or rax,r14; push rax; pop rsi; mov rdi,rbx
    mov rdx,-1; call dn_define; mov rax,rbx; add rax,1; push rax; mov eax,1; mov rcx,rbx; shl rax,cl; or rax,r14
    push rax; pop rsi; pop rdi; mov rdx,-1; call dn_define; mov eax,3; mov rcx,rbx; shl rax,cl; not rax
    and rax,r14; push rax; pop rdi; mov esi,195; call dn_bar; mov rax,rbx; imul rax,16; add rax,7; mov rcx,rax
    cmp rcx,1024; jae dense_bounds; add qword ptr [da_pref+rcx*8],4; mov rax,rbx; imul rax,16; add rax,16
    add rax,6; mov rcx,rax; cmp rcx,1024; jae dense_bounds; add qword ptr [da_pref+rcx*8],4; mov eax,3
    mov rcx,rbx; shl rax,cl; not rax; and rax,r14; push rax; pop rdx; mov rdi,r12; xor esi,esi; call dn_two
    jmp .Ldn1165
.Ldn1200:
    mov edi,offset dn_text_m56; jmp dense_stop
.Ldn1165:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_color:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,40
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]
    mov qword ptr [rsp+24],rax; xor r15d,r15d; mov rax,qword ptr [dv_pn]; sub rax,1; cmp rax,qword ptr [dv_cur]
    sete al; movzx eax,al; mov qword ptr [rsp+32],rax; jmp .Ldn1203
.Ldn1202:
    mov qword ptr [rsp+0],-1; xor r12d,r12d; jmp .Ldn1206
.Ldn1205:
    mov rax,r15; mov rcx,r12; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn1208; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,r12; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vty+rcx*8]; cmp rax,3
    je .Ldn1208; cmp qword ptr [rsp+0],0; jl .Ldn1209; cmp r12,64; jae dense_bounds; mov rax,[da_wt+r12*8]
    push rax; mov rcx,qword ptr [rsp+8]; cmp rcx,64; jae dense_bounds; mov rax,[da_wt+rcx*8]; mov rcx,rax
    pop rax; cmp rax,rcx; jle .Ldn1208
.Ldn1209:
    mov rax,r12; mov qword ptr [rsp+0],rax
.Ldn1208:
    add r12,1
.Ldn1206:
    cmp r12,qword ptr [rsp+24]; jl .Ldn1205
.Ldn1207:
    cmp qword ptr [rsp+0],0; jge .Ldn1210; jmp .Ldn1201
.Ldn1210:
    mov r12,qword ptr [rsp+0]; mov eax,1; mov rcx,r12; shl rax,cl; or r15,rax; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,r12; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_vreg+rcx*8],16
    cmp r12,64; jae dense_bounds; mov rax,[da_forced+r12*8]; test rax,rax; jnz .Ldn1212; cmp r12,64
    jae dense_bounds; mov rax,[da_wt+r12*8]; test rax,rax; jnz .Ldn1211
.Ldn1212:
    jmp .Ldn1203
.Ldn1211:
    cmp r12,64; jae dense_bounds; mov rax,[da_noreg+r12*8]; or rax,16; mov qword ptr [rsp+8],rax; xor ebp,ebp
    jmp .Ldn1214
.Ldn1213:
    cmp r12,64; jae dense_bounds; mov rax,[da_ig+r12*8]; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax
    jz .Ldn1216; mov rax,r15; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1216
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbp; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vreg+rcx*8]; cmp rax,16; jge .Ldn1216; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbp
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vreg+rcx*8]; mov rcx,rax; mov eax,1; shl rax,cl
    or qword ptr [rsp+8],rax
.Ldn1216:
    add rbp,1
.Ldn1214:
    cmp rbp,qword ptr [rsp+24]; jl .Ldn1213
.Ldn1215:
    mov qword ptr [rsp+16],-1; xor r13d,r13d; jmp .Ldn1218
.Ldn1217:
    mov rax,qword ptr [rsp+8]; mov rcx,r13; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn1220; mov rax,r12
    imul rax,16; add rax,r13; mov rcx,rax; cmp rcx,1024; jae dense_bounds; mov rax,[da_pref+rcx*8]; imul rax,8
    mov r14,rax; xor ebx,ebx; jmp .Ldn1222
.Ldn1221:
    mov rbp,-1; cmp rbx,4096; jae dense_bounds; mov rax,[da_pva+rbx*8]; cmp rax,r12; jne .Ldn1224; cmp rbx,4096
    jae dense_bounds; mov rax,[da_pvb+rbx*8]; mov rbp,rax; jmp .Ldn1225
.Ldn1224:
    cmp rbx,4096; jae dense_bounds; mov rax,[da_pvb+rbx*8]; cmp rax,r12; jne .Ldn1226; cmp rbx,4096
    jae dense_bounds; mov rax,[da_pva+rbx*8]; mov rbp,rax
.Ldn1226:
.Ldn1225:
    test rbp,rbp; jl .Ldn1227; mov rax,r15; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1227
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbp; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vreg+rcx*8]; cmp rax,r13; jne .Ldn1227; cmp rbx,4096; jae dense_bounds; mov rax,[da_pvw+rbx*8]
    imul rax,8; add r14,rax
.Ldn1227:
    add rbx,1
.Ldn1222:
    cmp rbx,qword ptr [dv_npv]; jl .Ldn1221
.Ldn1223:
    add r14,40; cmp r13,8; jge .Ldn1228; mov rdi,r12; call dn_cls; cmp rax,2; jge .Ldn1228; add r14,4
.Ldn1228:
    test r13,r13; jne .Ldn1229; sub r14,6
.Ldn1229:
    cmp r13,1; je .Ldn1231; cmp r13,2; jne .Ldn1230
.Ldn1231:
    sub r14,1
.Ldn1230:
    mov eax,61440; mov rcx,r13; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1232; mov rax,qword ptr [rsp+32]
    test rax,rax; jnz .Ldn1232; sub r14,30
.Ldn1232:
    cmp r14,qword ptr [rsp+16]; jle .Ldn1233; mov rax,r14; mov qword ptr [rsp+16],rax; mov rax,r13; push rax
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,r12; mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds
    mov [da_vreg+rcx*8],rax
.Ldn1233:
.Ldn1220:
    add r13,1
.Ldn1218:
    cmp r13,16; jl .Ldn1217
.Ldn1219:
.Ldn1203:
    mov eax,1; test rax,rax; jnz .Ldn1202
.Ldn1204:
.Ldn1201:
    add rsp,40; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_allocate:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov qword ptr [dv_npv],0
    mov qword ptr [dv_depth],0; xor ebx,ebx; jmp .Ldn1236
.Ldn1235:
    cmp rbx,64; jae dense_bounds; mov qword ptr [da_ig+rbx*8],0; cmp rbx,64; jae dense_bounds
    mov qword ptr [da_noreg+rbx*8],0; cmp rbx,64; jae dense_bounds; mov qword ptr [da_wt+rbx*8],0; add rbx,1
.Ldn1236:
    cmp rbx,64; jl .Ldn1235
.Ldn1237:
    xor ebx,ebx; jmp .Ldn1239
.Ldn1238:
    cmp rbx,1024; jae dense_bounds; mov qword ptr [da_pref+rbx*8],0; add rbx,1
.Ldn1239:
    cmp rbx,1024; jl .Ldn1238
.Ldn1240:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pargs+rcx*8]; mov rcx,rax; mov eax,1
    shl rax,cl; sub rax,1; mov r12,rax; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov rax,[da_pbody+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_ls; mov qword ptr [dv_entry],rax
    xor ebx,ebx; jmp .Ldn1242
.Ldn1241:
    mov rax,qword ptr [dv_entry]; or rax,r12; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1244
    mov rdi,rbx; mov rsi,qword ptr [dv_entry]; mov rdx,-1; call dn_define
.Ldn1244:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pargs+rcx*8]; cmp rax,rbx
    jle .Ldn1245; mov rax,rbx; imul rax,16; push rax; mov rdi,rbx; call dn_argreg; mov rcx,rax; pop rax
    add rax,rcx; mov rbp,rax; cmp rbp,1024; jae dense_bounds; add qword ptr [da_pref+rbp*8],3
.Ldn1245:
    add rbx,1
.Ldn1242:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn1241
.Ldn1243:
    call dn_color
.Ldn1234:
    pop r12; pop rbp; pop rbx; ret
dn_argreg:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; test rbx,rbx; jne .Ldn1247; mov eax,7
    jmp .Ldn1246
.Ldn1247:
    cmp rbx,1; jne .Ldn1248; mov eax,6; jmp .Ldn1246
.Ldn1248:
    cmp rbx,2; jne .Ldn1249; mov eax,2; jmp .Ldn1246
.Ldn1249:
    cmp rbx,3; jne .Ldn1250; mov eax,1; jmp .Ldn1246
.Ldn1250:
    cmp rbx,4; jne .Ldn1251; mov eax,8; jmp .Ldn1246
.Ldn1251:
    cmp rbx,5; jne .Ldn1252; mov eax,9; jmp .Ldn1246
.Ldn1252:
    mov edi,offset dn_text_m57; jmp dense_stop
.Ldn1246:
    pop rbx; ret
dn_plain:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,1; je .Ldn1255; cmp rbp,2; jne .Ldn1254; cmp rbx,65536
    jae dense_bounds; mov rax,[da_ty+rbx*8]; test rax,rax; jne .Ldn1254
.Ldn1255:
    mov eax,1; jmp .Ldn1253
.Ldn1254:
    cmp rbp,3; sete al; movzx eax,al; test rax,rax; jz .Ldn1256; mov rdi,rbx; call dn_noov; test rax,rax
    jz .Ldn1256; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_plain
    test rax,rax; jz .Ldn1256; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_plain
.Ldn1256:
    jmp .Ldn1253
.Ldn1253:
    pop rbp; pop rbx; ret
dn_twin:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn1258; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; call dn_twin; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax
    pop rdi; call dn_twin; push rax; pop rdx; pop rsi; mov edi,3; xor ecx,ecx; xor r8d,r8d; call dn_node
    jmp .Ldn1257
.Ldn1258:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop r8
    pop rsi; pop rdi; xor edx,edx; xor ecx,ecx; call dn_node; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_ty+rbx*8]; cmp rbp,65536; jae dense_bounds; mov [da_ty+rbp*8],rax; mov rax,rbp; jmp .Ldn1257
.Ldn1257:
    pop rbp; pop rbx; ret
dn_var_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov edi,2; mov rsi,rbx; xor edx,edx
    xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbp,rax; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vty+rcx*8]; cmp rbp,65536; jae dense_bounds
    mov [da_ty+rbp*8],rax; mov rax,rbp; jmp .Ldn1259
.Ldn1259:
    pop rbp; pop rbx; ret
dn_parts:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,3; je .Ldn1262; cmp rbx,4; je .Ldn1262; cmp rbx,5; je .Ldn1262
    cmp rbx,6; je .Ldn1262; cmp rbx,7; je .Ldn1262; cmp rbx,10; je .Ldn1262; cmp rbx,11; je .Ldn1262; cmp rbx,12
    jne .Ldn1261
.Ldn1262:
    mov eax,3; jmp .Ldn1260
.Ldn1261:
    cmp rbx,8; je .Ldn1264; cmp rbx,9; je .Ldn1264; cmp rbx,13; je .Ldn1264; cmp rbx,25; je .Ldn1264; cmp rbx,21
    jne .Ldn1263
.Ldn1264:
    mov eax,1; jmp .Ldn1260
.Ldn1263:
    cmp rbx,14; jne .Ldn1265; mov eax,7; jmp .Ldn1260
.Ldn1265:
    cmp rbx,15; je .Ldn1267; cmp rbx,16; je .Ldn1267; cmp rbx,17; je .Ldn1267; cmp rbx,18; jne .Ldn1266
.Ldn1267:
    mov eax,2; jmp .Ldn1260
.Ldn1266:
    xor eax,eax; jmp .Ldn1260
.Ldn1260:
    pop rbp; pop rbx; ret
dn_calm:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,20; je .Ldn1270; cmp rbx,24; je .Ldn1270
    cmp rbx,22; je .Ldn1270; cmp rbx,44; je .Ldn1270; cmp rbx,21; jne .Ldn1269
.Ldn1270:
    xor eax,eax; jmp .Ldn1268
.Ldn1269:
    cmp rbx,18; je .Ldn1272; cmp rbx,19; jne .Ldn1271
.Ldn1272:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; cmp rbx,19; sete al; movzx eax,al
    push rax; pop rsi; pop rdi; call dn_quiet; test rax,rax; jnz .Ldn1271; xor eax,eax; jmp .Ldn1268
.Ldn1271:
    mov rdi,rbp; call dn_parts; mov r12,rax; mov rax,r12; and rax,1; test rax,rax; jnz .Ldn1275; mov eax,1
    jmp .Ldn1276
.Ldn1275:
    xor eax,eax
.Ldn1276:
    test rax,rax; jnz .Ldn1274; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_calm
.Ldn1274:
    test rax,rax; jz .Ldn1273; mov rax,r12; and rax,2; test rax,rax; jnz .Ldn1278; mov eax,1; jmp .Ldn1279
.Ldn1278:
    xor eax,eax
.Ldn1279:
    test rax,rax; jnz .Ldn1277; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_calm
.Ldn1277:
    test rax,rax; jz .Ldn1273; mov rax,r12; and rax,4; test rax,rax; jnz .Ldn1281; mov eax,1; jmp .Ldn1282
.Ldn1281:
    xor eax,eax
.Ldn1282:
    test rax,rax; jnz .Ldn1280; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi
    call dn_calm
.Ldn1280:
.Ldn1273:
    jmp .Ldn1268
.Ldn1268:
    pop r12; pop rbp; pop rbx; ret
dn_quiet:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov r12,rsi; jmp .Ldn1285
.Ldn1284:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,40; je .Ldn1288; cmp rbp,42
    je .Ldn1288; cmp rbp,43; je .Ldn1288; cmp rbp,41; jne .Ldn1287; mov rax,r12; test rax,rax; jnz .Ldn1287
.Ldn1288:
    xor eax,eax; jmp .Ldn1283
.Ldn1287:
    cmp rbp,38; jne .Ldn1289; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jz .Ldn1290
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_calm; test rax,rax
    jz .Ldn1290; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r12
    call dn_quiet; test rax,rax; jnz .Ldn1289
.Ldn1290:
    xor eax,eax; jmp .Ldn1283
.Ldn1289:
    cmp rbp,37; jne .Ldn1291; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_calm; test rax,rax; jz .Ldn1292; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax
    pop rdi; mov rsi,r12; call dn_quiet; test rax,rax; jz .Ldn1292; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nc+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_quiet; test rax,rax; jnz .Ldn1291
.Ldn1292:
    xor eax,eax; jmp .Ldn1283
.Ldn1291:
    cmp rbp,39; jne .Ldn1293; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_calm; test rax,rax; jz .Ldn1294; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax
    pop rdi; call dn_calm; test rax,rax; jz .Ldn1294; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]
    push rax; pop rdi; mov rsi,r12; call dn_quiet; test rax,rax; jnz .Ldn1293
.Ldn1294:
    xor eax,eax; jmp .Ldn1283
.Ldn1293:
    cmp rbp,32; je .Ldn1296; cmp rbp,33; je .Ldn1296; cmp rbp,34; jne .Ldn1295
.Ldn1296:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_calm; test rax,rax
    jnz .Ldn1295; xor eax,eax; jmp .Ldn1283
.Ldn1295:
    cmp rbp,35; jne .Ldn1297; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_calm; test rax,rax; jz .Ldn1298; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax
    pop rdi; call dn_calm; test rax,rax; jnz .Ldn1297
.Ldn1298:
    xor eax,eax; jmp .Ldn1283
.Ldn1297:
    cmp rbp,41; je .Ldn1300; cmp rbp,48; jne .Ldn1299
.Ldn1300:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_calm; test rax,rax
    jnz .Ldn1299; xor eax,eax; jmp .Ldn1283
.Ldn1299:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1285:
    mov rax,rbx; test rax,rax; jnz .Ldn1284
.Ldn1286:
    mov eax,1; jmp .Ldn1283
.Ldn1283:
    pop r12; pop rbp; pop rbx; ret
dn_offset:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1302; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; cmp rax,rbp; jne .Ldn1302; xor eax,eax; jmp .Ldn1301
.Ldn1302:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn1303; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn1303; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,rbp; jne .Ldn1303; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    jne .Ldn1303; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; jmp .Ldn1301
.Ldn1303:
    mov rax,-1; jmp .Ldn1301
.Ldn1301:
    pop rbp; pop rbx; ret
dn_touch:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nlo+rbx*8]; test rax,rax; jl .Ldn1305; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nhi+rbx*8]; cmp rax,qword ptr [dv_tbsize]; jl .Ldn1305; mov rax,qword ptr [dv_reach]; push rax
    mov rdi,rbx; mov rsi,rbp; call dn_offset; push rax; pop rsi; pop rdi; call dn_most
    mov qword ptr [dv_reach],rax
.Ldn1305:
.Ldn1304:
    pop rbp; pop rbx; ret
dn_touches:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r12,rsi
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,16; jne .Ldn1307; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_touch
.Ldn1307:
    mov rdi,rbx; call dn_parts; mov r13,rax; mov rax,r13; and rax,1; test rax,rax; jz .Ldn1308; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_touches
.Ldn1308:
    mov rax,r13; and rax,2; test rax,rax; jz .Ldn1309; cmp rbp,11; je .Ldn1309; cmp rbp,12; je .Ldn1309
    cmp rbp,14; je .Ldn1309; cmp rbp,18; je .Ldn1309; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; mov rsi,r12; call dn_touches
.Ldn1309:
.Ldn1306:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_always:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov r12,rsi; jmp .Ldn1312
.Ldn1311:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,32; je .Ldn1315; cmp rbp,33
    je .Ldn1315; cmp rbp,34; jne .Ldn1314
.Ldn1315:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_touches
.Ldn1314:
    cmp rbp,35; jne .Ldn1316; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    mov rsi,r12; call dn_touch; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    mov rsi,r12; call dn_touches; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi
    mov rsi,r12; call dn_touches
.Ldn1316:
    cmp rbp,37; jne .Ldn1317; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    mov rsi,r12; call dn_touches
.Ldn1317:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1312:
    mov rax,rbx; test rax,rax; jnz .Ldn1311
.Ldn1313:
.Ldn1310:
    pop r12; pop rbp; pop rbx; ret
dn_runs:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbp,rdi
    mov rbx,rsi; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov r12,rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nc+rbp*8]; mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]
    and rax,1; mov r14,rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nlo+r13*8]; add rax,r14; push rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nhi+r12*8]; mov rcx,rax; pop rax; cmp rax,rcx; jle .Ldn1319
    mov eax,1; jmp .Ldn1318
.Ldn1319:
    mov rax,rbx; test rax,rax; jz .Ldn1320; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2
    sete al; movzx eax,al; test rax,rax; jz .Ldn1320; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; cmp rax,rcx; sete al
    movzx eax,al; test rax,rax; jz .Ldn1320; cmp r13,65536; jae dense_bounds; mov rax,[da_nk+r13*8]; cmp rax,2
    sete al; movzx eax,al; test rax,rax; jz .Ldn1320; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; sete al; movzx eax,al
    test rax,rax; jz .Ldn1320; cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov rcx,rax; pop rax; cmp rax,rcx; sete al; movzx eax,al; test rax,rax; jz .Ldn1320; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; and rax,1; cmp rax,r14; setle al; movzx eax,al
.Ldn1320:
    jmp .Ldn1318
.Ldn1318:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_unless_idle:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov r12,rsi; mov rbp,rdx
    mov rdi,rbx; mov rsi,r12; call dn_runs; test rax,rax; jz .Ldn1322; mov rax,rbp; jmp .Ldn1321
.Ldn1322:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_twin; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_twin; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; and rax,1; test rax,rax; jz .Ldn1323; mov eax,12
    jmp .Ldn1324
.Ldn1323:
    mov eax,14
.Ldn1324:
    push rax; pop r8; pop rdx; pop rsi; mov edi,10; xor ecx,ecx; call dn_node; push rax; pop rsi; mov edi,12
    mov rdx,rbp; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn1321
.Ldn1321:
    pop r12; pop rbp; pop rbx; ret
dn_guards:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov r12,rdi; mov qword ptr [rsp+0],rsi; mov rax,r12; mov qword ptr [rsp+24],rax; mov qword ptr [rsp+16],0
    jmp .Ldn1327
.Ldn1326:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; mov r15,rax; cmp r15,37; je .Ldn1330; cmp r15,38
    jne .Ldn1329
.Ldn1330:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; xor esi,esi; call dn_guards
    cmp r12,65536; jae dense_bounds; mov [da_nb+r12*8],rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; push rax; pop rdi; call dn_within
.Ldn1329:
    cmp r15,37; jne .Ldn1331; cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdi
    xor esi,esi; call dn_guards; cmp r12,65536; jae dense_bounds; mov [da_nc+r12*8],rax
.Ldn1331:
    cmp r15,32; je .Ldn1333; cmp r15,33; je .Ldn1333; cmp r15,34; je .Ldn1333; cmp r15,35; jne .Ldn1332
.Ldn1333:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; call dn_within
.Ldn1332:
    cmp r15,35; jne .Ldn1334; cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdi
    call dn_within
.Ldn1334:
    cmp r15,40; je .Ldn1336; cmp r15,41; je .Ldn1336; cmp r15,42; jne .Ldn1335
.Ldn1336:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; call dn_within
.Ldn1335:
    cmp r15,39; jne .Ldn1337; cmp r12,65536; jae dense_bounds; mov rax,[da_nd+r12*8]; push rax; pop rdi
    mov rsi,r12; call dn_guards; cmp r12,65536; jae dense_bounds; mov [da_nd+r12*8],rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nd+r12*8]; push rax; pop rdi; xor esi,esi; call dn_quiet; test rax,rax
    jz .Ldn1338; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; call dn_plain
    test rax,rax; jz .Ldn1338; cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1338; xor ebp,ebp; cmp r12,65536
    jae dense_bounds; mov rax,[da_nv+r12*8]; sar rax,1; cmp rax,1; jne .Ldn1339; mov qword ptr [dv_reach],-1
    cmp r12,65536; jae dense_bounds; mov rax,[da_nd+r12*8]; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; push rax; pop rsi; pop rdi; call dn_always; cmp qword ptr [dv_reach],0; jl .Ldn1340
    cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdi; call dn_twin; push rax
    mov rax,qword ptr [dv_tbsize]; sub rax,qword ptr [dv_reach]; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nv+r12*8]; and rax,1; mov rcx,rax; pop rax; sub rax,rcx; push rax; pop rdi; call dn_num
    push rax; pop rdx; pop rsi; mov edi,10; xor ecx,ecx; mov r8d,14; call dn_node; mov rbp,rax; mov rdi,r12
    mov rsi,qword ptr [rsp+0]; mov rdx,rbp; call dn_unless_idle; push rax; pop rsi; mov edi,48; xor edx,edx
    xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbp,rax
.Ldn1340:
.Ldn1339:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nd+r12*8]; mov rbx,rax; xor r14d,r14d; mov rdi,r12
    call dn_changes_of; mov qword ptr [rsp+8],rax; jmp .Ldn1342
.Ldn1341:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,48; jne .Ldn1344; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; call dn_uses; and rax,qword ptr [rsp+8]; test rax,rax; jnz .Ldn1344; mov rax,r14
    test rax,rax; jz .Ldn1345; mov rax,r13; cmp r14,65536; jae dense_bounds; mov [da_nx+r14*8],rax; jmp .Ldn1346
.Ldn1345:
    mov rax,r13; cmp r12,65536; jae dense_bounds; mov [da_nd+r12*8],rax
.Ldn1346:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdx; mov rdi,r12
    mov rsi,qword ptr [rsp+0]; call dn_unless_idle; cmp rbx,65536; jae dense_bounds; mov [da_na+rbx*8],rax
    mov rax,rbp; cmp rbx,65536; jae dense_bounds; mov [da_nx+rbx*8],rax; mov rbp,rbx; jmp .Ldn1347
.Ldn1344:
    mov r14,rbx
.Ldn1347:
    mov rbx,r13
.Ldn1342:
    mov rax,rbx; test rax,rax; jnz .Ldn1341
.Ldn1343:
    mov rax,rbp; test rax,rax; jz .Ldn1348; mov qword ptr [dv_changed],1; mov rax,qword ptr [rsp+16]
    test rax,rax; jz .Ldn1349; mov rax,rbp; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds
    mov [da_nx+rcx*8],rax; jmp .Ldn1350
.Ldn1349:
    mov rax,rbp; mov qword ptr [rsp+24],rax
.Ldn1350:
    jmp .Ldn1352
.Ldn1351:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nx+rbp*8]; mov rbp,rax
.Ldn1352:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nx+rbp*8]; test rax,rax; jnz .Ldn1351
.Ldn1353:
    mov rax,r12; cmp rbp,65536; jae dense_bounds; mov [da_nx+rbp*8],rax
.Ldn1348:
.Ldn1338:
.Ldn1337:
    mov rax,r12; mov qword ptr [rsp+16],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nx+r12*8]; mov r12,rax
.Ldn1327:
    mov rax,r12; test rax,rax; jnz .Ldn1326
.Ldn1328:
    mov rax,qword ptr [rsp+24]; jmp .Ldn1325
.Ldn1325:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_within:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r12,rax; cmp r12,18; je .Ldn1356; cmp r12,19; jne .Ldn1355
.Ldn1356:
    cmp qword ptr [dv_stage],0; jne .Ldn1357; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax
    pop rdi; xor esi,esi; call dn_guards; jmp .Ldn1358
.Ldn1357:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_rework
.Ldn1358:
    cmp rbx,65536; jae dense_bounds; mov [da_na+rbx*8],rax
.Ldn1355:
    mov rdi,rbx; call dn_parts; mov rbp,rax; mov rax,rbp; and rax,1; test rax,rax; jz .Ldn1359; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_within
.Ldn1359:
    mov rax,rbp; and rax,2; test rax,rax; jz .Ldn1360; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; call dn_within
.Ldn1360:
    mov rax,rbp; and rax,4; test rax,rax; jz .Ldn1361; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    push rax; pop rdi; call dn_within
.Ldn1361:
.Ldn1354:
    pop r12; pop rbp; pop rbx; ret
dn_swap_reads:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbx,rdi
    mov rbp,rsi; mov r12,rdx; mov r13,rcx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,16
    jne .Ldn1363; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; je .Ldn1363; mov rdi,rbx; call dn_sure; test rax,rax
    jz .Ldn1363; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp
    call dn_offset2; push rax; mov rax,r12; add rax,1000000; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn1363
    cmp rbx,65536; jae dense_bounds; mov qword ptr [da_nk+rbx*8],2; mov rax,r13; cmp rbx,65536; jae dense_bounds
    mov [da_na+rbx*8],rax; cmp rbx,65536; jae dense_bounds; mov qword ptr [da_nb+rbx*8],0; cmp rbx,65536
    jae dense_bounds; mov qword ptr [da_ty+rbx*8],0; mov qword ptr [dv_swapped],1; jmp .Ldn1362
.Ldn1363:
    mov rdi,rbx; call dn_parts; mov r14,rax; mov rax,r14; and rax,1; test rax,rax; jz .Ldn1364; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,rbp; mov rdx,r12; mov rcx,r13
    call dn_swap_reads
.Ldn1364:
    mov rax,r14; and rax,2; test rax,rax; jz .Ldn1365; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; mov rsi,rbp; mov rdx,r12; mov rcx,r13; call dn_swap_reads
.Ldn1365:
    mov rax,r14; and rax,4; test rax,rax; jz .Ldn1366; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    push rax; pop rdi; mov rsi,rbp; mov rdx,r12; mov rcx,r13; call dn_swap_reads
.Ldn1366:
.Ldn1362:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_offset2:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1368; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; cmp rax,rbp; jne .Ldn1368; mov eax,1000000; jmp .Ldn1367
.Ldn1368:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,3; jne .Ldn1369; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn1369; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,rbp; jne .Ldn1369; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    jne .Ldn1369; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,-100000; jle .Ldn1369; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,100000
    jge .Ldn1369; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; add rax,1000000; jmp .Ldn1367
.Ldn1369:
    xor eax,eax; jmp .Ldn1367
.Ldn1367:
    pop rbp; pop rbx; ret
dn_carry:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov qword ptr [rsp+0],rdi; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov r14,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nd+rcx*8]; mov r12,rax
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; sar rax,1; cmp rax,1
    jne .Ldn1372; mov rax,r12; test rax,rax; jz .Ldn1372; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nb+rcx*8]; push rax; pop rdi; call dn_plain; test rax,rax; jz .Ldn1372
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,58
    jle .Ldn1371
.Ldn1372:
    xor eax,eax; jmp .Ldn1370
.Ldn1371:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nd+rcx*8]; mov rbx,rax
    xor r15d,r15d; xor r12d,r12d; jmp .Ldn1374
.Ldn1373:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,39; je .Ldn1377; cmp rbp,38
    je .Ldn1377; cmp rbp,40; je .Ldn1377; cmp rbp,41; jne .Ldn1376
.Ldn1377:
    xor eax,eax; jmp .Ldn1370
.Ldn1376:
    mov rax,r12; test rax,rax; jz .Ldn1378; cmp rbp,32; je .Ldn1381; cmp rbp,33; je .Ldn1381; cmp rbp,34
    jne .Ldn1380
.Ldn1381:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_sees; test rax,rax
    jz .Ldn1379
.Ldn1380:
    xor eax,eax; jmp .Ldn1370
.Ldn1379:
    jmp .Ldn1382
.Ldn1378:
    cmp rbp,35; jne .Ldn1383; mov r12,rbx; jmp .Ldn1384
.Ldn1383:
    mov rdi,rbx; call dn_changes_of; push rax; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov rax,[da_ptab+rcx*8]; mov rcx,rax; pop rax; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1385; xor eax,eax
    jmp .Ldn1370; jmp .Ldn1386
.Ldn1385:
    mov r15,rbx
.Ldn1386:
.Ldn1384:
.Ldn1382:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1374:
    mov rax,rbx; test rax,rax; jnz .Ldn1373
.Ldn1375:
    mov rax,r12; test rax,rax; jz .Ldn1388; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; test rax,rax
    jnz .Ldn1388; mov rdi,r12; call dn_sure; test rax,rax; jz .Ldn1388; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; push rax; pop rdi; mov rsi,r14; call dn_offset2; test rax,rax; jz .Ldn1388
    mov rax,r15; test rax,rax; jnz .Ldn1387
.Ldn1388:
    xor eax,eax; jmp .Ldn1370
.Ldn1387:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; mov rsi,r14; call dn_offset2
    sub rax,1000001; mov rbp,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; mov qword ptr [rsp+8],rax; mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nlo+rcx*8]; add rax,rbp; test rax,rax; jl .Ldn1390; mov rcx,qword ptr [rsp+8]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nhi+rcx*8]; add rax,rbp; cmp rax,qword ptr [dv_tbsize]; jl .Ldn1389
.Ldn1390:
    xor eax,eax; jmp .Ldn1370
.Ldn1389:
    mov rdi,-1; xor esi,esi; mov edx,1; call dn_newvar; mov r13,rax; mov qword ptr [dv_swapped],0
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nd+rcx*8]; mov rbx,rax; jmp .Ldn1392
.Ldn1391:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,37; jne .Ldn1394; mov rdi,rbx; mov rsi,r14
    mov rdx,rbp; mov rcx,r13; call dn_carry_if; jmp .Ldn1395
.Ldn1394:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; je .Ldn1397; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; je .Ldn1397; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,34; jne .Ldn1396
.Ldn1397:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r14; mov rdx,rbp
    mov rcx,r13; call dn_swap_reads
.Ldn1396:
.Ldn1395:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1392:
    cmp rbx,r12; jne .Ldn1391
.Ldn1393:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdi; mov rsi,r14; mov rdx,rbp
    mov rcx,r13; call dn_swap_reads; mov rax,qword ptr [dv_swapped]; test rax,rax; jnz .Ldn1398; xor eax,eax
    jmp .Ldn1370
.Ldn1398:
    mov qword ptr [dv_changed],1; cmp r12,65536; jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdx
    mov edi,32; mov rsi,r13; xor ecx,ecx; xor r8d,r8d; call dn_node; mov rbx,rax; mov rax,rbx; cmp r15,65536
    jae dense_bounds; mov [da_nx+r15*8],rax; mov rax,r12; cmp rbx,65536; jae dense_bounds; mov [da_nx+rbx*8],rax
    mov rdi,r13; call dn_var_of; cmp r12,65536; jae dense_bounds; mov [da_nc+r12*8],rax
    mov rdi,qword ptr [rsp+8]; call dn_twin; mov qword ptr [rsp+16],rax; mov rax,rbp; test rax,rax; jz .Ldn1399
    mov rdi,rbp; call dn_num; push rax; pop rdx; mov edi,3; mov rsi,qword ptr [rsp+16]; call dn_binary
    mov qword ptr [rsp+16],rax
.Ldn1399:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_ptab+rcx*8]; push rax; pop rsi
    mov edi,16; mov rdx,qword ptr [rsp+16]; xor ecx,ecx; xor r8d,r8d; call dn_node; push rax; pop rdx
    mov edi,32; mov rsi,r13; xor ecx,ecx; xor r8d,r8d; call dn_node; jmp .Ldn1370
.Ldn1370:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_sees:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,1; je .Ldn1402; cmp rbp,2; je .Ldn1402
    cmp rbp,23; jne .Ldn1401
.Ldn1402:
    xor eax,eax; jmp .Ldn1400
.Ldn1401:
    cmp rbp,16; je .Ldn1404; cmp rbp,18; je .Ldn1404; cmp rbp,19; je .Ldn1404; mov rdi,rbx; call dn_parts
    test rax,rax; jnz .Ldn1403
.Ldn1404:
    mov eax,1; jmp .Ldn1400
.Ldn1403:
    mov rdi,rbx; call dn_parts; mov r12,rax; mov rax,r12; and rax,1; test rax,rax; jz .Ldn1406; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_sees
.Ldn1406:
    test rax,rax; jnz .Ldn1405; mov rax,r12; and rax,2; test rax,rax; jz .Ldn1407; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_sees
.Ldn1407:
    test rax,rax; jnz .Ldn1405; mov rax,r12; and rax,4; test rax,rax; jz .Ldn1408; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_sees
.Ldn1408:
.Ldn1405:
    jmp .Ldn1400
.Ldn1400:
    pop r12; pop rbp; pop rbx; ret
dn_carry_if:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r14,rdi
    mov rbp,rsi; mov r12,rdx; mov r13,rcx; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; push rax
    pop rdi; mov rsi,rbp; mov rdx,r12; mov rcx,r13; call dn_swap_reads; cmp r14,65536; jae dense_bounds
    mov rax,[da_nb+r14*8]; mov rbx,rax; jmp .Ldn1411
.Ldn1410:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; je .Ldn1414; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; je .Ldn1414; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,34; jne .Ldn1413
.Ldn1414:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp; mov rdx,r12
    mov rcx,r13; call dn_swap_reads
.Ldn1413:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1411:
    mov rax,rbx; test rax,rax; jnz .Ldn1410
.Ldn1412:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nc+r14*8]; mov rbx,rax; jmp .Ldn1416
.Ldn1415:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; je .Ldn1419; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; je .Ldn1419; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,34; jne .Ldn1418
.Ldn1419:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp; mov rdx,r12
    mov rcx,r13; call dn_swap_reads
.Ldn1418:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1416:
    mov rax,rbx; test rax,rax; jnz .Ldn1415
.Ldn1417:
.Ldn1409:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_rising:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov rdi,rbx
    mov rsi,rbp; call dn_step_of; push rax; mov rax,rbp; add rax,1; push rax; pop rsi; mov rdi,rbx
    call dn_step_of; push rax; pop rdx; pop rsi; mov edi,5; call dn_binary; mov r12,rax; mov rax,rbp; add rax,2
    push rax; pop rsi; mov rdi,rbx; call dn_step_of; push rax; pop rdx; mov edi,5; mov rsi,r12; call dn_binary
    jmp .Ldn1420
.Ldn1420:
    pop r12; pop rbp; pop rbx; ret
dn_step_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbp
    test rax,rax; jz .Ldn1422; mov rdi,rbx; call dn_var_of; push rax; mov rdi,rbp; call dn_num; push rax
    pop rdx; pop rsi; mov edi,3; call dn_binary; jmp .Ldn1423
.Ldn1422:
    mov rdi,rbx; call dn_var_of
.Ldn1423:
    jmp .Ldn1421
.Ldn1421:
    pop rbp; pop rbx; ret
dn_residues:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov r12,rdi; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov r13,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nd+r12*8]; mov r14,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]
    sar rax,1; cmp rax,1; jne .Ldn1426; mov rax,r14; test rax,rax; jz .Ldn1426; cmp r14,65536; jae dense_bounds
    mov rax,[da_nx+r14*8]; test rax,rax; jnz .Ldn1426; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]
    cmp rax,32; jne .Ldn1426; cmp r14,65536; jae dense_bounds; mov rax,[da_nb+r14*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,7; jne .Ldn1426; mov rcx,qword ptr [dv_cur]; cmp rcx,1024
    jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,58; jle .Ldn1425
.Ldn1426:
    xor eax,eax; jmp .Ldn1424
.Ldn1425:
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov qword ptr [rsp+0],rax; cmp r14,65536
    jae dense_bounds; mov rax,[da_nb+r14*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov r15,rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nb+r14*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]
    cmp rax,1; jne .Ldn1428; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,2; jl .Ldn1428
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,1073741824; jg .Ldn1428; cmp r15,65536
    jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,5; jne .Ldn1428; cmp r15,65536; jae dense_bounds
    mov rax,[da_na+r15*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2
    jne .Ldn1428; cmp r15,65536; jae dense_bounds; mov rax,[da_nb+r15*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; je .Ldn1427
.Ldn1428:
    xor eax,eax; jmp .Ldn1424
.Ldn1427:
    cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; cmp rax,qword ptr [rsp+0]; jne .Ldn1430; cmp r15,65536; jae dense_bounds
    mov rax,[da_nb+r15*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,r13
    jne .Ldn1430; cmp r15,65536; jae dense_bounds; mov rax,[da_na+r15*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nlo+rcx*8]; test rax,rax; jl .Ldn1430; cmp r15,65536; jae dense_bounds
    mov rax,[da_na+r15*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; mov rcx,rax; pop rax; cmp rax,rcx; jge .Ldn1430
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nlo+rcx*8]; test rax,rax; jl .Ldn1430; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]
    push rax; pop rdi; call dn_plain; test rax,rax; jz .Ldn1430; cmp r12,65536; jae dense_bounds
    mov rax,[da_nc+r12*8]; push rax; pop rdi; call dn_plain; test rax,rax; jnz .Ldn1429
.Ldn1430:
    xor eax,eax; jmp .Ldn1424
.Ldn1429:
    mov ebx,1; jmp .Ldn1432
.Ldn1431:
    add rbx,1
.Ldn1432:
    mov rax,rbx; add rax,1; push rax; mov rax,rbx; add rax,1; mov rcx,rax; pop rax; imul rax,rcx; push rax
    mov rax,rbx; add rax,1; mov rcx,rax; pop rax; imul rax,rcx; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; mov rcx,rax; movabs rax,4611686018427387903; cqo; idiv rcx; mov rcx,rax; pop rax
    cmp rax,rcx; jl .Ldn1431
.Ldn1433:
    cmp rbx,64; jge .Ldn1434; xor eax,eax; jmp .Ldn1424
.Ldn1434:
    mov rdi,-1; xor esi,esi; mov edx,1; call dn_newvar; mov qword ptr [rsp+8],rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nv+r12*8]; and rax,1; mov qword ptr [rsp+48],rax; mov rdi,r13; call dn_var_of
    push rax; mov rax,rbx; sub rax,5; push rax; pop rdi; call dn_num; push rax; pop rdx; pop rsi; mov edi,10
    xor ecx,ecx; mov r8d,14; call dn_node; mov qword ptr [rsp+16],rax; mov rdi,r13; call dn_var_of; push rax
    mov edi,5; call dn_num; push rax; pop rdx; pop rsi; mov edi,3; call dn_binary; push rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nc+r12*8]; push rax; pop rdi; call dn_twin; push rax
    mov rax,qword ptr [rsp+64]; test rax,rax; jz .Ldn1435; mov eax,14; jmp .Ldn1436
.Ldn1435:
    mov eax,12
.Ldn1436:
    push rax; pop r8; pop rdx; pop rsi; mov edi,10; xor ecx,ecx; call dn_node; mov qword ptr [rsp+56],rax
    mov rdi,qword ptr [rsp+0]; call dn_var_of; push rax; mov rdi,r13; xor esi,esi; call dn_rising; push rax
    pop rdx; pop rsi; mov edi,5; call dn_binary; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; push rax; pop rdi; call dn_num; push rax; pop rdx; pop rsi; mov edi,7; call dn_binary
    push rax; pop rdx; mov edi,32; mov rsi,qword ptr [rsp+0]; xor ecx,ecx; xor r8d,r8d; call dn_node
    mov qword ptr [rsp+24],rax; mov rdi,qword ptr [rsp+8]; call dn_var_of; push rax; mov rdi,r13; mov esi,3
    call dn_rising; push rax; pop rdx; pop rsi; mov edi,5; call dn_binary; push rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; pop rdi; call dn_num; push rax; pop rdx; pop rsi
    mov edi,7; call dn_binary; push rax; pop rdx; mov edi,32; mov rsi,qword ptr [rsp+8]; xor ecx,ecx
    xor r8d,r8d; call dn_node; mov qword ptr [rsp+32],rax; mov edi,6; call dn_num; push rax; pop rdx; mov edi,33
    mov rsi,r13; xor ecx,ecx; mov r8d,3; call dn_node; mov qword ptr [rsp+40],rax; mov edi,11
    mov rsi,qword ptr [rsp+16]; mov rdx,qword ptr [rsp+56]; xor ecx,ecx; xor r8d,r8d; call dn_node; push rax
    mov rdi,qword ptr [rsp+40]; mov rsi,qword ptr [rsp+48]; call dn_cat; push rax; pop rsi
    mov rdi,qword ptr [rsp+32]; call dn_cat; push rax; pop rdx; pop rsi; mov edi,38; xor ecx,ecx; xor r8d,r8d
    call dn_node; mov qword ptr [rsp+16],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax
    pop rdi; call dn_twin; push rax; pop rdx; mov edi,32; mov rsi,r13; xor ecx,ecx; xor r8d,r8d; call dn_node
    mov qword ptr [rsp+24],rax; mov edi,1; call dn_num; push rax; pop rdx; mov edi,32; mov rsi,qword ptr [rsp+8]
    xor ecx,ecx; xor r8d,r8d; call dn_node; mov qword ptr [rsp+32],rax; mov rdi,qword ptr [rsp+0]
    call dn_var_of; push rax; mov rdi,qword ptr [rsp+16]; call dn_var_of; push rax; pop rdx; pop rsi; mov edi,5
    call dn_binary; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; pop rdi
    call dn_num; push rax; pop rdx; pop rsi; mov edi,7; call dn_binary; push rax; pop rdx; mov edi,32
    mov rsi,qword ptr [rsp+0]; xor ecx,ecx; xor r8d,r8d; call dn_node; mov qword ptr [rsp+40],rax; mov rdi,r13
    call dn_var_of; cmp r12,65536; jae dense_bounds; mov [da_nb+r12*8],rax; mov qword ptr [dv_changed],1
    mov rdi,qword ptr [rsp+16]; mov rsi,qword ptr [rsp+40]; call dn_cat; push rax; pop rsi
    mov rdi,qword ptr [rsp+32]; call dn_cat; push rax; pop rsi; mov rdi,qword ptr [rsp+24]; call dn_cat
    jmp .Ldn1424
.Ldn1424:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_rework:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbp,rdi
    mov r14,rbp; xor r13d,r13d; jmp .Ldn1439
.Ldn1438:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; mov r12,rax; cmp r12,37; je .Ldn1442; cmp r12,38
    jne .Ldn1441
.Ldn1442:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_rework; cmp rbp,65536
    jae dense_bounds; mov [da_nb+rbp*8],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax
    pop rdi; call dn_within
.Ldn1441:
    cmp r12,37; jne .Ldn1443; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi
    call dn_rework; cmp rbp,65536; jae dense_bounds; mov [da_nc+rbp*8],rax
.Ldn1443:
    cmp r12,32; je .Ldn1445; cmp r12,33; je .Ldn1445; cmp r12,34; je .Ldn1445; cmp r12,35; jne .Ldn1444
.Ldn1445:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_within
.Ldn1444:
    cmp r12,35; jne .Ldn1446; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; push rax; pop rdi
    call dn_within
.Ldn1446:
    cmp r12,40; je .Ldn1448; cmp r12,41; je .Ldn1448; cmp r12,42; jne .Ldn1447
.Ldn1448:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_within
.Ldn1447:
    cmp r12,39; jne .Ldn1449; cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]; push rax; pop rdi
    call dn_rework; cmp rbp,65536; jae dense_bounds; mov [da_nd+rbp*8],rax; mov rcx,qword ptr [dv_cur]
    cmp rcx,1024; jae dense_bounds; mov rax,[da_ptab+rcx*8]; test rax,rax; jl .Ldn1450; mov rdi,rbp
    call dn_carry; jmp .Ldn1451
.Ldn1450:
    xor eax,eax
.Ldn1451:
    mov rbx,rax; mov rax,rbx; test rax,rax; jnz .Ldn1452; mov rdi,rbp; call dn_residues; mov rbx,rax
.Ldn1452:
    mov rax,rbx; test rax,rax; jz .Ldn1453; mov rax,r13; test rax,rax; jz .Ldn1454; mov rax,rbx; cmp r13,65536
    jae dense_bounds; mov [da_nx+r13*8],rax; jmp .Ldn1455
.Ldn1454:
    mov r14,rbx
.Ldn1455:
    jmp .Ldn1457
.Ldn1456:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1457:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax; jnz .Ldn1456
.Ldn1458:
    mov rax,rbp; cmp rbx,65536; jae dense_bounds; mov [da_nx+rbx*8],rax
.Ldn1453:
.Ldn1449:
    mov r13,rbp; cmp rbp,65536; jae dense_bounds; mov rax,[da_nx+rbp*8]; mov rbp,rax
.Ldn1439:
    mov rax,rbp; test rax,rax; jnz .Ldn1438
.Ldn1440:
    mov rax,r14; jmp .Ldn1437
.Ldn1437:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_improve:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov qword ptr [dv_changed],0
    mov qword ptr [dv_stage],0; cmp rbx,1024; jae dense_bounds; mov rax,[da_ptab+rbx*8]; test rax,rax
    jl .Ldn1460; cmp rbx,1024; jae dense_bounds; mov rax,[da_pbody+rbx*8]; push rax; pop rdi; xor esi,esi
    call dn_guards; cmp rbx,1024; jae dense_bounds; mov [da_pbody+rbx*8],rax; mov rax,qword ptr [dv_changed]
    test rax,rax; jz .Ldn1461; mov rdi,rbx; call dn_ranges
.Ldn1461:
.Ldn1460:
    mov qword ptr [dv_changed],0; mov qword ptr [dv_stage],1; cmp rbx,1024; jae dense_bounds
    mov rax,[da_pbody+rbx*8]; push rax; pop rdi; call dn_rework; cmp rbx,1024; jae dense_bounds
    mov [da_pbody+rbx*8],rax; mov rax,qword ptr [dv_changed]; test rax,rax; jz .Ldn1462; mov rdi,rbx
    call dn_ranges
.Ldn1462:
.Ldn1459:
    pop rbx; ret
dn_b1:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp qword ptr [dv_cn],1048000; jl .Ldn1464
    mov edi,offset dn_text_m58; jmp dense_stop
.Ldn1464:
    mov rax,rbx; and rax,255; mov rcx,qword ptr [dv_cn]; cmp rcx,1048576; jae dense_bounds; mov [da_code+rcx],al
    add qword ptr [dv_cn],1
.Ldn1463:
    pop rbx; ret
dn_b4:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,rbx; call dn_b1; mov rax,rbx; sar rax,8
    push rax; pop rdi; call dn_b1; mov rax,rbx; sar rax,16; push rax; pop rdi; call dn_b1; mov rax,rbx
    sar rax,24; push rax; pop rdi; call dn_b1
.Ldn1465:
    pop rbx; ret
dn_b8:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,rbx; call dn_b4; mov rax,rbx
    sar rax,32; push rax; pop rdi; call dn_b4
.Ldn1466:
    pop rbx; ret
dn_label:
    cmp rsp,[dense_floor]; jb dense_deep; cmp qword ptr [dv_ln],65536; jl .Ldn1468; mov edi,offset dn_text_m58
    jmp dense_stop
.Ldn1468:
    mov rcx,qword ptr [dv_ln]; cmp rcx,65536; jae dense_bounds; mov qword ptr [da_lat+rcx*8],-1
    add qword ptr [dv_ln],1; mov rax,qword ptr [dv_ln]; sub rax,1; jmp .Ldn1467
.Ldn1467:
    ret
dn_here:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_cn]; cmp rbx,65536
    jae dense_bounds; mov [da_lat+rbx*8],rax; mov rax,qword ptr [dv_bn]; cmp rbx,65536; jae dense_bounds
    mov [da_lbn+rbx*8],rax; mov qword ptr [dv_flagr],-1; mov qword ptr [dv_dqp],-1
.Ldn1469:
    pop rbx; ret
dn_branch_to:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi
    cmp qword ptr [dv_bn],65536; jl .Ldn1471; mov edi,offset dn_text_m58; jmp dense_stop
.Ldn1471:
    mov rax,qword ptr [dv_cn]; mov rcx,qword ptr [dv_bn]; cmp rcx,65536; jae dense_bounds
    mov [da_bat+rcx*8],rax; mov rax,rbx; mov rcx,qword ptr [dv_bn]; cmp rcx,65536; jae dense_bounds
    mov [da_bkind+rcx*8],rax; mov rax,rbp; mov rcx,qword ptr [dv_bn]; cmp rcx,65536; jae dense_bounds
    mov [da_blab+rcx*8],rax; add qword ptr [dv_bn],1
.Ldn1470:
    pop rbp; pop rbx; ret
dn_trap:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,rbx; xor esi,esi; call dn_branch_to
.Ldn1472:
    pop rbx; ret
dn_tiny:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,-128; setge al; movzx eax,al
    test rax,rax; jz .Ldn1474; cmp rbx,127; setle al; movzx eax,al
.Ldn1474:
    jmp .Ldn1473
.Ldn1473:
    pop rbx; ret
dn_opcode:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,255; jle .Ldn1476; mov rax,rbx
    sar rax,8; push rax; pop rdi; call dn_b1
.Ldn1476:
    mov rdi,rbx; call dn_b1
.Ldn1475:
    pop rbx; ret
dn_mem:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov r14,rdi; mov r15,rsi; mov rbx,rdx; mov qword ptr [rsp+0],rcx; mov rax,r15; shl rax,3; push rax
    mov rax,rbx; sar rax,3; shl rax,2; mov rcx,rax; pop rax; or rax,rcx; push rax; mov rax,qword ptr [dv_mbase]
    sar rax,3; mov rcx,rax; pop rax; or rax,rcx; mov r13,rax; cmp qword ptr [dv_mindex],0; jl .Ldn1478
    mov rax,qword ptr [dv_mindex]; sar rax,3; shl rax,1; or r13,rax
.Ldn1478:
    mov rax,r13; test rax,rax; jnz .Ldn1480; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn1479; cmp rbx,4
    jl .Ldn1479
.Ldn1480:
    mov eax,64; or rax,r13; push rax; pop rdi; call dn_b1
.Ldn1479:
    mov rdi,r14; call dn_opcode; mov rax,qword ptr [dv_mbase]; and rax,7; mov rbp,rax
    cmp qword ptr [dv_mdisp],0; jne .Ldn1481; cmp rbp,5; je .Ldn1481; xor eax,eax; jmp .Ldn1482
.Ldn1481:
    mov rdi,qword ptr [dv_mdisp]; call dn_tiny; test rax,rax; jz .Ldn1483; mov eax,1; jmp .Ldn1484
.Ldn1483:
    mov eax,2
.Ldn1484:
.Ldn1482:
    mov r12,rax; cmp qword ptr [dv_mindex],0; jl .Ldn1485; mov rax,r12; shl rax,6; push rax; mov rax,rbx
    and rax,7; shl rax,3; mov rcx,rax; pop rax; or rax,rcx; or rax,4; push rax; pop rdi; call dn_b1
    mov rax,qword ptr [dv_mscale]; shl rax,6; push rax; mov rax,qword ptr [dv_mindex]; and rax,7; shl rax,3
    mov rcx,rax; pop rax; or rax,rcx; or rax,rbp; push rax; pop rdi; call dn_b1; jmp .Ldn1486
.Ldn1485:
    cmp rbp,4; jne .Ldn1487; mov rax,r12; shl rax,6; push rax; mov rax,rbx; and rax,7; shl rax,3; mov rcx,rax
    pop rax; or rax,rcx; or rax,4; push rax; pop rdi; call dn_b1; mov eax,32; or rax,rbp; push rax; pop rdi
    call dn_b1; jmp .Ldn1488
.Ldn1487:
    mov rax,r12; shl rax,6; push rax; mov rax,rbx; and rax,7; shl rax,3; mov rcx,rax; pop rax; or rax,rcx
    or rax,rbp; push rax; pop rdi; call dn_b1
.Ldn1488:
.Ldn1486:
    cmp r12,1; jne .Ldn1489; mov rdi,qword ptr [dv_mdisp]; call dn_b1
.Ldn1489:
    cmp r12,2; jne .Ldn1490; mov rdi,qword ptr [dv_mdisp]; call dn_b4
.Ldn1490:
.Ldn1477:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_at_mem:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r12,rdx; mov r13,rcx; mov rax,rbx; mov qword ptr [dv_mbase],rax; mov rax,rbp
    mov qword ptr [dv_mindex],rax; mov rax,r12; mov qword ptr [dv_mscale],rax; mov rax,r13
    mov qword ptr [dv_mdisp],rax
.Ldn1491:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_ins:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov r12,rdi
    mov r13,rsi; mov rbp,rdx; mov rbx,rcx; cmp rbx,300; jne .Ldn1493; mov rdi,r12; mov rsi,r13; mov rdx,rbp
    xor ecx,ecx; call dn_mem; jmp .Ldn1492
.Ldn1493:
    cmp rbx,16; jl .Ldn1494; cmp rbx,200; je .Ldn1495; mov rax,rbx; sub rax,16; cmp rax,qword ptr [dv_spilled]
    jl .Ldn1495; mov edi,offset dn_text_m59; jmp dense_stop
.Ldn1495:
    cmp rbx,200; jne .Ldn1496; mov rax,qword ptr [dv_frame]; jmp .Ldn1497
.Ldn1496:
    mov rax,rbx; sub rax,16; imul rax,8; add rax,qword ptr [dv_spills]
.Ldn1497:
    push rax; pop rcx; mov edi,4; mov rsi,-1; xor edx,edx; call dn_at_mem; mov rdi,r12; mov rsi,r13; mov rdx,rbp
    xor ecx,ecx; call dn_mem; jmp .Ldn1492
.Ldn1494:
    mov rax,r13; shl rax,3; push rax; mov rax,rbp; sar rax,3; shl rax,2; mov rcx,rax; pop rax; or rax,rcx
    push rax; mov rax,rbx; sar rax,3; mov rcx,rax; pop rax; or rax,rcx; mov r14,rax; mov rax,r14; test rax,rax
    jz .Ldn1498; mov eax,64; or rax,r14; push rax; pop rdi; call dn_b1
.Ldn1498:
    mov rdi,r12; call dn_opcode; mov rax,rbp; and rax,7; shl rax,3; or rax,192; push rax; mov rax,rbx; and rax,7
    mov rcx,rax; pop rax; or rax,rcx; push rax; pop rdi; call dn_b1
.Ldn1492:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_insb:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r13,rdi; mov rbx,rsi
    mov rbp,rdx; mov rax,rbx; sar rax,3; shl rax,2; push rax; mov rax,rbp; sar rax,3; mov rcx,rax; pop rax
    or rax,rcx; mov r12,rax; mov rax,r12; test rax,rax; jnz .Ldn1501; cmp rbx,4; jge .Ldn1501; cmp rbp,4
    jl .Ldn1500
.Ldn1501:
    mov eax,64; or rax,r12; push rax; pop rdi; call dn_b1
.Ldn1500:
    mov rdi,r13; call dn_opcode; mov rax,rbx; and rax,7; shl rax,3; or rax,192; push rax; mov rax,rbp; and rax,7
    mov rcx,rax; pop rax; or rax,rcx; push rax; pop rdi; call dn_b1
.Ldn1499:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_alui:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; mov r12,rsi
    mov r13,rdx; mov rbx,rcx; test rbp,rbp; je .Ldn1504; cmp rbp,5; jne .Ldn1503
.Ldn1504:
    cmp rbx,1; je .Ldn1505; cmp rbx,-1; jne .Ldn1503
.Ldn1505:
    cmp rbx,1; sete al; movzx eax,al; push rax; test rbp,rbp; sete al; movzx eax,al; mov rcx,rax; pop rax
    cmp rax,rcx; setne al; movzx eax,al; push rax; pop rdx; mov edi,255; mov rsi,r12; mov rcx,r13; call dn_ins
    jmp .Ldn1502
.Ldn1503:
    test rbp,rbp; jne .Ldn1506; cmp rbx,128; jne .Ldn1506; mov ebp,5; mov rbx,-128
.Ldn1506:
    mov rdi,rbx; call dn_tiny; test rax,rax; jz .Ldn1507; mov edi,131; mov rsi,r12; mov rdx,rbp; mov rcx,r13
    call dn_ins; mov rdi,rbx; call dn_b1; jmp .Ldn1508
.Ldn1507:
    test r13,r13; jne .Ldn1509; mov rax,r12; test rax,rax; jz .Ldn1510; mov edi,72; call dn_b1
.Ldn1510:
    mov rax,rbp; imul rax,8; add rax,5; push rax; pop rdi; call dn_b1; mov rdi,rbx; call dn_b4; jmp .Ldn1511
.Ldn1509:
    mov edi,129; mov rsi,r12; mov rdx,rbp; mov rcx,r13; call dn_ins; mov rdi,rbx; call dn_b4
.Ldn1511:
.Ldn1508:
.Ldn1502:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_alu:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r12,rdx; mov r13,rcx; cmp r13,400; jne .Ldn1513; mov rdi,rbx; mov rsi,rbp; mov rdx,r12
    mov rcx,qword ptr [dv_simm]; call dn_alui; jmp .Ldn1514
.Ldn1513:
    mov rax,rbx; imul rax,8; add rax,3; push rax; pop rdi; mov rsi,rbp; mov rdx,r12; mov rcx,r13; call dn_ins
.Ldn1514:
    cmp rbx,7; je .Ldn1515; mov rax,r12; mov qword ptr [dv_flagr],rax; mov rax,qword ptr [dv_cn]
    mov qword ptr [dv_flagn],rax; mov rax,rbp; mov qword ptr [dv_flagw],rax
.Ldn1515:
.Ldn1512:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_move:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    cmp rbx,rbp; jne .Ldn1517; jmp .Ldn1516
.Ldn1517:
    cmp rbx,16; jl .Ldn1518; mov edi,137; mov esi,1; mov rdx,rbp; mov rcx,rbx; call dn_ins; jmp .Ldn1519
.Ldn1518:
    mov edi,139; mov rsi,r12; mov rdx,rbx; mov rcx,rbp; call dn_ins
.Ldn1519:
.Ldn1516:
    pop r12; pop rbp; pop rbx; ret
dn_number:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; test rbp,rbp
    jne .Ldn1521; mov edi,51; xor esi,esi; mov rdx,rbx; mov rcx,rbx; call dn_ins; jmp .Ldn1522
.Ldn1521:
    mov rdi,rbp; call dn_tiny; test rax,rax; jz .Ldn1523; mov rax,qword ptr [dv_turn]; test rax,rax
    jnz .Ldn1523; mov edi,106; call dn_b1; mov rdi,rbp; call dn_b1; cmp rbx,8; jl .Ldn1524; mov edi,65
    call dn_b1
.Ldn1524:
    mov rax,rbx; and rax,7; or rax,88; push rax; pop rdi; call dn_b1; jmp .Ldn1525
.Ldn1523:
    test rbp,rbp; jle .Ldn1526; movabs rax,4294967296; cmp rax,rbp; jle .Ldn1526; cmp rbx,8; jl .Ldn1527
    mov edi,65; call dn_b1
.Ldn1527:
    mov rax,rbx; and rax,7; or rax,184; push rax; pop rdi; call dn_b1; mov rdi,rbp; call dn_b4; jmp .Ldn1528
.Ldn1526:
    mov rdi,rbp; call dn_small; test rax,rax; jz .Ldn1529; mov edi,199; mov esi,1; xor edx,edx; mov rcx,rbx
    call dn_ins; mov rdi,rbp; call dn_b4; jmp .Ldn1530
.Ldn1529:
    cmp rbx,8; jl .Ldn1531; mov eax,73; jmp .Ldn1532
.Ldn1531:
    mov eax,72
.Ldn1532:
    push rax; pop rdi; call dn_b1; mov rax,rbx; and rax,7; or rax,184; push rax; pop rdi; call dn_b1
    mov rdi,rbp; call dn_b8
.Ldn1530:
.Ldn1528:
.Ldn1525:
.Ldn1522:
.Ldn1520:
    pop rbp; pop rbx; ret
dn_shift:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r12,rdx; mov r13,rcx; cmp r13,1; jne .Ldn1534; mov edi,209; mov rsi,rbp; mov rdx,rbx; mov rcx,r12
    call dn_ins; jmp .Ldn1535
.Ldn1534:
    mov edi,193; mov rsi,rbp; mov rdx,rbx; mov rcx,r12; call dn_ins; mov rdi,r13; call dn_b1
.Ldn1535:
    mov qword ptr [dv_flagr],-1
.Ldn1533:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_reg_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,qword ptr [dv_cur]; imul rax,64
    add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vreg+rcx*8]; jmp .Ldn1536
.Ldn1536:
    pop rbx; ret
dn_occ:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov r12,rdi; xor ebp,ebp; xor ebx,ebx
    jmp .Ldn1539
.Ldn1538:
    mov rax,r12; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn1541; mov rax,qword ptr [dv_cur]
    imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vreg+rcx*8]; cmp rax,16
    jge .Ldn1541; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_vreg+rcx*8]; mov rcx,rax; mov eax,1; shl rax,cl; or rbp,rax
.Ldn1541:
    add rbx,1
.Ldn1539:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn1538
.Ldn1540:
    mov rax,rbp; jmp .Ldn1537
.Ldn1537:
    pop r12; pop rbp; pop rbx; ret
dn_free:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rdi,rbp; call dn_occ
    or rax,qword ptr [dv_busy]; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn1543; mov eax,1
    jmp .Ldn1544
.Ldn1543:
    xor eax,eax
.Ldn1544:
    jmp .Ldn1542
.Ldn1542:
    pop rbp; pop rbx; ret
dn_take_reg:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,16; jge .Ldn1546; mov eax,1
    mov rcx,rbx; shl rax,cl; or qword ptr [dv_used],rax
.Ldn1546:
    mov rax,rbx; jmp .Ldn1545
.Ldn1545:
    pop rbx; ret
dn_pick:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; mov r13,rsi
    mov rdi,r12; call dn_occ; or rax,qword ptr [dv_busy]; or rax,r13; or rax,16; mov rbp,rax
    mov rax,qword ptr [dv_pn]; sub rax,1; cmp rax,qword ptr [dv_cur]; je .Ldn1548; or rbp,61440
.Ldn1548:
    xor ebx,ebx; jmp .Ldn1550
.Ldn1549:
    mov rax,rbp; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn1552; mov rdi,rbx; call dn_take_reg
    jmp .Ldn1547
.Ldn1552:
    add rbx,1
.Ldn1550:
    cmp rbx,16; jl .Ldn1549
.Ldn1551:
    mov qword ptr [dv_starved],1; xor eax,eax; jmp .Ldn1547
.Ldn1547:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_dest:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; test rbx,rbx
    jl .Ldn1554; mov rdi,rbx; mov rsi,rbp; call dn_free; test rax,rax; jz .Ldn1554; mov rax,rbx; jmp .Ldn1553
.Ldn1554:
    mov rdi,rbp; xor esi,esi; call dn_pick; jmp .Ldn1553
.Ldn1553:
    pop rbp; pop rbx; ret
dn_ext:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; test rax,rax; jge .Ldn1557; mov rdi,rbx; call dn_wide; test rax,rax; jnz .Ldn1557
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn1556
.Ldn1557:
    xor eax,eax; jmp .Ldn1555
.Ldn1556:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1560; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_cls; cmp rax,2; je .Ldn1558
.Ldn1560:
    mov eax,1; jmp .Ldn1559
.Ldn1558:
    xor eax,eax
.Ldn1559:
    jmp .Ldn1555
.Ldn1555:
    pop rbx; ret
dn_fin:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbp,rdi
    mov rbx,rsi; mov r12,rdx; mov r14,rcx; mov rax,r14; test rax,rax; jz .Ldn1562; mov rdi,rbp; call dn_ext
    test rax,rax; jz .Ldn1562; mov r13,r12; test r13,r13; jge .Ldn1563; cmp rbp,65536; jae dense_bounds
    mov rax,[da_aft+rbp*8]; push rax; pop rsi; mov rdi,rbx; call dn_free; test rax,rax; jz .Ldn1564; mov rax,rbx
    jmp .Ldn1565
.Ldn1564:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick
.Ldn1565:
    mov r13,rax
.Ldn1563:
    test r13,r13; jne .Ldn1566; test rbx,rbx; jne .Ldn1566; mov edi,72; call dn_b1; mov edi,152; call dn_b1
    jmp .Ldn1567
.Ldn1566:
    mov edi,99; mov esi,1; mov rdx,r13; mov rcx,rbx; call dn_ins
.Ldn1567:
    mov rax,r13; jmp .Ldn1561
.Ldn1562:
    test r12,r12; jl .Ldn1568; cmp r12,rbx; je .Ldn1568; mov rdi,rbp; call dn_wide; test rax,rax; jnz .Ldn1569
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setl al; movzx eax,al; test rax,rax
    jz .Ldn1570; mov rax,r14
.Ldn1570:
.Ldn1569:
    push rax; pop rdx; mov rdi,r12; mov rsi,rbx; call dn_move; mov rax,r12; jmp .Ldn1561
.Ldn1568:
    mov rax,rbx; jmp .Ldn1561
.Ldn1561:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_uses:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,1; je .Ldn1573; cmp rbx,23; jne .Ldn1572
.Ldn1573:
    xor eax,eax; jmp .Ldn1571
.Ldn1572:
    cmp rbx,2; jne .Ldn1574; mov rdi,rbp; call dn_lv; jmp .Ldn1571
.Ldn1574:
    cmp rbx,15; jne .Ldn1575; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; mov eax,3
    shl rax,cl; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_uses; mov rcx,rax; pop rax; or rax,rcx; jmp .Ldn1571
.Ldn1575:
    cmp rbx,16; je .Ldn1577; cmp rbx,17; jne .Ldn1576
.Ldn1577:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_uses; jmp .Ldn1571
.Ldn1576:
    cmp rbx,8; je .Ldn1579; cmp rbx,9; je .Ldn1579; cmp rbx,13; je .Ldn1579; cmp rbx,25; jne .Ldn1578
.Ldn1579:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_uses; jmp .Ldn1571
.Ldn1578:
    cmp rbx,14; jne .Ldn1580; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_uses; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_uses; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; pop rdi; call dn_uses; mov rcx,rax; pop rax; or rax,rcx; jmp .Ldn1571
.Ldn1580:
    cmp rbx,3; je .Ldn1582; cmp rbx,4; je .Ldn1582; cmp rbx,5; je .Ldn1582; cmp rbx,6; je .Ldn1582; cmp rbx,7
    je .Ldn1582; cmp rbx,10; je .Ldn1582; cmp rbx,11; je .Ldn1582; cmp rbx,12; jne .Ldn1581
.Ldn1582:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_uses; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_uses; mov rcx,rax
    pop rax; or rax,rcx; jmp .Ldn1571
.Ldn1581:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; mov rcx,rax; mov eax,1
    shl rax,cl; sub rax,1; jmp .Ldn1571
.Ldn1571:
    pop rbp; pop rbx; ret
dn_smash:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; mov rbx,rax; mov rdi,rbp; call dn_leaf; test rax,rax; jz .Ldn1584
    xor eax,eax; jmp .Ldn1583
.Ldn1584:
    cmp rbx,18; je .Ldn1586; cmp rbx,19; jne .Ldn1585
.Ldn1586:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_smashes; jmp .Ldn1583
.Ldn1585:
    cmp rbx,15; je .Ldn1588; cmp rbx,16; je .Ldn1588; cmp rbx,17; jne .Ldn1587
.Ldn1588:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_smash; jmp .Ldn1583
.Ldn1587:
    cmp rbx,8; je .Ldn1590; cmp rbx,9; je .Ldn1590; cmp rbx,13; je .Ldn1590; cmp rbx,25; jne .Ldn1589
.Ldn1590:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_smash; jmp .Ldn1583
.Ldn1589:
    cmp rbx,14; jne .Ldn1591; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_smash; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi
    call dn_smash; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; pop rdi; call dn_smash; mov rcx,rax; pop rax; or rax,rcx; jmp .Ldn1583
.Ldn1591:
    cmp rbx,6; je .Ldn1593; cmp rbx,7; jne .Ldn1592
.Ldn1593:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov r12,rax; mov rdi,r12; call dn_smash; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_smash; mov rcx,rax
    pop rax; or rax,rcx; mov r13,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nlo+r12*8]; push rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nhi+r12*8]; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; push rax; pop rcx; pop rdx; pop rsi; mov rdi,rbx; mov r8,r12; call dn_plan; push rax
    pop rdi; call dn_spoils; test rax,rax; jz .Ldn1594; mov rax,r13; or rax,5; jmp .Ldn1595
.Ldn1594:
    mov rax,r13
.Ldn1595:
    jmp .Ldn1583
.Ldn1592:
    cmp rbx,3; je .Ldn1597; cmp rbx,4; je .Ldn1597; cmp rbx,5; je .Ldn1597; cmp rbx,10; je .Ldn1597; cmp rbx,11
    je .Ldn1597; cmp rbx,12; jne .Ldn1596
.Ldn1597:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_smash; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_smash; mov rcx,rax
    pop rax; or rax,rcx; jmp .Ldn1583
.Ldn1596:
    mov eax,4095; jmp .Ldn1583
.Ldn1583:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_smashes:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; xor r12d,r12d; jmp .Ldn1600
.Ldn1599:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,32; je .Ldn1603; cmp rbp,33
    je .Ldn1603; cmp rbp,34; je .Ldn1603; cmp rbp,39; jne .Ldn1602
.Ldn1603:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; mov eax,1; shl rax,cl; push rax
    pop rdi; call dn_occ; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_smash; mov rcx,rax; pop rax; or rax,rcx; or rax,r12; mov r12,rax
.Ldn1602:
    cmp rbp,33; jne .Ldn1604; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,6; je .Ldn1605
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,7; jne .Ldn1604
.Ldn1605:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nc+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rcx; pop rdx; pop rsi; pop rdi
    xor r8d,r8d; call dn_plan; push rax; pop rdi; call dn_spoils; test rax,rax; jz .Ldn1606; mov eax,5
    jmp .Ldn1607
.Ldn1606:
    xor eax,eax
.Ldn1607:
    or rax,r12; mov r12,rax
.Ldn1604:
    cmp rbp,39; jne .Ldn1608; cmp rbx,65536; jae dense_bounds; mov rax,[da_nd+rbx*8]; push rax; pop rdi
    call dn_smashes; or rax,r12; mov r12,rax
.Ldn1608:
    cmp rbp,35; je .Ldn1610; cmp rbp,36; jne .Ldn1609
.Ldn1610:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_smash; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_smash; mov rcx,rax
    pop rax; or rax,rcx; or rax,r12; mov r12,rax
.Ldn1609:
    cmp rbp,37; jne .Ldn1611; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_smash; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_smashes; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nc+rbx*8]; push rax; pop rdi; call dn_smashes; mov rcx,rax; pop rax; or rax,rcx; or rax,r12
    mov r12,rax
.Ldn1611:
    cmp rbp,38; jne .Ldn1612; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_smash; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_smashes; mov rcx,rax; pop rax; or rax,rcx; or rax,r12; mov r12,rax
.Ldn1612:
    cmp rbp,40; je .Ldn1614; cmp rbp,41; je .Ldn1614; cmp rbp,42; je .Ldn1614; cmp rbp,48; jne .Ldn1613
.Ldn1614:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_smash; or rax,r12
    mov r12,rax
.Ldn1613:
    cmp rbp,43; jne .Ldn1615; or r12,4095
.Ldn1615:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn1600:
    mov rax,rbx; test rax,rax; jnz .Ldn1599
.Ldn1601:
    mov rax,r12; jmp .Ldn1598
.Ldn1598:
    pop r12; pop rbp; pop rbx; ret
dn_adr:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov r12,rdi; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; mov r14,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; mov r15,rax; mov rdi,r12; call dn_sure; mov qword ptr [rsp+0],rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+0]
    call dn_split; mov rbx,qword ptr [dv_gterm]; mov rax,qword ptr [dv_gdisp]; mov qword ptr [rsp+8],rax
    mov r13d,4; mov qword ptr [rsp+16],0; mov qword ptr [rsp+24],0; cmp r14,15; jne .Ldn1617; mov rdi,r15
    call dn_reg_of; mov r13,rax; jmp .Ldn1618
.Ldn1617:
    cmp r14,16; je .Ldn1620; cmp r14,35; jne .Ldn1619
.Ldn1620:
    mov rax,qword ptr [dv_tbsize]; mov qword ptr [rsp+24],rax; mov rcx,qword ptr [dv_cur]; cmp rcx,1024
    jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,4; jne .Ldn1621; mov eax,2; jmp .Ldn1622
.Ldn1621:
    mov eax,3
.Ldn1622:
    mov qword ptr [rsp+16],rax; mov rax,qword ptr [rsp+8]; mov rcx,qword ptr [rsp+16]; shl rax,cl
    mov qword ptr [rsp+8],rax; jmp .Ldn1623
.Ldn1619:
    cmp r15,64; jae dense_bounds; mov rax,[da_gsize+r15*8]; mov qword ptr [rsp+24],rax; cmp r15,64
    jae dense_bounds; mov rax,[da_goff+r15*8]; add qword ptr [rsp+8],rax
.Ldn1623:
.Ldn1618:
    mov rbp,-1; mov rax,rbx; test rax,rax; jz .Ldn1624; mov rax,qword ptr [rsp+0]; test rax,rax; jnz .Ldn1626
    mov eax,1; jmp .Ldn1627
.Ldn1626:
    xor eax,eax
.Ldn1627:
    test rax,rax; jz .Ldn1625; mov rdi,rbx; call dn_wide
.Ldn1625:
    push rax; pop rdx; mov rdi,rbx; mov rsi,-1; call dn_ev; mov rbp,rax
.Ldn1624:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+48],rax; test rbp,rbp; jl .Ldn1628; mov eax,1; mov rcx,rbp
    shl rax,cl; or qword ptr [dv_busy],rax
.Ldn1628:
    mov rax,qword ptr [rsp+0]; test rax,rax; jnz .Ldn1629; mov rdi,rbx; call dn_wide; mov qword ptr [rsp+32],rax
    cmp r14,15; jne .Ldn1630; mov rax,r15; add rax,1; push rax; pop rdi; call dn_reg_of; push rax; pop rcx
    mov edi,7; mov rsi,qword ptr [rsp+32]; mov rdx,rbp; call dn_alu; jmp .Ldn1631
.Ldn1630:
    mov edi,7; mov rsi,qword ptr [rsp+32]; mov rdx,rbp; mov rcx,qword ptr [rsp+24]; call dn_alui
.Ldn1631:
    mov edi,3; call dn_trap
.Ldn1629:
    cmp r13,16; jl .Ldn1632; mov rax,rbx; test rax,rax; jz .Ldn1633; cmp rbx,65536; jae dense_bounds
    mov rax,[da_aft+rbx*8]; jmp .Ldn1634
.Ldn1633:
    cmp r12,65536; jae dense_bounds; mov rax,[da_aft+r12*8]
.Ldn1634:
    push rax; pop rdi; xor esi,esi; call dn_pick; mov qword ptr [rsp+40],rax; mov rdi,qword ptr [rsp+40]
    mov rsi,r13; mov edx,1; call dn_move; mov r13,qword ptr [rsp+40]
.Ldn1632:
    mov rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax; mov rdi,r13; mov rsi,rbp
    mov rdx,qword ptr [rsp+16]; mov rcx,qword ptr [rsp+8]; call dn_at_mem
.Ldn1616:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_src2:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov r12,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,1; jne .Ldn1636; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn1636
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov qword ptr [dv_simm],rax; mov eax,400
    jmp .Ldn1635
.Ldn1636:
    cmp rbp,2; jne .Ldn1637; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_reg_of; cmp rax,16; jl .Ldn1637; mov rax,r12; test rax,rax; jz .Ldn1638; mov rdi,rbx; call dn_ext
    test rax,rax; jnz .Ldn1637
.Ldn1638:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; jmp .Ldn1635
.Ldn1637:
    cmp rbp,16; jne .Ldn1639; mov rax,r12; test rax,rax; jz .Ldn1640; mov rcx,qword ptr [dv_cur]; cmp rcx,1024
    jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,8; jne .Ldn1639
.Ldn1640:
    mov rdi,rbx; call dn_adr; mov eax,300; jmp .Ldn1635
.Ldn1639:
    cmp rbp,23; jne .Ldn1641; mov eax,200; jmp .Ldn1635
.Ldn1641:
    mov rdi,rbx; mov rsi,-1; mov rdx,r12; call dn_ev; jmp .Ldn1635
.Ldn1635:
    pop r12; pop rbp; pop rbx; ret
dn_pair:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov r12,rdi; mov rbp,rsi; mov r13,rdx; mov r15,qword ptr [dv_busy]; mov rdi,r12; call dn_leaf; test rax,rax
    jz .Ldn1643; mov rdi,rbp; call dn_leaf; test rax,rax; jnz .Ldn1643; mov rdi,rbp; mov rsi,-1; mov rdx,r13
    call dn_ev; mov r14,rax; mov eax,1; mov rcx,r14; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,r12
    mov rsi,-1; mov rdx,r13; call dn_ev; mov rbx,rax; jmp .Ldn1644
.Ldn1643:
    mov rbx,-1; mov rdi,rbp; call dn_smash; test rax,rax; jz .Ldn1645; cmp r12,65536; jae dense_bounds
    mov rax,[da_aft+r12*8]; push rax; mov rdi,rbp; call dn_smash; push rax; pop rsi; pop rdi; call dn_pick
    mov rbx,rax
.Ldn1645:
    mov rdi,r12; mov rsi,rbx; mov rdx,r13; call dn_ev; mov rbx,rax; mov eax,1; mov rcx,rbx; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,rbp; mov rsi,-1; mov rdx,r13; call dn_ev; mov r14,rax
.Ldn1644:
    mov rax,r15; mov qword ptr [dv_busy],rax; mov rax,rbx; mov qword ptr [dv_px],rax; mov rax,r14
    mov qword ptr [dv_py],rax
.Ldn1642:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_address:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12d,141
    mov rdi,r12; mov rsi,rbp; mov rdx,rbx; xor ecx,ecx; call dn_mem
.Ldn1646:
    pop r12; pop rbp; pop rbx; ret
dn_total_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov r14,rdi; mov qword ptr [rsp+16],rsi; mov rdi,r14; call dn_wide; mov r13,rax
    mov rbp,qword ptr [dv_lbase]; mov r12,qword ptr [dv_lindex]; mov rax,qword ptr [dv_lscale]
    mov qword ptr [rsp+8],rax; mov r15,qword ptr [dv_ldisp]; mov rax,r12; test rax,rax; jnz .Ldn1648
    mov rdi,rbp; mov rsi,-1; mov rdx,r13; call dn_ev; mov qword ptr [rsp+0],rax; mov rbx,qword ptr [rsp+16]
    test rbx,rbx; jge .Ldn1649; cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; push rax; pop rsi
    mov rdi,qword ptr [rsp+0]; call dn_free; test rax,rax; jz .Ldn1650; mov rax,qword ptr [rsp+0]; jmp .Ldn1651
.Ldn1650:
    cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; push rax; pop rdi; xor esi,esi; call dn_pick
.Ldn1651:
    mov rbx,rax
.Ldn1649:
    cmp rbx,qword ptr [rsp+0]; jne .Ldn1652; xor edi,edi; mov rsi,r13; mov rdx,rbx; mov rcx,r15; call dn_alui
    mov rdi,rbx; mov rsi,r13; call dn_flags; jmp .Ldn1653
.Ldn1652:
    mov rdi,qword ptr [rsp+0]; mov rsi,-1; xor edx,edx; mov rcx,r15; call dn_at_mem; mov rdi,rbx; mov rsi,r13
    call dn_address
.Ldn1653:
    mov rax,rbx; jmp .Ldn1647
.Ldn1648:
    mov rdi,rbp; mov rsi,r12; mov rdx,r13; call dn_pair; mov rbp,qword ptr [dv_px]; mov r12,qword ptr [dv_py]
    mov rbx,qword ptr [rsp+16]; test rbx,rbx; jge .Ldn1654; cmp r14,65536; jae dense_bounds
    mov rax,[da_aft+r14*8]; push rax; pop rsi; mov rdi,rbp; call dn_free; test rax,rax; jz .Ldn1655; mov rax,rbp
    jmp .Ldn1656
.Ldn1655:
    cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; push rax; pop rsi; mov rdi,r12; call dn_free
    test rax,rax; jz .Ldn1657; mov rax,r12; jmp .Ldn1658
.Ldn1657:
    cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; push rax; pop rdi; xor esi,esi; call dn_pick
.Ldn1658:
.Ldn1656:
    mov rbx,rax
.Ldn1654:
    cmp qword ptr [rsp+8],0; jne .Ldn1659; test r15,r15; jne .Ldn1659; cmp rbx,rbp; je .Ldn1660; cmp rbx,r12
    jne .Ldn1659
.Ldn1660:
    cmp rbx,rbp; jne .Ldn1661; mov rax,r12; jmp .Ldn1662
.Ldn1661:
    mov rax,rbp
.Ldn1662:
    push rax; pop rcx; xor edi,edi; mov rsi,r13; mov rdx,rbx; call dn_alu; mov rax,rbx; jmp .Ldn1647
.Ldn1659:
    cmp qword ptr [rsp+8],0; jne .Ldn1663; mov rax,rbp; and rax,7; cmp rax,5; jne .Ldn1663; test r15,r15
    jne .Ldn1663; mov rbp,qword ptr [dv_py]; mov r12,qword ptr [dv_px]
.Ldn1663:
    mov rdi,rbp; mov rsi,r12; mov rdx,qword ptr [rsp+8]; mov rcx,r15; call dn_at_mem; mov rdi,rbx; mov rsi,r13
    call dn_address; mov rax,rbx; jmp .Ldn1647
.Ldn1647:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_flags:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbx
    mov qword ptr [dv_flagr],rax; mov rax,qword ptr [dv_cn]; mov qword ptr [dv_flagn],rax; mov rax,rbp
    mov qword ptr [dv_flagw],rax
.Ldn1664:
    pop rbp; pop rbx; ret
dn_math:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov r14,rdi; mov qword ptr [rsp+0],rsi; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]
    mov qword ptr [rsp+8],rax; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov r15,rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_nb+r14*8]; mov rbx,rax; mov rdi,r14; call dn_wide; mov r12,rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; mov qword ptr [rsp+24],rax; cmp qword ptr [rsp+8],3
    jne .Ldn1666; mov rdi,r14; call dn_lea; test rax,rax; jz .Ldn1666; mov rdi,r14; mov rsi,qword ptr [rsp+0]
    call dn_total_of; jmp .Ldn1665
.Ldn1666:
    cmp qword ptr [rsp+8],5; jne .Ldn1667; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1
    jne .Ldn1667; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi; call dn_small
    test rax,rax; jz .Ldn1667; mov rdi,r14; mov rsi,qword ptr [rsp+0]; call dn_times; jmp .Ldn1665
.Ldn1667:
    mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn1668; mov rdi,rbx; call dn_leaf; test rax,rax; jnz .Ldn1668
    cmp qword ptr [rsp+8],4; je .Ldn1668; cmp r14,65536; jae dense_bounds; mov rax,[da_nb+r14*8]; mov r15,rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov rbx,rax
.Ldn1668:
    cmp qword ptr [rsp+8],5; jne .Ldn1669; mov eax,4015; jmp .Ldn1670
.Ldn1669:
    cmp qword ptr [rsp+8],4; jne .Ldn1671; mov eax,43; jmp .Ldn1672
.Ldn1671:
    mov eax,3
.Ldn1672:
.Ldn1670:
    mov qword ptr [rsp+48],rax; mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn1673; mov rdi,rbx; call dn_leaf
    test rax,rax; jnz .Ldn1673; mov rdi,rbx; mov rsi,-1; mov rdx,r12; call dn_ev; mov r13,rax; mov rdi,r14
    call dn_noov; test rax,rax; jz .Ldn1674; mov rdi,r13; mov rsi,qword ptr [rsp+24]; call dn_free; test rax,rax
    jz .Ldn1674; mov edi,247; mov rsi,r12; mov edx,3; mov rcx,r13; call dn_ins; mov rax,qword ptr [dv_busy]
    mov qword ptr [rsp+32],rax; mov eax,1; mov rcx,r13; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,r15
    mov rsi,r12; call dn_src2; push rax; pop rcx; xor edi,edi; mov rsi,r12; mov rdx,r13; call dn_alu
    mov rax,qword ptr [rsp+32]; mov qword ptr [dv_busy],rax; mov rax,r13; jmp .Ldn1665
.Ldn1674:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+32],rax; mov eax,1; mov rcx,r13; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+24]; call dn_dest; mov rbp,rax
    mov rdi,r15; mov rsi,rbp; mov rdx,r12; call dn_ev; mov qword ptr [rsp+40],rax; mov rdi,qword ptr [rsp+48]
    mov rsi,r12; mov rdx,rbp; mov rcx,r13; call dn_ins; mov rax,qword ptr [rsp+32]; mov qword ptr [dv_busy],rax
    jmp .Ldn1675
.Ldn1673:
    mov rdi,rbx; call dn_leaf; test rax,rax; jz .Ldn1676; mov rdi,rbx; call dn_lv; jmp .Ldn1677
.Ldn1676:
    xor eax,eax
.Ldn1677:
    or rax,qword ptr [rsp+24]; mov qword ptr [rsp+16],rax; mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn1678
    mov rdi,r15; mov rsi,-1; mov rdx,r12; call dn_ev; mov r13,rax; cmp qword ptr [rsp+8],4; je .Ldn1679
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1679; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16; jge .Ldn1679
    mov rax,r12; test rax,rax; jz .Ldn1680; mov rdi,rbx; call dn_ext; test rax,rax; jnz .Ldn1679
.Ldn1680:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of
    cmp rax,qword ptr [rsp+0]; je .Ldn1681; cmp qword ptr [rsp+0],0; jge .Ldn1679; mov rdi,r13
    mov rsi,qword ptr [rsp+16]; call dn_free; test rax,rax; jnz .Ldn1679
.Ldn1681:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; push rax
    mov rdi,r15; call dn_lv; or rax,qword ptr [rsp+32]; push rax; pop rsi; pop rdi; call dn_free; test rax,rax
    jz .Ldn1679; cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; mov rbx,rax; cmp r14,65536
    jae dense_bounds; mov rax,[da_nb+r14*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    push rax; pop rdi; call dn_reg_of; mov r13,rax; mov rdi,rbx; call dn_lv; or rax,qword ptr [rsp+24]
    mov qword ptr [rsp+16],rax
.Ldn1679:
    cmp qword ptr [rsp+0],0; jl .Ldn1682; mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+16]; call dn_free
    test rax,rax; jz .Ldn1682; mov rbp,qword ptr [rsp+0]; jmp .Ldn1683
.Ldn1682:
    mov rdi,r13; mov rsi,qword ptr [rsp+16]; call dn_free; test rax,rax; jz .Ldn1684; mov rbp,r13; jmp .Ldn1685
.Ldn1684:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick; mov rbp,rax
.Ldn1685:
.Ldn1683:
    mov rax,r12; test rax,rax; jnz .Ldn1686; cmp r15,65536; jae dense_bounds; mov rax,[da_nlo+r15*8]
    test rax,rax; setge al; movzx eax,al; test rax,rax; jz .Ldn1687; mov rdi,r15; call dn_wide
.Ldn1687:
.Ldn1686:
    push rax; pop rdx; mov rdi,rbp; mov rsi,r13; call dn_move; jmp .Ldn1688
.Ldn1678:
    mov rbp,-1; mov rdi,rbx; call dn_smash; test rax,rax; jz .Ldn1689; cmp r15,65536; jae dense_bounds
    mov rax,[da_aft+r15*8]; push rax; mov rdi,rbx; call dn_smash; push rax; pop rsi; pop rdi; call dn_pick
    mov rbp,rax; jmp .Ldn1690
.Ldn1689:
    cmp qword ptr [rsp+0],0; jl .Ldn1691; cmp r15,65536; jae dense_bounds; mov rax,[da_aft+r15*8]; push rax
    pop rsi; mov rdi,qword ptr [rsp+0]; call dn_free; test rax,rax; jz .Ldn1691; mov rbp,qword ptr [rsp+0]
.Ldn1691:
.Ldn1690:
    mov rdi,r15; mov rsi,rbp; mov rdx,r12; call dn_ev; mov r13,rax; mov rbp,r13; mov rdi,r13
    mov rsi,qword ptr [rsp+16]; call dn_free; test rax,rax; jnz .Ldn1692; mov rdi,qword ptr [rsp+0]
    mov rsi,qword ptr [rsp+16]; call dn_dest; mov rbp,rax; mov rdi,rbp; mov rsi,r13; mov rdx,r12; call dn_move
.Ldn1692:
.Ldn1688:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+32],rax; mov eax,1; mov rcx,rbp; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,rbx; mov rsi,r12; call dn_src2; mov qword ptr [rsp+40],rax
    cmp qword ptr [rsp+40],400; jne .Ldn1693; cmp qword ptr [rsp+8],4; jne .Ldn1694; mov eax,5; jmp .Ldn1695
.Ldn1694:
    xor eax,eax
.Ldn1695:
    push rax; pop rdi; mov rsi,r12; mov rdx,rbp; mov ecx,400; call dn_alu; jmp .Ldn1696
.Ldn1693:
    mov rdi,qword ptr [rsp+48]; mov rsi,r12; mov rdx,rbp; mov rcx,qword ptr [rsp+40]; call dn_ins
.Ldn1696:
    mov rax,qword ptr [rsp+32]; mov qword ptr [dv_busy],rax
.Ldn1675:
    mov rdi,r14; call dn_noov; test rax,rax; jnz .Ldn1697; xor edi,edi; call dn_trap; jmp .Ldn1698
.Ldn1697:
    cmp qword ptr [rsp+8],5; je .Ldn1699; mov rax,r12; test rax,rax; jnz .Ldn1700; mov rdi,r15; call dn_wide
    test rax,rax; jnz .Ldn1699; mov rdi,rbx; call dn_wide; test rax,rax; jnz .Ldn1699
.Ldn1700:
    mov rdi,rbp; mov rsi,r12; call dn_flags; jmp .Ldn1701
.Ldn1699:
    mov rdi,-1; mov rsi,r12; call dn_flags
.Ldn1701:
.Ldn1698:
    mov rax,rbp; jmp .Ldn1665
.Ldn1665:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_log2:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; xor ebx,ebx; jmp .Ldn1704
.Ldn1703:
    add rbx,1
.Ldn1704:
    mov eax,1; mov rcx,rbx; shl rax,cl; cmp rax,rbp; jl .Ldn1703
.Ldn1705:
    mov rax,rbx; jmp .Ldn1702
.Ldn1702:
    pop rbp; pop rbx; ret
dn_times:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov r13,rdi; mov r15,rsi; mov rdi,r13; call dn_wide; mov r14,rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_nb+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rbx,rax
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; push rax; pop rdi; mov rsi,-1; mov rdx,r14
    call dn_ev; mov r12,rax; mov rbp,r15; test rbp,rbp; jge .Ldn1707; cmp r13,65536; jae dense_bounds
    mov rax,[da_aft+r13*8]; push rax; pop rsi; mov rdi,r12; call dn_free; test rax,rax; jz .Ldn1708; mov rax,r12
    jmp .Ldn1709
.Ldn1708:
    cmp r13,65536; jae dense_bounds; mov rax,[da_aft+r13*8]; push rax; pop rdi; xor esi,esi; call dn_pick
.Ldn1709:
    mov rbp,rax
.Ldn1707:
    mov rdi,r13; call dn_noov; test rax,rax; jz .Ldn1710; cmp rbx,3; je .Ldn1711; cmp rbx,5; je .Ldn1711
    cmp rbx,9; jne .Ldn1710
.Ldn1711:
    cmp rbx,3; jne .Ldn1712; mov eax,1; jmp .Ldn1713
.Ldn1712:
    cmp rbx,5; jne .Ldn1714; mov eax,2; jmp .Ldn1715
.Ldn1714:
    mov eax,3
.Ldn1715:
.Ldn1713:
    push rax; pop rdx; mov rdi,r12; mov rsi,r12; xor ecx,ecx; call dn_at_mem; mov rdi,rbp; mov rsi,r14
    call dn_address; mov rax,rbp; jmp .Ldn1706
.Ldn1710:
    mov rdi,r13; call dn_noov; test rax,rax; jz .Ldn1716; cmp rbx,2; jne .Ldn1716; cmp rbp,r12; je .Ldn1716
    mov rdi,r12; mov rsi,r12; xor edx,edx; xor ecx,ecx; call dn_at_mem; mov rdi,rbp; mov rsi,r14
    call dn_address; mov rax,rbp; jmp .Ldn1706
.Ldn1716:
    mov rdi,r13; call dn_noov; test rax,rax; jz .Ldn1717; test rbx,rbx; jle .Ldn1717; mov rax,rbx; sub rax,1
    and rax,rbx; test rax,rax; jnz .Ldn1717; mov rdi,rbp; mov rsi,r12; mov rdx,r14; call dn_move; cmp rbx,1
    jle .Ldn1718; mov rdi,rbx; call dn_log2; push rax; pop rcx; mov edi,4; mov rsi,r14; mov rdx,rbp
    call dn_shift
.Ldn1718:
    mov rax,rbp; jmp .Ldn1706
.Ldn1717:
    mov rdi,rbx; call dn_tiny; test rax,rax; jz .Ldn1719; mov edi,107; mov rsi,r14; mov rdx,rbp; mov rcx,r12
    call dn_ins; mov rdi,rbx; call dn_b1; jmp .Ldn1720
.Ldn1719:
    mov edi,105; mov rsi,r14; mov rdx,rbp; mov rcx,r12; call dn_ins; mov rdi,rbx; call dn_b4
.Ldn1720:
    mov rdi,r13; call dn_noov; test rax,rax; jnz .Ldn1721; xor edi,edi; call dn_trap
.Ldn1721:
    mov rax,rbp; jmp .Ldn1706
.Ldn1706:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_divide:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    sub rsp,120; mov qword ptr [rsp+24],rdi; mov qword ptr [rsp+32],rsi; mov qword ptr [rsp+56],rdx
    mov qword ptr [rsp+40],rcx; mov qword ptr [rsp+16],r8; mov rbp,r9; mov qword ptr [rsp+0],r10; mov r15,r11
    mov qword ptr [rsp+64],rax; mov rdi,qword ptr [rsp+24]; mov rsi,qword ptr [rsp+32]
    mov rdx,qword ptr [rsp+56]; mov rcx,qword ptr [rsp+16]; mov r8,qword ptr [rsp+40]; call dn_plan
    mov qword ptr [rsp+8],rax; cmp qword ptr [rsp+56],2147483647; setg al; movzx eax,al; test rax,rax
    jnz .Ldn1723; cmp qword ptr [rsp+32],-2147483648; setl al; movzx eax,al
.Ldn1723:
    mov r14,rax; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov r12,rax
    mov rax,qword ptr [dv_mmul]; mov qword ptr [rsp+80],rax; mov rax,qword ptr [dv_mshift]
    mov qword ptr [rsp+88],rax; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+48],rax; cmp qword ptr [rsp+8],5
    jne .Ldn1724; mov rax,qword ptr [dv_dqp]; cmp rax,qword ptr [dv_cn]; jne .Ldn1724
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1724
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    cmp rax,qword ptr [dv_dqy]; jne .Ldn1724; mov rax,qword ptr [rsp+40]; test rax,rax; jz .Ldn1725
    mov rcx,qword ptr [rsp+40]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; sete al
    movzx eax,al; test rax,rax; jz .Ldn1727; mov rcx,qword ptr [rsp+40]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; cmp rax,qword ptr [dv_dqx]; sete al; movzx eax,al
.Ldn1727:
    jmp .Ldn1726
.Ldn1725:
    mov rax,qword ptr [dv_dqo]; cmp rax,qword ptr [dv_dqx]; sete al; movzx eax,al
.Ldn1726:
    test rax,rax; jz .Ldn1724; call dn_used_ad; cmp qword ptr [rsp+24],7; jne .Ldn1728; mov eax,2; jmp .Ldn1729
.Ldn1728:
    xor eax,eax
.Ldn1729:
    jmp .Ldn1722
.Ldn1724:
    cmp qword ptr [rsp+8],1; je .Ldn1731; cmp qword ptr [rsp+8],2; jne .Ldn1730
.Ldn1731:
    mov rbx,qword ptr [rsp+0]; test rbx,rbx; jge .Ldn1732; mov rdi,rbp; mov rsi,r15; call dn_free; test rax,rax
    jz .Ldn1733; mov rax,rbp; jmp .Ldn1734
.Ldn1733:
    mov rdi,r15; xor esi,esi; call dn_pick
.Ldn1734:
    mov rbx,rax
.Ldn1732:
    cmp qword ptr [rsp+8],1; jne .Ldn1735; sub r12,1; cmp r12,255; jne .Ldn1736; mov edi,4022; mov rsi,rbx
    mov rdx,rbp; call dn_insb; mov rax,rbx; jmp .Ldn1722
.Ldn1736:
    mov rdi,r12; call dn_small; test rax,rax; jz .Ldn1737; xor eax,eax; jmp .Ldn1738
.Ldn1737:
    mov eax,1
.Ldn1738:
    push rax; pop rdx; mov rdi,rbx; mov rsi,rbp; call dn_move; mov rdi,r12; call dn_small; test rax,rax
    jz .Ldn1739; mov edi,4; xor esi,esi; mov rdx,rbx; mov rcx,r12; call dn_alui; mov rdi,rbx; xor esi,esi
    call dn_flags; jmp .Ldn1740
.Ldn1739:
    mov rax,r12; add rax,1; push rax; pop rdi; call dn_log2; mov rcx,rax; mov eax,64; sub rax,rcx; push rax
    pop rcx; mov edi,4; mov esi,1; mov rdx,rbx; call dn_shift; mov rax,r12; add rax,1; push rax; pop rdi
    call dn_log2; mov rcx,rax; mov eax,64; sub rax,rcx; push rax; pop rcx; mov edi,5; mov esi,1; mov rdx,rbx
    call dn_shift
.Ldn1740:
    jmp .Ldn1741
.Ldn1735:
    mov rax,r14; test rax,rax; jnz .Ldn1742; cmp r12,2147483647; setg al; movzx eax,al
.Ldn1742:
    mov r14,rax; mov rdi,rbx; mov rsi,rbp; mov rdx,r14; call dn_move; mov rdi,r12; call dn_log2; push rax
    pop rcx; mov edi,5; mov rsi,r14; mov rdx,rbx; call dn_shift
.Ldn1741:
    mov rax,rbx; jmp .Ldn1722
.Ldn1730:
    cmp qword ptr [rsp+8],6; jne .Ldn1743; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1744; mov rdi,qword ptr [rsp+16]; call dn_lv; jmp .Ldn1745
.Ldn1744:
    xor eax,eax
.Ldn1745:
    or rax,r15; mov qword ptr [rsp+72],rax; cmp qword ptr [rsp+0],0; jl .Ldn1746; mov rdi,qword ptr [rsp+0]
    mov rsi,qword ptr [rsp+72]; call dn_free; test rax,rax; jz .Ldn1746; mov rax,qword ptr [rsp+0]; jmp .Ldn1747
.Ldn1746:
    mov rdi,rbp; mov rsi,qword ptr [rsp+72]; call dn_free; test rax,rax; jz .Ldn1748; mov rax,rbp; jmp .Ldn1749
.Ldn1748:
    mov rdi,qword ptr [rsp+72]; xor esi,esi; call dn_pick
.Ldn1749:
.Ldn1747:
    mov rbx,rax; mov rdi,rbx; mov rsi,rbp; mov rdx,r14; call dn_move; mov eax,1; mov rcx,rbx; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+72]; xor esi,esi; call dn_pick; mov r13,rax
    mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn1750
    xor eax,eax; sub rax,r12; push rax; pop rcx; mov rdi,rbx; mov rsi,-1; xor edx,edx; call dn_at_mem
    mov rdi,r13; mov rsi,r14; call dn_address; mov edi,7; mov rsi,r14; mov rdx,rbx; mov rcx,r12; call dn_alui
    jmp .Ldn1751
.Ldn1750:
    mov rdi,r13; mov rsi,rbx; mov rdx,r14; call dn_move; mov rdi,qword ptr [rsp+16]; mov rsi,r14; call dn_src2
    push rax; pop rcx; mov edi,5; mov rsi,r14; mov rdx,r13; call dn_alu
.Ldn1751:
    mov edi,3907; mov rsi,r14; mov rdx,rbx; mov rcx,r13; call dn_ins; mov rax,qword ptr [rsp+48]
    mov qword ptr [dv_busy],rax; mov rax,rbx; jmp .Ldn1722
.Ldn1743:
    cmp qword ptr [rsp+8],7; jne .Ldn1752; mov eax,1; mov rcx,rbp; shl rax,cl; or qword ptr [dv_busy],rax
    mov rdi,r15; xor esi,esi; call dn_pick; mov r13,rax; mov rax,r14; test rax,rax; jz .Ldn1753; mov eax,63
    jmp .Ldn1754
.Ldn1753:
    mov eax,31
.Ldn1754:
    mov qword ptr [rsp+96],rax; mov rdi,r13; mov rsi,rbp; mov rdx,r14; call dn_move; cmp r12,2; jle .Ldn1755
    mov edi,7; mov rsi,r14; mov rdx,r13; mov rcx,qword ptr [rsp+96]; call dn_shift
.Ldn1755:
    mov rax,qword ptr [rsp+96]; add rax,1; push rax; mov rdi,r12; call dn_log2; mov rcx,rax; pop rax
    sub rax,rcx; push rax; pop rcx; mov edi,5; mov rsi,r14; mov rdx,r13; call dn_shift; mov eax,1; mov rcx,r13
    shl rax,cl; or qword ptr [dv_busy],rax; cmp qword ptr [rsp+24],6; jne .Ldn1756; xor edi,edi; mov rsi,r14
    mov rdx,r13; mov rcx,rbp; call dn_alu; mov rdi,r12; call dn_log2; push rax; pop rcx; mov edi,7; mov rsi,r14
    mov rdx,r13; call dn_shift; mov rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax; mov rax,r13
    jmp .Ldn1722
.Ldn1756:
    mov eax,1; mov rcx,r13; shl rax,cl; or rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax
    cmp qword ptr [rsp+0],0; jl .Ldn1757; mov rdi,qword ptr [rsp+0]; mov rsi,r15; call dn_free; test rax,rax
    jz .Ldn1757; mov rax,qword ptr [rsp+0]; jmp .Ldn1758
.Ldn1757:
    mov rdi,rbp; mov rsi,r15; call dn_free; test rax,rax; jz .Ldn1759; mov rax,rbp; jmp .Ldn1760
.Ldn1759:
    mov rdi,r15; xor esi,esi; call dn_pick
.Ldn1760:
.Ldn1758:
    mov rbx,rax; mov rdi,rbp; mov rsi,r13; xor edx,edx; xor ecx,ecx; call dn_at_mem; mov rdi,rbx; mov rsi,r14
    call dn_address; mov rax,r12; sub rax,1; push rax; pop rcx; mov edi,4; xor esi,esi; mov rdx,rbx
    call dn_alui; mov edi,5; xor esi,esi; mov rdx,rbx; mov rcx,r13; call dn_alu; mov rax,qword ptr [rsp+48]
    mov qword ptr [dv_busy],rax; mov rax,rbx; jmp .Ldn1722
.Ldn1752:
    cmp qword ptr [rsp+8],3; jne .Ldn1761; cmp qword ptr [rsp+24],7; jne .Ldn1761; cmp qword ptr [rsp+32],0
    jge .Ldn1761; mov eax,64; imul rax,r12; cmp rax,qword ptr [rsp+56]; jl .Ldn1761; cmp r12,1073741824
    jge .Ldn1761; mov rax,qword ptr [dv_turn]; test rax,rax; jz .Ldn1761; mov eax,1; mov rcx,rbp; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,r15; xor esi,esi; call dn_pick; mov r13,rax; mov eax,1; mov rcx,r13
    shl rax,cl; or rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax; cmp qword ptr [rsp+0],0; jl .Ldn1762
    mov rdi,qword ptr [rsp+0]; mov rsi,r15; call dn_free; test rax,rax; jz .Ldn1762; mov rax,qword ptr [rsp+0]
    jmp .Ldn1763
.Ldn1762:
    mov rdi,rbp; mov rsi,r15; call dn_free; test rax,rax; jz .Ldn1764; mov rax,rbp; jmp .Ldn1765
.Ldn1764:
    mov rdi,r15; xor esi,esi; call dn_pick
.Ldn1765:
.Ldn1763:
    mov rbx,rax; call dn_label; mov qword ptr [rsp+104],rax; call dn_label; mov qword ptr [rsp+112],rax
    mov eax,2; imul rax,r12; push rax; pop rcx; mov edi,7; xor esi,esi; mov rdx,rbp; call dn_alui; mov edi,2
    mov rsi,qword ptr [rsp+104]; call dn_branch_to; mov rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax
    mov rdi,qword ptr [rsp+24]; mov rsi,qword ptr [rsp+32]; mov rdx,rbp; mov rcx,r12; mov r8,qword ptr [rsp+80]
    mov r9,qword ptr [rsp+88]; mov r10,rbx; mov r11,r15; mov rax,qword ptr [rsp+64]; call dn_divide_by_product
    mov qword ptr [rsp+40],rax; mov rdi,rbx; mov rsi,qword ptr [rsp+40]; mov rdx,qword ptr [rsp+64]
    call dn_move; mov edi,16; mov rsi,qword ptr [rsp+112]; call dn_branch_to; mov rdi,qword ptr [rsp+104]
    call dn_here; mov rdi,rbx; mov rsi,rbp; xor edx,edx; call dn_move; xor eax,eax; sub rax,r12; push rax
    pop rcx; mov rdi,rbx; mov rsi,-1; xor edx,edx; call dn_at_mem; mov rdi,r13; xor esi,esi; call dn_address
    mov edi,7; xor esi,esi; mov rdx,rbx; mov rcx,r12; call dn_alui; mov edi,3907; xor esi,esi; mov rdx,rbx
    mov rcx,r13; call dn_ins; mov rdi,qword ptr [rsp+112]; call dn_here; mov rax,qword ptr [rsp+48]
    mov qword ptr [dv_busy],rax; mov rax,rbx; jmp .Ldn1722
.Ldn1761:
    cmp qword ptr [rsp+8],3; jne .Ldn1766; mov rdi,qword ptr [rsp+24]; mov rsi,qword ptr [rsp+32]; mov rdx,rbp
    mov rcx,r12; mov r8,qword ptr [rsp+80]; mov r9,qword ptr [rsp+88]; mov r10,qword ptr [rsp+0]; mov r11,r15
    mov rax,qword ptr [rsp+64]; call dn_divide_by_product; jmp .Ldn1722
.Ldn1766:
    cmp qword ptr [rsp+8],4; je .Ldn1768; cmp qword ptr [rsp+8],8; jne .Ldn1767
.Ldn1768:
    mov rdi,qword ptr [rsp+24]; mov rsi,qword ptr [rsp+32]; mov rdx,rbp; mov rcx,r12; mov r8,qword ptr [rsp+80]
    mov r9,qword ptr [rsp+88]; mov r10,qword ptr [rsp+0]; mov r11,r15; mov rax,qword ptr [rsp+64]
    call dn_divide_high; jmp .Ldn1722
.Ldn1767:
    mov rdi,qword ptr [rsp+24]; mov rsi,qword ptr [rsp+32]; mov rdx,qword ptr [rsp+56]
    mov rcx,qword ptr [rsp+40]; mov r8,qword ptr [rsp+16]; mov r9,rbp; mov r10,qword ptr [rsp+0]; mov r11,r15
    call dn_hardware; jmp .Ldn1722
.Ldn1722:
    add rsp,120; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_divide_by_product:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,48
    mov qword ptr [rsp+0],rdi; mov r13,rsi; mov r12,rdx; mov qword ptr [rsp+8],rcx; mov rbp,r8
    mov qword ptr [rsp+16],r9; mov qword ptr [rsp+24],r10; mov r14,r11; mov qword ptr [rsp+32],rax
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov eax,1; test rax,rax; jz .Ldn1770; mov eax,1
    mov rcx,r12; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,r14; xor esi,esi; call dn_pick; mov rbx,rax
    mov rdi,rbp; call dn_small; test rax,rax; jz .Ldn1771; mov rdi,rbp; call dn_tiny; test rax,rax; jz .Ldn1772
    mov eax,107; jmp .Ldn1773
.Ldn1772:
    mov eax,105
.Ldn1773:
    push rax; pop rdi; mov esi,1; mov rdx,rbx; mov rcx,r12; call dn_ins; mov rdi,rbp; call dn_tiny; test rax,rax
    jz .Ldn1774; mov rdi,rbp; call dn_b1; jmp .Ldn1775
.Ldn1774:
    mov rdi,rbp; call dn_b4
.Ldn1775:
    jmp .Ldn1776
.Ldn1771:
    mov rdi,rbx; mov rsi,rbp; call dn_number; mov edi,4015; mov esi,1; mov rdx,rbx; mov rcx,r12; call dn_ins
.Ldn1776:
    test r13,r13; jge .Ldn1777; mov eax,7; jmp .Ldn1778
.Ldn1777:
    mov eax,5
.Ldn1778:
    push rax; pop rdi; mov esi,1; mov rdx,rbx; mov rcx,qword ptr [rsp+16]; call dn_shift; mov eax,1; mov rcx,rbx
    shl rax,cl; or qword ptr [dv_busy],rax; test r13,r13; jge .Ldn1779; mov rdi,r14; xor esi,esi; call dn_pick
    mov r15,rax; mov rdi,r15; mov rsi,r12; mov edx,1; call dn_move; mov edi,5; mov esi,1; mov rdx,r15
    mov ecx,63; call dn_shift; xor edi,edi; mov esi,1; mov rdx,rbx; mov rcx,r15; call dn_alu
.Ldn1779:
    mov rax,qword ptr [rsp+40]; mov qword ptr [dv_busy],rax; mov rax,qword ptr [rsp+32]; test rax,rax
    jz .Ldn1780; test r13,r13; setl al; movzx eax,al
.Ldn1780:
    push rax; pop r10; mov rdi,qword ptr [rsp+0]; mov rsi,r12; mov rdx,rbx; mov rcx,qword ptr [rsp+8]
    mov r8,qword ptr [rsp+24]; mov r9,r14; call dn_left; jmp .Ldn1769
.Ldn1770:
.Ldn1769:
    add rsp,48; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_divide_high:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,32
    mov r13,rdi; mov rbp,rsi; mov rbx,rdx; mov qword ptr [rsp+8],rcx; mov r14,r8; mov r12,r9
    mov qword ptr [rsp+16],r10; mov r15,r11; mov qword ptr [rsp+24],rax; cmp r13,7; je .Ldn1783; test rbp,rbp
    jge .Ldn1782
.Ldn1783:
    test rbx,rbx; je .Ldn1784; cmp rbx,2; jne .Ldn1782
.Ldn1784:
    mov rdi,r15; mov esi,5; call dn_pick; mov qword ptr [rsp+0],rax; mov rdi,qword ptr [rsp+0]; mov rsi,rbx
    mov edx,1; call dn_move; mov rbx,qword ptr [rsp+0]
.Ldn1782:
    test rbx,rbx; jne .Ldn1785; mov edi,2; mov rsi,r14; call dn_number; mov edi,247; mov esi,1; mov edx,4
    mov ecx,2; call dn_ins; jmp .Ldn1786
.Ldn1785:
    xor edi,edi; mov rsi,r14; call dn_number; test rbp,rbp; jge .Ldn1787; mov eax,5; jmp .Ldn1788
.Ldn1787:
    mov eax,4
.Ldn1788:
    push rax; pop rdx; mov edi,247; mov esi,1; mov rcx,rbx; call dn_ins
.Ldn1786:
    call dn_used_ad; test rbp,rbp; jge .Ldn1789; xor edi,edi; mov esi,1; mov edx,2; mov rcx,rbx; call dn_alu
    mov rax,r12; test rax,rax; jz .Ldn1790; mov edi,7; mov esi,1; mov edx,2; mov rcx,r12; call dn_shift
.Ldn1790:
    xor edi,edi; mov rsi,rbx; mov edx,1; call dn_move; mov edi,5; mov esi,1; xor edx,edx; mov ecx,63
    call dn_shift; xor edi,edi; mov esi,1; mov edx,2; xor ecx,ecx; call dn_alu; jmp .Ldn1791
.Ldn1789:
    mov rax,r12; test rax,rax; jz .Ldn1792; mov edi,5; mov esi,1; mov edx,2; mov rcx,r12; call dn_shift
.Ldn1792:
.Ldn1791:
    mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn1793; test rbp,rbp; setl al; movzx eax,al
.Ldn1793:
    push rax; pop r10; mov rdi,r13; mov rsi,rbx; mov edx,2; mov rcx,qword ptr [rsp+8]; mov r8,qword ptr [rsp+16]
    mov r9,r15; call dn_left; jmp .Ldn1781
.Ldn1781:
    add rsp,32; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_used_ad:
    cmp rsp,[dense_floor]; jb dense_deep; xor edi,edi; call dn_take_reg; mov edi,2; call dn_take_reg
.Ldn1794:
    ret
dn_left:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov qword ptr [rsp+8],rdi; mov r12,rsi; mov rbx,rdx; mov rbp,rcx; mov r13,r8; mov r14,r9; mov r15,r10
    cmp qword ptr [rsp+8],6; jne .Ldn1796; mov rax,rbx; jmp .Ldn1795
.Ldn1796:
    mov rdi,rbp; call dn_tiny; test rax,rax; jz .Ldn1797; mov eax,107; jmp .Ldn1798
.Ldn1797:
    mov eax,105
.Ldn1798:
    push rax; pop rdi; mov rsi,r15; mov rdx,rbx; mov rcx,rbx; call dn_ins; mov rdi,rbp; call dn_tiny
    test rax,rax; jz .Ldn1799; mov rdi,rbp; call dn_b1; jmp .Ldn1800
.Ldn1799:
    mov rdi,rbp; call dn_b4
.Ldn1800:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+16],rax; mov eax,1; mov rcx,rbx; shl rax,cl
    or qword ptr [dv_busy],rax; test r13,r13; jl .Ldn1801; mov rdi,r13; mov rsi,r14; call dn_free; test rax,rax
    jz .Ldn1801; mov rax,r13; jmp .Ldn1802
.Ldn1801:
    mov rdi,r12; mov rsi,r14; call dn_free; test rax,rax; jz .Ldn1803; mov rax,r12; jmp .Ldn1804
.Ldn1803:
    mov rdi,r14; xor esi,esi; call dn_pick
.Ldn1804:
.Ldn1802:
    mov qword ptr [rsp+0],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r12; mov rdx,r15; call dn_move; mov edi,43
    mov rsi,r15; mov rdx,qword ptr [rsp+0]; mov rcx,rbx; call dn_ins; mov rax,qword ptr [rsp+16]
    mov qword ptr [dv_busy],rax; mov rax,qword ptr [rsp+0]; jmp .Ldn1795
.Ldn1795:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_hardware:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov qword ptr [rsp+0],rdi; mov qword ptr [rsp+8],rsi; mov qword ptr [rsp+32],rdx; mov r14,rcx; mov rbp,r8
    mov qword ptr [rsp+16],r9; mov qword ptr [rsp+56],r10; mov qword ptr [rsp+24],r11
    cmp qword ptr [rsp+32],2147483647; setg al; movzx eax,al; test rax,rax; jnz .Ldn1806
    cmp qword ptr [rsp+8],-2147483648; setl al; movzx eax,al; test rax,rax; jnz .Ldn1806; mov rdi,rbp
    call dn_wide
.Ldn1806:
    mov r12,rax; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov eax,1; mov rcx,qword ptr [rsp+16]
    shl rax,cl; or qword ptr [dv_busy],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1
    jne .Ldn1807; mov rdi,qword ptr [rsp+24]; mov esi,5; call dn_pick; mov rbx,rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; pop rsi; mov rdi,rbx; call dn_number; jmp .Ldn1808
.Ldn1807:
    mov rdi,rbp; mov rsi,-1; mov rdx,r12; call dn_ev; mov rbx,rax; test rbx,rbx; je .Ldn1810; cmp rbx,2
    jne .Ldn1809
.Ldn1810:
    mov rdi,qword ptr [rsp+24]; mov esi,5; call dn_pick; mov r15,rax; mov rdi,r15; mov rsi,rbx; mov rdx,r12
    call dn_move; mov rbx,r15
.Ldn1809:
.Ldn1808:
    call dn_used_ad; cmp qword ptr [rsp+8],0; setge al; movzx eax,al; test rax,rax; jz .Ldn1811; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setge al; movzx eax,al
.Ldn1811:
    mov qword ptr [rsp+48],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax
    jg .Ldn1812; cmp rbp,65536; jae dense_bounds; mov rax,[da_nhi+rbp*8]; test rax,rax; jl .Ldn1812; mov edi,133
    mov rsi,r12; mov rdx,rbx; mov rcx,rbx; call dn_ins; mov edi,4; call dn_trap
.Ldn1812:
    xor edi,edi; mov rsi,qword ptr [rsp+16]; mov rdx,r12; call dn_move; mov rax,qword ptr [rsp+40]
    mov qword ptr [dv_busy],rax; xor r13d,r13d; mov rax,qword ptr [rsp+48]; test rax,rax; jz .Ldn1813
    cmp qword ptr [rsp+0],7; jne .Ldn1814; mov rax,r14; test rax,rax; jz .Ldn1814; cmp r14,65536
    jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,3; jne .Ldn1814; call dn_label; mov r13,rax; mov edi,7
    mov rsi,r12; xor edx,edx; mov rcx,rbx; call dn_alu; mov edi,2; mov rsi,r13; call dn_branch_to
.Ldn1814:
    mov edi,51; xor esi,esi; mov edx,2; mov ecx,2; call dn_ins; mov edi,247; mov rsi,r12; mov edx,6; mov rcx,rbx
    call dn_ins; jmp .Ldn1815
.Ldn1813:
    movabs rax,-4611686018427387904; cmp rax,qword ptr [rsp+8]; jl .Ldn1816; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nlo+rbp*8]; cmp rax,-1; jg .Ldn1816; mov edi,7; mov esi,1; mov rdx,rbx; mov rcx,-1; call dn_alui
    call dn_label; mov r13,rax; call dn_label; mov r15,rax; mov edi,5; mov rsi,r15; call dn_branch_to
    mov edi,247; mov esi,1; mov edx,3; xor ecx,ecx; call dn_ins; xor edi,edi; call dn_trap
    cmp qword ptr [rsp+0],7; jne .Ldn1817; mov edi,51; xor esi,esi; xor edx,edx; xor ecx,ecx; call dn_ins
.Ldn1817:
    mov edi,16; mov rsi,r13; call dn_branch_to; mov rdi,r15; call dn_here
.Ldn1816:
    mov rax,r12; test rax,rax; jz .Ldn1818; mov edi,72; call dn_b1
.Ldn1818:
    mov edi,153; call dn_b1; mov edi,247; mov rsi,r12; mov edx,7; mov rcx,rbx; call dn_ins
.Ldn1815:
    cmp qword ptr [rsp+0],7; jne .Ldn1819; mov rax,r13; test rax,rax; jz .Ldn1819; xor edi,edi; mov esi,2
    mov edx,1; call dn_move
.Ldn1819:
    mov rax,r13; test rax,rax; jz .Ldn1820; mov rdi,r13; call dn_here; xor eax,eax; jmp .Ldn1805
.Ldn1820:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn1821; mov rax,r14; test rax,rax
    jz .Ldn1822; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,2; sete al; movzx eax,al
    jmp .Ldn1823
.Ldn1822:
    cmp qword ptr [dv_dqo],0; setge al; movzx eax,al
.Ldn1823:
    test rax,rax; jz .Ldn1821; mov rax,r14; test rax,rax; jz .Ldn1824; cmp r14,65536; jae dense_bounds
    mov rax,[da_na+r14*8]; jmp .Ldn1825
.Ldn1824:
    mov rax,qword ptr [dv_dqo]
.Ldn1825:
    mov qword ptr [dv_dqx],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    mov qword ptr [dv_dqy],rax; mov rax,qword ptr [dv_cn]; mov qword ptr [dv_dqp],rax
.Ldn1821:
    cmp qword ptr [rsp+0],7; jne .Ldn1826; mov eax,2; jmp .Ldn1827
.Ldn1826:
    xor eax,eax
.Ldn1827:
    jmp .Ldn1805
.Ldn1805:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_halves_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; mov rbx,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]
    cmp rax,10; jne .Ldn1830; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,7; jne .Ldn1830
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1830; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn1830; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,1; jne .Ldn1830; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_small; test rax,rax; jnz .Ldn1829
.Ldn1830:
    xor eax,eax; jmp .Ldn1828
.Ldn1829:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov r12,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nhi+rbx*8]; push rax; pop rdx; pop rsi; mov edi,7; mov rcx,r12; mov r8,rbx; call dn_plan
    cmp rax,5; sete al; movzx eax,al; test rax,rax; jz .Ldn1831; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; movabs rcx,-4611686018427387904; cmp rax,rcx; jg .Ldn1834; cmp r12,65536
    jae dense_bounds; mov rax,[da_nlo+r12*8]; cmp rax,-1; jle .Ldn1832
.Ldn1834:
    mov eax,1; jmp .Ldn1833
.Ldn1832:
    xor eax,eax
.Ldn1833:
.Ldn1831:
    jmp .Ldn1828
.Ldn1828:
    pop r12; pop rbp; pop rbx; ret
dn_ev:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,48
    mov rbx,rdi; mov rbp,rsi; mov qword ptr [rsp+0],rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; mov qword ptr [rsp+16],rax; cmp r13,1
    jne .Ldn1836; test rbp,rbp; jl .Ldn1837; mov rax,rbp; jmp .Ldn1838
.Ldn1837:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1838:
    mov r12,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rsi; mov rdi,r12
    call dn_number; mov rax,r12; jmp .Ldn1835
.Ldn1836:
    cmp r13,2; jne .Ldn1839; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_reg_of; mov r14,rax; cmp r14,16; jl .Ldn1840; test rbp,rbp; jl .Ldn1841; mov rax,rbp; jmp .Ldn1842
.Ldn1841:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1842:
    mov r12,rax; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn1843; mov rdi,rbx; call dn_ext; test rax,rax
    jz .Ldn1843; mov edi,99; mov esi,1; mov rdx,r12; mov rcx,r14; call dn_ins; jmp .Ldn1844
.Ldn1843:
    mov rdi,r12; mov rsi,r14; mov edx,1; call dn_move
.Ldn1844:
    mov rax,r12; jmp .Ldn1835
.Ldn1840:
    mov rdi,rbx; mov rsi,r14; mov rdx,rbp; mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1839:
    cmp r13,23; jne .Ldn1845; test rbp,rbp; jl .Ldn1846; mov rax,rbp; jmp .Ldn1847
.Ldn1846:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1847:
    mov r12,rax; mov edi,139; xor esi,esi; mov rdx,r12; mov ecx,200; call dn_ins; mov rax,r12; jmp .Ldn1835
.Ldn1845:
    cmp r13,3; je .Ldn1849; cmp r13,4; je .Ldn1849; cmp r13,5; jne .Ldn1848
.Ldn1849:
    mov rdi,rbx; mov rsi,rbp; call dn_math; push rax; pop rsi; mov rdi,rbx; mov rdx,rbp
    mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1848:
    cmp r13,6; je .Ldn1851; cmp r13,7; jne .Ldn1850
.Ldn1851:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov r15,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov qword ptr [rsp+24],rax; mov r14,rbp; test r14,r14; jl .Ldn1853; cmp r15,65536
    jae dense_bounds; mov rax,[da_aft+r15*8]; push rax; pop rsi; mov rdi,r14; call dn_free; test rax,rax
    jnz .Ldn1852
.Ldn1853:
    mov r14,-1
.Ldn1852:
    mov rdi,qword ptr [rsp+24]; call dn_smash; test rax,rax; jz .Ldn1854; mov rdi,r15; call dn_leaf
    test rax,rax; jnz .Ldn1854; cmp r15,65536; jae dense_bounds; mov rax,[da_aft+r15*8]; push rax
    mov rdi,qword ptr [rsp+32]; call dn_smash; push rax; pop rsi; pop rdi; call dn_pick; mov r14,rax
.Ldn1854:
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; je .Ldn1856; mov rcx,qword ptr [rsp+24]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; je .Ldn1855
.Ldn1856:
    mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn1857; mov rax,-1; jmp .Ldn1858
.Ldn1857:
    mov rax,r14
.Ldn1858:
    mov r14,rax
.Ldn1855:
    mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn1859; mov rdi,qword ptr [rsp+24]; call dn_leaf; test rax,rax
    jnz .Ldn1859; cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,2; jne .Ldn1860; cmp r15,65536
    jae dense_bounds; mov rax,[da_na+r15*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16; jge .Ldn1860
    mov rdi,r15; call dn_ext; test rax,rax; jz .Ldn1859
.Ldn1860:
    cmp r15,65536; jae dense_bounds; mov rax,[da_aft+r15*8]; push rax; mov rdi,qword ptr [rsp+32]; call dn_uses
    mov rcx,rax; pop rax; or rax,rcx; push rax; mov rdi,qword ptr [rsp+32]; call dn_smash; push rax; pop rsi
    pop rdi; call dn_pick; mov r14,rax
.Ldn1859:
    mov rdi,r15; mov rsi,r14; mov edx,1; call dn_ev; mov qword ptr [rsp+8],rax; cmp r15,65536; jae dense_bounds
    mov rax,[da_nlo+r15*8]; push rax; cmp r15,65536; jae dense_bounds; mov rax,[da_nhi+r15*8]; push rax; pop rdx
    pop rsi; mov rdi,r13; mov rcx,r15; mov r8,qword ptr [rsp+24]; mov r9,qword ptr [rsp+8]; mov r10,rbp
    mov r11,qword ptr [rsp+16]; mov rax,qword ptr [rsp+0]; call dn_divide; push rax; pop rsi; mov rdi,rbx
    mov rdx,rbp; mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1850:
    cmp r13,8; jne .Ldn1861; mov rdi,rbx; call dn_wide; mov qword ptr [rsp+8],rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,-1; mov rdx,qword ptr [rsp+8]
    call dn_ev; mov r14,rax; test rbp,rbp; jl .Ldn1862; mov rax,rbp; jmp .Ldn1863
.Ldn1862:
    mov rdi,r14; mov rsi,qword ptr [rsp+16]; call dn_free; test rax,rax; jz .Ldn1864; mov rax,r14; jmp .Ldn1865
.Ldn1864:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1865:
.Ldn1863:
    mov r12,rax; mov rdi,r12; mov rsi,r14; mov rdx,qword ptr [rsp+8]; call dn_move; mov edi,247
    mov rsi,qword ptr [rsp+8]; mov edx,3; mov rcx,r12; call dn_ins; mov rdi,rbx; call dn_noov; test rax,rax
    jnz .Ldn1866; xor edi,edi; call dn_trap
.Ldn1866:
    mov rdi,rbx; mov rsi,r12; mov rdx,rbp; mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1861:
    cmp r13,9; jne .Ldn1867; mov rdi,rbx; call dn_wide; mov qword ptr [rsp+8],rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,-1; mov rdx,qword ptr [rsp+8]
    call dn_ev; mov r14,rax; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov eax,1; mov rcx,r14
    shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,rbp; mov rsi,qword ptr [rsp+16]; call dn_dest; mov r12,rax
    mov rax,qword ptr [rsp+40]; mov qword ptr [dv_busy],rax; mov rdi,r12; mov rsi,r14; mov rdx,qword ptr [rsp+8]
    call dn_move; mov edi,247; mov rsi,qword ptr [rsp+8]; mov edx,3; mov rcx,r12; call dn_ins; mov rdi,rbx
    call dn_noov; test rax,rax; jnz .Ldn1868; xor edi,edi; call dn_trap
.Ldn1868:
    mov edi,3912; mov rsi,qword ptr [rsp+8]; mov rdx,r12; mov rcx,r14; call dn_ins; mov rdi,rbx; mov rsi,r12
    mov rdx,rbp; mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1867:
    cmp r13,15; je .Ldn1870; cmp r13,17; jne .Ldn1869
.Ldn1870:
    mov rdi,rbx; call dn_adr; test rbp,rbp; jl .Ldn1871; mov rax,rbp; jmp .Ldn1872
.Ldn1871:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1872:
    mov r12,rax; mov edi,4022; xor esi,esi; mov rdx,r12; xor ecx,ecx; call dn_mem; mov rax,r12; jmp .Ldn1835
.Ldn1869:
    cmp r13,16; jne .Ldn1873; mov rdi,rbx; call dn_adr; test rbp,rbp; jl .Ldn1874; mov rax,rbp; jmp .Ldn1875
.Ldn1874:
    mov rdi,qword ptr [rsp+16]; xor esi,esi; call dn_pick
.Ldn1875:
    mov r12,rax; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,4
    jne .Ldn1876; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn1876; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; test rax,rax; jge .Ldn1876; mov edi,99; mov esi,1; mov rdx,r12; xor ecx,ecx
    call dn_mem; jmp .Ldn1877
.Ldn1876:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,8; sete al
    movzx eax,al; push rax; pop rsi; mov edi,139; mov rdx,r12; xor ecx,ecx; call dn_mem
.Ldn1877:
    mov rax,r12; jmp .Ldn1835
.Ldn1873:
    cmp r13,18; jne .Ldn1878; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_gs; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp
    mov rdx,qword ptr [rsp+0]; call dn_ev; jmp .Ldn1835
.Ldn1878:
    cmp r13,14; je .Ldn1880; cmp r13,25; jne .Ldn1879
.Ldn1880:
    mov rdi,rbx; mov rsi,rbp; mov rdx,qword ptr [rsp+0]; call dn_either_of; jmp .Ldn1835
.Ldn1879:
    cmp r13,20; jne .Ldn1881; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    call dn_call_args; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov rcx,rax; cmp rcx,1024
    jae dense_bounds; mov rax,[da_pbase+rcx*8]; push rax; pop rsi; mov edi,17; call dn_branch_to; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; mov rcx,rax; cmp rcx,1024; jae dense_bounds
    mov rax,[da_clob+rcx*8]; push rax; pop rdi; call dn_used_mask; mov rdi,rbx; xor esi,esi; mov rdx,rbp
    mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1881:
    cmp r13,21; jne .Ldn1882; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov qword ptr [rsp+32],rax
    mov rcx,qword ptr [rsp+32]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,18; jne .Ldn1883
    mov rcx,qword ptr [rsp+32]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi
    call dn_gs; mov rcx,qword ptr [rsp+32]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]
    mov qword ptr [rsp+32],rax
.Ldn1883:
    mov rcx,qword ptr [rsp+32]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi
    call dn_reg_of; push rax; pop rsi; mov edi,7; mov edx,1; call dn_move; mov edi,17; mov esi,2
    call dn_branch_to; mov edi,199; call dn_used_mask; mov rdi,rbx; xor esi,esi; mov rdx,rbp
    mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1882:
    cmp r13,22; jne .Ldn1884; mov rdi,rbx; mov rsi,rbp; call dn_put_number; jmp .Ldn1835
.Ldn1884:
    cmp r13,24; jne .Ldn1885; mov rdi,rbx; call dn_select; push rax; pop rsi; mov rdi,rbx; mov rdx,rbp
    mov rcx,qword ptr [rsp+0]; call dn_fin; jmp .Ldn1835
.Ldn1885:
    cmp r13,44; jne .Ldn1886; mov rdi,rbx; call dn_write_out; xor eax,eax; jmp .Ldn1835
.Ldn1886:
    mov edi,offset dn_text_m60; jmp dense_stop
.Ldn1835:
    add rsp,48; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_used_mask:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; or qword ptr [dv_used],rbx
.Ldn1887:
    pop rbx; ret
dn_either_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov rbx,rdi; mov r12,rsi; mov r13,rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov r14,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; mov r15,rax; mov rax,r13; test rax,rax
    jnz .Ldn1889; mov rdi,rbx; call dn_wide
.Ldn1889:
    mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,25; jne .Ldn1890; cmp r14,65536
    jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,10; jne .Ldn1890; mov rdi,r14; call dn_compare_code
    mov qword ptr [rsp+16],rax; mov rdi,r12; mov rsi,r15; call dn_dest; mov rbp,rax; mov eax,3984
    add rax,qword ptr [rsp+16]; push rax; pop rdi; xor esi,esi; mov rdx,rbp; call dn_insb; mov edi,4022
    mov rsi,rbp; mov rdx,rbp; call dn_insb; mov rdi,rbx; mov rsi,rbp; mov rdx,r12; xor ecx,ecx; call dn_fin
    jmp .Ldn1888
.Ldn1890:
    test r12,r12; jl .Ldn1891; mov rdi,r12; mov rsi,r15; call dn_free; test rax,rax; jz .Ldn1891; mov rbp,r12
    jmp .Ldn1892
.Ldn1891:
    mov rdi,r15; xor esi,esi; call dn_pick; mov rbp,rax
.Ldn1892:
    call dn_label; mov qword ptr [rsp+0],rax; call dn_label; mov qword ptr [rsp+8],rax; mov rdi,r14; xor esi,esi
    mov rdx,qword ptr [rsp+0]; call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,25
    jne .Ldn1893; mov rdi,rbp; mov esi,1; call dn_number; jmp .Ldn1894
.Ldn1893:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; mov rax,r13; test rax,rax; jz .Ldn1896
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; test rax,rax; setl al; movzx eax,al
.Ldn1896:
    test rax,rax; jnz .Ldn1895; mov rdi,rbx; call dn_wide
.Ldn1895:
    push rax; pop rdx; pop rdi; mov rsi,rbp; call dn_ev
.Ldn1894:
    mov edi,16; mov rsi,qword ptr [rsp+8]; call dn_branch_to; mov rdi,qword ptr [rsp+0]; call dn_here
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,25; jne .Ldn1897; mov rdi,rbp; xor esi,esi
    call dn_number; jmp .Ldn1898
.Ldn1897:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; mov rax,r13; test rax,rax; jz .Ldn1900
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]; test rax,rax; setl al; movzx eax,al
.Ldn1900:
    test rax,rax; jnz .Ldn1899; mov rdi,rbx; call dn_wide
.Ldn1899:
    push rax; pop rdx; pop rdi; mov rsi,rbp; call dn_ev
.Ldn1898:
    mov rdi,qword ptr [rsp+8]; call dn_here; test r12,r12; jl .Ldn1901; cmp rbp,r12; je .Ldn1901; mov rdi,r12
    mov rsi,rbp; mov edx,1; call dn_move; mov rax,r12; jmp .Ldn1888
.Ldn1901:
    mov rax,rbp; jmp .Ldn1888
.Ldn1888:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_unsign:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,12; jne .Ldn1903; mov eax,2
    jmp .Ldn1902
.Ldn1903:
    cmp rbx,13; jne .Ldn1904; mov eax,3; jmp .Ldn1902
.Ldn1904:
    cmp rbx,14; jne .Ldn1905; mov eax,6; jmp .Ldn1902
.Ldn1905:
    cmp rbx,15; jne .Ldn1906; mov eax,7; jmp .Ldn1902
.Ldn1906:
    mov rax,rbx; jmp .Ldn1902
.Ldn1902:
    pop rbx; ret
dn_octet:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; test rax,rax; setge al; movzx eax,al; test rax,rax; jz .Ldn1908; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nhi+rbx*8]; cmp rax,255; setle al; movzx eax,al
.Ldn1908:
    jmp .Ldn1907
.Ldn1907:
    pop rbx; ret
dn_inverse:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov r12,rdi; mov rbx,r12; xor ebp,ebp
    jmp .Ldn1911
.Ldn1910:
    mov rax,r12; imul rax,rbx; mov rcx,rax; mov eax,2; sub rax,rcx; imul rax,rbx; mov rbx,rax; add rbp,1
.Ldn1911:
    cmp rbp,5; jl .Ldn1910
.Ldn1912:
    mov rax,rbx; jmp .Ldn1909
.Ldn1909:
    pop r12; pop rbp; pop rbx; ret
dn_multiple:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov qword ptr [rsp+40],rdi; mov r13,rsi; mov rcx,qword ptr [rsp+40]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov qword ptr [rsp+0],rax; mov rcx,qword ptr [rsp+40]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    mov rbx,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]
    mov qword ptr [rsp+24],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nhi+rcx*8]; mov qword ptr [rsp+8],rax; cmp rbx,3; jl .Ldn1915; mov rax,rbx; sub rax,1
    and rax,rbx; test rax,rax; jz .Ldn1915; mov eax,2147483648; cmp rax,rbx; jle .Ldn1915; test r13,r13
    jl .Ldn1915; cmp r13,rbx; jge .Ldn1915; cmp qword ptr [rsp+8],r13; jge .Ldn1914
.Ldn1915:
    xor eax,eax; jmp .Ldn1913
.Ldn1914:
    xor ebp,ebp; jmp .Ldn1917
.Ldn1916:
    mov rax,rbx; sar rax,1; mov rbx,rax; add rbp,1
.Ldn1917:
    mov rax,rbx; and rax,1; test rax,rax; jz .Ldn1916
.Ldn1918:
    cmp qword ptr [rsp+24],0; jge .Ldn1919; test r13,r13; jne .Ldn1919; mov rax,rbp; test rax,rax; jz .Ldn1919
    xor eax,eax; jmp .Ldn1913
.Ldn1919:
    cmp qword ptr [rsp+8],2147483647; setg al; movzx eax,al; test rax,rax; jnz .Ldn1920
    cmp qword ptr [rsp+24],-2147483648; setl al; movzx eax,al
.Ldn1920:
    mov qword ptr [rsp+32],rax; cmp qword ptr [rsp+24],0; jge .Ldn1921; mov rax,qword ptr [rsp+32]; test rax,rax
    jnz .Ldn1921; xor eax,eax; jmp .Ldn1913
.Ldn1921:
    movabs rax,4611686018427387904; cmp rax,qword ptr [rsp+8]; jg .Ldn1922; movabs rax,9223372036854775807
    mov qword ptr [rsp+8],rax
.Ldn1922:
    mov rdi,qword ptr [rsp+0]; mov rsi,-1; mov rdx,qword ptr [rsp+32]; call dn_ev; mov qword ptr [rsp+16],rax
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+56],rax; mov eax,1; mov rcx,qword ptr [rsp+16]; shl rax,cl
    or qword ptr [dv_busy],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_aft+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov r12,rax; mov rdi,rbx
    call dn_inverse; mov qword ptr [rsp+48],rax; mov rax,qword ptr [rsp+8]; sub rax,r13; push rax
    mov rcx,qword ptr [rsp+48]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rcx,rax; pop rax; cqo; idiv rcx; mov r14,rax
    mov rax,r13; test rax,rax; jz .Ldn1923; xor eax,eax; sub rax,r13; push rax; pop rcx
    mov rdi,qword ptr [rsp+16]; mov rsi,-1; xor edx,edx; call dn_at_mem; mov rdi,r12; mov rsi,qword ptr [rsp+32]
    call dn_address; mov rax,r12; mov qword ptr [rsp+16],rax
.Ldn1923:
    mov rax,qword ptr [rsp+32]; test rax,rax; jz .Ldn1924; mov eax,1; mov rcx,r12; shl rax,cl
    or qword ptr [dv_busy],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_aft+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov r15,rax; mov rdi,r15
    mov rsi,qword ptr [rsp+48]; call dn_number; mov edi,4015; mov esi,1; mov rdx,r15; mov rcx,qword ptr [rsp+16]
    call dn_ins; test r13,r13; jne .Ldn1925; cmp qword ptr [rsp+24],0; jge .Ldn1925; mov rdi,r12; mov rsi,r14
    call dn_number; xor edi,edi; mov esi,1; mov rdx,r15; mov rcx,r12; call dn_alu; mov eax,2; imul rax,r14
    mov r14,rax
.Ldn1925:
    mov rax,rbp; test rax,rax; jz .Ldn1926; mov edi,1; mov rsi,r15; mov rdx,rbp; call dn_ror
.Ldn1926:
    mov rdi,r14; call dn_small; test rax,rax; jz .Ldn1927; mov edi,7; mov esi,1; mov rdx,r15; mov rcx,r14
    call dn_alui; jmp .Ldn1928
.Ldn1927:
    mov rdi,r12; mov rsi,r14; call dn_number; mov edi,7; mov esi,1; mov rdx,r15; mov rcx,r12; call dn_alu
.Ldn1928:
    jmp .Ldn1929
.Ldn1924:
    mov edi,105; xor esi,esi; mov rdx,r12; mov rcx,qword ptr [rsp+16]; call dn_ins; mov rdi,qword ptr [rsp+48]
    call dn_b4; mov rax,rbp; test rax,rax; jz .Ldn1930; xor edi,edi; mov rsi,r12; mov rdx,rbp; call dn_ror
.Ldn1930:
    mov edi,7; xor esi,esi; mov rdx,r12; mov rcx,r14; call dn_alui
.Ldn1929:
    mov rax,qword ptr [rsp+56]; mov qword ptr [dv_busy],rax; mov eax,1; jmp .Ldn1913
.Ldn1913:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_ror:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    mov edi,193; mov rsi,rbx; mov edx,1; mov rcx,rbp; call dn_ins; mov rdi,r12; call dn_b1
.Ldn1931:
    pop r12; pop rbp; pop rbx; ret
dn_compare_code:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,48
    mov qword ptr [rsp+24],rdi; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov rbx,rax; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; mov rbp,rax; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; mov r12,rax; mov rdi,rbx; call dn_wide; test rax,rax; jnz .Ldn1933; mov rdi,rbp
    call dn_wide
.Ldn1933:
    mov r15,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1; jne .Ldn1934; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; mov r14,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nlo+rbx*8]; test rax,rax; jl .Ldn1935; cmp r14,1; jne .Ldn1936; cmp r12,13; je .Ldn1937
    cmp r12,12; jne .Ldn1936
.Ldn1937:
    xor r14d,r14d; cmp r12,13; jne .Ldn1938; mov eax,5; jmp .Ldn1939
.Ldn1938:
    mov eax,4
.Ldn1939:
    mov r12,rax; jmp .Ldn1940
.Ldn1936:
    test r14,r14; jne .Ldn1941; cmp r12,15; je .Ldn1942; cmp r12,14; jne .Ldn1941
.Ldn1942:
    cmp r12,15; jne .Ldn1943; mov eax,5; jmp .Ldn1944
.Ldn1943:
    mov eax,4
.Ldn1944:
    mov r12,rax
.Ldn1941:
.Ldn1940:
.Ldn1935:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,7; jne .Ldn1945; cmp r12,4; je .Ldn1946
    cmp r12,5; jne .Ldn1945
.Ldn1946:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn1945; mov rdi,rbx; mov rsi,r14; call dn_multiple; mov r13,rax
    mov rax,r13; test rax,rax; jz .Ldn1947; cmp r12,4; jne .Ldn1948; mov eax,6; jmp .Ldn1949
.Ldn1948:
    mov eax,7
.Ldn1949:
    jmp .Ldn1932
.Ldn1947:
.Ldn1945:
    test r14,r14; je .Ldn1951; cmp r14,1; jne .Ldn1950; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    cmp rax,7; jne .Ldn1950; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,2; jne .Ldn1950; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; test rax,rax
    jl .Ldn1950
.Ldn1951:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,7; jne .Ldn1952; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,1; jne .Ldn1952; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; cmp rax,1; jle .Ldn1952; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; sub rax,1; mov rcx,rax; pop rax; and rax,rcx; test rax,rax; jnz .Ldn1952
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; cmp rax,256; jg .Ldn1952; cmp r12,4; je .Ldn1953; cmp r12,5; jne .Ldn1952
.Ldn1953:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,15; je .Ldn1952; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; mov rsi,-1; xor edx,edx; call dn_ev; mov r13,rax; test r13,r13; jne .Ldn1954; mov edi,168
    call dn_b1; jmp .Ldn1955
.Ldn1954:
    mov edi,246; xor esi,esi; mov rdx,r13; call dn_insb
.Ldn1955:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; sub rax,1; push rax; pop rdi; call dn_b1; mov rax,r12; xor rax,r14; jmp .Ldn1932
.Ldn1952:
.Ldn1950:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,15; jne .Ldn1956; test r14,r14; jl .Ldn1956
    cmp r14,255; jg .Ldn1956; mov rdi,rbx; call dn_adr; mov edi,128; xor esi,esi; mov edx,7; xor ecx,ecx
    call dn_mem; mov rdi,r14; call dn_b1; mov rdi,r12; call dn_unsign; jmp .Ldn1932
.Ldn1956:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,16; jne .Ldn1957; mov rdi,r14; call dn_small
    test rax,rax; jz .Ldn1957; mov rdi,rbx; call dn_adr; mov rcx,qword ptr [dv_cur]; cmp rcx,1024
    jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,8; sete al; movzx eax,al; push rax; pop rsi; mov edi,7
    mov edx,300; mov rcx,r14; call dn_alui; mov rax,r12; jmp .Ldn1932
.Ldn1957:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1958; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16; jl .Ldn1958
    mov rdi,r14; call dn_small; test rax,rax; jz .Ldn1958; mov rax,r15; test rax,rax; jz .Ldn1959; mov rdi,rbx
    call dn_ext; test rax,rax; jnz .Ldn1958
.Ldn1959:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; push rax; pop rdx
    mov edi,7; mov rsi,r15; mov rcx,r14; call dn_alui; mov rax,r12; jmp .Ldn1932
.Ldn1958:
    mov rdi,rbx; mov rsi,-1; mov rdx,r15; call dn_ev; mov r13,rax; test r14,r14; jne .Ldn1960
    cmp qword ptr [dv_flagr],r13; jne .Ldn1962; mov rax,qword ptr [dv_flagn]; cmp rax,qword ptr [dv_cn]
    jne .Ldn1962; cmp qword ptr [dv_flagw],r15; je .Ldn1961
.Ldn1962:
    mov edi,133; mov rsi,r15; mov rdx,r13; mov rcx,r13; call dn_ins
.Ldn1961:
    mov rax,r12; jmp .Ldn1932
.Ldn1960:
    mov rdi,r14; call dn_small; test rax,rax; jz .Ldn1963; mov edi,7; mov rsi,r15; mov rdx,r13; mov rcx,r14
    call dn_alui; mov rax,r12; jmp .Ldn1932
.Ldn1963:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+8],rax; mov eax,1; mov rcx,r13; shl rax,cl
    or qword ptr [dv_busy],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; pop rdi
    xor esi,esi; call dn_pick; mov qword ptr [rsp+0],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r14; call dn_number
    mov rax,qword ptr [rsp+8]; mov qword ptr [dv_busy],rax; mov edi,59; mov rsi,r15; mov rdx,r13
    mov rcx,qword ptr [rsp+0]; call dn_ins; mov rax,r12; jmp .Ldn1932
.Ldn1934:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,15; jne .Ldn1966; mov rdi,rbx; call dn_octet
    test rax,rax; jz .Ldn1966; mov rdi,rbp; call dn_inside; test rax,rax; jz .Ldn1965
.Ldn1966:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,15; jne .Ldn1964; mov rdi,rbp; call dn_octet
    test rax,rax; jz .Ldn1964; mov rdi,rbp; call dn_inside; test rax,rax; jnz .Ldn1964; mov rdi,rbx
    call dn_sure; test rax,rax; jz .Ldn1968; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax
    pop rdi; call dn_smooth; test rax,rax; jnz .Ldn1967
.Ldn1968:
    mov rdi,rbp; call dn_leaf; test rax,rax; jz .Ldn1964
.Ldn1967:
.Ldn1965:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,15; je .Ldn1969; mov rax,rbx
    mov qword ptr [rsp+0],rax; mov rbx,rbp; mov rbp,qword ptr [rsp+0]; mov rdi,r12; call dn_mirror; mov r12,rax
.Ldn1969:
    mov rdi,rbx; call dn_leaf; test rax,rax; jz .Ldn1970; mov rdi,rbp; call dn_leaf; test rax,rax; jnz .Ldn1970
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; je .Ldn1970; mov rdi,rbp; call dn_adr
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; mov r13,rax
    cmp r13,16; jge .Ldn1971; mov edi,58; xor esi,esi; mov rdx,r13; mov ecx,1; call dn_mem; mov rdi,r12
    call dn_unsign; jmp .Ldn1932
.Ldn1971:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+8],rax; mov eax,1; mov rcx,qword ptr [dv_mbase]; shl rax,cl
    push rax; cmp qword ptr [dv_mindex],0; jl .Ldn1972; mov eax,1; mov rcx,qword ptr [dv_mindex]; shl rax,cl
    jmp .Ldn1973
.Ldn1972:
    xor eax,eax
.Ldn1973:
    mov rcx,rax; pop rax; or rax,rcx; or qword ptr [dv_busy],rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov qword ptr [rsp+0],rax
    mov rax,qword ptr [rsp+8]; mov qword ptr [dv_busy],rax; mov rax,qword ptr [dv_mbase]
    mov qword ptr [rsp+32],rax; mov rax,qword ptr [dv_mindex]; mov qword ptr [rsp+40],rax
    mov rax,qword ptr [dv_mdisp]; mov qword ptr [rsp+16],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r13
    xor edx,edx; call dn_move; mov rdi,qword ptr [rsp+32]; mov rsi,qword ptr [rsp+40]; xor edx,edx
    mov rcx,qword ptr [rsp+16]; call dn_at_mem; mov edi,58; xor esi,esi; mov rdx,qword ptr [rsp+0]; mov ecx,1
    call dn_mem; mov rdi,r12; call dn_unsign; jmp .Ldn1932
.Ldn1970:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; mov rdi,rbp; call dn_uses; mov rcx,rax
    pop rax; or rax,rcx; push rax; mov rdi,rbp; call dn_smash; push rax; pop rsi; pop rdi; call dn_pick
    push rax; pop rsi; mov rdi,rbx; xor edx,edx; call dn_ev; mov r13,rax; mov rax,qword ptr [dv_busy]
    mov qword ptr [rsp+8],rax; mov eax,1; mov rcx,r13; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,rbp
    call dn_adr; mov edi,58; xor esi,esi; mov rdx,r13; mov ecx,1; call dn_mem; mov rax,qword ptr [rsp+8]
    mov qword ptr [dv_busy],rax; mov rdi,r12; call dn_unsign; jmp .Ldn1932
.Ldn1964:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,16; jne .Ldn1974; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn1974; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16; jge .Ldn1974
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,8; je .Ldn1975
    mov rax,r15; test rax,rax; jnz .Ldn1974
.Ldn1975:
    mov rax,r15; test rax,rax; jz .Ldn1976; mov rdi,rbp; call dn_ext; test rax,rax; jnz .Ldn1974
.Ldn1976:
    mov rdi,rbx; call dn_adr; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi
    call dn_reg_of; push rax; pop rdx; mov edi,57; mov rsi,r15; xor ecx,ecx; call dn_mem; mov rax,r12
    jmp .Ldn1932
.Ldn1974:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+8],rax; mov rdi,rbx; call dn_leaf; test rax,rax; jz .Ldn1977
    mov rdi,rbp; call dn_leaf; test rax,rax; jnz .Ldn1977; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; cmp rax,16; jne .Ldn1978; mov rdi,rbp; call dn_inside; test rax,rax; jz .Ldn1977
.Ldn1978:
    mov rdi,rbp; mov rsi,-1; mov rdx,r15; call dn_ev; mov r13,rax; mov eax,1; mov rcx,r13; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,rbx; mov rsi,r15; call dn_src2; mov qword ptr [rsp+16],rax
    mov rax,qword ptr [rsp+8]; mov qword ptr [dv_busy],rax; mov edi,7; mov rsi,r15; mov rdx,r13
    mov rcx,qword ptr [rsp+16]; call dn_alu; mov rdi,r12; call dn_mirror; jmp .Ldn1932
.Ldn1977:
    mov qword ptr [rsp+0],-1; mov rdi,rbp; call dn_smash; test rax,rax; jnz .Ldn1980; mov rdi,rbx; call dn_leaf
    test rax,rax; jz .Ldn1979; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn1979
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16
    jl .Ldn1979
.Ldn1980:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; mov rdi,rbp; call dn_uses; mov rcx,rax
    pop rax; or rax,rcx; push rax; mov rdi,rbp; call dn_smash; push rax; pop rsi; pop rdi; call dn_pick
    mov qword ptr [rsp+0],rax
.Ldn1979:
    mov rdi,rbx; mov rsi,qword ptr [rsp+0]; mov rdx,r15; call dn_ev; mov r13,rax; mov eax,1; mov rcx,r13
    shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,rbp; mov rsi,r15; call dn_src2; mov qword ptr [rsp+16],rax
    mov rax,qword ptr [rsp+8]; mov qword ptr [dv_busy],rax; mov edi,7; mov rsi,r15; mov rdx,r13
    mov rcx,qword ptr [rsp+16]; call dn_alu; mov rax,r12; jmp .Ldn1932
.Ldn1932:
    add rsp,48; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_jcond:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov rbx,rdi; mov rbp,rsi; mov r12,rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r14,rax
    cmp r14,10; jne .Ldn1982; mov rdi,rbx; call dn_compare_code; mov r15,rax; mov rax,rbp; test rax,rax
    jz .Ldn1983; mov rax,r15; jmp .Ldn1984
.Ldn1983:
    mov rax,r15; xor rax,1
.Ldn1984:
    push rax; pop rdi; mov rsi,r12; call dn_branch_to; jmp .Ldn1981
.Ldn1982:
    cmp r14,13; jne .Ldn1985; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; mov rax,rbp
    test rax,rax; jnz .Ldn1986; mov eax,1; jmp .Ldn1987
.Ldn1986:
    xor eax,eax
.Ldn1987:
    push rax; pop rsi; pop rdi; mov rdx,r12; call dn_jcond; jmp .Ldn1981
.Ldn1985:
    cmp r14,11; je .Ldn1989; cmp r14,12; jne .Ldn1988
.Ldn1989:
    mov rdi,rbx; mov rsi,rbp; mov rdx,r12; call dn_span; test rax,rax; jz .Ldn1990; jmp .Ldn1981
.Ldn1990:
    cmp r14,11; sete al; movzx eax,al; push rax; test rbp,rbp; sete al; movzx eax,al; mov rcx,rax; pop rax
    cmp rax,rcx; jne .Ldn1991; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    mov rsi,rbp; mov rdx,r12; call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax
    pop rdi; mov rsi,rbp; mov rdx,r12; call dn_jcond; jmp .Ldn1981
.Ldn1991:
    call dn_label; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; mov rax,rbp
    test rax,rax; jnz .Ldn1992; mov eax,1; jmp .Ldn1993
.Ldn1992:
    xor eax,eax
.Ldn1993:
    push rax; pop rsi; pop rdi; mov rdx,r13; call dn_jcond; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp; mov rdx,r12; call dn_jcond; mov rdi,r13; call dn_here
    jmp .Ldn1981
.Ldn1988:
    cmp r14,19; jne .Ldn1994; mov rax,qword ptr [dv_qhit]; mov qword ptr [rsp+0],rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; sete al; movzx eax,al; mov qword ptr [rsp+8],rax
    xor r13d,r13d; cmp qword ptr [rsp+8],rbp; je .Ldn1995; call dn_label; mov r13,rax; mov rax,r13
    mov qword ptr [dv_qhit],rax; jmp .Ldn1996
.Ldn1995:
    mov rax,r12; mov qword ptr [dv_qhit],rax
.Ldn1996:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_gs
    mov rax,qword ptr [rsp+0]; mov qword ptr [dv_qhit],rax; mov rax,r13; test rax,rax; jz .Ldn1997; mov edi,16
    mov rsi,r12; call dn_branch_to; mov rdi,r13; call dn_here
.Ldn1997:
    jmp .Ldn1981
.Ldn1994:
    mov edi,offset dn_text_m61; jmp dense_stop
.Ldn1981:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_span:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov r12,rdi; mov qword ptr [rsp+0],rsi; mov qword ptr [rsp+8],rdx; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; mov rbx,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rbp,rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,11; jne .Ldn2000; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,10; jne .Ldn2000; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; cmp rax,10; jne .Ldn2000; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn2000; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,2; jne .Ldn2000; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax; pop rax; cmp rax,rcx
    jne .Ldn2000; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2000; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    je .Ldn1999
.Ldn2000:
    xor eax,eax; jmp .Ldn1998
.Ldn1999:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; push rax; pop rdi; call dn_reg_of; cmp rax,16; jge .Ldn2002; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_wide; test rax,rax; jnz .Ldn2002
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn2002; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    push rax; pop rdi; call dn_small; test rax,rax; jnz .Ldn2001
.Ldn2002:
    xor eax,eax; jmp .Ldn1998
.Ldn2001:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,12; je .Ldn2004; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,14; jne .Ldn2003
.Ldn2004:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rbx,rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_na+r12*8]; mov rbp,rax
.Ldn2003:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,13; je .Ldn2007; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,15; jne .Ldn2006
.Ldn2007:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,14; je .Ldn2005; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,12; je .Ldn2005
.Ldn2006:
    xor eax,eax; jmp .Ldn1998
.Ldn2005:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,15; sete al
    movzx eax,al; mov rcx,rax; pop rax; add rax,rcx; mov r13,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,12; sete al; movzx eax,al; mov rcx,rax
    pop rax; sub rax,rcx; mov r14,rax; cmp r13,r14; jle .Ldn2008; xor eax,eax; jmp .Ldn1998
.Ldn2008:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_aft+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_lv; mov rcx,rax; pop rax
    or rax,rcx; push rax; pop rdi; xor esi,esi; call dn_pick; mov r15,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax
    pop rdi; call dn_reg_of; push rax; xor eax,eax; sub rax,r13; push rax; pop rcx; pop rdi; mov rsi,-1
    xor edx,edx; call dn_at_mem; mov rdi,r15; xor esi,esi; call dn_address; mov rax,r14; sub rax,r13; push rax
    pop rcx; mov edi,7; xor esi,esi; mov rdx,r15; call dn_alui; mov rax,qword ptr [rsp+0]; test rax,rax
    jz .Ldn2009; mov eax,6; jmp .Ldn2010
.Ldn2009:
    mov eax,7
.Ldn2010:
    push rax; pop rdi; mov rsi,qword ptr [rsp+8]; call dn_branch_to; mov eax,1; jmp .Ldn1998
.Ldn1998:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_gs:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; jmp .Ldn2013
.Ldn2012:
    mov rdi,rbx; call dn_one_statement; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn2013:
    mov rax,rbx; test rax,rax; jnz .Ldn2012
.Ldn2014:
.Ldn2011:
    pop rbx; ret
dn_halves_kept:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbp,rdi; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; mov r12,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]
    mov rbx,rax; mov rdi,r12; call dn_reg_of; mov r13,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,6; je .Ldn2017; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    cmp rax,7; jne .Ldn2016
.Ldn2017:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn2016; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn2016; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    cmp rax,qword ptr [dv_dqx]; jne .Ldn2016; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; cmp rax,qword ptr [dv_dqy]
    jne .Ldn2016; cmp qword ptr [dv_dqp],0; jl .Ldn2016; test r13,r13; je .Ldn2016; cmp r13,2; je .Ldn2016
    cmp r13,16; jge .Ldn2016; cmp r12,qword ptr [dv_dqx]; je .Ldn2016; cmp r12,qword ptr [dv_dqy]; je .Ldn2016
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,32; je .Ldn2018; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,3; je .Ldn2018; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; cmp rax,4; jne .Ldn2016
.Ldn2018:
    mov rax,qword ptr [dv_cn]; sub rax,qword ptr [dv_dqp]; cmp rax,8; jge .Ldn2016; mov rax,qword ptr [dv_cn]
    mov qword ptr [dv_dqp],rax; jmp .Ldn2019
.Ldn2016:
    mov qword ptr [dv_dqp],-1
.Ldn2019:
.Ldn2015:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_one_statement:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbx,rdi; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov r15,rax; cmp rbp,32; jne .Ldn2021; cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax
    pop rdx; mov rdi,r13; mov rsi,r15; call dn_assign_to; mov rdi,rbx; call dn_halves_kept; jmp .Ldn2020
.Ldn2021:
    cmp rbp,33; jne .Ldn2022; mov rdi,rbx; call dn_operate; mov rdi,rbx; call dn_halves_kept; jmp .Ldn2020
.Ldn2022:
    cmp rbp,34; jne .Ldn2023; mov rdi,rbx; call dn_count_if; jmp .Ldn2020
.Ldn2023:
    cmp rbp,35; je .Ldn2025; cmp rbp,36; jne .Ldn2024
.Ldn2025:
    mov rdi,rbx; call dn_store_at; jmp .Ldn2020
.Ldn2024:
    cmp rbp,37; jne .Ldn2026; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,40; jne .Ldn2027; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2027; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; jnz .Ldn2027; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_constant; push rax; pop rdx; pop rdi; mov esi,1
    call dn_jcond; jmp .Ldn2020
.Ldn2027:
    mov rdi,rbx; call dn_choose; test rax,rax; jz .Ldn2028; jmp .Ldn2020
.Ldn2028:
    call dn_label; mov r12,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    xor esi,esi; mov rdx,r12; call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax
    pop rdi; call dn_halves_of; test rax,rax; jz .Ldn2029; cmp qword ptr [dv_dqp],0; jl .Ldn2029
    mov rax,qword ptr [dv_cn]; sub rax,qword ptr [dv_dqp]; cmp rax,8; jge .Ldn2029; mov rax,qword ptr [dv_cn]
    mov qword ptr [dv_dqp],rax
.Ldn2029:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_gs; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; jz .Ldn2030; call dn_label; mov r14,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_ends; test rax,rax
    jnz .Ldn2031; mov edi,16; mov rsi,r14; call dn_branch_to
.Ldn2031:
    mov rdi,r12; call dn_here; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi
    call dn_gs; mov rdi,r14; call dn_here; jmp .Ldn2032
.Ldn2030:
    mov rdi,r12; call dn_here
.Ldn2032:
    jmp .Ldn2020
.Ldn2026:
    cmp rbp,38; jne .Ldn2033; call dn_label; mov r14,rax; call dn_label; mov r12,rax; mov edi,16; mov rsi,r12
    call dn_branch_to; mov rdi,r14; call dn_here; add qword ptr [dv_turn],1; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_halves_of; test rax,rax; jz .Ldn2034; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; mov qword ptr [dv_dqx],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; mov qword ptr [dv_dqy],rax; mov rax,qword ptr [dv_cn]; mov qword ptr [dv_dqp],rax
.Ldn2034:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_gs; mov rdi,r12
    call dn_here; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov esi,1
    mov rdx,r14; call dn_jcond; sub qword ptr [dv_turn],1; jmp .Ldn2020
.Ldn2033:
    cmp rbp,39; jne .Ldn2035; mov rdi,rbx; call dn_count_up; jmp .Ldn2020
.Ldn2035:
    cmp rbp,40; jne .Ldn2036; mov rdi,r13; call dn_give; jmp .Ldn2020
.Ldn2036:
    cmp rbp,41; jne .Ldn2037; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jnz .Ldn2038
    mov eax,1; jmp .Ldn2039
.Ldn2038:
    xor eax,eax
.Ldn2039:
    push rax; pop rsi; mov rdi,r13; mov rdx,qword ptr [dv_qhit]; call dn_jcond; jmp .Ldn2020
.Ldn2037:
    cmp rbp,42; jne .Ldn2040; mov rdi,r13; mov rsi,-1; xor edx,edx; call dn_ev; jmp .Ldn2020
.Ldn2040:
    cmp rbp,48; jne .Ldn2041; mov rdi,r13; xor esi,esi; xor edx,edx; call dn_jcond; jmp .Ldn2020
.Ldn2041:
    cmp rbp,43; jne .Ldn2042; mov rdi,rbx; call dn_get_text; jmp .Ldn2020
.Ldn2042:
    mov edi,offset dn_text_m62; jmp dense_stop
.Ldn2020:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_assign_to:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbx,rdi; mov r12,rsi; mov r15,rdx; mov rdi,rbx; call dn_reg_of; mov rbp,rax; mov rdi,rbx; call dn_cls
    cmp rax,2; sete al; movzx eax,al; mov r13,rax; cmp rbx,64; jae dense_bounds; mov rax,[da_wt+rbx*8]
    test rax,rax; jnz .Ldn2044; jmp .Ldn2043
.Ldn2044:
    cmp rbp,16; jge .Ldn2045; mov rdi,r12; mov rsi,rbp; mov rdx,r13; call dn_ev; jmp .Ldn2043
.Ldn2045:
    mov rdi,r12; mov rsi,-1; mov edx,1; call dn_ev; mov r14,rax; mov rdi,rbp; mov rsi,r14; mov edx,1
    call dn_move
.Ldn2043:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_operate:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov rbp,rdi; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; mov qword ptr [rsp+0],rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov r14,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; mov r13,rax; mov rdi,qword ptr [rsp+0]; call dn_reg_of; mov rbx,rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_aft+rbp*8]; mov qword ptr [rsp+8],rax; mov rdi,rbp; call dn_wide; test rax,rax
    jnz .Ldn2047; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setl al; movzx eax,al
    test rax,rax; jz .Ldn2048; mov rdi,qword ptr [rsp+0]; call dn_cls; cmp rax,2; sete al; movzx eax,al
.Ldn2048:
.Ldn2047:
    mov r12,rax; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov rax,rbx
    mov qword ptr [rsp+16],rax; cmp rbx,16; jl .Ldn2049; cmp r13,3; je .Ldn2051; cmp r13,4; jne .Ldn2050
.Ldn2051:
    cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,1; jne .Ldn2050; cmp r14,65536
    jae dense_bounds; mov rax,[da_nv+r14*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn2050
    cmp r13,3; jne .Ldn2052; xor eax,eax; jmp .Ldn2053
.Ldn2052:
    mov eax,5
.Ldn2053:
    push rax; cmp r14,65536; jae dense_bounds; mov rax,[da_nv+r14*8]; push rax; pop rcx; pop rdi; mov esi,1
    mov rdx,rbx; call dn_alui; mov rdi,rbp; call dn_noov; test rax,rax; jnz .Ldn2054; xor edi,edi; call dn_trap
.Ldn2054:
    jmp .Ldn2046
.Ldn2050:
    mov rdi,r14; call dn_uses; or rax,qword ptr [rsp+8]; push rax; mov rdi,r14; call dn_smash; push rax; pop rsi
    pop rdi; call dn_pick; mov rbx,rax; mov rdi,rbx; mov rsi,qword ptr [rsp+16]; mov edx,1; call dn_move
    mov eax,1; mov rcx,rbx; shl rax,cl; or qword ptr [dv_busy],rax; mov rax,r12; test rax,rax; jnz .Ldn2055
    mov rdi,qword ptr [rsp+0]; call dn_cls; cmp rax,2; sete al; movzx eax,al; test rax,rax; jz .Ldn2056
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setl al; movzx eax,al
.Ldn2056:
.Ldn2055:
    mov r12,rax
.Ldn2049:
    cmp r13,3; jne .Ldn2057; mov rdi,rbp; call dn_lea2; test rax,rax; jz .Ldn2057; mov rax,qword ptr [dv_lindex]
    mov qword ptr [rsp+24],rax; mov r15,qword ptr [dv_lscale]; mov rax,qword ptr [dv_ldisp]
    mov qword ptr [rsp+48],rax; mov rdi,qword ptr [rsp+24]; mov rsi,-1; mov rdx,r12; call dn_ev
    mov qword ptr [rsp+24],rax; mov rdi,rbx; mov rsi,qword ptr [rsp+24]; mov rdx,r15; mov rcx,qword ptr [rsp+48]
    call dn_at_mem; mov rdi,rbx; mov rsi,r12; call dn_address; jmp .Ldn2058
.Ldn2057:
    cmp r13,6; je .Ldn2060; cmp r13,7; jne .Ldn2059
.Ldn2060:
    mov rdi,rbp; mov rsi,qword ptr [rsp+0]; call dn_ext_old; test rax,rax; jz .Ldn2061; mov edi,99; mov esi,1
    mov rdx,rbx; mov rcx,rbx; call dn_ins
.Ldn2061:
    mov rax,qword ptr [rsp+0]; mov qword ptr [dv_dqo],rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nc+rbp*8]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]; push rax; mov eax,1
    mov rcx,qword ptr [rsp+16]; shl rax,cl; not rax; and rax,qword ptr [rsp+24]; push rax; pop r11; pop rdx
    pop rsi; mov rdi,r13; xor ecx,ecx; mov r8,r14; mov r9,rbx; mov r10,rbx; mov rax,r12; call dn_divide
    mov qword ptr [rsp+32],rax; mov qword ptr [dv_dqo],-1; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nlo+rbp*8]; test rax,rax; jge .Ldn2062; mov rdi,qword ptr [rsp+0]; call dn_cls; cmp rax,2
    jne .Ldn2062; mov rdi,rbp; call dn_wide; test rax,rax; jnz .Ldn2062; mov edi,99; mov esi,1; mov rdx,rbx
    mov rcx,qword ptr [rsp+32]; call dn_ins; jmp .Ldn2063
.Ldn2062:
    mov rax,r12; test rax,rax; jnz .Ldn2064; mov rdi,rbp; call dn_wide
.Ldn2064:
    push rax; pop rdx; mov rdi,rbx; mov rsi,qword ptr [rsp+32]; call dn_move
.Ldn2063:
    jmp .Ldn2065
.Ldn2059:
    cmp r13,46; je .Ldn2067; cmp r13,47; jne .Ldn2066
.Ldn2067:
    mov rax,r12; test rax,rax; jnz .Ldn2068; mov rdi,r14; call dn_wide; test rax,rax; jnz .Ldn2069
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; cmp rax,-2147483648; jl .Ldn2069; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nd+rbp*8]; cmp rax,2147483647; jle .Ldn2068
.Ldn2069:
    mov r12d,1; mov rdi,rbp; mov rsi,qword ptr [rsp+0]; call dn_ext_old; test rax,rax; jz .Ldn2070; mov edi,99
    mov esi,1; mov rdx,rbx; mov rcx,rbx; call dn_ins
.Ldn2070:
.Ldn2068:
    mov rdi,r14; mov rsi,r12; call dn_src2; mov r15,rax; cmp r15,400; jne .Ldn2071; mov rdi,qword ptr [rsp+8]
    xor esi,esi; call dn_pick; mov r15,rax; mov rdi,r15; mov rsi,qword ptr [dv_simm]; call dn_number
.Ldn2071:
    mov edi,7; mov rsi,r12; mov rdx,rbx; mov rcx,r15; call dn_alu; cmp r13,46; jne .Ldn2072; mov eax,3916
    jmp .Ldn2073
.Ldn2072:
    mov eax,3919
.Ldn2073:
    push rax; pop rdi; mov rsi,r12; mov rdx,rbx; mov rcx,r15; call dn_ins; jmp .Ldn2074
.Ldn2066:
    cmp r13,5; jne .Ldn2075; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,1; jne .Ldn2075
    cmp r14,65536; jae dense_bounds; mov rax,[da_nv+r14*8]; push rax; pop rdi; call dn_small; test rax,rax
    jz .Ldn2075; mov rdi,rbp; mov rsi,rbx; mov rdx,r12; call dn_scale; jmp .Ldn2076
.Ldn2075:
    mov rdi,r14; mov rsi,r12; call dn_src2; mov r15,rax; cmp r13,5; jne .Ldn2077; mov edi,4015; mov rsi,r12
    mov rdx,rbx; mov rcx,r15; call dn_ins; jmp .Ldn2078
.Ldn2077:
    cmp r13,3; jne .Ldn2079; xor eax,eax; jmp .Ldn2080
.Ldn2079:
    mov eax,5
.Ldn2080:
    push rax; pop rdi; mov rsi,r12; mov rdx,rbx; mov rcx,r15; call dn_alu
.Ldn2078:
    mov rdi,rbp; call dn_noov; test rax,rax; jnz .Ldn2081; xor edi,edi; call dn_trap; jmp .Ldn2082
.Ldn2081:
    cmp r13,5; je .Ldn2083; mov rax,r12; test rax,rax; jnz .Ldn2084; mov rdi,r14; call dn_wide; test rax,rax
    jnz .Ldn2083; cmp rbp,65536; jae dense_bounds; mov rax,[da_nc+rbp*8]; cmp rax,-2147483648; jl .Ldn2083
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nd+rbp*8]; cmp rax,2147483647; jg .Ldn2083
.Ldn2084:
    mov rdi,rbx; mov rsi,r12; call dn_flags
.Ldn2083:
.Ldn2082:
.Ldn2076:
.Ldn2074:
.Ldn2065:
.Ldn2058:
    cmp qword ptr [rsp+16],rbx; je .Ldn2085; mov rdi,qword ptr [rsp+16]; mov rsi,rbx; mov edx,1; call dn_move
.Ldn2085:
    mov rax,qword ptr [rsp+40]; mov qword ptr [dv_busy],rax
.Ldn2046:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_ext_old:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nc+rbx*8]; test rax,rax; setl al; movzx eax,al; test rax,rax; jz .Ldn2087
    mov rdi,rbp; call dn_cls; cmp rax,2; setl al; movzx eax,al
.Ldn2087:
    jmp .Ldn2086
.Ldn2086:
    pop rbp; pop rbx; ret
dn_scale:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; mov rbp,rsi
    mov r13,rdx; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rbx,rax; mov rdi,r12; call dn_noov; test rax,rax; jz .Ldn2089
    cmp rbx,2; jne .Ldn2089; xor edi,edi; mov rsi,r13; mov rdx,rbp; mov rcx,rbp; call dn_alu; jmp .Ldn2090
.Ldn2089:
    mov rdi,r12; call dn_noov; test rax,rax; jz .Ldn2091; cmp rbx,3; je .Ldn2092; cmp rbx,5; je .Ldn2092
    cmp rbx,9; jne .Ldn2091
.Ldn2092:
    cmp rbx,3; jne .Ldn2093; mov eax,1; jmp .Ldn2094
.Ldn2093:
    cmp rbx,5; jne .Ldn2095; mov eax,2; jmp .Ldn2096
.Ldn2095:
    mov eax,3
.Ldn2096:
.Ldn2094:
    push rax; pop rdx; mov rdi,rbp; mov rsi,rbp; xor ecx,ecx; call dn_at_mem; mov rdi,rbp; mov rsi,r13
    call dn_address; jmp .Ldn2097
.Ldn2091:
    mov rdi,r12; call dn_noov; test rax,rax; jz .Ldn2098; test rbx,rbx; jle .Ldn2098; mov rax,rbx; sub rax,1
    and rax,rbx; test rax,rax; jnz .Ldn2098; mov rdi,rbx; call dn_log2; push rax; pop rcx; mov edi,4
    mov rsi,r13; mov rdx,rbp; call dn_shift; jmp .Ldn2099
.Ldn2098:
    mov rdi,rbx; call dn_tiny; test rax,rax; jz .Ldn2100; mov eax,107; jmp .Ldn2101
.Ldn2100:
    mov eax,105
.Ldn2101:
    push rax; pop rdi; mov rsi,r13; mov rdx,rbp; mov rcx,rbp; call dn_ins; mov rdi,rbx; call dn_tiny
    test rax,rax; jz .Ldn2102; mov rdi,rbx; call dn_b1; jmp .Ldn2103
.Ldn2102:
    mov rdi,rbx; call dn_b4
.Ldn2103:
    mov rdi,r12; call dn_noov; test rax,rax; jnz .Ldn2104; xor edi,edi; call dn_trap
.Ldn2104:
.Ldn2099:
.Ldn2097:
.Ldn2090:
.Ldn2088:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_count_if:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov rbx,rdi; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov r14,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r15,rax; mov rdi,r14; call dn_reg_of; mov rbp,rax; mov rdi,rbx
    call dn_wide; test rax,rax; jnz .Ldn2106; cmp rbx,65536; jae dense_bounds; mov rax,[da_nlo+rbx*8]
    test rax,rax; setl al; movzx eax,al; test rax,rax; jz .Ldn2107; mov rdi,r14; call dn_cls; cmp rax,2; sete al
    movzx eax,al
.Ldn2107:
.Ldn2106:
    mov r12,rax; cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,10; jne .Ldn2108; mov rdi,rbx
    call dn_noov; test rax,rax; jz .Ldn2108; mov rdi,r15; call dn_compare_code; mov qword ptr [rsp+0],rax
    cmp qword ptr [rsp+0],2; jne .Ldn2109; mov edi,2; mov rsi,r12; mov rdx,rbp; xor ecx,ecx; call dn_alui
    jmp .Ldn2110
.Ldn2109:
    cmp qword ptr [rsp+0],3; jne .Ldn2111; mov edi,3; mov rsi,r12; mov rdx,rbp; mov rcx,-1; call dn_alui
    jmp .Ldn2112
.Ldn2111:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; mov eax,1; mov rcx,r14; shl rax,cl
    mov rcx,rax; pop rax; or rax,rcx; push rax; pop rdi; xor esi,esi; call dn_pick; mov r13,rax; mov eax,3984
    add rax,qword ptr [rsp+0]; push rax; pop rdi; xor esi,esi; mov rdx,r13; call dn_insb; mov edi,4022
    mov rsi,r13; mov rdx,r13; call dn_insb; mov edi,1; mov rsi,r12; mov rdx,r13; mov rcx,rbp; call dn_ins
.Ldn2112:
.Ldn2110:
    jmp .Ldn2105
.Ldn2108:
    call dn_label; mov qword ptr [rsp+8],rax; mov rdi,r15; xor esi,esi; mov rdx,qword ptr [rsp+8]; call dn_jcond
    xor edi,edi; mov rsi,r12; mov rdx,rbp; mov ecx,1; call dn_alui; mov rdi,rbx; call dn_noov; test rax,rax
    jnz .Ldn2113; xor edi,edi; call dn_trap
.Ldn2113:
    mov rdi,qword ptr [rsp+8]; call dn_here
.Ldn2105:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_store_at:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov r14,rdi; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; mov qword ptr [rsp+40],rax
    cmp r14,65536; jae dense_bounds; mov rax,[da_nc+r14*8]; mov r12,rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_nv+r14*8]; mov rbp,rax; cmp qword ptr [rsp+40],35; sete al; movzx eax,al; test rax,rax
    jz .Ldn2115; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,8
    sete al; movzx eax,al
.Ldn2115:
    mov r13,rax; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+56],rax; mov rbx,-1; mov rdi,r12; call dn_leaf
    test rax,rax; jnz .Ldn2116; mov eax,1; jmp .Ldn2117
.Ldn2116:
    xor eax,eax
.Ldn2117:
    mov qword ptr [rsp+48],rax; mov rax,r13; test rax,rax; jnz .Ldn2118; cmp rbp,46; sete al; movzx eax,al
    test rax,rax; jnz .Ldn2120; cmp rbp,47; sete al; movzx eax,al
.Ldn2120:
    test rax,rax; jz .Ldn2119; mov rdi,r12; call dn_wide
.Ldn2119:
.Ldn2118:
    mov qword ptr [rsp+32],rax; mov rax,qword ptr [rsp+48]; test rax,rax; jz .Ldn2121; mov rdi,r14
    call dn_late_index; test rax,rax; jz .Ldn2121; mov rdi,r12; mov rsi,-1; mov rdx,qword ptr [rsp+32]
    call dn_ev; mov rbx,rax; mov eax,1; mov rcx,rbx; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,r14
    call dn_adr; jmp .Ldn2122
.Ldn2121:
    mov rax,qword ptr [rsp+48]; test rax,rax; jz .Ldn2123; mov rdi,r14; mov rsi,r12; call dn_adr_held
    mov rax,qword ptr [dv_mbase]; mov qword ptr [rsp+0],rax; mov r15,qword ptr [dv_mindex]
    mov rax,qword ptr [dv_mscale]; mov qword ptr [rsp+16],rax; mov rax,qword ptr [dv_mdisp]
    mov qword ptr [rsp+24],rax; mov rdi,r12; mov rsi,-1; mov rdx,qword ptr [rsp+32]; call dn_ev; mov rbx,rax
    mov eax,1; mov rcx,rbx; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r15
    mov rdx,qword ptr [rsp+16]; mov rcx,qword ptr [rsp+24]; call dn_at_mem; jmp .Ldn2124
.Ldn2123:
    mov rdi,r14; call dn_adr; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2; jne .Ldn2125
    mov rax,qword ptr [dv_mbase]; mov qword ptr [rsp+0],rax; mov r15,qword ptr [dv_mindex]
    mov rax,qword ptr [dv_mscale]; mov qword ptr [rsp+16],rax; mov rax,qword ptr [dv_mdisp]
    mov qword ptr [rsp+24],rax; mov eax,1; mov rcx,qword ptr [rsp+0]; shl rax,cl; push rax; test r15,r15
    jl .Ldn2126; mov eax,1; mov rcx,r15; shl rax,cl; jmp .Ldn2127
.Ldn2126:
    xor eax,eax
.Ldn2127:
    mov rcx,rax; pop rax; or rax,rcx; or qword ptr [dv_busy],rax; mov rdi,r12; mov rsi,-1
    mov rdx,qword ptr [rsp+32]; call dn_ev; mov rbx,rax; mov eax,1; mov rcx,rbx; shl rax,cl
    or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r15; mov rdx,qword ptr [rsp+16]
    mov rcx,qword ptr [rsp+24]; call dn_at_mem; jmp .Ldn2128
.Ldn2125:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rdi; call dn_small; test rax,rax
    jz .Ldn2130; cmp rbp,5; je .Ldn2130; cmp rbp,46; je .Ldn2130; cmp rbp,47; je .Ldn2130; cmp rbp,6
    je .Ldn2130; cmp rbp,7; jne .Ldn2129
.Ldn2130:
    mov rax,qword ptr [dv_mbase]; mov qword ptr [rsp+0],rax; mov r15,qword ptr [dv_mindex]
    mov rax,qword ptr [dv_mscale]; mov qword ptr [rsp+16],rax; mov rax,qword ptr [dv_mdisp]
    mov qword ptr [rsp+24],rax; mov eax,1; mov rcx,qword ptr [rsp+0]; shl rax,cl; push rax; test r15,r15
    jl .Ldn2131; mov eax,1; mov rcx,r15; shl rax,cl; jmp .Ldn2132
.Ldn2131:
    xor eax,eax
.Ldn2132:
    mov rcx,rax; pop rax; or rax,rcx; or qword ptr [dv_busy],rax; cmp r14,65536; jae dense_bounds
    mov rax,[da_aft+r14*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov rbx,rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rsi; mov rdi,rbx; call dn_number; mov eax,1
    mov rcx,rbx; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+0]; mov rsi,r15
    mov rdx,qword ptr [rsp+16]; mov rcx,qword ptr [rsp+24]; call dn_at_mem
.Ldn2129:
.Ldn2128:
.Ldn2124:
.Ldn2122:
    cmp qword ptr [rsp+40],36; jne .Ldn2133; test rbx,rbx; jge .Ldn2134; mov edi,198; xor esi,esi; xor edx,edx
    xor ecx,ecx; call dn_mem; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rdi
    call dn_b1; jmp .Ldn2135
.Ldn2134:
    mov edi,136; xor esi,esi; mov rdx,rbx; mov ecx,1; call dn_mem
.Ldn2135:
    jmp .Ldn2136
.Ldn2133:
    mov rax,rbp; test rax,rax; jnz .Ldn2137; test rbx,rbx; jge .Ldn2138; mov edi,199; mov rsi,r13; xor edx,edx
    xor ecx,ecx; call dn_mem; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rdi
    call dn_b4; jmp .Ldn2139
.Ldn2138:
    mov edi,137; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; call dn_mem
.Ldn2139:
    jmp .Ldn2140
.Ldn2137:
    cmp rbp,3; je .Ldn2142; cmp rbp,4; jne .Ldn2141
.Ldn2142:
    test rbx,rbx; jge .Ldn2143; cmp rbp,3; jne .Ldn2144; xor eax,eax; jmp .Ldn2145
.Ldn2144:
    mov eax,5
.Ldn2145:
    push rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rcx; pop rdi; mov rsi,r13
    mov edx,300; call dn_alui; jmp .Ldn2146
.Ldn2143:
    cmp rbp,3; jne .Ldn2147; mov eax,1; jmp .Ldn2148
.Ldn2147:
    mov eax,41
.Ldn2148:
    push rax; pop rdi; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; call dn_mem
.Ldn2146:
    mov rdi,r14; call dn_noov; test rax,rax; jnz .Ldn2149; xor edi,edi; call dn_trap
.Ldn2149:
    jmp .Ldn2150
.Ldn2141:
    cmp rbp,46; je .Ldn2152; cmp rbp,47; jne .Ldn2151
.Ldn2152:
    cmp r14,65536; jae dense_bounds; mov rax,[da_aft+r14*8]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov qword ptr [rsp+8],rax; mov rdi,r12; call dn_wide; test rax,rax; jz .Ldn2153; mov rax,r13; test rax,rax
    jnz .Ldn2153; mov edi,99; mov esi,1; mov rdx,qword ptr [rsp+8]; xor ecx,ecx; call dn_mem; mov edi,59
    mov esi,1; mov rdx,qword ptr [rsp+8]; mov rcx,rbx; call dn_ins; jmp .Ldn2154
.Ldn2153:
    mov edi,139; mov rsi,r13; mov rdx,qword ptr [rsp+8]; xor ecx,ecx; call dn_mem; mov edi,59; mov rsi,r13
    mov rdx,qword ptr [rsp+8]; mov rcx,rbx; call dn_ins
.Ldn2154:
    cmp rbp,46; jne .Ldn2155; mov eax,3916; jmp .Ldn2156
.Ldn2155:
    mov eax,3919
.Ldn2156:
    push rax; pop rdi; mov rsi,r13; mov rdx,qword ptr [rsp+8]; mov rcx,rbx; call dn_ins; mov rdi,r13
    mov rsi,qword ptr [rsp+8]; call dn_mem_again; jmp .Ldn2157
.Ldn2151:
    cmp rbp,5; jne .Ldn2158; mov edi,4015; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; call dn_mem; mov rdi,r14
    call dn_noov; test rax,rax; jnz .Ldn2159; xor edi,edi; call dn_trap
.Ldn2159:
    mov edi,137; mov rsi,r13; mov rdx,rbx; xor ecx,ecx; call dn_mem; jmp .Ldn2160
.Ldn2158:
    mov edi,offset dn_text_m63; jmp dense_stop
.Ldn2160:
.Ldn2157:
.Ldn2150:
.Ldn2140:
.Ldn2136:
    mov rax,qword ptr [rsp+56]; mov qword ptr [dv_busy],rax
.Ldn2114:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_mem_again:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov edi,137; mov rsi,rbx
    mov rdx,rbp; xor ecx,ecx; call dn_mem
.Ldn2161:
    pop rbp; pop rbx; ret
dn_term:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; mov rdi,rbx; call dn_sure; push rax; pop rsi; pop rdi; call dn_split
    mov rax,qword ptr [dv_gterm]; test rax,rax; jz .Ldn2163; mov rax,qword ptr [dv_gterm]; jmp .Ldn2164
.Ldn2163:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
.Ldn2164:
    jmp .Ldn2162
.Ldn2162:
    pop rbx; ret
dn_adr_held:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov rbp,rdi; mov r12,rsi; mov rdi,rbp; call dn_adr; mov rbx,qword ptr [dv_mindex]; test rbx,rbx; jl .Ldn2166
    mov rdi,r12; call dn_smash; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jnz .Ldn2167; mov rdi,rbp
    call dn_term; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_aft+rcx*8]; push rax; pop rsi
    mov rdi,rbx; call dn_free; test rax,rax; jnz .Ldn2166
.Ldn2167:
    mov rdi,rbp; call dn_term; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_aft+rcx*8]; push rax
    mov rdi,r12; call dn_uses; mov rcx,rax; pop rax; or rax,rcx; push rax; mov rdi,r12; call dn_smash; push rax
    pop rsi; pop rdi; call dn_pick; mov r13,rax; mov r14,qword ptr [dv_mbase]; mov r15,qword ptr [dv_mscale]
    mov rax,qword ptr [dv_mdisp]; mov qword ptr [rsp+0],rax; mov rdi,r13; mov rsi,rbx; mov edx,1; call dn_move
    mov rdi,r14; mov rsi,r13; mov rdx,r15; mov rcx,qword ptr [rsp+0]; call dn_at_mem; mov rbx,r13
.Ldn2166:
    mov eax,1; mov rcx,qword ptr [dv_mbase]; shl rax,cl; push rax; test rbx,rbx; jl .Ldn2168; mov eax,1
    mov rcx,rbx; shl rax,cl; jmp .Ldn2169
.Ldn2168:
    xor eax,eax
.Ldn2169:
    mov rcx,rax; pop rax; or rax,rcx; or qword ptr [dv_busy],rax
.Ldn2165:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_count_up:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov rbx,rdi; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov r15,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    mov qword ptr [rsp+0],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; sar rax,1
    mov qword ptr [rsp+48],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; and rax,1
    mov qword ptr [rsp+8],rax; mov rdi,r15; call dn_reg_of; mov rbp,rax; mov rdi,r15; call dn_cls; cmp rax,2
    sete al; movzx eax,al; test rax,rax; jnz .Ldn2171; mov rdi,qword ptr [rsp+0]; call dn_wide; test rax,rax
    jnz .Ldn2171; mov rdi,r13; call dn_wide
.Ldn2171:
    mov r14,rax; mov rdi,r13; call dn_wide; test rax,rax; jz .Ldn2172; cmp rbp,16; jge .Ldn2172; mov rdi,r13
    mov rsi,rbp; mov edx,1; call dn_ev; jmp .Ldn2173
.Ldn2172:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; pop rdx; mov rdi,r15; mov rsi,r13
    call dn_assign_to
.Ldn2173:
    call dn_label; mov qword ptr [rsp+16],rax; call dn_label; mov qword ptr [rsp+24],rax; call dn_label
    mov qword ptr [rsp+32],rax; mov rdi,rbx; call dn_lanes; test rax,rax; jz .Ldn2174; jmp .Ldn2170
.Ldn2174:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]
    add rax,qword ptr [rsp+8]; push rax; cmp r13,65536; jae dense_bounds; mov rax,[da_nhi+r13*8]; mov rcx,rax
    pop rax; cmp rax,rcx; jg .Ldn2175; mov edi,16; mov rsi,qword ptr [rsp+24]; call dn_branch_to
.Ldn2175:
    mov rdi,qword ptr [rsp+16]; call dn_here; add qword ptr [dv_turn],1; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nd+rbx*8]; push rax; pop rdi; call dn_gs; sub qword ptr [dv_turn],1; xor edi,edi; mov rsi,r14
    mov rdx,rbp; mov rcx,qword ptr [rsp+48]; call dn_alui; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nhi+rbx*8]; movabs rcx,4611686018427387904; cmp rax,rcx; jl .Ldn2176; xor edi,edi
    mov rsi,qword ptr [rsp+32]; call dn_branch_to
.Ldn2176:
    mov rdi,qword ptr [rsp+24]; call dn_here; mov rdi,qword ptr [rsp+0]; mov rsi,r14; call dn_src2; mov r12,rax
    cmp r12,400; jne .Ldn2177; mov edi,7; mov rsi,r14; mov rdx,rbp; mov rcx,qword ptr [dv_simm]; call dn_alui
    jmp .Ldn2178
.Ldn2177:
    cmp rbp,16; jl .Ldn2179; cmp r12,16; jl .Ldn2180; cmp rbx,65536; jae dense_bounds; mov rax,[da_aft+rbx*8]
    push rax; pop rdi; xor esi,esi; call dn_pick; mov qword ptr [rsp+40],rax; mov rdi,qword ptr [rsp+40]
    mov rsi,r12; mov edx,1; call dn_move; mov r12,qword ptr [rsp+40]
.Ldn2180:
    mov edi,57; mov rsi,r14; mov rdx,r12; mov rcx,rbp; call dn_ins; jmp .Ldn2181
.Ldn2179:
    mov edi,7; mov rsi,r14; mov rdx,rbp; mov rcx,r12; call dn_alu
.Ldn2181:
.Ldn2178:
    mov rax,qword ptr [rsp+8]; test rax,rax; jz .Ldn2182; mov eax,14; jmp .Ldn2183
.Ldn2182:
    mov eax,12
.Ldn2183:
    push rax; pop rdi; mov rsi,qword ptr [rsp+16]; call dn_branch_to; mov rdi,qword ptr [rsp+32]; call dn_here
.Ldn2170:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_constant:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; xor ebx,ebx; jmp .Ldn2186
.Ldn2185:
    cmp rbx,64; jae dense_bounds; mov rax,[da_rcv+rbx*8]; cmp rax,rbp; jne .Ldn2188; cmp rbx,64
    jae dense_bounds; mov rax,[da_rcl+rbx*8]; jmp .Ldn2184
.Ldn2188:
    add rbx,1
.Ldn2186:
    cmp rbx,qword ptr [dv_rcn]; jl .Ldn2185
.Ldn2187:
    cmp qword ptr [dv_rcn],64; jl .Ldn2189; mov edi,offset dn_text_m64; jmp dense_stop
.Ldn2189:
    mov rax,rbp; mov rcx,qword ptr [dv_rcn]; cmp rcx,64; jae dense_bounds; mov [da_rcv+rcx*8],rax; call dn_label
    mov rcx,qword ptr [dv_rcn]; cmp rcx,64; jae dense_bounds; mov [da_rcl+rcx*8],rax; add qword ptr [dv_rcn],1
    mov rax,qword ptr [dv_rcn]; sub rax,1; mov rcx,rax; cmp rcx,64; jae dense_bounds; mov rax,[da_rcl+rcx*8]
    jmp .Ldn2184
.Ldn2184:
    pop rbp; pop rbx; ret
dn_give:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,14; je .Ldn2192; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    cmp rax,25; jne .Ldn2191
.Ldn2192:
    call dn_label; mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,25; jne .Ldn2193
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; xor edi,edi; call dn_constant; push rax
    pop rdx; pop rdi; xor esi,esi; call dn_jcond; xor edi,edi; mov esi,1; call dn_number; call dn_leave
    jmp .Ldn2190
.Ldn2193:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2194; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_constant; push rax; pop rdx; pop rdi
    xor esi,esi; call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_give; jmp .Ldn2190
.Ldn2194:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2195; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_constant; push rax; pop rdx; pop rdi
    mov esi,1; call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi
    call dn_give; jmp .Ldn2190
.Ldn2195:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; xor esi,esi; mov rdx,rbp
    call dn_jcond; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_give
    mov rdi,rbp; call dn_here; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; push rax; pop rdi
    call dn_give; jmp .Ldn2190
.Ldn2191:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,1; jne .Ldn2196; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi; call dn_constant; push rax; pop rsi; mov edi,16
    call dn_branch_to; jmp .Ldn2190
.Ldn2196:
    mov rdi,rbx; xor esi,esi; mov edx,1; call dn_ev; call dn_leave
.Ldn2190:
    pop rbp; pop rbx; ret
dn_leave:
    cmp rsp,[dense_floor]; jb dense_deep; xor edi,edi; call dn_take_reg; mov rax,qword ptr [dv_frame]
    test rax,rax; jnz .Ldn2199; mov rax,qword ptr [dv_pn]; sub rax,1; cmp rax,qword ptr [dv_cur]; jne .Ldn2198
.Ldn2199:
    mov edi,16; mov rsi,qword ptr [dv_tail]; call dn_branch_to; jmp .Ldn2200
.Ldn2198:
    mov edi,195; call dn_b1
.Ldn2200:
.Ldn2197:
    ret
dn_arrange:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; jmp .Ldn2203
.Ldn2202:
    xor ebp,ebp; jmp .Ldn2206
.Ldn2205:
    xor ebx,ebx; jmp .Ldn2209
.Ldn2208:
    add rbx,1
.Ldn2209:
    cmp rbx,qword ptr [dv_mvn]; jge .Ldn2211; cmp rbx,rbp; je .Ldn2208; cmp rbx,32; jae dense_bounds
    mov rax,[da_mvs+rbx*8]; push rax; cmp rbp,32; jae dense_bounds; mov rax,[da_mvd+rbp*8]; mov rcx,rax; pop rax
    cmp rax,rcx; jne .Ldn2208
.Ldn2211:
.Ldn2210:
    cmp rbx,qword ptr [dv_mvn]; jne .Ldn2212; jmp .Ldn2207
.Ldn2212:
    add rbp,1
.Ldn2206:
    cmp rbp,qword ptr [dv_mvn]; jl .Ldn2205
.Ldn2207:
    cmp rbp,qword ptr [dv_mvn]; jge .Ldn2213; cmp rbp,32; jae dense_bounds; mov rax,[da_mvd+rbp*8]; push rax
    cmp rbp,32; jae dense_bounds; mov rax,[da_mvs+rbp*8]; push rax; pop rsi; pop rdi; mov edx,1; call dn_move
    sub qword ptr [dv_mvn],1; mov rcx,qword ptr [dv_mvn]; cmp rcx,32; jae dense_bounds; mov rax,[da_mvd+rcx*8]
    cmp rbp,32; jae dense_bounds; mov [da_mvd+rbp*8],rax; mov rcx,qword ptr [dv_mvn]; cmp rcx,32
    jae dense_bounds; mov rax,[da_mvs+rcx*8]; cmp rbp,32; jae dense_bounds; mov [da_mvs+rbp*8],rax; jmp .Ldn2214
.Ldn2213:
    mov rax,[da_mvd+0]; push rax; mov rax,[da_mvs+0]; mov rcx,rax; pop rax; cmp rax,rcx; jne .Ldn2215
    sub qword ptr [dv_mvn],1; mov rcx,qword ptr [dv_mvn]; cmp rcx,32; jae dense_bounds; mov rax,[da_mvd+rcx*8]
    mov [da_mvd+0],rax; mov rcx,qword ptr [dv_mvn]; cmp rcx,32; jae dense_bounds; mov rax,[da_mvs+rcx*8]
    mov [da_mvs+0],rax; jmp .Ldn2216
.Ldn2215:
    mov rax,[da_mvd+0]; mov r12,rax; mov rax,[da_mvs+0]; mov r13,rax; mov edi,135; mov esi,1; mov rdx,r12
    mov rcx,r13; call dn_ins; xor ebp,ebp; jmp .Ldn2218
.Ldn2217:
    cmp rbp,32; jae dense_bounds; mov rax,[da_mvs+rbp*8]; cmp rax,r12; jne .Ldn2220; mov rax,r13; cmp rbp,32
    jae dense_bounds; mov [da_mvs+rbp*8],rax; jmp .Ldn2221
.Ldn2220:
    cmp rbp,32; jae dense_bounds; mov rax,[da_mvs+rbp*8]; cmp rax,r13; jne .Ldn2222; mov rax,r12; cmp rbp,32
    jae dense_bounds; mov [da_mvs+rbp*8],rax
.Ldn2222:
.Ldn2221:
    add rbp,1
.Ldn2218:
    cmp rbp,qword ptr [dv_mvn]; jl .Ldn2217
.Ldn2219:
.Ldn2216:
.Ldn2214:
.Ldn2203:
    mov rax,qword ptr [dv_mvn]; test rax,rax; jnz .Ldn2202
.Ldn2204:
.Ldn2201:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_queue:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,rbp; je .Ldn2224
    mov rax,rbx; mov rcx,qword ptr [dv_mvn]; cmp rcx,32; jae dense_bounds; mov [da_mvd+rcx*8],rax; mov rax,rbp
    mov rcx,qword ptr [dv_mvn]; cmp rcx,32; jae dense_bounds; mov [da_mvs+rcx*8],rax; add qword ptr [dv_mvn],1
.Ldn2224:
.Ldn2223:
    pop rbp; pop rbx; ret
dn_call_args:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov r14,rdi; mov r15,qword ptr [dv_busy]; mov rbx,r14; xor r13d,r13d; jmp .Ldn2227
.Ldn2226:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbp,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; cmp rax,2; jne .Ldn2229; mov rdi,rbp; call dn_ext; test rax,rax; jnz .Ldn2229
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi; call dn_argreg; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_reg_of; push rax; pop rsi
    pop rdi; call dn_queue; cmp rbp,65536; jae dense_bounds; mov rax,[da_ty+rbp*8]; cmp rax,2; jne .Ldn2230
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; add rax,1; push rax; pop rdi; call dn_argreg
    push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; add rax,1; push rax; pop rdi
    call dn_reg_of; push rax; pop rsi; pop rdi; call dn_queue
.Ldn2230:
    jmp .Ldn2231
.Ldn2229:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nx+rbx*8]; push rax; pop rdi; call dn_late; push rax; pop rsi; pop rdi; call dn_pick; push rax
    pop rsi; mov rdi,rbp; mov edx,1; call dn_ev; mov r12,rax; mov eax,1; mov rcx,r12; shl rax,cl
    or qword ptr [dv_busy],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; push rax; pop rdi
    call dn_argreg; push rax; pop rdi; mov rsi,r12; call dn_queue
.Ldn2231:
    add r13,1; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn2227:
    mov rax,rbx; test rax,rax; jnz .Ldn2226
.Ldn2228:
    call dn_arrange; mov rax,r15; mov qword ptr [dv_busy],rax
.Ldn2225:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_late:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; xor ebp,ebp; jmp .Ldn2234
.Ldn2233:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_smash; or rax,rbp
    mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn2234:
    mov rax,rbx; test rax,rax; jnz .Ldn2233
.Ldn2235:
    mov rax,rbp; jmp .Ldn2232
.Ldn2232:
    pop rbp; pop rbx; ret
dn_argmask:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; xor r12d,r12d; xor ebx,ebx
    jmp .Ldn2238
.Ldn2237:
    mov rdi,rbx; call dn_argreg; mov rcx,rax; mov eax,1; shl rax,cl; or rax,r12; mov r12,rax; add rbx,1
.Ldn2238:
    cmp rbp,1024; jae dense_bounds; mov rax,[da_pargs+rbp*8]; cmp rax,rbx; jg .Ldn2237; cmp rbx,2; jge .Ldn2240
    cmp rbp,1024; jae dense_bounds; mov rax,[da_psink+rbp*8]; test rax,rax; jnz .Ldn2237
.Ldn2240:
.Ldn2239:
    mov rax,r12; jmp .Ldn2236
.Ldn2236:
    pop r12; pop rbp; pop rbx; ret
dn_select:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov qword ptr [rsp+0],rdi; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov r15,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    mov qword ptr [rsp+16],rax; mov rdi,r15; call dn_wide; mov qword ptr [rsp+24],rax; mov rdi,qword ptr [rsp+0]
    call dn_uniform; mov r12,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; mov rbx,rax; mov rax,r12; test rax,rax; jz .Ldn2242; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax
    pop rdi; call dn_argmask; jmp .Ldn2243
.Ldn2242:
    xor eax,eax
.Ldn2243:
    mov qword ptr [rsp+8],rax; mov rdi,r15; call dn_leaf; test rax,rax; jz .Ldn2244; cmp r15,65536
    jae dense_bounds; mov rax,[da_aft+r15*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+8]; call dn_pick
    jmp .Ldn2245
.Ldn2244:
    mov rax,-1
.Ldn2245:
    push rax; pop rsi; mov rdi,r15; mov rdx,qword ptr [rsp+24]; call dn_ev; mov r13,rax
    mov rax,qword ptr [rsp+8]; mov rcx,r13; sar rax,cl; and rax,1; test rax,rax; jz .Ldn2246; cmp r15,65536
    jae dense_bounds; mov rax,[da_aft+r15*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+8]; call dn_pick
    mov rbp,rax; mov rdi,rbp; mov rsi,r13; mov rdx,qword ptr [rsp+24]; call dn_move; mov r13,rbp
.Ldn2246:
    mov edi,7; mov rsi,qword ptr [rsp+24]; mov rdx,r13; mov rcx,qword ptr [rsp+16]; call dn_alui; call dn_label
    mov qword ptr [rsp+32],rax; call dn_label; mov r14,rax; call dn_label; mov qword ptr [rsp+40],rax; mov edi,3
    mov rsi,qword ptr [rsp+32]; call dn_branch_to; mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+48],rax
    mov eax,1; mov rcx,r13; shl rax,cl; or qword ptr [dv_busy],rax; cmp r15,65536; jae dense_bounds
    mov rax,[da_aft+r15*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+8]; call dn_pick; mov rbp,rax; mov rax,rbp
    sar rax,3; shl rax,2; or rax,72; push rax; pop rdi; call dn_b1; mov edi,141; call dn_b1; mov rax,rbp
    and rax,7; shl rax,3; or rax,5; push rax; pop rdi; call dn_b1; mov edi,19; mov rsi,qword ptr [rsp+40]
    call dn_branch_to; mov rdi,rbp; mov rsi,r13; mov edx,1; xor ecx,ecx; call dn_at_mem; mov edi,4031; mov esi,1
    mov rdx,r13; xor ecx,ecx; call dn_mem; xor edi,edi; mov esi,1; mov rdx,r13; mov rcx,rbp; call dn_alu
    mov rax,r12; test rax,rax; jz .Ldn2247; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi; call dn_call_args; mov edi,255
    xor esi,esi; mov edx,2; mov rcx,r13; call dn_ins; mov rax,qword ptr [rsp+48]; mov qword ptr [dv_busy],rax
    mov edi,16; mov rsi,r14; call dn_branch_to; jmp .Ldn2248
.Ldn2247:
    mov edi,255; xor esi,esi; mov edx,4; mov rcx,r13; call dn_ins; mov rax,qword ptr [rsp+48]
    mov qword ptr [dv_busy],rax
.Ldn2248:
    mov rax,qword ptr [dv_tabn]; add rax,qword ptr [rsp+16]; cmp rax,4096; jle .Ldn2249
    mov edi,offset dn_text_m65; jmp dense_stop
.Ldn2249:
    mov rdi,qword ptr [rsp+40]; mov rsi,qword ptr [rsp+16]; call dn_queue_table; jmp .Ldn2251
.Ldn2250:
    mov rax,r12; test rax,rax; jz .Ldn2253; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rcx,rax; cmp rcx,1024; jae dense_bounds
    mov rax,[da_pbase+rcx*8]; push rax; pop rdi; call dn_table_arm; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rcx,rax
    cmp rcx,1024; jae dense_bounds; mov rax,[da_clob+rcx*8]; push rax; pop rdi; call dn_used_mask; jmp .Ldn2254
.Ldn2253:
    call dn_label; mov rbp,rax; mov rdi,rbp; call dn_table_arm; mov rdi,rbp; call dn_here; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; xor esi,esi; mov edx,1; call dn_ev; mov edi,16
    mov rsi,r14; call dn_branch_to
.Ldn2254:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; mov rbx,rax
.Ldn2251:
    mov rax,rbx; test rax,rax; jnz .Ldn2250
.Ldn2252:
    xor edi,edi; call dn_take_reg; mov rdi,qword ptr [rsp+32]; call dn_here; mov rcx,qword ptr [rsp+0]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nc+rcx*8]; push rax; pop rdi; xor esi,esi; mov edx,1
    call dn_ev; mov rdi,r14; call dn_here; xor eax,eax; jmp .Ldn2241
.Ldn2241:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_table_arm:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rax,rbx; mov rcx,qword ptr [dv_tabn]
    cmp rcx,8192; jae dense_bounds; mov [da_tab+rcx*8],rax; add qword ptr [dv_tabn],1
.Ldn2255:
    pop rbx; ret
dn_queue_table:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rdi,rbx
    call dn_table_arm; mov rdi,rbp; call dn_table_arm
.Ldn2256:
    pop rbp; pop rbx; ret
dn_place_tables:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; xor ebx,ebx; jmp .Ldn2259
.Ldn2258:
    cmp rbx,8192; jae dense_bounds; mov rax,[da_tab+rbx*8]; push rax; pop rdi; call dn_here; mov rax,rbx
    add rax,1; mov rcx,rax; cmp rcx,8192; jae dense_bounds; mov rax,[da_tab+rcx*8]; mov rbp,rax; mov r12,rbx
    add rbx,2; jmp .Ldn2262
.Ldn2261:
    cmp rbx,8192; jae dense_bounds; mov rax,[da_tab+rbx*8]; push rax; pop rsi; mov edi,20; call dn_branch_to
    cmp r12,8192; jae dense_bounds; mov rax,[da_tab+r12*8]; push rax; mov rax,qword ptr [dv_bn]; sub rax,1
    mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds; mov [da_bext+rcx*8],rax; add rbx,1; sub rbp,1
.Ldn2262:
    mov rax,rbp; test rax,rax; jnz .Ldn2261
.Ldn2263:
.Ldn2259:
    cmp rbx,qword ptr [dv_tabn]; jl .Ldn2258
.Ldn2260:
.Ldn2257:
    pop r12; pop rbp; pop rbx; ret
dn_get_text:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r12,rdi; cmp r12,65536
    jae dense_bounds; mov rax,[da_na+r12*8]; mov rbx,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]
    mov rbp,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,1; jne .Ldn2265; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; pop rcx; mov edi,7; mov esi,1; mov edx,200; call dn_alui
    mov edi,14; call dn_trap; mov rax,qword ptr [dv_frame]; add rax,8; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; imul rax,8; mov rcx,rax; pop rax; add rax,rcx; push rax; pop rcx; mov edi,4
    mov rsi,-1; xor edx,edx; call dn_at_mem; jmp .Ldn2266
.Ldn2265:
    mov rdi,rbp; mov rsi,-1; mov edx,1; call dn_ev; mov r13,rax; mov edi,59; mov esi,1; mov rdx,r13; mov ecx,200
    call dn_ins; mov edi,3; call dn_trap; mov rax,qword ptr [dv_frame]; add rax,8; push rax; pop rcx; mov edi,4
    mov rsi,r13; mov edx,3; call dn_at_mem
.Ldn2266:
    mov edi,139; mov esi,1; mov edx,7; xor ecx,ecx; call dn_mem; mov rax,rbx; add rax,1; mov rcx,rax; cmp rcx,64
    jae dense_bounds; mov rax,[da_wt+rcx*8]; test rax,rax; jz .Ldn2267; mov edi,17; mov esi,1; call dn_branch_to
    mov edi,195; call dn_used_mask; mov rax,rbx; add rax,1; push rax; pop rdi; call dn_reg_of; push rax; pop rdi
    mov esi,6; call dn_queue
.Ldn2267:
    mov rdi,rbx; call dn_reg_of; cmp rax,7; je .Ldn2268; mov rdi,rbx; call dn_reg_of; push rax; pop rdi
    mov esi,7; call dn_queue
.Ldn2268:
    call dn_arrange
.Ldn2264:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_put_number:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,24
    mov r12,rdi; mov qword ptr [rsp+8],rsi; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; mov r13,rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rbp,rax; mov rax,qword ptr [dv_busy]
    mov qword ptr [rsp+16],rax; mov rdi,rbp; call dn_smash; mov r14,rax; mov rax,r14; test rax,rax; jz .Ldn2270
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_aft+rcx*8]; push rax
    pop rdi; mov rsi,r14; call dn_pick; push rax; pop rsi; pop rdi; mov edx,1; call dn_ev; mov r15,rax
    mov eax,1; mov rcx,r15; shl rax,cl; or qword ptr [dv_busy],rax; mov rdi,rbp; mov esi,1; mov edx,1
    call dn_ev; mov rbx,rax; xor edi,edi; mov rsi,r15; mov edx,1; call dn_move; jmp .Ldn2271
.Ldn2270:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]; push rax; pop rdi; xor esi,esi; mov edx,1
    call dn_ev; or qword ptr [dv_busy],1; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,2
    jne .Ldn2272; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_reg_of
    cmp rax,16; jge .Ldn2272; mov rax,-1; jmp .Ldn2273
.Ldn2272:
    mov eax,1
.Ldn2273:
    push rax; pop rsi; mov rdi,rbp; mov edx,1; call dn_ev; mov rbx,rax
.Ldn2271:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; jl .Ldn2275; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nhi+rbp*8]; push rax; cmp r13,64; jae dense_bounds; mov rax,[da_gsize+r13*8]
    mov rcx,rax; pop rax; cmp rax,rcx; jle .Ldn2274
.Ldn2275:
    cmp r13,64; jae dense_bounds; mov rax,[da_gsize+r13*8]; push rax; pop rcx; mov edi,7; mov esi,1; mov rdx,rbx
    call dn_alui; mov edi,7; call dn_trap
.Ldn2274:
    cmp r13,64; jae dense_bounds; mov rax,[da_goff+r13*8]; push rax; pop rcx; mov edi,4; mov rsi,rbx
    xor edx,edx; call dn_at_mem; mov edi,7; mov esi,1; call dn_address; cmp r13,64; jae dense_bounds
    mov rax,[da_gsize+r13*8]; push rax; pop rsi; mov edi,6; call dn_number; mov edi,5; xor esi,esi; mov edx,6
    mov rcx,rbx; call dn_alu; mov eax,455; mov rcx,rbx; sar rax,cl; and rax,1; mov qword ptr [rsp+0],rax
    mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn2276; cmp rbx,7; jle .Ldn2277; mov edi,65; call dn_b1
.Ldn2277:
    mov rax,rbx; and rax,7; add rax,80; push rax; pop rdi; call dn_b1
.Ldn2276:
    mov edi,17; mov esi,3; call dn_branch_to; mov edi,455; call dn_used_mask; mov rax,qword ptr [rsp+0]
    test rax,rax; jz .Ldn2278; mov ebx,1; mov eax,88; add rax,rbx; push rax; pop rdi; call dn_b1
.Ldn2278:
    mov rax,qword ptr [rsp+16]; mov qword ptr [dv_busy],rax; xor edi,edi; xor esi,esi; xor edx,edx; mov rcx,rbx
    call dn_alu; mov rdi,r12; xor esi,esi; mov rdx,qword ptr [rsp+8]; xor ecx,ecx; call dn_fin; jmp .Ldn2269
.Ldn2269:
    add rsp,24; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_write_out:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbx,rdi
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov r12,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; mov r13,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2281; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]
    cmp rax,1; jne .Ldn2281; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; test rax,rax; jl .Ldn2281
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; push rax; cmp r12,64; jae dense_bounds
    mov rax,[da_gsize+r12*8]; mov rcx,rax; pop rax; cmp rax,rcx; jle .Ldn2280
.Ldn2281:
    mov edi,offset dn_text_m66; jmp dense_stop
.Ldn2280:
    cmp r12,64; jae dense_bounds; mov rax,[da_gsize+r12*8]; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; mov rcx,rax; pop rax; sub rax,rcx; mov r14,rax; mov rdi,r13; mov esi,2; mov edx,1
    call dn_ev; cmp r13,65536; jae dense_bounds; mov rax,[da_nlo+r13*8]; test rax,rax; jl .Ldn2283
    cmp r13,65536; jae dense_bounds; mov rax,[da_nhi+r13*8]; cmp rax,r14; jle .Ldn2282
.Ldn2283:
    mov edi,7; mov esi,1; mov edx,2; mov rcx,r14; call dn_alui; mov edi,7; call dn_trap
.Ldn2282:
    cmp r12,64; jae dense_bounds; mov rax,[da_goff+r12*8]; push rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nv+rbp*8]; mov rcx,rax; pop rax; add rax,rcx; push rax; pop rcx; mov edi,4; mov rsi,-1
    xor edx,edx; call dn_at_mem; mov edi,6; mov esi,1; call dn_address; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax
    pop rsi; mov edi,7; call dn_number; mov edi,17; mov esi,4; call dn_branch_to; mov edi,4039
    call dn_used_mask
.Ldn2279:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_sink:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov ebx,1; jmp .Ldn2286
.Ldn2285:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,20; jne .Ldn2288; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; test rax,rax; jz .Ldn2288; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov r13,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; mov rbp,rax
    cmp r13,65536; jae dense_bounds; mov rax,[da_na+r13*8]; mov r12,rax; cmp rbp,1024; jae dense_bounds
    mov rax,[da_psites+rbp*8]; cmp rax,1; jne .Ldn2289; cmp rbp,1024; jae dense_bounds; mov rax,[da_pargs+rbp*8]
    cmp rax,1; jne .Ldn2289; cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,21; jne .Ldn2289
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,2; jne .Ldn2289; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    cmp r13,65536; jae dense_bounds; mov [da_na+r13*8],rax; cmp rbp,1024; jae dense_bounds
    mov qword ptr [da_psink+rbp*8],1
.Ldn2289:
.Ldn2288:
    add rbx,1
.Ldn2286:
    cmp rbx,qword ptr [dv_nn]; jl .Ldn2285
.Ldn2287:
.Ldn2284:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_compile_proc:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rax,qword ptr [dv_pn]; sub rax,1
    cmp rax,qword ptr [dv_cur]; sete al; movzx eax,al; mov r12,rax; mov qword ptr [dv_busy],0
    mov qword ptr [dv_turn],0; mov qword ptr [dv_rcn],0; mov qword ptr [dv_mvn],0; mov qword ptr [dv_used],0
    mov qword ptr [dv_slots],0; mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds
    mov rax,[da_ptab+rcx*8]; test rax,rax; jl .Ldn2291; mov rax,qword ptr [dv_cur]; imul rax,64; push rax
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_ptab+rcx*8]; mov rcx,rax; pop rax
    add rax,rcx; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_vl+rbx*8]; cmp rax,-2147483648
    jl .Ldn2292; cmp rbx,65536; jae dense_bounds; mov rax,[da_vh+rbx*8]; cmp rax,2147483647; jg .Ldn2292
    mov eax,4; jmp .Ldn2293
.Ldn2292:
    mov eax,8
.Ldn2293:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov [da_esz+rcx*8],rax
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]
    imul rax,qword ptr [dv_tbsize]; add rax,63; shr rax,6; imul rax,64; mov qword ptr [dv_slots],rax
.Ldn2291:
    xor ebx,ebx; xor ebp,ebp; jmp .Ldn2295
.Ldn2294:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,3; je .Ldn2297; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vreg+rcx*8]; cmp rax,16; jl .Ldn2297; cmp rbx,64
    jae dense_bounds; mov rax,[da_wt+rbx*8]; test rax,rax; jz .Ldn2297; mov eax,16; add rax,rbp; push rax
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; pop rax; cmp rcx,65536; jae dense_bounds
    mov [da_vreg+rcx*8],rax; add rbp,1
.Ldn2297:
    add rbx,1
.Ldn2295:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn2294
.Ldn2296:
    mov rax,qword ptr [dv_slots]; mov qword ptr [dv_spills],rax; mov rax,rbp; mov qword ptr [dv_spilled],rax
    mov rax,rbp; imul rax,8; add rax,qword ptr [dv_slots]; mov qword ptr [dv_frame],rax; mov rax,r12
    test rax,rax; jz .Ldn2298; xor ebx,ebx; jmp .Ldn2300
.Ldn2299:
    mov rax,qword ptr [dv_frame]; cmp rbx,64; jae dense_bounds; mov [da_goff+rbx*8],rax; cmp rbx,64
    jae dense_bounds; mov rax,[da_gsize+rbx*8]; add rax,7; shr rax,3; imul rax,8; add qword ptr [dv_frame],rax
    add rbx,1
.Ldn2300:
    cmp rbx,qword ptr [dv_gn]; jl .Ldn2299
.Ldn2301:
    mov rax,qword ptr [dv_bclear]; test rax,rax; jz .Ldn2302; mov rax,qword ptr [dv_frame]; add rax,63
    shr rax,6; imul rax,64; mov qword ptr [dv_frame],rax; mov rax,qword ptr [dv_frame]
    mov qword ptr [dv_slots],rax
.Ldn2302:
.Ldn2298:
    mov rax,r12; test rax,rax; jz .Ldn2303; mov eax,6; jmp .Ldn2304
.Ldn2303:
    call dn_label
.Ldn2304:
    mov qword ptr [dv_tail],rax; mov rax,r12; test rax,rax; jz .Ldn2305; mov eax,7; jmp .Ldn2306
.Ldn2305:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pbase+rcx*8]
.Ldn2306:
    push rax; pop rdi; call dn_here; mov rax,qword ptr [dv_frame]; test rax,rax; jz .Ldn2307; mov edi,5
    mov esi,1; mov edx,4; mov rcx,qword ptr [dv_frame]; call dn_alui
.Ldn2307:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_ptab+rcx*8]; test rax,rax
    jge .Ldn2309; mov rax,r12; test rax,rax; jz .Ldn2308; mov rax,qword ptr [dv_bclear]; test rax,rax
    jz .Ldn2308
.Ldn2309:
    xor edi,edi; mov rsi,qword ptr [dv_slots]; call dn_number; mov edi,17; mov esi,5; call dn_branch_to
    mov edi,1; call dn_used_mask
.Ldn2308:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_psink+rcx*8]; test rax,rax
    jz .Ldn2310; mov edi,17; mov esi,2; call dn_branch_to; mov edi,199; call dn_used_mask
    mov rax,qword ptr [dv_entry]; and rax,1; test rax,rax; jz .Ldn2311; xor edi,edi; call dn_reg_of; push rax
    pop rdi; xor esi,esi; mov edx,1; call dn_move
.Ldn2311:
    jmp .Ldn2312
.Ldn2310:
    xor ebx,ebx; jmp .Ldn2314
.Ldn2313:
    mov rax,qword ptr [dv_entry]; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn2316; mov rdi,rbx
    call dn_reg_of; push rax; mov rdi,rbx; call dn_argreg; push rax; pop rsi; pop rdi; call dn_queue
.Ldn2316:
    add rbx,1
.Ldn2314:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pargs+rcx*8]; cmp rax,rbx
    jg .Ldn2313
.Ldn2315:
    call dn_arrange
.Ldn2312:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pargs+rcx*8]; mov rbx,rax
    jmp .Ldn2318
.Ldn2317:
    mov rax,qword ptr [dv_entry]; mov rcx,rbx; sar rax,cl; and rax,1; test rax,rax; jz .Ldn2320
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,3; je .Ldn2320; mov rdi,rbx; call dn_reg_of; cmp rax,16; jl .Ldn2321
    mov rdi,rbx; call dn_reg_of; push rax; pop rcx; mov edi,199; mov esi,1; xor edx,edx; call dn_ins
    xor edi,edi; call dn_b4; jmp .Ldn2322
.Ldn2321:
    mov rdi,rbx; call dn_reg_of; push rax; pop rdi; xor esi,esi; call dn_number
.Ldn2322:
.Ldn2320:
    add rbx,1
.Ldn2318:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn2317
.Ldn2319:
    xor ebx,ebx; jmp .Ldn2324
.Ldn2323:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,3; je .Ldn2326; cmp rbx,64; jae dense_bounds; mov rax,[da_wt+rbx*8]
    test rax,rax; jz .Ldn2326; mov rdi,rbx; call dn_reg_of; push rax; pop rdi; call dn_take_reg
.Ldn2326:
    add rbx,1
.Ldn2324:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn2323
.Ldn2325:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pbody+rcx*8]; push rax; pop rdi
    call dn_gs; xor ebx,ebx; jmp .Ldn2328
.Ldn2327:
    cmp rbx,64; jae dense_bounds; mov rax,[da_rcl+rbx*8]; push rax; pop rdi; call dn_here; cmp rbx,64
    jae dense_bounds; mov rax,[da_rcv+rbx*8]; push rax; pop rsi; xor edi,edi; call dn_number
    mov rax,qword ptr [dv_rcn]; sub rax,1; cmp rax,rbx; jne .Ldn2330; call dn_finish; jmp .Ldn2331
.Ldn2330:
    call dn_leave
.Ldn2331:
    add rbx,1
.Ldn2328:
    cmp rbx,qword ptr [dv_rcn]; jl .Ldn2327
.Ldn2329:
    mov rax,qword ptr [dv_rcn]; test rax,rax; jnz .Ldn2332; call dn_finish
.Ldn2332:
.Ldn2290:
    pop r12; pop rbp; pop rbx; ret
dn_finish:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rax,qword ptr [dv_frame]; test rax,rax; jz .Ldn2334
    mov rax,qword ptr [dv_pn]; sub rax,1; cmp rax,qword ptr [dv_cur]; je .Ldn2334; mov rax,qword ptr [dv_bn]
    test rax,rax; jz .Ldn2335; mov rax,qword ptr [dv_bn]; sub rax,1; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_bat+rcx*8]; cmp rax,qword ptr [dv_cn]; jne .Ldn2335; mov rax,qword ptr [dv_bn]
    sub rax,1; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_bkind+rcx*8]; cmp rax,16; jne .Ldn2335
    mov rax,qword ptr [dv_bn]; sub rax,1; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_blab+rcx*8]
    cmp rax,qword ptr [dv_tail]; jne .Ldn2335; sub qword ptr [dv_bn],1; mov rax,qword ptr [dv_ln]; sub rax,1
    mov rbx,rax; jmp .Ldn2337
.Ldn2336:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_lat+rbx*8]; cmp rax,qword ptr [dv_cn]; jne .Ldn2339
    cmp rbx,65536; jae dense_bounds; mov rax,[da_lbn+rbx*8]; cmp rax,qword ptr [dv_bn]; jle .Ldn2339
    mov rax,qword ptr [dv_bn]; cmp rbx,65536; jae dense_bounds; mov [da_lbn+rbx*8],rax
.Ldn2339:
    sub rbx,1
.Ldn2337:
    cmp rbx,8; jle .Ldn2340; mov rax,qword ptr [dv_ln]; sub rax,4096; cmp rax,rbx; jl .Ldn2336
.Ldn2340:
.Ldn2338:
.Ldn2335:
    mov rdi,qword ptr [dv_tail]; call dn_here; xor edi,edi; mov esi,1; mov edx,4; mov rcx,qword ptr [dv_frame]
    call dn_alui; mov edi,195; call dn_b1; jmp .Ldn2341
.Ldn2334:
    mov rax,qword ptr [dv_pn]; sub rax,1; cmp rax,qword ptr [dv_cur]; jne .Ldn2342; mov edi,16
    mov rsi,qword ptr [dv_tail]; call dn_branch_to; jmp .Ldn2343
.Ldn2342:
    mov rax,qword ptr [dv_rcn]; test rax,rax; jz .Ldn2344; mov edi,195; call dn_b1
.Ldn2344:
.Ldn2343:
.Ldn2341:
.Ldn2333:
    pop rbx; ret
dn_forced_out:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,-1; xor ebx,ebx; jmp .Ldn2347
.Ldn2346:
    mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_vty+rcx*8]; cmp rax,3; je .Ldn2349; mov rax,qword ptr [dv_cur]; imul rax,64; add rax,rbx
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_vreg+rcx*8]; cmp rax,16; jge .Ldn2349; cmp rbx,64
    jae dense_bounds; mov rax,[da_wt+rbx*8]; test rax,rax; jz .Ldn2349; test rbp,rbp; jl .Ldn2350; cmp rbx,64
    jae dense_bounds; mov rax,[da_wt+rbx*8]; push rax; cmp rbp,64; jae dense_bounds; mov rax,[da_wt+rbp*8]
    mov rcx,rax; pop rax; cmp rax,rcx; jge .Ldn2349
.Ldn2350:
    mov rbp,rbx
.Ldn2349:
    add rbx,1
.Ldn2347:
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_pvars+rcx*8]; cmp rax,rbx
    jg .Ldn2346
.Ldn2348:
    test rbp,rbp; jge .Ldn2351; mov edi,offset dn_text_m67; jmp dense_stop
.Ldn2351:
    cmp rbp,64; jae dense_bounds; mov qword ptr [da_forced+rbp*8],1
.Ldn2345:
    pop rbp; pop rbx; ret
dn_translate:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    call dn_sink; xor r15d,r15d; jmp .Ldn2354
.Ldn2353:
    call dn_label; cmp r15,1024; jae dense_bounds; mov [da_pbase+r15*8],rax; add r15,1
.Ldn2354:
    cmp r15,qword ptr [dv_pn]; jl .Ldn2353
.Ldn2355:
    xor r15d,r15d; jmp .Ldn2357
.Ldn2356:
    mov rdi,r15; call dn_ranges; mov rdi,r15; call dn_improve; xor ebx,ebx; jmp .Ldn2360
.Ldn2359:
    cmp rbx,64; jae dense_bounds; mov qword ptr [da_forced+rbx*8],0; add rbx,1
.Ldn2360:
    cmp rbx,64; jl .Ldn2359
.Ldn2361:
    jmp .Ldn2363
.Ldn2362:
    call dn_allocate; mov qword ptr [dv_starved],0; mov rbp,qword ptr [dv_cn]; mov r12,qword ptr [dv_bn]
    mov r13,qword ptr [dv_ln]; mov r14,qword ptr [dv_tabn]; call dn_compile_proc; mov rax,qword ptr [dv_starved]
    test rax,rax; jnz .Ldn2365; jmp .Ldn2364
.Ldn2365:
    call dn_forced_out; mov rax,rbp; mov qword ptr [dv_cn],rax; mov rax,r12; mov qword ptr [dv_bn],rax
    mov rax,r13; mov qword ptr [dv_ln],rax; mov rax,r14; mov qword ptr [dv_tabn],rax
.Ldn2363:
    mov eax,1; test rax,rax; jnz .Ldn2362
.Ldn2364:
    mov rax,qword ptr [dv_used]; push rax; mov rdi,r15; call dn_argmask; mov rcx,rax; pop rax; or rax,rcx
    or rax,1; cmp r15,1024; jae dense_bounds; mov [da_clob+r15*8],rax; add r15,1
.Ldn2357:
    cmp r15,qword ptr [dv_pn]; jl .Ldn2356
.Ldn2358:
    call dn_place_tables
.Ldn2352:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_base_size:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,17; jne .Ldn2367; mov eax,5
    jmp .Ldn2366
.Ldn2367:
    cmp rbx,19; jne .Ldn2368; mov eax,4; jmp .Ldn2366
.Ldn2368:
    mov eax,2; jmp .Ldn2366
.Ldn2366:
    pop rbx; ret
dn_address_of:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_lat+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_lbn+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_bpos+rcx*8]; mov rcx,rax; pop rax; add rax,rcx; jmp .Ldn2369
.Ldn2369:
    pop rbx; ret
dn_relax:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; xor ebx,ebx
    jmp .Ldn2372
.Ldn2371:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_bkind+rbx*8]; push rax; pop rdi; call dn_base_size
    cmp rbx,65536; jae dense_bounds; mov [da_bsz+rbx*8],rax; add rbx,1
.Ldn2372:
    cmp rbx,qword ptr [dv_bn]; jl .Ldn2371
.Ldn2373:
    mov r14d,1; jmp .Ldn2375
.Ldn2374:
    xor r14d,r14d; xor r12d,r12d; xor ebx,ebx; jmp .Ldn2378
.Ldn2377:
    mov rax,r12; cmp rbx,65536; jae dense_bounds; mov [da_bpos+rbx*8],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_bsz+rbx*8]; add r12,rax; add rbx,1
.Ldn2378:
    cmp rbx,qword ptr [dv_bn]; jl .Ldn2377
.Ldn2379:
    mov rax,r12; mov rcx,qword ptr [dv_bn]; cmp rcx,65536; jae dense_bounds; mov [da_bpos+rcx*8],rax
    xor ebx,ebx; jmp .Ldn2381
.Ldn2380:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_bkind+rbx*8]; mov rbp,rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_bsz+rbx*8]; cmp rax,2; jne .Ldn2383; cmp rbp,16; jg .Ldn2383; cmp rbx,65536; jae dense_bounds
    mov rax,[da_blab+rbx*8]; push rax; pop rdi; call dn_address_of; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_bat+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_bpos+rbx*8]; mov rcx,rax
    pop rax; add rax,rcx; add rax,2; mov rcx,rax; pop rax; sub rax,rcx; mov r13,rax; mov rdi,r13; call dn_tiny
    test rax,rax; jnz .Ldn2384; cmp rbp,16; jne .Ldn2385; mov eax,5; jmp .Ldn2386
.Ldn2385:
    mov eax,6
.Ldn2386:
    cmp rbx,65536; jae dense_bounds; mov [da_bsz+rbx*8],rax; mov r14d,1
.Ldn2384:
.Ldn2383:
    add rbx,1
.Ldn2381:
    cmp rbx,qword ptr [dv_bn]; jl .Ldn2380
.Ldn2382:
.Ldn2375:
    mov rax,r14; test rax,rax; jnz .Ldn2374
.Ldn2376:
.Ldn2370:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_o1:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp qword ptr [dv_imn],1048576; jl .Ldn2388
    mov edi,offset dn_text_m58; jmp dense_stop
.Ldn2388:
    mov rax,rbx; and rax,255; mov rcx,qword ptr [dv_imn]; cmp rcx,1048576; jae dense_bounds; mov [da_img+rcx],al
    add qword ptr [dv_imn],1
.Ldn2387:
    pop rbx; ret
dn_o4:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,rbx; call dn_o1; mov rax,rbx; sar rax,8
    push rax; pop rdi; call dn_o1; mov rax,rbx; sar rax,16; push rax; pop rdi; call dn_o1; mov rax,rbx
    sar rax,24; push rax; pop rdi; call dn_o1
.Ldn2389:
    pop rbx; ret
dn_o8:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov rdi,rbx; call dn_o4; mov rax,rbx
    sar rax,32; push rax; pop rdi; call dn_o4
.Ldn2390:
    pop rbx; ret
dn_lay:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; xor r13d,r13d; xor ebp,ebp
    jmp .Ldn2393
.Ldn2392:
    cmp rbp,qword ptr [dv_bn]; jge .Ldn2395; cmp rbp,65536; jae dense_bounds; mov rax,[da_bat+rbp*8]
    cmp rax,r13; jne .Ldn2395; cmp rbp,65536; jae dense_bounds; mov rax,[da_bkind+rbp*8]; mov r12,rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_blab+rbp*8]; push rax; pop rdi; call dn_address_of; mov rbx,rax
    cmp r12,20; jne .Ldn2396; cmp rbp,65536; jae dense_bounds; mov rax,[da_bext+rbp*8]; push rax; pop rdi
    call dn_address_of; mov rcx,rax; mov rax,rbx; sub rax,rcx; mov rbx,rax; cmp rbx,-32768; jl .Ldn2398
    cmp rbx,32767; jle .Ldn2397
.Ldn2398:
    mov edi,offset dn_text_m58; jmp dense_stop
.Ldn2397:
    mov rdi,rbx; call dn_o1; mov rax,rbx; sar rax,8; push rax; pop rdi; call dn_o1; jmp .Ldn2399
.Ldn2396:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_bpos+rbp*8]; add rax,r13; push rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_bsz+rbp*8]; mov rcx,rax; pop rax; add rax,rcx; sub rbx,rax; cmp r12,17
    jne .Ldn2400; mov edi,232; call dn_o1; mov rdi,rbx; call dn_o4; jmp .Ldn2401
.Ldn2400:
    cmp r12,19; jne .Ldn2402; mov rdi,rbx; call dn_o4; jmp .Ldn2403
.Ldn2402:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_bsz+rbp*8]; cmp rax,2; jne .Ldn2404; cmp r12,16; jne .Ldn2405
    mov eax,235; jmp .Ldn2406
.Ldn2405:
    mov eax,112; add rax,r12
.Ldn2406:
    push rax; pop rdi; call dn_o1; mov rdi,rbx; call dn_o1; jmp .Ldn2407
.Ldn2404:
    cmp r12,16; jne .Ldn2408; mov edi,233; call dn_o1; mov rdi,rbx; call dn_o4; jmp .Ldn2409
.Ldn2408:
    mov edi,15; call dn_o1; mov eax,128; add rax,r12; push rax; pop rdi; call dn_o1; mov rdi,rbx; call dn_o4
.Ldn2409:
.Ldn2407:
.Ldn2403:
.Ldn2401:
.Ldn2399:
    add rbp,1; jmp .Ldn2410
.Ldn2395:
    cmp r13,1048576; jae dense_bounds; movzx eax,byte ptr [da_code+r13]; push rax; pop rdi; call dn_o1
    add r13,1
.Ldn2410:
.Ldn2393:
    cmp r13,qword ptr [dv_cn]; jl .Ldn2392; cmp rbp,qword ptr [dv_bn]; jl .Ldn2392
.Ldn2394:
.Ldn2391:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_crc_byte:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov r12,rsi; xor rbx,r12
    xor ebp,ebp; jmp .Ldn2413
.Ldn2412:
    mov rax,rbx; sar rax,1; push rax; mov rax,rbx; and rax,1; test rax,rax; jz .Ldn2415; mov eax,2197175160
    jmp .Ldn2416
.Ldn2415:
    xor eax,eax
.Ldn2416:
    mov rcx,rax; pop rax; xor rax,rcx; mov rbx,rax; add rbp,1
.Ldn2413:
    cmp rbp,8; jl .Ldn2412
.Ldn2414:
    mov rax,rbx; jmp .Ldn2411
.Ldn2411:
    pop r12; pop rbp; pop rbx; ret
dn_fold:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov r13,rdi; mov ebx,1
    mov eax,8; imul rax,r13; sub rax,33; mov rbp,rax; jmp .Ldn2419
.Ldn2418:
    mov rax,rbx; imul rax,2; mov rbx,rax; mov rax,rbx; sar rax,32; test rax,rax; jz .Ldn2421
    movabs rax,4812730177; xor rbx,rax
.Ldn2421:
    sub rbp,1
.Ldn2419:
    mov rax,rbp; test rax,rax; jnz .Ldn2418
.Ldn2420:
    xor r12d,r12d; jmp .Ldn2423
.Ldn2422:
    mov rax,r12; shl rax,1; push rax; mov rax,rbx; and rax,1; mov rcx,rax; pop rax; or rax,rcx; mov r12,rax
    mov rax,rbx; sar rax,1; mov rbx,rax; add rbp,1
.Ldn2423:
    cmp rbp,32; jl .Ldn2422
.Ldn2424:
    mov rax,r12; jmp .Ldn2417
.Ldn2417:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_patch:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbp,rdi; mov r12,rsi; mov rbx,rdx
    jmp .Ldn2427
.Ldn2426:
    mov rax,rbx; and rax,255; cmp rbp,1048576; jae dense_bounds; mov [da_img+rbp],al; mov rax,rbx; sar rax,8
    mov rbx,rax; add rbp,1; sub r12,1
.Ldn2427:
    mov rax,r12; test rax,rax; jnz .Ldn2426
.Ldn2428:
.Ldn2425:
    pop r12; pop rbp; pop rbx; ret
dn_seal:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; jmp .Ldn2431
.Ldn2430:
    xor edi,edi; call dn_o1
.Ldn2431:
    mov rax,qword ptr [dv_imn]; add rax,4; mov rcx,24; cqo; idiv rcx; mov rax,rdx; test rax,rax; jnz .Ldn2430
.Ldn2432:
    mov edi,827216459; call dn_o4; mov rax,qword ptr [dv_imn]; mov rcx,3; cqo; idiv rcx; mov r12,rax
    mov rax,qword ptr [dv_imn]; add rax,4; mov r13,rax; xor edi,edi; mov esi,8; movabs rdx,282584257676671
    call dn_patch; mov edi,16; mov esi,8; movabs rdx,4299030531; call dn_patch; mov eax,120
    add rax,offset RT_START; push rax; pop rdx; mov edi,24; mov esi,8; call dn_patch; mov edi,32; mov esi,8
    mov edx,64; call dn_patch; mov edi,52; mov esi,8; movabs rdx,4298637376; call dn_patch; mov edi,64
    mov esi,8; movabs rdx,21474836481; call dn_patch; mov edi,96; mov esi,8; mov rdx,r13; call dn_patch
    mov edi,104; mov esi,8; mov rdx,r13; call dn_patch; mov edi,112; mov esi,8; mov edx,4096; call dn_patch
    mov eax,120; add rax,offset RT_LANE; push rax; pop rdi; mov esi,4; mov rdx,r12; call dn_patch; mov eax,120
    add rax,offset RT_FOLD; push rax; mov eax,2; imul rax,r12; push rax; pop rdi; call dn_fold; push rax
    pop rdx; pop rdi; mov esi,8; call dn_patch; mov eax,120; add rax,offset RT_FOLD; add rax,8; push rax
    mov rdi,r12; call dn_fold; push rax; pop rdx; pop rdi; mov esi,8; call dn_patch; mov eax,4294967295
    mov rbp,rax; xor ebx,ebx; jmp .Ldn2434
.Ldn2433:
    cmp rbx,1048576; jae dense_bounds; movzx eax,byte ptr [da_img+rbx]; push rax; pop rsi; mov rdi,rbp
    call dn_crc_byte; mov rbp,rax; add rbx,1
.Ldn2434:
    cmp rbx,qword ptr [dv_imn]; jl .Ldn2433
.Ldn2435:
    mov rax,rbp; mov ecx,4294967295; xor rax,rcx; push rax; pop rdi; call dn_o4
.Ldn2429:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_image:
    cmp rsp,[dense_floor]; jb dense_deep; call dn_place_support; call dn_translate; call dn_relax
    mov qword ptr [dv_imn],0; call dn_lay; call dn_seal
.Ldn2436:
    ret
dn_chain:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,11; jne .Ldn2438; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; call dn_chain; test rax,rax; jz .Ldn2439; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_chain
.Ldn2439:
    jmp .Ldn2437
.Ldn2438:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,10; jne .Ldn2441; cmp qword ptr [dv_cmpn],3
    jge .Ldn2441; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_smooth
    test rax,rax; jz .Ldn2441; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    call dn_smooth; test rax,rax; jnz .Ldn2440
.Ldn2441:
    xor eax,eax; jmp .Ldn2437
.Ldn2440:
    mov rax,rbx; mov rcx,qword ptr [dv_cmpn]; cmp rcx,4; jae dense_bounds; mov [da_cmps+rcx*8],rax
    add qword ptr [dv_cmpn],1; mov eax,1; jmp .Ldn2437
.Ldn2437:
    pop rbx; ret
dn_smooth:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,1; je .Ldn2444; cmp rbp,2; jne .Ldn2443
.Ldn2444:
    mov eax,1; jmp .Ldn2442
.Ldn2443:
    cmp rbp,3; je .Ldn2446; cmp rbp,4; je .Ldn2446; cmp rbp,5; jne .Ldn2445
.Ldn2446:
    mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn2447; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; call dn_smooth; test rax,rax; jz .Ldn2447; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_smooth
.Ldn2447:
    jmp .Ldn2442
.Ldn2445:
    cmp rbp,8; je .Ldn2449; cmp rbp,9; jne .Ldn2448
.Ldn2449:
    mov rdi,rbx; call dn_noov; test rax,rax; jz .Ldn2450; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    push rax; pop rdi; call dn_smooth
.Ldn2450:
    jmp .Ldn2442
.Ldn2448:
    cmp rbp,15; je .Ldn2452; cmp rbp,16; jne .Ldn2451
.Ldn2452:
    mov rdi,rbx; call dn_sure; test rax,rax; jz .Ldn2453; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; call dn_smooth
.Ldn2453:
    jmp .Ldn2442
.Ldn2451:
    cmp rbp,7; jne .Ldn2454; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2454; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; test rax,rax
    jl .Ldn2454; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_smooth
    test rax,rax; jz .Ldn2455; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nlo+rcx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nhi+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; pop r8; pop rcx; pop rdx; pop rsi; mov edi,7; call dn_plan; cmp rax,1
    sete al; movzx eax,al
.Ldn2455:
    jmp .Ldn2442
.Ldn2454:
    xor eax,eax; jmp .Ldn2442
.Ldn2442:
    pop rbp; pop rbx; ret
dn_varied:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; mov rbx,rax; cmp rbx,15; je .Ldn2458; cmp rbx,16; jne .Ldn2457
.Ldn2458:
    mov eax,1; jmp .Ldn2456
.Ldn2457:
    cmp rbx,3; je .Ldn2460; cmp rbx,4; je .Ldn2460; cmp rbx,5; je .Ldn2460; cmp rbx,10; je .Ldn2460; cmp rbx,7
    jne .Ldn2459
.Ldn2460:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_varied; test rax,rax
    jnz .Ldn2461; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; push rax; pop rdi; call dn_varied
.Ldn2461:
    jmp .Ldn2456
.Ldn2459:
    xor eax,eax; jmp .Ldn2456
.Ldn2456:
    pop rbp; pop rbx; ret
dn_arm_ok:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; mov rax,rbx
    test rax,rax; jz .Ldn2464; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax
    jnz .Ldn2464; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; je .Ldn2465; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn2464
.Ldn2465:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,rbp; jne .Ldn2464; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_smooth; test rax,rax; jnz .Ldn2463
.Ldn2464:
    xor eax,eax; jmp .Ldn2462
.Ldn2463:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; sete al; movzx eax,al; test rax,rax
    jnz .Ldn2466; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,3; sete al; movzx eax,al
    test rax,rax; jnz .Ldn2468; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,4; sete al
    movzx eax,al
.Ldn2468:
    test rax,rax; jz .Ldn2467; mov rdi,rbx; call dn_noov
.Ldn2467:
.Ldn2466:
    jmp .Ldn2462
.Ldn2462:
    pop rbp; pop rbx; ret
dn_arm_value:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,16
    mov rbp,rdi; mov r13,rsi; mov qword ptr [rsp+0],rdx; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    mov qword ptr [rsp+8],rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov r12,rax
    mov rdi,qword ptr [rsp+8]; call dn_reg_of; mov r15,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nk+rbp*8]; cmp rax,32; jne .Ldn2470; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn2471
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,2; jne .Ldn2471; cmp rbp,65536
    jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov rbx,rax
    mov rdi,r12; mov rsi,rbx; mov rdx,r13; call dn_ev; jmp .Ldn2469
.Ldn2471:
    mov rdi,r12; mov rsi,-1; mov rdx,r13; call dn_ev; jmp .Ldn2469
.Ldn2470:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,1; jne .Ldn2472; cmp r12,65536
    jae dense_bounds; mov rax,[da_nv+r12*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn2472
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov rbx,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,3; jne .Ldn2473; cmp r12,65536
    jae dense_bounds; mov rax,[da_nv+r12*8]; jmp .Ldn2474
.Ldn2473:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; mov rcx,rax; xor eax,eax; sub rax,rcx
.Ldn2474:
    push rax; pop rcx; mov rdi,r15; mov rsi,-1; xor edx,edx; call dn_at_mem; mov rdi,rbx; mov rsi,r13
    call dn_address; mov rax,rbx; jmp .Ldn2469
.Ldn2472:
    mov rdi,r12; mov rsi,-1; mov rdx,r13; call dn_ev; mov r14,rax; mov rdi,r14; call dn_held; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,3; jne .Ldn2475; mov rdi,r14; mov rsi,rbp; call dn_own
    test rax,rax; jz .Ldn2476; mov rax,r14; jmp .Ldn2477
.Ldn2476:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick
.Ldn2477:
    mov rbx,rax; mov rdi,r15; mov rsi,r14; xor edx,edx; xor ecx,ecx; call dn_at_mem; mov rdi,rbx; mov rsi,r13
    call dn_address; mov rax,rbx; jmp .Ldn2469
.Ldn2475:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov rbx,rax; mov rdi,rbx; mov rsi,r15; mov rdx,r13; call dn_move; mov edi,5; mov rsi,r13; mov rdx,rbx
    mov rcx,r14; call dn_alu; mov rax,rbx; jmp .Ldn2469
.Ldn2469:
    add rsp,16; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_held:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov eax,1; mov rcx,rbx; shl rax,cl
    or qword ptr [dv_busy],rax
.Ldn2478:
    pop rbx; ret
dn_own:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; mov rbx,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_aft+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; call dn_uses; mov rcx,rax; pop rax; or rax,rcx; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; mov eax,1; shl rax,cl; mov rcx,rax; pop rax; or rax,rcx; push rax
    pop rdi; call dn_occ; or rax,qword ptr [dv_barred]; mov rcx,rbp; sar rax,cl; and rax,1; test rax,rax
    jnz .Ldn2480; mov eax,1; jmp .Ldn2481
.Ldn2480:
    xor eax,eax
.Ldn2481:
    jmp .Ldn2479
.Ldn2479:
    pop rbp; pop rbx; ret
dn_choose:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov qword ptr [rsp+24],rdi; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; mov qword ptr [rsp+0],rax; mov rcx,qword ptr [rsp+24]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nc+rcx*8]; mov r14,rax; mov rax,qword ptr [dv_turn]; test rax,rax; jz .Ldn2484
    mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; test rax,rax
    jz .Ldn2484; mov rax,qword ptr [rsp+0]; test rax,rax; jz .Ldn2484; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nx+rcx*8]; test rax,rax; jnz .Ldn2484; mov rax,r14; test rax,rax; jz .Ldn2483
    cmp r14,65536; jae dense_bounds; mov rax,[da_nx+r14*8]; test rax,rax; jz .Ldn2483
.Ldn2484:
    xor eax,eax; jmp .Ldn2482
.Ldn2483:
    mov qword ptr [dv_cmpn],0; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_na+rcx*8]; push rax; pop rdi; call dn_chain; test rax,rax; jnz .Ldn2485; xor eax,eax
    jmp .Ldn2482
.Ldn2485:
    mov rbp,qword ptr [dv_cmpn]; xor ebx,ebx; jmp .Ldn2487
.Ldn2486:
    add rbx,1
.Ldn2487:
    cmp rbx,rbp; jge .Ldn2489; cmp rbx,4; jae dense_bounds; mov rax,[da_cmps+rbx*8]; push rax; pop rdi
    call dn_varied; test rax,rax; jz .Ldn2486
.Ldn2489:
.Ldn2488:
    cmp rbx,rbp; jne .Ldn2490; xor eax,eax; jmp .Ldn2482
.Ldn2490:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,35; jne .Ldn2491
    mov rax,r14; test rax,rax; jnz .Ldn2491; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; test rax,rax; jnz .Ldn2491; cmp rbp,1; jne .Ldn2491; mov rdi,qword ptr [rsp+0]
    call dn_sure; test rax,rax; jz .Ldn2491; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nc+rcx*8]; push rax; pop rdi; call dn_smooth; test rax,rax; jz .Ldn2491
    mov rcx,qword ptr [dv_cur]; cmp rcx,1024; jae dense_bounds; mov rax,[da_esz+rcx*8]; cmp rax,4; jne .Ldn2491
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov rax,qword ptr [dv_busy]; push rax
    mov rcx,qword ptr [rsp+32]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi
    call dn_uses; push rax; mov rcx,qword ptr [rsp+16]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]
    push rax; pop rdi; call dn_uses; mov rcx,rax; pop rax; or rax,rcx; push rax; mov rcx,qword ptr [rsp+16]
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nc+rcx*8]; push rax; pop rdi; call dn_uses; mov rcx,rax
    pop rax; or rax,rcx; push rax; pop rdi; call dn_occ; mov rcx,rax; pop rax; or rax,rcx
    mov qword ptr [dv_busy],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nc+rcx*8]; push rax; pop rdi; mov rsi,-1; xor edx,edx; call dn_ev; mov qword ptr [rsp+48],rax
    mov rdi,qword ptr [rsp+48]; call dn_held; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_aft+rcx*8]; push rax; pop rdi; xor esi,esi; call dn_pick; mov r13,rax; mov rdi,r13; call dn_held
    mov rdi,qword ptr [rsp+0]; call dn_adr; mov edi,139; xor esi,esi; mov rdx,r13; xor ecx,ecx; call dn_mem
    mov rax,[da_cmps+0]; push rax; pop rdi; call dn_compare_code; mov r12,rax; mov eax,3904; add rax,r12
    push rax; pop rdi; xor esi,esi; mov rdx,r13; mov rcx,qword ptr [rsp+48]; call dn_ins
    mov rdi,qword ptr [rsp+0]; call dn_adr; mov edi,137; xor esi,esi; mov rdx,r13; xor ecx,ecx; call dn_mem
    mov rax,qword ptr [rsp+40]; mov qword ptr [dv_busy],rax; mov eax,1; jmp .Ldn2482
.Ldn2491:
    mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]
    mov qword ptr [rsp+32],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,35; je .Ldn2493; mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+32]
    call dn_arm_ok; test rax,rax; jz .Ldn2493; mov rax,r14; test rax,rax; jz .Ldn2494; mov rdi,r14
    mov rsi,qword ptr [rsp+32]; call dn_arm_ok; test rax,rax; jz .Ldn2493
.Ldn2494:
    mov rdi,qword ptr [rsp+32]; call dn_reg_of; cmp rax,16; jl .Ldn2492
.Ldn2493:
    xor eax,eax; jmp .Ldn2482
.Ldn2492:
    mov rax,qword ptr [dv_busy]; mov qword ptr [rsp+40],rax; mov rcx,qword ptr [rsp+24]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_na+rcx*8]; push rax; pop rdi; call dn_uses; push rax
    mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; push rax; pop rdi
    call dn_uses; mov rcx,rax; pop rax; or rax,rcx; push rax; mov eax,1; mov rcx,qword ptr [rsp+40]; shl rax,cl
    mov rcx,rax; pop rax; or rax,rcx; push rax; mov rax,r14; test rax,rax; jz .Ldn2495; cmp r14,65536
    jae dense_bounds; mov rax,[da_nb+r14*8]; push rax; pop rdi; call dn_uses; jmp .Ldn2496
.Ldn2495:
    xor eax,eax
.Ldn2496:
    mov rcx,rax; pop rax; or rax,rcx; push rax; pop rdi; call dn_occ; mov qword ptr [dv_barred],rax
    mov rax,qword ptr [dv_barred]; or qword ptr [dv_busy],rax; mov rdi,qword ptr [rsp+32]; call dn_cls
    cmp rax,2; sete al; movzx eax,al; mov r15,rax; mov rdi,qword ptr [rsp+32]; call dn_reg_of
    mov qword ptr [rsp+8],rax; mov rax,r14; test rax,rax; jnz .Ldn2497; cmp rbp,1; setg al; movzx eax,al
.Ldn2497:
    push rax; pop rdx; mov rdi,qword ptr [rsp+0]; mov rsi,r15; call dn_arm_value; mov r13,rax; mov rdi,r13
    call dn_held; mov rax,qword ptr [rsp+8]; mov qword ptr [rsp+16],rax; mov rax,r14; test rax,rax; jz .Ldn2498
    mov rdi,r14; mov rsi,r15; xor edx,edx; call dn_arm_value; mov qword ptr [rsp+16],rax
    mov rdi,qword ptr [rsp+16]; call dn_held
.Ldn2498:
    xor ebx,ebx; jmp .Ldn2500
.Ldn2499:
    cmp rbx,4; jae dense_bounds; mov rax,[da_cmps+rbx*8]; push rax; pop rdi; call dn_compare_code; mov r12,rax
    add rbx,1; cmp rbx,rbp; jne .Ldn2502; mov rax,r14; test rax,rax; jnz .Ldn2502; mov eax,3904; add rax,r12
    push rax; pop rdi; mov rsi,r15; mov rdx,qword ptr [rsp+8]; mov rcx,r13; call dn_ins; jmp .Ldn2503
.Ldn2502:
    mov rax,r12; xor rax,1; add rax,3904; push rax; pop rdi; mov rsi,r15; mov rdx,r13
    mov rcx,qword ptr [rsp+16]; call dn_ins
.Ldn2503:
.Ldn2500:
    cmp rbx,rbp; jl .Ldn2499
.Ldn2501:
    mov rax,r14; test rax,rax; jz .Ldn2504; mov rdi,qword ptr [rsp+8]; mov rsi,r13; mov rdx,r15; call dn_move
.Ldn2504:
    mov rax,qword ptr [rsp+40]; mov qword ptr [dv_busy],rax; mov eax,1; jmp .Ldn2482
.Ldn2482:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_sse:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov rbp,rsi
    mov r12,rdx; mov r13,rcx; mov rdi,rbx; call dn_b1; mov eax,3840; or rax,rbp; push rax; pop rdi; xor esi,esi
    mov rdx,r12; mov rcx,r13; call dn_ins
.Ldn2505:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_feed:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nk+rbx*8]; cmp rax,2; jne .Ldn2507; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    cmp rax,qword ptr [dv_hbyte]; jne .Ldn2507; mov rax,qword ptr [dv_hnode]; jmp .Ldn2508
.Ldn2507:
    mov rax,rbx
.Ldn2508:
    jmp .Ldn2506
.Ldn2506:
    pop rbx; ret
dn_stream:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r12,rsi
    mov rbp,rdx; mov rdi,rbx; call dn_feed; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]
    cmp rax,15; jne .Ldn2511; mov rdi,rbx; call dn_sure; test rax,rax; jz .Ldn2511; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; add rax,1; cmp rax,qword ptr [dv_lenslot]; jne .Ldn2511
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_offset2
    test rax,rax; jnz .Ldn2510
.Ldn2511:
    xor eax,eax; jmp .Ldn2509
.Ldn2510:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r12; call dn_offset2
    sub rax,1000000; mov r13,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; add rax,r13
    cmp rax,-16; setge al; movzx eax,al; test rax,rax; jz .Ldn2512; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nsy+rbp*8]; add rax,r13; test rax,rax; setle al; movzx eax,al; test rax,rax; jz .Ldn2512
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nlo+rbp*8]; test rax,rax; setge al; movzx eax,al
.Ldn2512:
    jmp .Ldn2509
.Ldn2509:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_level:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r13,rsi
    mov r12,rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; cmp rbp,1; jne .Ldn2514
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; setge al; movzx eax,al; test rax,rax
    jz .Ldn2515; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,255; setle al; movzx eax,al
.Ldn2515:
    jmp .Ldn2513
.Ldn2514:
    mov rdi,rbx; call dn_uses; push rax; mov rdi,r12; call dn_changes_of; mov rcx,rax; pop rax; and rax,rcx
    test rax,rax; jz .Ldn2516; xor eax,eax; jmp .Ldn2513
.Ldn2516:
    cmp rbp,2; jne .Ldn2517; mov rdi,rbx; call dn_octet; jmp .Ldn2513
.Ldn2517:
    cmp rbp,15; sete al; movzx eax,al; test rax,rax; jz .Ldn2518; mov rdi,rbx; call dn_sure; test rax,rax
    jz .Ldn2518; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_smooth
.Ldn2518:
    jmp .Ldn2513
.Ldn2513:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_opening:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,8
    mov rbp,rdi; mov qword ptr [rsp+0],rsi; mov r13,rdx; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    mov r14,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov r15,rax; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; mov rbx,rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]
    cmp rax,10; jne .Ldn2521; cmp r14,65536; jae dense_bounds; mov rax,[da_nk+r14*8]; cmp rax,2; jne .Ldn2521
    cmp r14,65536; jae dense_bounds; mov rax,[da_na+r14*8]; cmp rax,qword ptr [rsp+0]; jne .Ldn2521
    cmp r15,65536; jae dense_bounds; mov rax,[da_nk+r15*8]; cmp rax,1; jne .Ldn2521; cmp r13,65536
    jae dense_bounds; mov rax,[da_nb+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]
    cmp rax,1; je .Ldn2520
.Ldn2521:
    xor eax,eax; jmp .Ldn2519
.Ldn2520:
    cmp r15,65536; jae dense_bounds; mov rax,[da_nv+r15*8]; push rax; cmp r13,65536; jae dense_bounds
    mov rax,[da_nb+r13*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; mov rcx,rax
    pop rax; sub rax,rcx; mov r12,rax; test r12,r12; jne .Ldn2524; cmp rbx,4; je .Ldn2523; cmp rbx,14
    je .Ldn2523
.Ldn2524:
    cmp r12,1; jne .Ldn2522; cmp rbx,12; jne .Ldn2522
.Ldn2523:
    mov eax,1; jmp .Ldn2519
.Ldn2522:
    test r12,r12; jne .Ldn2528; cmp rbx,5; je .Ldn2527; cmp rbx,15; je .Ldn2527
.Ldn2528:
    cmp r12,1; jne .Ldn2525; cmp rbx,13; jne .Ldn2525
.Ldn2527:
    mov eax,2; jmp .Ldn2526
.Ldn2525:
    xor eax,eax
.Ldn2526:
    jmp .Ldn2519
.Ldn2519:
    add rsp,8; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_pairable:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbx,rdi
    mov rbp,rsi; mov r12,rdx; mov r13,rcx; mov rdi,rbx; mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax
    jnz .Ldn2530; mov r14,rbx; mov rbx,rbp; mov rbp,r14
.Ldn2530:
    mov rdi,rbx; mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax; jnz .Ldn2531; xor eax,eax; jmp .Ldn2529
.Ldn2531:
    mov rdi,rbp; mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax; jz .Ldn2532; mov eax,1; jmp .Ldn2529
.Ldn2532:
    add qword ptr [dv_xcount],1; mov rdi,rbp; mov rsi,r12; mov rdx,r13; call dn_level; jmp .Ldn2529
.Ldn2529:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_wideable:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; mov r12,rdx
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,11; je .Ldn2535; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,12; jne .Ldn2534
.Ldn2535:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,rbp; mov rdx,r12
    call dn_wideable; test rax,rax; jz .Ldn2536; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    push rax; pop rdi; mov rsi,rbp; mov rdx,r12; call dn_wideable
.Ldn2536:
    jmp .Ldn2533
.Ldn2534:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,10; je .Ldn2537; xor eax,eax; jmp .Ldn2533
.Ldn2537:
    mov rdi,rbx; mov rsi,rbp; mov rdx,r12; call dn_opening; test rax,rax; jz .Ldn2538
    mov qword ptr [dv_xfirst],1; mov eax,1; jmp .Ldn2533
.Ldn2538:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rsi; pop rdi; mov rdx,rbp; mov rcx,r12; call dn_pairable; jmp .Ldn2533
.Ldn2533:
    pop r12; pop rbp; pop rbx; ret
dn_spread:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbx,rdi; mov r13,rsi; mov rbp,rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,9
    jne .Ldn2540; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax
.Ldn2540:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,10; je .Ldn2541; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,4; je .Ldn2541; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,r13; mov rdx,rbp; call dn_spread; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,r13; mov rdx,rbp; call dn_spread
    jmp .Ldn2539
.Ldn2541:
    mov rdi,rbx; mov rsi,r13; mov rdx,rbp; call dn_opening; test rax,rax; jz .Ldn2542; jmp .Ldn2539
.Ldn2542:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r12,rax; mov rdi,r12; mov rsi,r13; mov rdx,rbp
    call dn_stream; test rax,rax; jz .Ldn2543; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]
    mov r12,rax; mov rdi,r12; mov rsi,r13; mov rdx,rbp; call dn_stream; test rax,rax; jz .Ldn2544; jmp .Ldn2539
.Ldn2544:
.Ldn2543:
    cmp r12,65536; jae dense_bounds; mov rax,[da_nk+r12*8]; cmp rax,1; jne .Ldn2545; cmp rbp,65536
    jae dense_bounds; mov rax,[da_aft+rbp*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi; xor esi,esi
    call dn_pick; mov r14,rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; imul rax,16843009
    push rax; pop rsi; mov rdi,r14; call dn_number32; jmp .Ldn2546
.Ldn2545:
    mov rdi,r12; mov rsi,-1; xor edx,edx; call dn_ev; mov r15,rax; cmp rbp,65536; jae dense_bounds
    mov rax,[da_aft+rbp*8]; or rax,qword ptr [dv_xuses]; push rax; pop rsi; mov rdi,r15; call dn_free
    test rax,rax; jz .Ldn2547; mov rax,r15; jmp .Ldn2548
.Ldn2547:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_aft+rbp*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi
    xor esi,esi; call dn_pick
.Ldn2548:
    mov r14,rax; mov edi,105; xor esi,esi; mov rdx,r14; mov rcx,r15; call dn_ins; mov edi,16843009; call dn_b4
.Ldn2546:
    sub qword ptr [dv_xkeep],1; mov rax,qword ptr [dv_xkeep]; cmp r12,65536; jae dense_bounds
    mov [da_xreg+r12*8],rax; mov edi,102; mov esi,110; mov rdx,qword ptr [dv_xkeep]; mov rcx,r14; call dn_sse
    mov edi,102; mov esi,112; mov rdx,qword ptr [dv_xkeep]; mov rcx,qword ptr [dv_xkeep]; call dn_sse
    xor edi,edi; call dn_b1
.Ldn2539:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_number32:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbx,rdi; mov rbp,rsi; cmp rbx,8; jl .Ldn2550
    mov edi,65; call dn_b1
.Ldn2550:
    mov rax,rbx; and rax,7; or rax,184; push rax; pop rdi; call dn_b1; mov rdi,rbp; call dn_b4
.Ldn2549:
    pop rbp; pop rbx; ret
dn_lane:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15
    mov rbx,rdi; mov rbp,rsi; mov r13,rdx; mov r14,rcx; mov r15,r8; mov rdi,rbx; mov rsi,rbp; mov rdx,r13
    call dn_stream; test rax,rax; jz .Ldn2552; mov rdi,rbx; call dn_feed; mov rbx,rax
    mov r12,qword ptr [dv_xfree]; add qword ptr [dv_xfree],1; mov edi,243; call dn_b1; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_offset2; sub rax,1000000
    push rax; pop rcx; mov rdi,r14; mov rsi,r15; xor edx,edx; call dn_at_mem; mov edi,3951; xor esi,esi
    mov rdx,r12; xor ecx,ecx; call dn_mem; mov rax,r12; jmp .Ldn2551
.Ldn2552:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_xreg+rbx*8]; jmp .Ldn2551
.Ldn2551:
    pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_test16:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,56
    mov r12,rdi; mov r14,rsi; mov r15,rdx; mov qword ptr [rsp+0],rcx; mov qword ptr [rsp+8],r8; cmp r12,65536
    jae dense_bounds; mov rax,[da_nk+r12*8]; mov rbx,rax; cmp rbx,11; je .Ldn2555; cmp rbx,12; jne .Ldn2554
.Ldn2555:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; push rax; pop rdi; mov rsi,r14; mov rdx,r15
    mov rcx,qword ptr [rsp+0]; mov r8,qword ptr [rsp+8]; call dn_test16; mov rbp,rax
    mov rax,qword ptr [dv_xinv]; mov qword ptr [rsp+16],rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nb+r12*8]; push rax; pop rdi; mov rsi,r14; mov rdx,r15; mov rcx,qword ptr [rsp+0]
    mov r8,qword ptr [rsp+8]; call dn_test16; mov r13,rax; mov rax,qword ptr [dv_xinv]
    mov qword ptr [rsp+24],rax; cmp rbx,12; jne .Ldn2556; xor qword ptr [rsp+16],1; xor qword ptr [rsp+24],1
.Ldn2556:
    mov rax,qword ptr [rsp+16]; test rax,rax; jz .Ldn2557; mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2557
    mov edi,102; mov esi,235; mov rdx,rbp; mov rcx,r13; call dn_sse; mov qword ptr [dv_xinv],1; jmp .Ldn2558
.Ldn2557:
    mov rax,qword ptr [rsp+16]; test rax,rax; jz .Ldn2559; mov edi,102; mov esi,223; mov rdx,rbp; mov rcx,r13
    call dn_sse; mov qword ptr [dv_xinv],0; jmp .Ldn2560
.Ldn2559:
    mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2561; mov edi,102; mov esi,223; mov rdx,r13; mov rcx,rbp
    call dn_sse; mov edi,102; mov esi,111; mov rdx,rbp; mov rcx,r13; call dn_sse; mov qword ptr [dv_xinv],0
    jmp .Ldn2562
.Ldn2561:
    mov edi,102; mov esi,219; mov rdx,rbp; mov rcx,r13; call dn_sse; mov qword ptr [dv_xinv],0
.Ldn2562:
.Ldn2560:
.Ldn2558:
    cmp rbx,12; jne .Ldn2563; xor qword ptr [dv_xinv],1
.Ldn2563:
    mov rax,rbp; add rax,1; mov qword ptr [dv_xfree],rax; mov rax,rbp; jmp .Ldn2553
.Ldn2554:
    mov rdi,r12; mov rsi,r14; mov rdx,r15; call dn_opening; mov rbx,rax; mov rax,rbx; test rax,rax; jz .Ldn2564
    mov rbp,qword ptr [dv_xfree]; add qword ptr [dv_xfree],1; mov edi,102; mov esi,111; mov rdx,rbp; mov ecx,8
    call dn_sse; cmp rbx,2; sete al; movzx eax,al; mov qword ptr [dv_xinv],rax; mov rax,rbp; jmp .Ldn2553
.Ldn2564:
    cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov qword ptr [rsp+32],rax; cmp r12,65536
    jae dense_bounds; mov rax,[da_nb+r12*8]; mov qword ptr [rsp+48],rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nv+r12*8]; mov rbx,rax; mov rdi,qword ptr [rsp+32]; mov rsi,r14; mov rdx,r15; call dn_stream
    test rax,rax; jnz .Ldn2565; cmp r12,65536; jae dense_bounds; mov rax,[da_nb+r12*8]
    mov qword ptr [rsp+32],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]
    mov qword ptr [rsp+48],rax; mov rdi,rbx; call dn_mirror; mov rbx,rax
.Ldn2565:
    mov rdi,qword ptr [rsp+32]; mov rsi,r14; mov rdx,r15; mov rcx,qword ptr [rsp+0]; mov r8,qword ptr [rsp+8]
    call dn_lane; mov rbp,rax; mov rdi,qword ptr [rsp+48]; mov rsi,r14; mov rdx,r15; mov rcx,qword ptr [rsp+0]
    mov r8,qword ptr [rsp+8]; call dn_lane; mov r13,rax; cmp rbx,4; je .Ldn2567; cmp rbx,5; jne .Ldn2566
.Ldn2567:
    mov edi,102; mov esi,116; mov rdx,rbp; mov rcx,r13; call dn_sse; cmp rbx,5; sete al; movzx eax,al
    mov qword ptr [dv_xinv],rax; jmp .Ldn2568
.Ldn2566:
    mov rax,qword ptr [dv_xfree]; mov qword ptr [rsp+40],rax; add qword ptr [dv_xfree],1; mov edi,102
    mov esi,111; mov rdx,qword ptr [rsp+40]; mov rcx,rbp; call dn_sse; cmp rbx,13; je .Ldn2571; cmp rbx,12
    jne .Ldn2569
.Ldn2571:
    mov eax,222; jmp .Ldn2570
.Ldn2569:
    mov eax,218
.Ldn2570:
    push rax; pop rsi; mov edi,102; mov rdx,qword ptr [rsp+40]; mov rcx,r13; call dn_sse; mov edi,102
    mov esi,116; mov rdx,rbp; mov rcx,qword ptr [rsp+40]; call dn_sse; cmp rbx,12; sete al; movzx eax,al
    test rax,rax; jnz .Ldn2572; cmp rbx,15; sete al; movzx eax,al
.Ldn2572:
    mov qword ptr [dv_xinv],rax
.Ldn2568:
    mov rax,rbp; add rax,1; mov qword ptr [dv_xfree],rax; mov rax,rbp; jmp .Ldn2553
.Ldn2553:
    add rsp,56; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_tail_mask:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; mov rbp,rdi; cmp rbp,65536; jae dense_bounds
    mov rax,[da_aft+rbp*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov rbx,rax; mov rax,rbx; sar rax,3; shl rax,2; or rax,72; push rax; pop rdi; call dn_b1; mov edi,141
    call dn_b1; mov rax,rbx; and rax,7; shl rax,3; or rax,5; push rax; pop rdi; call dn_b1; mov edi,19
    mov esi,8; call dn_branch_to; mov edi,243; call dn_b1; mov rdi,rbx; mov rsi,qword ptr [dv_lindexr]
    xor edx,edx; xor ecx,ecx; call dn_at_mem; mov edi,3951; xor esi,esi; mov edx,7; xor ecx,ecx; call dn_mem
.Ldn2573:
    pop rbp; pop rbx; ret
dn_addend:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; mov rbx,rdi; mov r12,rsi
    mov r13,rdx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov rbp,rax; mov qword ptr [dv_xplus],0
    cmp rbp,3; je .Ldn2576; cmp rbp,4; jne .Ldn2575
.Ldn2576:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2575; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_small
    test rax,rax; jz .Ldn2575; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax; jz .Ldn2575; cmp rbp,3; jne .Ldn2577; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    jmp .Ldn2578
.Ldn2577:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; mov rcx,rax; xor eax,eax; sub rax,rcx
.Ldn2578:
    mov qword ptr [dv_xplus],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; jmp .Ldn2574
.Ldn2575:
    cmp rbp,9; jne .Ldn2579; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,4; jne .Ldn2579; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; push rax; pop rsi; pop rdi; mov rdx,r12; mov rcx,r13; call dn_pairable; test rax,rax
    jz .Ldn2579; mov rax,rbx; jmp .Ldn2574
.Ldn2579:
    mov rdi,rbx; mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax; jz .Ldn2580; mov rax,rbx; jmp .Ldn2581
.Ldn2580:
    xor eax,eax
.Ldn2581:
    jmp .Ldn2574
.Ldn2574:
    pop r13; pop r12; pop rbp; pop rbx; ret
dn_lanes:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,88
    mov r12,rdi; cmp r12,65536; jae dense_bounds; mov rax,[da_na+r12*8]; mov qword ptr [rsp+8],rax
    cmp r12,65536; jae dense_bounds; mov rax,[da_nd+r12*8]; mov rbx,rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_nc+r12*8]; mov qword ptr [rsp+0],rax; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]
    and rax,1; mov qword ptr [rsp+24],rax; mov qword ptr [dv_hbyte],-1; mov qword ptr [dv_xcount],0
    mov qword ptr [dv_xfirst],0; cmp r12,65536; jae dense_bounds; mov rax,[da_nv+r12*8]; sar rax,1; cmp rax,1
    jne .Ldn2584; mov rax,rbx; test rax,rax; jz .Ldn2584; cmp r12,65536; jae dense_bounds
    mov rax,[da_still+r12*8]; test rax,rax; jz .Ldn2584; cmp qword ptr [dv_lenslot],0; jl .Ldn2584
    mov rdi,qword ptr [rsp+8]; call dn_reg_of; cmp rax,16; jge .Ldn2584; mov rdi,qword ptr [rsp+8]; call dn_cls
    cmp rax,2; je .Ldn2584; mov rdi,qword ptr [rsp+0]; call dn_wide; test rax,rax; jnz .Ldn2584
    mov rax,qword ptr [dv_lenslot]; sub rax,1; push rax; pop rdi; call dn_reg_of; cmp rax,16; jl .Ldn2583
.Ldn2584:
    xor eax,eax; jmp .Ldn2582
.Ldn2583:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax; jz .Ldn2585; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,32; jne .Ldn2587; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,qword ptr [rsp+8]; mov rdx,r12; call dn_stream
    test rax,rax; jz .Ldn2587; cmp r12,65536; jae dense_bounds; mov rax,[da_aft+r12*8]; push rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rcx,rax; pop rax; sar rax,cl; and rax,1; test rax,rax
    jz .Ldn2586
.Ldn2587:
    xor eax,eax; jmp .Ldn2582
.Ldn2586:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov qword ptr [dv_hnode],rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov qword ptr [dv_hbyte],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nx+rbx*8]; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nx+rbx*8]; test rax,rax
    jnz .Ldn2589; cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,33; jne .Ldn2588
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; cmp rax,qword ptr [dv_hbyte]; jne .Ldn2588
.Ldn2589:
    xor eax,eax; jmp .Ldn2582
.Ldn2588:
.Ldn2585:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; mov qword ptr [rsp+16],rax; xor r15d,r15d
    mov rbp,-1; mov qword ptr [dv_xeach],1; cmp qword ptr [rsp+16],34; jne .Ldn2590; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; mov r15,rax; mov rbp,rbx; jmp .Ldn2591
.Ldn2590:
    cmp qword ptr [rsp+16],37; jne .Ldn2592; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]
    test rax,rax; jnz .Ldn2592; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; test rax,rax
    jz .Ldn2592; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nx+rcx*8]; test rax,rax; jnz .Ldn2592; cmp rbx,65536; jae dense_bounds
    mov rax,[da_na+rbx*8]; mov r15,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; mov rbp,rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,40; jne .Ldn2593; mov rdi,r15; mov esi,1
    call dn_likely; test rax,rax; jnz .Ldn2595; cmp qword ptr [dv_hbyte],0; jl .Ldn2594; cmp rbp,65536
    jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_uses; mov rcx,qword ptr [dv_hbyte]
    sar rax,cl; and rax,1; test rax,rax; jz .Ldn2594
.Ldn2595:
    xor eax,eax; jmp .Ldn2582
.Ldn2594:
    mov rbp,-1; jmp .Ldn2596
.Ldn2593:
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nk+rbp*8]; cmp rax,33; jne .Ldn2597; cmp rbp,65536
    jae dense_bounds; mov rax,[da_nv+rbp*8]; cmp rax,3; jne .Ldn2597; cmp rbp,65536; jae dense_bounds
    mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1
    jne .Ldn2597; cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; push rax; pop rdi; call dn_small; test rax,rax; jz .Ldn2597
    cmp rbp,65536; jae dense_bounds; mov rax,[da_nb+rbp*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; mov qword ptr [dv_xeach],rax; cmp qword ptr [dv_xeach],0; jl .Ldn2599
    cmp qword ptr [dv_xeach],32767; jle .Ldn2598
.Ldn2599:
    xor eax,eax; jmp .Ldn2582
.Ldn2598:
    mov qword ptr [rsp+16],34; jmp .Ldn2600
.Ldn2597:
    xor eax,eax; jmp .Ldn2582
.Ldn2600:
.Ldn2596:
    jmp .Ldn2601
.Ldn2592:
    cmp qword ptr [rsp+16],41; jne .Ldn2602; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov r15,rax
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; test rax,rax; jnz .Ldn2604; mov eax,1; jmp .Ldn2605
.Ldn2604:
    xor eax,eax
.Ldn2605:
    push rax; pop rsi; mov rdi,r15; call dn_likely; test rax,rax; jz .Ldn2603; xor eax,eax; jmp .Ldn2582
.Ldn2603:
    jmp .Ldn2606
.Ldn2602:
    cmp qword ptr [rsp+16],33; jne .Ldn2607; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,3
    jne .Ldn2607; mov rbp,rbx; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    mov rsi,qword ptr [rsp+8]; mov rdx,r12; call dn_addend; mov r15,rax
.Ldn2607:
.Ldn2606:
.Ldn2601:
.Ldn2591:
    mov rax,r15; test rax,rax; jz .Ldn2609; test rbp,rbp; jl .Ldn2608; mov rdi,rbp; call dn_noov; test rax,rax
    jz .Ldn2610; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_reg_of
    cmp rax,16; jge .Ldn2610; cmp rbp,rbx; je .Ldn2608; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    cmp rax,qword ptr [rsp+8]; jne .Ldn2608
.Ldn2610:
.Ldn2609:
    xor eax,eax; jmp .Ldn2582
.Ldn2608:
    cmp qword ptr [rsp+16],33; je .Ldn2613; mov rdi,r15; mov rsi,qword ptr [rsp+8]; mov rdx,r12
    call dn_wideable; test rax,rax; jz .Ldn2612
.Ldn2613:
    cmp qword ptr [dv_xcount],5; jle .Ldn2611
.Ldn2612:
    xor eax,eax; jmp .Ldn2582
.Ldn2611:
    mov rdi,qword ptr [rsp+8]; call dn_reg_of; mov r14,rax; mov rax,qword ptr [dv_busy]
    mov qword ptr [rsp+64],rax; call dn_label; mov qword ptr [rsp+48],rax; mov rdi,r12; mov rsi,r14
    call dn_compare_bound; mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2614; mov eax,15; jmp .Ldn2615
.Ldn2614:
    mov eax,13
.Ldn2615:
    push rax; pop rdi; mov rsi,qword ptr [rsp+48]; call dn_branch_to; mov rdi,r15; call dn_uses; push rax
    cmp qword ptr [dv_hbyte],0; jl .Ldn2616; mov rdi,qword ptr [dv_hnode]; call dn_uses; jmp .Ldn2617
.Ldn2616:
    xor eax,eax
.Ldn2617:
    mov rcx,rax; pop rax; or rax,rcx; push rax; mov eax,1; mov rcx,qword ptr [rsp+16]; shl rax,cl; mov rcx,rax
    pop rax; or rax,rcx; mov qword ptr [dv_xuses],rax; mov rax,qword ptr [dv_busy]; push rax
    mov rdi,qword ptr [dv_xuses]; call dn_occ; push rax; mov eax,1; mov rcx,r14; shl rax,cl; mov rcx,rax
    pop rax; or rax,rcx; mov rcx,rax; pop rax; or rax,rcx; mov qword ptr [dv_busy],rax; test rbp,rbp
    jl .Ldn2618; mov rax,qword ptr [dv_busy]; push rax; cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]
    push rax; pop rdi; call dn_reg_of; mov rcx,rax; mov eax,1; shl rax,cl; mov rcx,rax; pop rax; or rax,rcx
    mov qword ptr [dv_busy],rax
.Ldn2618:
    mov qword ptr [dv_xkeep],16; cmp qword ptr [rsp+16],33; jne .Ldn2620; cmp r15,65536; jae dense_bounds
    mov rax,[da_nk+r15*8]; cmp rax,9; jne .Ldn2619
.Ldn2620:
    mov rdi,r15; mov rsi,qword ptr [rsp+8]; mov rdx,r12; call dn_spread
.Ldn2619:
    cmp qword ptr [rsp+16],33; jne .Ldn2621; mov rax,qword ptr [dv_xplus]; test rax,rax; jz .Ldn2621
    cmp r12,65536; jae dense_bounds; mov rax,[da_aft+r12*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi
    xor esi,esi; call dn_pick; mov r13,rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2622; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nv+rcx*8]; add rax,qword ptr [rsp+24]; push rax; pop rsi; mov rdi,r13; call dn_number
    jmp .Ldn2623
.Ldn2622:
    mov rdi,qword ptr [rsp+0]; mov esi,1; call dn_src2; push rax; pop rsi; mov rdi,r13; mov edx,1; call dn_move
    mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2624; xor edi,edi; mov esi,1; mov rdx,r13; mov ecx,1
    call dn_alui
.Ldn2624:
.Ldn2623:
    mov edi,5; mov esi,1; mov rdx,r13; mov rcx,r14; call dn_alu; mov edi,105; mov esi,1; mov rdx,r13
    mov rcx,r13; call dn_ins; mov rdi,qword ptr [dv_xplus]; call dn_b4; cmp rbp,65536; jae dense_bounds
    mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_cls; cmp rax,2; sete al; movzx eax,al; push rax
    cmp rbp,65536; jae dense_bounds; mov rax,[da_na+rbp*8]; push rax; pop rdi; call dn_reg_of; push rax; pop rdx
    pop rsi; xor edi,edi; mov rcx,r13; call dn_alu
.Ldn2621:
    mov rax,qword ptr [dv_xfirst]; test rax,rax; jz .Ldn2625; cmp r12,65536; jae dense_bounds
    mov rax,[da_aft+r12*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov r13,rax; mov rdi,r13; mov esi,255; call dn_number; mov edi,102; mov esi,110; mov edx,8; mov rcx,r13
    call dn_sse
.Ldn2625:
    cmp r12,65536; jae dense_bounds; mov rax,[da_aft+r12*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi
    xor esi,esi; call dn_pick; mov qword ptr [rsp+32],rax; mov eax,1; mov rcx,qword ptr [rsp+32]; shl rax,cl
    or qword ptr [dv_busy],rax; mov rcx,qword ptr [rsp+0]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2626; mov rax,qword ptr [dv_lenslot]; sub rax,1; push rax; pop rdi
    call dn_reg_of; push rax; mov rcx,qword ptr [rsp+8]; cmp rcx,65536; jae dense_bounds; mov rax,[da_nv+rcx*8]
    add rax,qword ptr [rsp+32]; push rax; pop rcx; pop rdi; mov rsi,-1; xor edx,edx; call dn_at_mem
    mov rdi,qword ptr [rsp+32]; mov esi,1; call dn_address; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; add rax,qword ptr [rsp+24]; push rax; pop rcx; mov edi,5; mov esi,1
    mov rdx,r14; call dn_alui; jmp .Ldn2627
.Ldn2626:
    mov rdi,qword ptr [rsp+0]; mov esi,1; call dn_src2; mov qword ptr [rsp+40],rax; cmp qword ptr [rsp+40],16
    jl .Ldn2628; mov rdi,qword ptr [rsp+0]; mov rsi,qword ptr [rsp+32]; mov edx,1; call dn_ev
    mov qword ptr [rsp+40],rax
.Ldn2628:
    mov rax,qword ptr [dv_lenslot]; sub rax,1; push rax; pop rdi; call dn_reg_of; push rax; pop rdi
    mov rsi,qword ptr [rsp+40]; xor edx,edx; mov rcx,qword ptr [rsp+24]; call dn_at_mem
    mov rax,qword ptr [rsp+40]; cmp rax,qword ptr [rsp+32]; jne .Ldn2629; mov edi,5; mov esi,1; mov rdx,r14
    mov rcx,qword ptr [rsp+40]; call dn_alu; mov rdi,qword ptr [rsp+32]; mov esi,1; call dn_address
    jmp .Ldn2630
.Ldn2629:
    mov rdi,qword ptr [rsp+32]; mov esi,1; call dn_address; mov edi,5; mov esi,1; mov rdx,r14
    mov rcx,qword ptr [rsp+40]; call dn_alu
.Ldn2630:
    mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2631; mov edi,5; mov esi,1; mov rdx,r14; mov ecx,1
    call dn_alui
.Ldn2631:
.Ldn2627:
    call dn_label; mov qword ptr [rsp+56],rax; mov rax,r14; mov qword ptr [dv_lindexr],rax; test rbp,rbp
    jl .Ldn2632; mov rdi,r12; mov rsi,qword ptr [rsp+16]; mov rdx,r15; mov rcx,qword ptr [rsp+8]
    mov r8,qword ptr [rsp+32]; mov r9,r14; mov r10,rbp; mov r11,qword ptr [rsp+56]; call dn_add_lanes
    jmp .Ldn2633
.Ldn2632:
    call dn_label; mov qword ptr [rsp+72],rax; mov rdi,qword ptr [rsp+56]; call dn_here
    mov qword ptr [dv_xfree],0; mov rdi,r15; mov rsi,qword ptr [rsp+8]; mov rdx,r12; mov rcx,qword ptr [rsp+32]
    mov r8,r14; call dn_test16; mov qword ptr [rsp+80],rax; cmp r12,65536; jae dense_bounds
    mov rax,[da_aft+r12*8]; or rax,qword ptr [dv_xuses]; push rax; pop rdi; xor esi,esi; call dn_pick
    mov r13,rax; mov edi,102; mov esi,215; mov rdx,r13; mov rcx,qword ptr [rsp+80]; call dn_sse
    cmp qword ptr [rsp+16],41; jne .Ldn2634; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]
    test rax,rax; jz .Ldn2634; xor qword ptr [dv_xinv],1
.Ldn2634:
    mov rax,qword ptr [dv_xinv]; test rax,rax; jz .Ldn2635; mov edi,6; xor esi,esi; mov rdx,r13; mov ecx,65535
    call dn_alui
.Ldn2635:
    mov edi,133; xor esi,esi; mov rdx,r13; mov rcx,r13; call dn_ins; mov edi,5; mov rsi,qword ptr [rsp+72]
    call dn_branch_to; mov rax,qword ptr [dv_xfirst]; test rax,rax; jz .Ldn2636; mov edi,102; mov esi,239
    mov edx,8; mov ecx,8; call dn_sse
.Ldn2636:
    xor edi,edi; mov esi,1; mov rdx,r14; mov ecx,16; call dn_alui; mov edi,12; mov rsi,qword ptr [rsp+56]
    call dn_branch_to; mov edi,16; mov rsi,qword ptr [rsp+48]; call dn_branch_to; mov rdi,qword ptr [rsp+72]
    call dn_here; mov edi,4028; xor esi,esi; mov rdx,r13; mov rcx,r13; call dn_ins; xor edi,edi; mov esi,1
    mov rdx,r14; mov rcx,r13; call dn_alu; cmp qword ptr [rsp+16],41; jne .Ldn2637; mov edi,12
    mov rsi,qword ptr [dv_qhit]; call dn_branch_to; jmp .Ldn2638
.Ldn2637:
    mov edi,13; mov rsi,qword ptr [rsp+48]; call dn_branch_to; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nk+rcx*8]; cmp rax,1; jne .Ldn2639; mov rcx,qword ptr [rsp+0]; cmp rcx,65536
    jae dense_bounds; mov rax,[da_nv+rcx*8]; add rax,qword ptr [rsp+24]; push rax; pop rcx; xor edi,edi
    mov esi,1; mov rdx,r14; call dn_alui; jmp .Ldn2640
.Ldn2639:
    mov rdi,qword ptr [rsp+0]; mov esi,1; call dn_src2; push rax; pop rcx; xor edi,edi; mov esi,1; mov rdx,r14
    call dn_alu; mov rax,qword ptr [rsp+24]; test rax,rax; jz .Ldn2641; xor edi,edi; mov esi,1; mov rdx,r14
    mov ecx,1; call dn_alui
.Ldn2641:
.Ldn2640:
    mov rax,qword ptr [rsp+64]; mov qword ptr [dv_busy],rax; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; push rax
    pop rdi; call dn_give
.Ldn2638:
.Ldn2633:
    mov rdi,qword ptr [rsp+48]; call dn_here; mov rax,qword ptr [rsp+64]; mov qword ptr [dv_busy],rax; mov eax,1
    jmp .Ldn2582
.Ldn2582:
    add rsp,88; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_add_lanes:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; push r15; sub rsp,64
    mov r13,rdi; mov qword ptr [rsp+16],rsi; mov rbx,rdx; mov r12,rcx; mov qword ptr [rsp+0],r8; mov r14,r9
    mov qword ptr [rsp+24],r10; mov qword ptr [rsp+32],r11; mov qword ptr [rsp+40],0; mov r15d,9; mov edi,102
    mov esi,239; mov edx,9; mov ecx,9; call dn_sse; mov edi,102; mov esi,239; mov edx,10; mov ecx,10
    call dn_sse; mov rdi,qword ptr [rsp+32]; call dn_here; mov qword ptr [dv_xfree],0; cmp qword ptr [rsp+16],34
    jne .Ldn2643; mov rdi,rbx; mov rsi,r12; mov rdx,r13; mov rcx,qword ptr [rsp+0]; mov r8,r14; call dn_test16
    mov rbp,rax; mov rax,qword ptr [dv_xinv]; test rax,rax; jz .Ldn2644; mov edi,102; mov esi,116; mov edx,7
    mov ecx,7; call dn_sse; mov edi,102; mov esi,223; mov rdx,rbp; mov ecx,7; call dn_sse
.Ldn2644:
    jmp .Ldn2645
.Ldn2643:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nk+rbx*8]; cmp rax,9; jne .Ldn2646; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]
    mov qword ptr [rsp+48],rax; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; mov rbx,rax; mov rdi,rbx
    mov rsi,r12; mov rdx,r13; call dn_stream; test rax,rax; jnz .Ldn2647; mov rax,rbx
    mov qword ptr [rsp+48],rax; mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds
    mov rax,[da_nb+rcx*8]; mov rcx,rax; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov rcx,rax
    cmp rcx,65536; jae dense_bounds; mov rax,[da_nb+rcx*8]; mov rbx,rax
.Ldn2647:
    mov rdi,rbx; mov rsi,r12; mov rdx,r13; mov rcx,qword ptr [rsp+0]; mov r8,r14; call dn_lane; mov rbp,rax
    mov rdi,qword ptr [rsp+48]; mov rsi,r12; mov rdx,r13; mov rcx,qword ptr [rsp+0]; mov r8,r14; call dn_lane
    mov r15,rax; cmp r15,qword ptr [dv_xkeep]; jl .Ldn2648; mov edi,102; mov esi,111; mov edx,1; mov rcx,r15
    call dn_sse; mov r15d,1
.Ldn2648:
    mov qword ptr [rsp+40],1; jmp .Ldn2649
.Ldn2646:
    mov rdi,rbx; mov rsi,r12; mov rdx,r13; mov rcx,qword ptr [rsp+0]; mov r8,r14; call dn_lane; mov rbp,rax
.Ldn2649:
.Ldn2645:
    mov rax,qword ptr [dv_xfirst]; test rax,rax; jz .Ldn2650; mov edi,102; mov esi,239; mov edx,8; mov ecx,8
    call dn_sse
.Ldn2650:
    call dn_label; mov qword ptr [rsp+56],rax; xor edi,edi; mov esi,1; mov rdx,r14; mov ecx,16; call dn_alui
    mov edi,14; mov rsi,qword ptr [rsp+56]; call dn_branch_to; mov rdi,r13; call dn_tail_mask; mov edi,102
    mov esi,219; mov rdx,rbp; mov ecx,7; call dn_sse; mov rax,qword ptr [rsp+40]; test rax,rax; jz .Ldn2651
    mov edi,102; mov esi,219; mov rdx,r15; mov ecx,7; call dn_sse
.Ldn2651:
    mov rdi,qword ptr [rsp+56]; call dn_here; mov edi,102; mov esi,246; mov rdx,rbp; mov rcx,r15; call dn_sse
    mov edi,102; mov esi,212; mov edx,10; mov rcx,rbp; call dn_sse; mov edi,133; mov esi,1; mov rdx,r14
    mov rcx,r14; call dn_ins; mov edi,12; mov rsi,qword ptr [rsp+32]; call dn_branch_to; mov edi,102
    mov esi,112; mov rdx,rbp; mov ecx,10; call dn_sse; mov edi,238; call dn_b1; mov edi,102; mov esi,212
    mov rdx,rbp; mov ecx,10; call dn_sse; cmp r13,65536; jae dense_bounds; mov rax,[da_aft+r13*8]
    or rax,qword ptr [dv_xuses]; push rax; pop rdi; xor esi,esi; call dn_pick; mov qword ptr [rsp+8],rax
    mov edi,102; mov esi,126; mov rdx,rbp; mov rcx,qword ptr [rsp+8]; call dn_sse; cmp qword ptr [rsp+16],34
    jne .Ldn2652; mov edi,105; xor esi,esi; mov rdx,qword ptr [rsp+8]; mov rcx,qword ptr [rsp+8]; call dn_ins
    mov eax,4278124287; imul rax,qword ptr [dv_xeach]; push rax; pop rdi; call dn_signed4; push rax; pop rdi
    call dn_b4
.Ldn2652:
    mov rcx,qword ptr [rsp+24]; cmp rcx,65536; jae dense_bounds; mov rax,[da_na+rcx*8]; mov r12,rax; mov rdi,r12
    call dn_cls; cmp rax,2; sete al; movzx eax,al; push rax; mov rdi,r12; call dn_reg_of; push rax; pop rdx
    pop rsi; xor edi,edi; mov rcx,qword ptr [rsp+8]; call dn_alu
.Ldn2642:
    add rsp,64; pop r15; pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
dn_signed4:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; mov rbx,rdi; mov eax,4294967295; and rbx,rax
    cmp rbx,2147483647; jle .Ldn2654; mov rax,rbx; movabs rcx,4294967296; sub rax,rcx; jmp .Ldn2655
.Ldn2654:
    mov rax,rbx
.Ldn2655:
    jmp .Ldn2653
.Ldn2653:
    pop rbx; ret
dn_likely:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; mov rbx,rdi; mov rbp,rsi; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nk+rbx*8]; mov r12,rax; cmp r12,10; jne .Ldn2657; mov rax,rbp; test rax,rax
    jz .Ldn2658; cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,5; sete al; movzx eax,al
    jmp .Ldn2659
.Ldn2658:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_nv+rbx*8]; cmp rax,4; sete al; movzx eax,al
.Ldn2659:
    jmp .Ldn2656
.Ldn2657:
    cmp r12,11; je .Ldn2661; cmp r12,12; jne .Ldn2660
.Ldn2661:
    cmp r12,11; sete al; movzx eax,al; push rax; cmp rbp,1; sete al; movzx eax,al; mov rcx,rax; pop rax
    cmp rax,rcx; jne .Ldn2662; cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi
    mov rsi,rbp; call dn_likely; test rax,rax; jz .Ldn2663; cmp rbx,65536; jae dense_bounds
    mov rax,[da_nb+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_likely
.Ldn2663:
    jmp .Ldn2656
.Ldn2662:
    cmp rbx,65536; jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; mov rsi,rbp; call dn_likely
    test rax,rax; jnz .Ldn2664; cmp rbx,65536; jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi
    mov rsi,rbp; call dn_likely
.Ldn2664:
    jmp .Ldn2656
.Ldn2660:
    xor eax,eax; jmp .Ldn2656
.Ldn2656:
    pop r12; pop rbp; pop rbx; ret
dn_compare_bound:
    cmp rsp,[dense_floor]; jb dense_deep; push rbx; push rbp; push r12; push r13; push r14; mov rbx,rdi
    mov r12,rsi; cmp rbx,65536; jae dense_bounds; mov rax,[da_nc+rbx*8]; mov r13,rax; cmp rbx,65536
    jae dense_bounds; mov rax,[da_na+rbx*8]; push rax; pop rdi; call dn_cls; cmp rax,2; sete al; movzx eax,al
    test rax,rax; jnz .Ldn2666; mov rdi,r13; call dn_wide; test rax,rax; jnz .Ldn2666; cmp rbx,65536
    jae dense_bounds; mov rax,[da_nb+rbx*8]; push rax; pop rdi; call dn_wide
.Ldn2666:
    mov rbp,rax; mov rdi,r13; mov rsi,rbp; call dn_src2; mov r14,rax; cmp r14,400; jne .Ldn2667; mov edi,7
    mov rsi,rbp; mov rdx,r12; mov rcx,qword ptr [dv_simm]; call dn_alui; jmp .Ldn2668
.Ldn2667:
    mov edi,7; mov rsi,rbp; mov rdx,r12; mov rcx,r14; call dn_alu
.Ldn2668:
.Ldn2665:
    pop r14; pop r13; pop r12; pop rbp; pop rbx; ret
