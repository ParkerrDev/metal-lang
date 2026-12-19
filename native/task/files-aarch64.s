# Linux AArch64 file operations. Keep the table and its code together.
.text
files_begin:
    .long .Lfiles_create - files_begin
    .long .Lfiles_seek - files_begin
    .long .Lfiles_sync - files_begin
    .long .Lfiles_lock - files_begin
    .long .Lfiles_resize - files_begin
    .long .Lfiles_rename - files_begin
    .long .Lfiles_unlink - files_begin
    .long .Lfiles_mkdir - files_begin
    .long .Lfiles_rmdir - files_begin
    .long .Lfiles_rename_new - files_begin

.Lfiles_invalid:
    mov x0, #-22
    ret
.Lfiles_badfd:
    mov x0, #-9
    ret

# Copy (base, capacity, length) into x6. Preserve x3 through x6 and x15.
.Lfiles_path:
    cbz x0, .Lfiles_invalid
    tbnz x1, #63, .Lfiles_invalid
    cmp x2, #0
    b.le .Lfiles_invalid
    cmp x2, x1
    b.hi .Lfiles_invalid
    adds x7, x0, x1
    b.cs .Lfiles_invalid
    cmp x2, #4095
    b.hi .Lfiles_long
    mov x7, #0
1:  ldrb w8, [x0, x7]
    cbz w8, .Lfiles_invalid
    strb w8, [x6, x7]
    add x7, x7, #1
    cmp x7, x2
    b.lo 1b
    strb wzr, [x6, x7]
    mov x0, #0
    ret
.Lfiles_long:
    mov x0, #-36
    ret

# Linux returns the result in x0. Restore argument zero on EINTR.
.Lfiles_retry:
    mov x10, x0
1:  mov x0, x10
    svc #0
    cmn x0, #4
    b.eq 1b
    ret

.Lfiles_seek:
    lsr x6, x0, #31
    cbnz x6, .Lfiles_badfd
    cmp x2, #2
    b.hi .Lfiles_invalid
    mov x8, #62
    svc #0
    ret

.Lfiles_sync:
    lsr x6, x0, #31
    cbnz x6, .Lfiles_badfd
    mov x8, #82
    b .Lfiles_retry

.Lfiles_lock:
    lsr x6, x0, #31
    cbnz x6, .Lfiles_badfd
    cmp x1, #6
    b.hi .Lfiles_invalid
    and x6, x1, #3
    cmp x6, #3
    b.eq .Lfiles_invalid
    cbnz x6, 1f
    orr x1, x1, #8
1:  mov x8, #32
    b .Lfiles_retry

.Lfiles_resize:
    lsr x6, x0, #31
    cbnz x6, .Lfiles_badfd
    tbnz x1, #63, .Lfiles_invalid
    mov x8, #46
    b .Lfiles_retry

# Single-path calls use a private page and save the link in x15.
.Lfiles_create:
    cmp x3, #7
    b.hi .Lfiles_invalid
    cmp x4, #511
    b.hi .Lfiles_invalid
    mov x15, x30
    sub sp, sp, #4096
    mov x6, sp
    bl .Lfiles_path
    cbnz x0, .Lfiles_pop
    mov x2, #0x80000             // O_CLOEXEC
    orr x2, x2, #0x8000         // AArch64 O_NOFOLLOW
    orr x2, x2, #2              // O_RDWR
    tbz x3, #2, 1f
    orr x2, x2, #0x400          // O_APPEND
1:  and x7, x3, #3
    cbz x7, 3f
    orr x2, x2, #0x40           // O_CREAT
    cmp x7, #2
    b.lo 3f
    b.hi 2f
    orr x2, x2, #0x80           // O_EXCL
    b 3f
2:  orr x2, x2, #0x200          // O_TRUNC
3:  mov x3, x4
    mov x8, #56
    b .Lfiles_at

.Lfiles_mkdir:
    cmp x3, #511
    b.hi .Lfiles_invalid
    mov x15, x30
    sub sp, sp, #4096
    mov x6, sp
    bl .Lfiles_path
    cbnz x0, .Lfiles_pop
    mov x2, x3
    mov x8, #34
    b .Lfiles_at

.Lfiles_unlink:
    mov x3, #0
    b .Lfiles_remove
.Lfiles_rmdir:
    mov x3, #512                // AT_REMOVEDIR
.Lfiles_remove:
    mov x15, x30
    sub sp, sp, #4096
    mov x6, sp
    bl .Lfiles_path
    cbnz x0, .Lfiles_pop
    mov x2, x3
    mov x8, #35
.Lfiles_at:
    mov x0, #-100
    mov x1, sp
    bl .Lfiles_retry
.Lfiles_pop:
    add sp, sp, #4096
    mov x30, x15
    ret

# Preserve the renameat2 flags in x9 while validating both paths.
.Lfiles_rename_new:
    mov x9, #1                 // RENAME_NOREPLACE
    b .Lfiles_move
.Lfiles_rename:
    mov x9, #0
.Lfiles_move:
    mov x15, x30
    sub sp, sp, #8192
    mov x6, sp
    bl .Lfiles_path
    cbnz x0, 1f
    mov x0, x3
    mov x1, x4
    mov x2, x5
    add x6, sp, #4096
    bl .Lfiles_path
    cbnz x0, 1f
    mov x0, #-100
    mov x1, sp
    mov x2, #-100
    mov x3, x6
    mov x4, x9
    mov x8, #276
    bl .Lfiles_retry
1:  add sp, sp, #8192
    mov x30, x15
    ret
files_end:
