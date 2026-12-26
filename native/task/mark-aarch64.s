# Read-only path and descriptor snapshots. Keep adapters local to users.
mark_begin:
    .long .Lmark_open - mark_begin
    .long .Lmark_path - mark_begin
    .long .Lmark_fd - mark_begin
    .long .Lmark_uid - mark_begin

.Lmark_uid:
    mov x8,#174
    svc #0
    ret
.Lmark_invalid:
    mov x0,#-22
    ret
.Lmark_long:
    mov x0,#-36
    ret
.Lmark_badfd:
    mov x0,#-9
    ret
.Lmark_fd:
    lsr x4,x0,#31
    cbnz x4,.Lmark_badfd
    cmp x2,#12
    b.lo .Lmark_invalid
    mov x9,x1
    sub sp,sp,#4096
    strb wzr,[sp]
    mov x2,#0x1000
    b .Lmark_stat
.Lmark_open:
    mov x9,xzr
    b .Lmark_copy
.Lmark_path:
    cmp x4,#12
    b.lo .Lmark_invalid
    mov x9,x3
.Lmark_copy:
    cmp x2,x1
    b.hi .Lmark_invalid
    cbz x2,.Lmark_invalid
    cmp x2,#4095
    b.hi .Lmark_long
    sub sp,sp,#4096
    mov x3,xzr
.Lmark_loop:
    ldrb w4,[x0,x3]
    cbz w4,.Lmark_nul
    strb w4,[sp,x3]
    add x3,x3,#1
    cmp x3,x2
    b.lo .Lmark_loop
    strb wzr,[sp,x3]
    mov x0,#-100
    mov x2,#0x100
    cbnz x9,.Lmark_stat
    mov x1,sp
    mov x2,#0x8900
    movk x2,#8,lsl #16
    mov x3,xzr
.Lmark_open_again:
    mov x0,#-100
    mov x8,#56
    svc #0
    cmn x0,#4
    b.eq .Lmark_open_again
    b .Lmark_done
.Lmark_nul:
    mov x0,#-22
    b .Lmark_done
.Lmark_stat:
    mov x1,sp
    sub sp,sp,#256
    mov x4,sp
    mov x3,#0x3df
    mov x5,x0
.Lmark_again:
    mov x0,x5
    mov x8,#291
    svc #0
    cmn x0,#4
    b.eq .Lmark_again
    tbnz x0,#63,.Lmark_stat_done
    ldr w6,[sp]
    and w6,w6,w3
    cmp w6,w3
    mov x0,#-61
    b.ne .Lmark_stat_done
    ldrh w6,[sp,#28]
    ldr w7,[sp,#16]
    stp x6,x7,[x9]
    ldr w6,[sp,#20]
    ldr w7,[sp,#24]
    stp x6,x7,[x9,#16]
    ldr x6,[sp,#40]
    ldr x7,[sp,#112]
    stp x6,x7,[x9,#32]
    ldr x6,[sp,#32]
    ldr w7,[sp,#136]
    stp x6,x7,[x9,#48]
    ldr w6,[sp,#140]
    ldr w7,[sp,#120]
    stp x6,x7,[x9,#64]
    ldr x6,[sp,#96]
    ldr w7,[sp,#104]
    stp x6,x7,[x9,#80]
    mov x0,xzr
.Lmark_stat_done:
    add sp,sp,#256
.Lmark_done:
    add sp,sp,#4096
    ret
mark_end:
