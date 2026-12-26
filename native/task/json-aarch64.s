.text
// JSON values to and from layout records.
// Rebuild with python3 native/task/json.py.
// Source native/task/json.c (clang version 23.1.5).
op_TJSON_RECORD:
    .long .Ljson_decode - op_TJSON_RECORD
    .long .Ljson_members - op_TJSON_RECORD
    .long .Ljson_encode - op_TJSON_RECORD
.Ljson_decode:
    mov x2, #0
    b .Ljson_enter
.Ljson_members:
    mov x2, #1
.Ljson_enter:
    mov x0, x28
    add x28, x28, #80
    b .Ljs_kn_json_decode
.Ljson_encode:
    mov x0, x28
    add x28, x28, #64
    b .Ljs_kn_json_encode
.Ljs_kn_json_decode:
	sub	sp, sp, #448
	ldp	x9, x10, [x0, #8]
	stp	x24, x23, [sp, #400]
	ldr	x8, [x0]
	ldr	w23, [x1]
	stp	x22, x21, [sp, #416]
	stp	x20, x19, [sp, #432]
	orr	x11, x9, x10
	cmp	x23, #0
	stp	x29, x30, [sp, #352]
	orr	x12, x11, x8
	cset	w14, eq
	ldr	x11, [x0, #24]
	cmp	x12, #0
	stp	x28, x27, [sp, #368]
	add	x29, sp, #352
	cset	w12, mi
	subs	x10, x10, x9
	stp	x26, x25, [sp, #384]
	csinc	w15, w12, wzr, ge
	ldp	x13, x12, [x0, #48]
	cmp	x11, #0
	csinc	w15, w15, wzr, ne
	cmp	x8, x10
	csinc	w10, w15, wzr, le
	cmp	x12, #0
	ldp	x15, x22, [x0, #32]
	csinc	w10, w10, wzr, ne
	cmp	x13, #0
	csinc	w16, w10, wzr, pl
	ldp	x10, x19, [x0, #64]
	cmp	x22, #0
	csinc	w16, w16, wzr, ne
	cmp	x15, #1
	cset	w15, lt
	cmp	x19, #0
	cset	w17, eq
	cmp	x10, #0
	orr	w15, w15, w17
	cset	w17, mi
	orr	w15, w15, w17
	orr	w14, w15, w14
	orr	w14, w16, w14
	tbz	w14, #0, .Ljs_BB0_3
.Ljs_BB0_1:
	mov	x0, #-22
.Ljs_BB0_2:
	ldp	x20, x19, [sp, #432]
	ldp	x22, x21, [sp, #416]
	ldp	x24, x23, [sp, #400]
	ldp	x26, x25, [sp, #384]
	ldp	x28, x27, [sp, #368]
	ldp	x29, x30, [sp, #352]
	add	sp, sp, #448
	ret
.Ljs_BB0_3:
	ldr	x14, [x22]
	mov	x0, #-22
	tbnz	x14, #63, .Ljs_BB0_2
	cmp	x14, x13
	b.gt	.Ljs_BB0_2
	add	x9, x11, x9
	cmp	x2, #1
	stp	x8, x12, [sp, #40]
	stp	x9, xzr, [sp, #24]
	stp	x13, x14, [sp, #56]
	str	xzr, [sp, #72]
	b.ne	.Ljs_BB0_8
	ldr	w11, [x1, #4]
	cbz	w11, .Ljs_BB0_2
	ldrh	w11, [x1, #18]
	lsl	w11, w11, #16
	cmp	w11, #128, lsl #12
	b.ne	.Ljs_BB0_2
.Ljs_BB0_8:
	mov	x11, xzr
	cbz	x8, .Ljs_BB0_15
	mov	x12, #9728
	movk	x12, #1, lsl #32
.Ljs_BB0_10:
	ldrb	w13, [x9, x11]
	cmp	w13, #32
	b.hi	.Ljs_BB0_14
	lsr	x13, x12, x13
	tbz	w13, #0, .Ljs_BB0_14
	add	x11, x11, #1
	cmp	x8, x11
	b.ne	.Ljs_BB0_10
	mov	x11, x8
.Ljs_BB0_14:
	str	x11, [sp, #32]
.Ljs_BB0_15:
	cmp	x11, x8
	b.hs	.Ljs_BB0_20
	ldrb	w12, [x9, x11]
	cmp	w12, #123
	cset	w13, eq
	cmp	x2, #0
	cset	w14, eq
	cbnz	x2, .Ljs_BB0_21
	cmp	w12, #123
	b.ne	.Ljs_BB0_21
	cmp	x10, x23
	b.hs	.Ljs_BB0_106
	add	x0, sp, #24
	mov	w1, wzr
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB0_116
	b	.Ljs_BB0_107
.Ljs_BB0_20:
	cmp	x2, #0
	mov	w13, wzr
	mov	w12, #-1
	cset	w14, eq
.Ljs_BB0_21:
	cmp	x2, #1
	cset	w15, eq
	cmp	w12, #91
	csel	w14, wzr, w14, ne
	and	w13, w15, w13
	orr	w13, w14, w13
	cbz	w13, .Ljs_BB0_32
	cmp	w12, #91
	mov	w12, #125
	mov	w13, #93
	add	x11, x11, #1
	csel	w24, w13, w12, eq
	cmp	x11, x8
	str	x11, [sp, #32]
	b.hs	.Ljs_BB0_29
	mov	x12, #9728
	movk	x12, #1, lsl #32
.Ljs_BB0_24:
	ldrb	w13, [x9, x11]
	cmp	w13, #32
	b.hi	.Ljs_BB0_28
	lsr	x13, x12, x13
	tbz	w13, #0, .Ljs_BB0_28
	add	x11, x11, #1
	cmp	x8, x11
	b.ne	.Ljs_BB0_24
	mov	x11, x8
.Ljs_BB0_28:
	str	x11, [sp, #32]
.Ljs_BB0_29:
	cmp	x11, x8
	b.hs	.Ljs_BB0_40
	ldrb	w12, [x9, x11]
	cmp	w24, w12
	b.ne	.Ljs_BB0_40
	mov	x0, xzr
	add	x8, x11, #1
	str	x8, [sp, #32]
	b	.Ljs_BB0_108
.Ljs_BB0_32:
	add	x0, sp, #24
	mov	w1, wzr
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB0_116
	ldp	x9, x8, [sp, #32]
	cmp	x9, x8
	b.hs	.Ljs_BB0_39
	ldr	x10, [sp, #24]
	mov	x11, #9728
	movk	x11, #1, lsl #32
.Ljs_BB0_35:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB0_39
	lsr	x12, x11, x12
	tbz	w12, #0, .Ljs_BB0_39
	add	x9, x9, #1
	cmp	x8, x9
	b.ne	.Ljs_BB0_35
	mov	x9, x8
.Ljs_BB0_39:
	cmp	x9, x8
	mov	x8, #-22
	mov	x9, #-74
	csel	x0, x9, x8, eq
	b	.Ljs_BB0_2
.Ljs_BB0_40:
	udiv	x26, x10, x23
	mov	x28, #9728
	mov	x25, xzr
	mov	w10, w2
	movk	x28, #1, lsl #32
	mov	x20, x1
	stp	x10, x2, [sp]
.Ljs_BB0_41:
	cmp	x25, x26
	b.hs	.Ljs_BB0_50
	madd	x21, x25, x23, x19
	mov	x0, x1
	mov	w2, wzr
	mov	x1, x21
	bl	.Ljs_init
	ldp	x9, x8, [sp, #32]
	cmp	x9, x8
	b.hs	.Ljs_BB0_65
	ldr	x11, [sp, #24]
	ldr	x5, [sp, #8]
	mov	x10, x20
.Ljs_BB0_44:
	ldrb	w12, [x11, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB0_48
	lsr	x12, x28, x12
	tbz	w12, #0, .Ljs_BB0_48
	add	x9, x9, #1
	cmp	x8, x9
	b.ne	.Ljs_BB0_44
	mov	x9, x8
.Ljs_BB0_48:
	str	x9, [sp, #32]
	cmp	x5, #1
	b.eq	.Ljs_BB0_66
.Ljs_BB0_49:
	mov	x27, xzr
	cmp	x9, x8
	b.hs	.Ljs_BB0_93
	b	.Ljs_BB0_90
.Ljs_BB0_50:
	cmp	x11, x8
	b.hs	.Ljs_BB0_56
.Ljs_BB0_51:
	ldrb	w10, [x9, x11]
	cmp	w10, #32
	b.hi	.Ljs_BB0_55
	lsr	x10, x28, x10
	tbz	w10, #0, .Ljs_BB0_55
	add	x11, x11, #1
	cmp	x8, x11
	b.ne	.Ljs_BB0_51
	mov	x11, x8
.Ljs_BB0_55:
	str	x11, [sp, #32]
.Ljs_BB0_56:
	ldr	x10, [sp]
	cbz	x10, .Ljs_BB0_78
	cmp	x11, x8
	b.hs	.Ljs_BB0_115
	ldrb	w8, [x9, x11]
	cmp	w8, #34
	b.ne	.Ljs_BB0_115
	add	x0, sp, #24
	sub	x3, x29, #16
	mov	x1, xzr
	mov	x2, xzr
	mov	w4, wzr
	bl	.Ljs_string
	cbnz	w0, .Ljs_BB0_116
	ldp	x8, x9, [sp, #32]
	cmp	x8, x9
	b.hs	.Ljs_BB0_75
	ldr	x10, [sp, #24]
.Ljs_BB0_62:
	ldrb	w11, [x10, x8]
	cmp	w11, #32
	b.hi	.Ljs_BB0_75
	lsr	x11, x28, x11
	tbz	w11, #0, .Ljs_BB0_75
	add	x8, x8, #1
	cmp	x9, x8
	b.ne	.Ljs_BB0_62
	b	.Ljs_BB0_115
.Ljs_BB0_65:
	ldr	x5, [sp, #8]
	mov	x10, x20
	cmp	x5, #1
	b.ne	.Ljs_BB0_49
.Ljs_BB0_66:
	cmp	x9, x8
	b.hs	.Ljs_BB0_1
	ldr	x8, [sp, #24]
	ldrb	w8, [x8, x9]
	cmp	w8, #34
	b.ne	.Ljs_BB0_1
	ldp	x9, x8, [sp, #56]
	add	x0, sp, #24
	ldr	x11, [sp, #48]
	ldr	w27, [x10, #20]
	sub	x3, x29, #16
	mov	w4, wzr
	sub	x2, x9, x8
	add	x1, x11, x8
	bl	.Ljs_string
	cbnz	w0, .Ljs_BB0_116
	ldr	x10, [sp, #64]
	ldur	x11, [x29, #-16]
	add	x8, x21, x27
	stp	x10, x11, [x8]
	add	x10, x11, x10
	ldp	x9, x8, [sp, #32]
	str	x10, [sp, #64]
	cmp	x9, x8
	b.hs	.Ljs_BB0_79
	ldr	x10, [sp, #24]
	ldr	x5, [sp, #8]
.Ljs_BB0_71:
	ldrb	w11, [x10, x9]
	cmp	w11, #32
	b.hi	.Ljs_BB0_80
	lsr	x11, x28, x11
	tbz	w11, #0, .Ljs_BB0_80
	add	x9, x9, #1
	cmp	x8, x9
	b.ne	.Ljs_BB0_71
	mov	x9, x8
	b	.Ljs_BB0_80
.Ljs_BB0_75:
	cmp	x8, x9
	b.hs	.Ljs_BB0_115
	ldr	x9, [sp, #24]
	ldrb	w9, [x9, x8]
	cmp	w9, #58
	b.ne	.Ljs_BB0_115
	add	x8, x8, #1
	str	x8, [sp, #32]
.Ljs_BB0_78:
	add	x0, sp, #24
	mov	w1, #1
	bl	.Ljs_skip
	mov	x1, x20
	cbz	w0, .Ljs_BB0_96
	b	.Ljs_BB0_116
.Ljs_BB0_79:
	ldr	x5, [sp, #8]
.Ljs_BB0_80:
	cmp	x9, x8
	b.hs	.Ljs_BB0_1
	ldr	x10, [sp, #24]
	ldrb	w11, [x10, x9]
	cmp	w11, #58
	b.ne	.Ljs_BB0_1
	add	x9, x9, #1
	cmp	x9, x8
	str	x9, [sp, #32]
	b.hs	.Ljs_BB0_89
	ldr	x11, [sp, #32]
.Ljs_BB0_84:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB0_88
	lsr	x12, x28, x12
	tbz	w12, #0, .Ljs_BB0_88
	add	x11, x9, #1
	cmp	x8, x11
	mov	x9, x11
	b.ne	.Ljs_BB0_84
	mov	w27, #1
	str	x11, [sp, #32]
	b	.Ljs_BB0_93
.Ljs_BB0_88:
	str	x11, [sp, #32]
.Ljs_BB0_89:
	mov	w27, #1
	cmp	x9, x8
	b.hs	.Ljs_BB0_93
.Ljs_BB0_90:
	ldr	x8, [sp, #24]
	ldrb	w8, [x8, x9]
	cmp	w8, #123
	b.ne	.Ljs_BB0_93
	add	x0, sp, #24
	add	x4, sp, #16
	mov	w1, #1
	mov	x2, x20
	mov	x3, x21
	bl	.Ljs_object
	cbnz	w0, .Ljs_BB0_116
	ldr	x8, [sp, #16]
	orr	x27, x8, x27
	b	.Ljs_BB0_94
.Ljs_BB0_93:
	add	x0, sp, #24
	mov	w1, #1
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB0_116
.Ljs_BB0_94:
	ldr	w8, [x20, #8]
	mov	x1, x20
	str	x27, [sp, #16]
	cmn	w8, #1
	b.eq	.Ljs_BB0_96
	str	x27, [x21, x8]
.Ljs_BB0_96:
	ldp	x10, x8, [sp, #32]
	cmp	x10, x8
	b.hs	.Ljs_BB0_102
	ldp	x9, x11, [sp, #24]
.Ljs_BB0_98:
	ldrb	w12, [x9, x10]
	cmp	w12, #32
	b.hi	.Ljs_BB0_101
	lsr	x12, x28, x12
	tbz	w12, #0, .Ljs_BB0_101
	add	x11, x10, #1
	cmp	x8, x11
	mov	x10, x11
	b.ne	.Ljs_BB0_98
	b	.Ljs_BB0_105
.Ljs_BB0_101:
	str	x11, [sp, #32]
.Ljs_BB0_102:
	cmp	x10, x8
	b.hs	.Ljs_BB0_1
	ldr	x9, [sp, #24]
	add	x11, x10, #1
	add	x25, x25, #1
	ldrb	w12, [x9, x10]
	str	x11, [sp, #32]
	cmp	w24, w12
	b.eq	.Ljs_BB0_117
	cmp	w12, #44
	mov	x0, #-22
	b.eq	.Ljs_BB0_41
	b	.Ljs_BB0_2
.Ljs_BB0_105:
	str	x11, [sp, #32]
	b	.Ljs_BB0_1
.Ljs_BB0_106:
	mov	x0, x1
	mov	x20, x1
	mov	x1, x19
	mov	w2, wzr
	bl	.Ljs_init
	add	x0, sp, #24
	add	x4, sp, #16
	mov	w1, wzr
	mov	x2, x20
	mov	x3, x19
	mov	w5, wzr
	bl	.Ljs_object
	cbnz	w0, .Ljs_BB0_116
.Ljs_BB0_107:
	mov	w0, #1
.Ljs_BB0_108:
	ldp	x9, x8, [sp, #32]
	cmp	x9, x8
	b.hs	.Ljs_BB0_113
	ldr	x10, [sp, #24]
	mov	x11, #9728
	movk	x11, #1, lsl #32
.Ljs_BB0_110:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB0_113
	lsr	x12, x11, x12
	tbz	w12, #0, .Ljs_BB0_113
	add	x9, x9, #1
	cmp	x8, x9
	b.ne	.Ljs_BB0_110
	b	.Ljs_BB0_114
.Ljs_BB0_113:
	cmp	x9, x8
	b.ne	.Ljs_BB0_1
.Ljs_BB0_114:
	ldr	x8, [sp, #64]
	str	x8, [x22]
	b	.Ljs_BB0_2
.Ljs_BB0_115:
	ldr	x8, [sp, #72]
	mov	w9, #22
	cmp	x8, #0
	csel	x8, x9, x8, eq
	str	x8, [sp, #72]
.Ljs_BB0_116:
	ldr	x8, [sp, #72]
	neg	x0, x8
	b	.Ljs_BB0_2
.Ljs_BB0_117:
	mov	x0, x25
	b	.Ljs_BB0_108
.Ljs_func_end0:
.Ljs_skip:
	sub	sp, sp, #80
	ldp	x9, x8, [x0, #8]
	stp	x29, x30, [sp, #16]
	str	x23, [sp, #32]
	add	x29, sp, #16
	stp	x22, x21, [sp, #48]
	cmp	x9, x8
	stp	x20, x19, [sp, #64]
	b.hs	.Ljs_BB1_5
	ldr	x10, [x0]
	mov	x11, #9728
	movk	x11, #1, lsl #32
.Ljs_BB1_2:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB1_5
	lsr	x12, x11, x12
	tbz	w12, #0, .Ljs_BB1_5
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x0, #8]
	b.ne	.Ljs_BB1_2
	b	.Ljs_BB1_73
.Ljs_BB1_5:
	subs	x12, x8, x9
	b.ls	.Ljs_BB1_73
	ldr	x10, [x0]
	add	x11, x10, x9
	ldrb	w19, [x11]
	cmp	w19, #90
	b.gt	.Ljs_BB1_9
	cmp	w19, #34
	b.eq	.Ljs_BB1_20
	cmp	w19, #45
	b.eq	.Ljs_BB1_19
	b	.Ljs_BB1_18
.Ljs_BB1_9:
	cmp	w19, #123
	b.eq	.Ljs_BB1_11
	cmp	w19, #91
	b.ne	.Ljs_BB1_18
.Ljs_BB1_11:
	cmp	w19, #123
	mov	w11, #93
	mov	w12, #125
	csel	w20, w12, w11, eq
	cmp	w1, #127
	b.ge	.Ljs_BB1_73
	add	x9, x9, #1
	cmp	x9, x8
	str	x9, [x0, #8]
	b.hs	.Ljs_BB1_21
	mov	x11, #9728
	movk	x11, #1, lsl #32
.Ljs_BB1_14:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB1_21
	lsr	x12, x11, x12
	tbz	w12, #0, .Ljs_BB1_21
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x0, #8]
	b.ne	.Ljs_BB1_14
	mov	x9, x8
	b	.Ljs_BB1_25
.Ljs_BB1_18:
	sub	w8, w19, #48
	cmp	w8, #9
	b.hi	.Ljs_BB1_53
.Ljs_BB1_19:
	add	x1, x29, #24
	sub	x2, x29, #4
	add	x3, sp, #8
	bl	.Ljs_number
	b	.Ljs_BB1_76
.Ljs_BB1_20:
	add	x3, x29, #24
	mov	x1, xzr
	mov	x2, xzr
	mov	w4, wzr
	bl	.Ljs_string
	b	.Ljs_BB1_76
.Ljs_BB1_21:
	cmp	x9, x8
	b.hs	.Ljs_BB1_25
	ldrb	w11, [x10, x9]
	cmp	w20, w11
	b.ne	.Ljs_BB1_25
	add	x9, x9, #1
.Ljs_BB1_24:
	str	x9, [x0, #8]
	mov	w0, wzr
	b	.Ljs_BB1_76
.Ljs_BB1_25:
	mov	x21, #9728
	mov	x22, x0
	movk	x21, #1, lsl #32
.Ljs_BB1_26:
	cmp	w19, #123
	b.ne	.Ljs_BB1_43
	cmp	x9, x8
	b.hs	.Ljs_BB1_31
.Ljs_BB1_28:
	ldrb	w11, [x10, x9]
	cmp	w11, #32
	b.hi	.Ljs_BB1_31
	lsr	x11, x21, x11
	tbz	w11, #0, .Ljs_BB1_31
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x0, #8]
	b.ne	.Ljs_BB1_28
	b	.Ljs_BB1_73
.Ljs_BB1_31:
	cmp	x9, x8
	b.hs	.Ljs_BB1_73
	ldrb	w8, [x10, x9]
	cmp	w8, #34
	b.ne	.Ljs_BB1_73
	mov	w23, w1
	add	x3, x29, #24
	mov	x1, xzr
	mov	x2, xzr
	mov	w4, wzr
	bl	.Ljs_string
	cbnz	w0, .Ljs_BB1_75
	ldp	x8, x9, [x22, #8]
	mov	x0, x22
	cmp	x8, x9
	b.hs	.Ljs_BB1_39
	ldr	x10, [x0]
	mov	w1, w23
.Ljs_BB1_36:
	ldrb	w11, [x10, x8]
	cmp	w11, #32
	b.hi	.Ljs_BB1_40
	lsr	x11, x21, x11
	tbz	w11, #0, .Ljs_BB1_40
	add	x8, x8, #1
	cmp	x9, x8
	str	x8, [x0, #8]
	b.ne	.Ljs_BB1_36
	b	.Ljs_BB1_73
.Ljs_BB1_39:
	mov	w1, w23
.Ljs_BB1_40:
	cmp	x8, x9
	b.hs	.Ljs_BB1_73
	ldr	x9, [x0]
	ldrb	w9, [x9, x8]
	cmp	w9, #58
	b.ne	.Ljs_BB1_73
	add	x8, x8, #1
	str	x8, [x0, #8]
.Ljs_BB1_43:
	mov	w23, w1
	add	w1, w1, #1
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB1_75
	ldp	x9, x8, [x22, #8]
	mov	x0, x22
	cmp	x9, x8
	b.hs	.Ljs_BB1_49
	ldr	x10, [x0]
	mov	w1, w23
.Ljs_BB1_46:
	ldrb	w11, [x10, x9]
	cmp	w11, #32
	b.hi	.Ljs_BB1_50
	lsr	x11, x21, x11
	tbz	w11, #0, .Ljs_BB1_50
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x0, #8]
	b.ne	.Ljs_BB1_46
	b	.Ljs_BB1_72
.Ljs_BB1_49:
	mov	w1, w23
.Ljs_BB1_50:
	cmp	x9, x8
	b.hs	.Ljs_BB1_71
	ldr	x10, [x0]
	ldrb	w11, [x10, x9]
	add	x9, x9, #1
	str	x9, [x0, #8]
	cmp	w20, w11
	b.eq	.Ljs_BB1_77
	cmp	w11, #44
	b.eq	.Ljs_BB1_26
	b	.Ljs_BB1_73
.Ljs_BB1_53:
	cmp	w19, #102
	b.eq	.Ljs_BB1_65
	cmp	w19, #110
	b.eq	.Ljs_BB1_60
	cmp	w19, #116
	b.ne	.Ljs_BB1_73
	cmp	x12, #3
	b.ls	.Ljs_BB1_73
	ldrb	w8, [x11, #1]
	cmp	w8, #114
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #2]
	cmp	w8, #117
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #3]
	cmp	w8, #101
	b.eq	.Ljs_BB1_64
	b	.Ljs_BB1_73
.Ljs_BB1_60:
	cmp	x12, #3
	b.ls	.Ljs_BB1_73
	ldrb	w8, [x11, #1]
	cmp	w8, #117
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #2]
	cmp	w8, #108
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #3]
	cmp	w8, #108
	b.ne	.Ljs_BB1_73
.Ljs_BB1_64:
	add	x9, x9, #4
	b	.Ljs_BB1_24
.Ljs_BB1_65:
	cmp	x12, #4
	b.ls	.Ljs_BB1_73
	ldrb	w8, [x11, #1]
	cmp	w8, #97
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #2]
	cmp	w8, #108
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #3]
	cmp	w8, #115
	b.ne	.Ljs_BB1_73
	ldrb	w8, [x11, #4]
	cmp	w8, #101
	b.ne	.Ljs_BB1_73
	add	x9, x9, #5
	b	.Ljs_BB1_24
.Ljs_BB1_71:
	mov	x8, x9
.Ljs_BB1_72:
	add	x8, x8, #1
	str	x8, [x0, #8]
.Ljs_BB1_73:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB1_75
	mov	w8, #22
	str	x8, [x0, #48]
.Ljs_BB1_75:
	mov	w0, #1
.Ljs_BB1_76:
	ldp	x20, x19, [sp, #64]
	ldr	x23, [sp, #32]
	ldp	x22, x21, [sp, #48]
	ldp	x29, x30, [sp, #16]
	add	sp, sp, #80
	ret
.Ljs_BB1_77:
	mov	w0, wzr
	b	.Ljs_BB1_76
.Ljs_func_end1:
.Ljs_init:
	stp	x29, x30, [sp, #-80]!
	stp	x22, x21, [sp, #48]
	mov	x21, x1
	mov	x29, sp
	ldp	w8, w22, [x0]
	stp	x20, x19, [sp, #64]
	mov	w19, w2
	mov	x20, x0
	str	x25, [sp, #16]
	stp	x24, x23, [sp, #32]
	cbz	w8, .Ljs_BB2_8
	cmp	w8, #4
	b.hs	.Ljs_BB2_3
	mov	x9, xzr
	b	.Ljs_BB2_6
.Ljs_BB2_3:
	and	x9, x8, #0xfffffffc
	add	x10, x21, #3
	and	x11, x8, #0xfffffffc
.Ljs_BB2_4:
	subs	x11, x11, #4
	stur	wzr, [x10, #-3]
	add	x10, x10, #4
	b.ne	.Ljs_BB2_4
	cmp	x9, x8
	b.eq	.Ljs_BB2_8
.Ljs_BB2_6:
	add	x10, x21, x9
	sub	x8, x8, x9
.Ljs_BB2_7:
	subs	x8, x8, #1
	strb	wzr, [x10], #1
	b.ne	.Ljs_BB2_7
.Ljs_BB2_8:
	cmp	w22, #0
	mov	w8, #299
	ccmp	w19, w8, #0, ne
	b.gt	.Ljs_BB2_15
	mov	x23, xzr
	add	x24, x20, #24
	mov	x25, #-1
	b	.Ljs_BB2_12
.Ljs_BB2_10:
	str	x25, [x1, #8]
.Ljs_BB2_11:
	add	x23, x23, #1
	add	x24, x24, #16
	cmp	x23, x22
	b.hs	.Ljs_BB2_15
.Ljs_BB2_12:
	ldp	w8, w9, [x24, #-8]
	and	w10, w8, #0xfffe0000
	add	x1, x21, x9
	cmp	w10, #128, lsl #12
	b.eq	.Ljs_BB2_10
	and	w8, w8, #0xffff0000
	cmp	w8, #160, lsl #12
	b.ne	.Ljs_BB2_11
	ldrsw	x8, [x24]
	add	w2, w19, #1
	add	x0, x20, x8
	bl	.Ljs_init
	b	.Ljs_BB2_11
.Ljs_BB2_15:
	ldp	x20, x19, [sp, #64]
	ldr	x25, [sp, #16]
	ldp	x22, x21, [sp, #48]
	ldp	x24, x23, [sp, #32]
	ldp	x29, x30, [sp], #80
	ret
.Ljs_func_end2:
.Ljs_object:
	sub	sp, sp, #160
	stp	x20, x19, [sp, #144]
	mov	x19, x0
	cmp	w1, #127
	stp	x29, x30, [sp, #64]
	add	x29, sp, #64
	stp	x28, x27, [sp, #80]
	stp	x26, x25, [sp, #96]
	stp	x24, x23, [sp, #112]
	stp	x22, x21, [sp, #128]
	str	xzr, [x4]
	b.lt	.Ljs_BB3_3
.Ljs_BB3_1:
	ldr	x8, [x19, #48]
	cbz	x8, .Ljs_BB3_9
.Ljs_BB3_2:
	mov	w0, #1
	b	.Ljs_BB3_10
.Ljs_BB3_3:
	ldp	x9, x8, [x19, #8]
	mov	w22, w5
	mov	x20, x3
	mov	w23, w1
	mov	x21, x2
	add	x9, x9, #1
	cmp	x9, x8
	str	x9, [x19, #8]
	b.hs	.Ljs_BB3_11
	ldr	x10, [x19]
	mov	x11, #9728
	movk	x11, #1, lsl #32
.Ljs_BB3_5:
	ldrb	w12, [x10, x9]
	cmp	w12, #32
	b.hi	.Ljs_BB3_11
	lsr	x12, x11, x12
	tbz	w12, #0, .Ljs_BB3_11
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x19, #8]
	b.ne	.Ljs_BB3_5
	mov	x9, x8
	b	.Ljs_BB3_16
.Ljs_BB3_9:
	mov	w8, #22
	mov	w0, #1
	str	x8, [x19, #48]
.Ljs_BB3_10:
	ldp	x20, x19, [sp, #144]
	ldp	x22, x21, [sp, #128]
	ldp	x24, x23, [sp, #112]
	ldp	x26, x25, [sp, #96]
	ldp	x28, x27, [sp, #80]
	ldp	x29, x30, [sp, #64]
	add	sp, sp, #160
	ret
.Ljs_BB3_11:
	cmp	x9, x8
	b.hs	.Ljs_BB3_16
	ldr	x10, [x19]
	ldrb	w10, [x10, x9]
	cmp	w10, #125
	b.ne	.Ljs_BB3_16
	add	x8, x9, #1
	str	x8, [x19, #8]
.Ljs_BB3_14:
	ldr	w8, [x21, #8]
	cmn	w8, #1
	b.eq	.Ljs_BB3_113
	mov	w0, wzr
	ldr	x9, [x4]
	str	x9, [x20, x8]
	b	.Ljs_BB3_10
.Ljs_BB3_16:
	mov	x28, #9728
	add	x24, x21, #12
	mov	w27, w22
	movk	x28, #1, lsl #32
.Ljs_BB3_17:
	cmp	x9, x8
	b.hs	.Ljs_BB3_22
	ldr	x10, [x19]
.Ljs_BB3_19:
	ldrb	w11, [x10, x9]
	cmp	w11, #32
	b.hi	.Ljs_BB3_22
	lsr	x11, x28, x11
	tbz	w11, #0, .Ljs_BB3_22
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x19, #8]
	b.ne	.Ljs_BB3_19
	b	.Ljs_BB3_1
.Ljs_BB3_22:
	cmp	x9, x8
	b.hs	.Ljs_BB3_1
	ldr	x8, [x19]
	ldrb	w8, [x8, x9]
	cmp	w8, #34
	b.ne	.Ljs_BB3_1
	mov	x26, x4
	add	x1, x19, #56
	sub	x3, x29, #24
	mov	x0, x19
	mov	w2, #256
	mov	w4, #1
	bl	.Ljs_string
	cbnz	w0, .Ljs_BB3_2
	ldp	x8, x25, [x19, #8]
	cmp	x8, x25
	b.hs	.Ljs_BB3_30
	ldr	x9, [x19]
.Ljs_BB3_27:
	ldrb	w10, [x9, x8]
	cmp	w10, #32
	b.hi	.Ljs_BB3_30
	lsr	x10, x28, x10
	tbz	w10, #0, .Ljs_BB3_30
	add	x8, x8, #1
	cmp	x25, x8
	str	x8, [x19, #8]
	b.ne	.Ljs_BB3_27
	b	.Ljs_BB3_1
.Ljs_BB3_30:
	cmp	x8, x25
	b.hs	.Ljs_BB3_1
	ldr	x9, [x19]
	ldrb	w10, [x9, x8]
	cmp	w10, #58
	b.ne	.Ljs_BB3_1
	add	x10, x8, #1
	str	x27, [sp, #32]
	str	x10, [x19, #8]
	ldr	w11, [x21, #4]
	cmp	w22, w11
	b.hs	.Ljs_BB3_46
	ldur	x12, [x29, #-24]
	ldr	x27, [sp, #32]
	b	.Ljs_BB3_36
.Ljs_BB3_34:
	cbz	w13, .Ljs_BB3_41
.Ljs_BB3_35:
	add	x27, x27, #1
	add	x24, x21, #12
	cmp	x27, x11
	b.eq	.Ljs_BB3_46
.Ljs_BB3_36:
	add	x8, x24, x27, lsl #4
	mov	w15, #720896
	ldr	w24, [x8, #4]
	and	x13, x24, #0xffff
	and	w14, w24, #0xffff0000
	cmp	x12, x13
	ccmp	w14, w15, #4, eq
	b.eq	.Ljs_BB3_35
	cbz	w13, .Ljs_BB3_41
	ldr	w14, [x8]
	add	x15, x19, #56
	mov	x16, x12
	add	x14, x21, x14
.Ljs_BB3_39:
	ldrb	w17, [x14], #1
	ldrb	w0, [x15], #1
	cmp	w17, w0
	b.ne	.Ljs_BB3_34
	subs	x16, x16, #1
	sub	w13, w13, #1
	b.ne	.Ljs_BB3_39
.Ljs_BB3_41:
	ldr	w12, [x8, #8]
	cmp	x10, x25
	b.hs	.Ljs_BB3_47
.Ljs_BB3_42:
	ldrb	w11, [x9, x10]
	cmp	w11, #32
	b.hi	.Ljs_BB3_47
	lsr	x11, x28, x11
	tbz	w11, #0, .Ljs_BB3_47
	add	x10, x10, #1
	cmp	x25, x10
	str	x10, [x19, #8]
	b.ne	.Ljs_BB3_42
	mov	w11, #-1
	b	.Ljs_BB3_51
.Ljs_BB3_46:
	add	w1, w23, #1
	mov	x0, x19
	bl	.Ljs_skip
	mov	x4, x26
	cbz	w0, .Ljs_BB3_85
	b	.Ljs_BB3_2
.Ljs_BB3_47:
	cmp	x10, x25
	b.hs	.Ljs_BB3_49
	ldrb	w11, [x9, x10]
	b	.Ljs_BB3_50
.Ljs_BB3_49:
	mov	w11, #-1
.Ljs_BB3_50:
	mov	x25, x10
.Ljs_BB3_51:
	lsr	w9, w24, #19
	add	x1, x20, x12
	cbnz	w9, .Ljs_BB3_54
	lsr	x10, x24, #17
	lsr	w13, w24, #17
	mov	w8, #1
	mov	w9, #8
	lsl	w8, w8, w10
	cmp	w13, #2
	csel	w25, w9, w8, hi
	add	x8, x20, x12
	cmp	w25, #3
	mov	x9, x25
	b.hi	.Ljs_BB3_57
.Ljs_BB3_53:
	subs	x9, x9, #1
	strb	wzr, [x8], #1
	b.ne	.Ljs_BB3_53
	b	.Ljs_BB3_59
.Ljs_BB3_54:
	lsr	w24, w24, #16
	str	x1, [sp, #24]
	cmp	w24, #10
	b.ne	.Ljs_BB3_68
	ldrsw	x24, [x8, #12]
	mov	w2, wzr
	mov	w25, w11
	add	x0, x21, x24
	bl	.Ljs_init
	cmp	w25, #123
	b.ne	.Ljs_BB3_62
	ldr	x3, [sp, #24]
	add	w1, w23, #1
	add	x2, x21, x24
	sub	x4, x29, #8
	mov	x0, x19
	mov	w5, wzr
	bl	.Ljs_object
	eor	w8, w0, #0x1
	b	.Ljs_BB3_63
.Ljs_BB3_57:
	add	x9, x20, #1
	and	x8, x25, #0xc
	add	x9, x9, x12
.Ljs_BB3_58:
	subs	x8, x8, #4
	stur	wzr, [x9, #-1]
	add	x9, x9, #4
	b.ne	.Ljs_BB3_58
.Ljs_BB3_59:
	sub	w8, w11, #48
	cmp	w8, #10
	mov	w8, #45
	ccmp	w11, w8, #4, hs
	b.ne	.Ljs_BB3_62
	add	x8, x20, x12
	sub	x1, x29, #8
	sub	x2, x29, #12
	sub	x3, x29, #16
	mov	x0, x19
	stp	x10, x13, [sp]
	stp	x12, x8, [sp, #16]
	bl	.Ljs_number
	cbz	w0, .Ljs_BB3_93
	mov	w8, wzr
	mov	w0, #1
	b	.Ljs_BB3_63
.Ljs_BB3_62:
	add	w1, w23, #1
	mov	x0, x19
	bl	.Ljs_skip
	mov	w8, wzr
.Ljs_BB3_63:
	mov	x4, x26
.Ljs_BB3_64:
	add	x24, x21, #12
.Ljs_BB3_65:
	cbnz	w0, .Ljs_BB3_2
	cbz	w8, .Ljs_BB3_83
.Ljs_BB3_67:
	mov	w8, #1
	ldr	x9, [x4]
	lsl	x8, x8, x27
	orr	x8, x9, x8
	b	.Ljs_BB3_84
.Ljs_BB3_68:
	cmp	w24, #9
	mov	x8, #-1
	stp	xzr, x8, [x1]
	b.ne	.Ljs_BB3_70
	strb	wzr, [x1, #16]
.Ljs_BB3_70:
	cmp	w11, #34
	b.ne	.Ljs_BB3_75
	ldp	x9, x8, [x19, #32]
	sub	x3, x29, #8
	ldr	x10, [x19, #24]
	mov	x0, x19
	mov	w4, wzr
	sub	x2, x9, x8
	add	x1, x10, x8
	bl	.Ljs_string
	cbnz	w0, .Ljs_BB3_2
	ldr	x8, [x19, #40]
	ldur	x9, [x29, #-8]
	cmp	w24, #9
	ldr	x10, [sp, #24]
	mov	x4, x26
	add	x24, x21, #12
	stp	x8, x9, [x10]
	ldr	x8, [x19, #40]
	add	x8, x8, x9
	str	x8, [x19, #40]
	b.ne	.Ljs_BB3_67
	mov	w8, #1
.Ljs_BB3_74:
	strb	w8, [x10, #16]
	b	.Ljs_BB3_67
.Ljs_BB3_75:
	add	w1, w23, #1
	mov	x0, x19
	str	w11, [sp, #16]
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB3_2
	ldr	x3, [sp, #24]
	cmp	w24, #9
	mov	x4, x26
	add	x24, x21, #12
	b.ne	.Ljs_BB3_83
	ldr	w8, [sp, #16]
	cmp	w8, #110
	b.eq	.Ljs_BB3_67
	ldr	x2, [x19, #8]
	mov	x0, x19
	mov	x1, x25
	mov	x25, x3
	bl	.Ljs_append
	cbnz	w0, .Ljs_BB3_2
	ldr	w8, [sp, #16]
	cmp	w8, #115
	b.gt	.Ljs_BB3_104
	cmp	w8, #91
	mov	x4, x26
	mov	x10, x25
	b.eq	.Ljs_BB3_111
	cmp	w8, #102
	b.ne	.Ljs_BB3_110
	mov	w8, #4
	b	.Ljs_BB3_74
.Ljs_BB3_83:
	mov	w8, #1
	ldr	x9, [x4]
	lsl	x8, x8, x27
	bic	x8, x9, x8
.Ljs_BB3_84:
	str	x8, [x4]
.Ljs_BB3_85:
	ldp	x9, x8, [x19, #8]
	cmp	x9, x8
	b.hs	.Ljs_BB3_90
	ldr	x10, [x19]
	ldr	x27, [sp, #32]
.Ljs_BB3_87:
	ldrb	w11, [x10, x9]
	cmp	w11, #32
	b.hi	.Ljs_BB3_91
	lsr	x11, x28, x11
	tbz	w11, #0, .Ljs_BB3_91
	add	x9, x9, #1
	cmp	x8, x9
	str	x9, [x19, #8]
	b.ne	.Ljs_BB3_87
	b	.Ljs_BB3_116
.Ljs_BB3_90:
	ldr	x27, [sp, #32]
.Ljs_BB3_91:
	cmp	x9, x8
	b.hs	.Ljs_BB3_115
	ldr	x10, [x19]
	ldrb	w10, [x10, x9]
	add	x9, x9, #1
	str	x9, [x19, #8]
	cmp	w10, #44
	b.eq	.Ljs_BB3_17
	b	.Ljs_BB3_114
.Ljs_BB3_93:
	ldr	x12, [sp, #16]
	ldur	w8, [x29, #-16]
	mov	x4, x26
	cbz	w8, .Ljs_BB3_99
	ldur	x8, [x29, #-8]
	ldur	w9, [x29, #-12]
	tbnz	w24, #16, .Ljs_BB3_100
	add	x24, x21, #12
	cbnz	w9, .Ljs_BB3_98
	ldr	x10, [sp, #8]
	cmp	w10, #2
	b.hi	.Ljs_BB3_101
	ldr	x11, [sp]
	mov	w10, #8
	lsl	x10, x10, x11
	lsr	x10, x8, x10
	cbz	x10, .Ljs_BB3_101
.Ljs_BB3_98:
	mov	w8, wzr
	mov	w0, wzr
	b	.Ljs_BB3_65
.Ljs_BB3_99:
	mov	w0, wzr
	b	.Ljs_BB3_64
.Ljs_BB3_100:
	ldr	x11, [sp]
	mov	w10, #8
	add	x24, x21, #12
	lsl	w10, w10, w11
	ldr	x11, [sp, #8]
	cmp	w11, #2
	mov	w11, #64
	csel	w10, w11, w10, hi
	mov	w11, #1
	sub	x10, x10, #1
	lsl	x10, x11, x10
	cmp	x8, x10
	cset	w10, ls
	cset	w11, lo
	cmp	w9, #0
	csel	w10, w11, w10, eq
	tbz	w10, #0, .Ljs_BB3_98
.Ljs_BB3_101:
	cmp	w9, #0
	cneg	x8, x8, ne
	cmp	w25, #3
	b.hi	.Ljs_BB3_107
	ldr	x11, [sp, #24]
	mov	x9, xzr
.Ljs_BB3_103:
	lsr	x10, x8, x9
	subs	x25, x25, #1
	add	x9, x9, #8
	strb	w10, [x11], #1
	b.ne	.Ljs_BB3_103
	b	.Ljs_BB3_109
.Ljs_BB3_104:
	cmp	w8, #116
	mov	x4, x26
	mov	x10, x25
	b.eq	.Ljs_BB3_112
	cmp	w8, #123
	b.ne	.Ljs_BB3_110
	mov	w8, #5
	b	.Ljs_BB3_74
.Ljs_BB3_107:
	add	x10, x20, #1
	and	x9, x25, #0xc
	mov	w11, #24
	add	x10, x10, x12
.Ljs_BB3_108:
	sub	x12, x11, #24
	sub	x13, x11, #16
	sub	x14, x11, #8
	lsr	x12, x8, x12
	lsr	x13, x8, x13
	lsr	x14, x8, x14
	subs	x9, x9, #4
	sturb	w12, [x10, #-1]
	lsr	x12, x8, x11
	add	x11, x11, #32
	strb	w13, [x10]
	strb	w14, [x10, #1]
	strb	w12, [x10, #2]
	add	x10, x10, #4
	b.ne	.Ljs_BB3_108
.Ljs_BB3_109:
	mov	w0, wzr
	mov	w8, #1
	b	.Ljs_BB3_65
.Ljs_BB3_110:
	mov	w8, #2
	b	.Ljs_BB3_74
.Ljs_BB3_111:
	mov	w8, #6
	b	.Ljs_BB3_74
.Ljs_BB3_112:
	mov	w8, #3
	b	.Ljs_BB3_74
.Ljs_BB3_113:
	mov	w0, wzr
	b	.Ljs_BB3_10
.Ljs_BB3_114:
	cmp	w10, #125
	b.ne	.Ljs_BB3_1
	b	.Ljs_BB3_14
.Ljs_BB3_115:
	mov	x8, x9
.Ljs_BB3_116:
	add	x8, x8, #1
	str	x8, [x19, #8]
	b	.Ljs_BB3_1
.Ljs_func_end3:
.Ljs_kn_json_encode:
	ldp	x11, x10, [x0, #48]
	ldr	w15, [x1]
	ldp	x9, x8, [x0, #32]
	ldp	x14, x16, [x0, #16]
	cmp	x10, #0
	orr	x12, x8, x11
	ccmp	x12, #0, #8, ne
	ldp	x13, x12, [x0]
	ccmp	x8, x11, #0, pl
	ccmp	x9, #0, #4, le
	ccmp	x16, #0, #8, ne
	ccmp	x12, #0, #4, pl
	ccmp	x13, #0, #8, ne
	ccmp	x14, #0, #8, pl
	ccmp	x15, #0, #4, pl
	b.eq	.Ljs_BB4_3
	udiv	x16, x16, x15
	cmp	x14, x16
	b.hs	.Ljs_BB4_3
	sub	sp, sp, #64
	madd	x2, x14, x15, x9
	mov	x0, sp
	mov	w3, wzr
	stp	x29, x30, [sp, #48]
	add	x29, sp, #48
	stp	x10, x11, [sp]
	stp	x8, x12, [sp, #16]
	stp	x13, xzr, [sp, #32]
	bl	.Ljs_record
	ldr	x8, [sp, #40]
	ldr	x9, [sp, #16]
	cmp	w0, #0
	ldp	x29, x30, [sp, #48]
	csneg	x0, x9, x8, eq
	add	sp, sp, #64
	ret
.Ljs_BB4_3:
	mov	x0, #-22
	ret
.Ljs_func_end4:
.Ljs_record:
	sub	sp, sp, #112
	ldr	w8, [x1, #8]
	stp	x22, x21, [sp, #80]
	mov	x21, x2
	stp	x20, x19, [sp, #96]
	mov	w20, w3
	mov	x22, x1
	cmn	w8, #1
	mov	x19, x0
	stp	x29, x30, [sp, #16]
	stp	x28, x27, [sp, #32]
	add	x29, sp, #16
	stp	x26, x25, [sp, #48]
	stp	x24, x23, [sp, #64]
	b.eq	.Ljs_BB5_4
	ldr	x24, [x21, x8]
	cmp	w20, #300
	b.le	.Ljs_BB5_5
.Ljs_BB5_2:
	ldr	x8, [x19, #40]
	cbnz	x8, .Ljs_BB5_63
.Ljs_BB5_3:
	mov	w8, #22
	b	.Ljs_BB5_62
.Ljs_BB5_4:
	mov	x24, #-1
	cmp	w20, #300
	b.gt	.Ljs_BB5_2
.Ljs_BB5_5:
	ldp	x9, x8, [x19, #8]
	cmp	x9, x8
	b.eq	.Ljs_BB5_61
	ldr	x9, [x19]
	ldr	w26, [x22, #4]
	mov	w10, #123
	strb	w10, [x9, x8]
	ldr	x8, [x19, #16]
	add	x8, x8, #1
	str	x8, [x19, #16]
	cbz	w26, .Ljs_BB5_60
	mov	x27, xzr
	add	x0, x22, #12
	mov	w1, #34
	mov	w10, #1
	b	.Ljs_BB5_11
.Ljs_BB5_8:
	ldrsw	x8, [x9, #12]
	add	w3, w20, #1
	mov	x0, x19
	mov	x2, x23
	add	x1, x22, x8
	bl	.Ljs_record
	cbnz	w0, .Ljs_BB5_63
.Ljs_BB5_9:
	mov	w10, wzr
	add	x0, x22, #12
	mov	w1, #34
.Ljs_BB5_10:
	add	x27, x27, #1
	cmp	x27, x26
	b.eq	.Ljs_BB5_59
.Ljs_BB5_11:
	add	x9, x0, x27, lsl #4
	ldr	w8, [x9, #4]
	lsr	w28, w8, #16
	cmp	w28, #11
	b.eq	.Ljs_BB5_10
	lsr	x11, x24, x27
	tbz	w11, #0, .Ljs_BB5_10
	ldr	x11, [x19, #16]
	cbnz	w10, .Ljs_BB5_16
	ldr	x10, [x19, #8]
	cmp	x10, x11
	b.eq	.Ljs_BB5_61
	ldr	x10, [x19]
	mov	w12, #44
	strb	w12, [x10, x11]
	ldr	x10, [x19, #16]
	add	x11, x10, #1
	str	x11, [x19, #16]
.Ljs_BB5_16:
	ldr	x10, [x19, #8]
	cmp	x10, x11
	b.eq	.Ljs_BB5_61
	ldr	x10, [x19]
	strb	w1, [x10, x11]
	ldp	x11, x10, [x19, #8]
	add	x12, x10, #1
	str	x12, [x19, #16]
	sub	x13, x11, x12
	ldrh	w10, [x9, #4]
	cmp	x13, x10
	b.lo	.Ljs_BB5_61
	cbz	w10, .Ljs_BB5_22
	ldr	w12, [x9]
	mov	x11, xzr
	add	x12, x22, x12
.Ljs_BB5_20:
	ldr	x13, [x19]
	ldr	x14, [x19, #16]
	ldrb	w15, [x12, x11]
	add	x13, x13, x14
	strb	w15, [x13, x11]
	add	x11, x11, #1
	cmp	x10, x11
	b.ne	.Ljs_BB5_20
	ldp	x11, x12, [x19, #8]
.Ljs_BB5_22:
	add	x10, x12, x10
	sub	x11, x11, x10
	str	x10, [x19, #16]
	cmp	x11, #2
	b.lo	.Ljs_BB5_61
	ldr	x11, [x19]
	cmp	w8, #128, lsl #12
	strb	w1, [x11, x10]
	ldr	x10, [x19]
	ldr	x11, [x19, #16]
	add	x10, x10, x11
	mov	w11, #58
	strb	w11, [x10, #1]
	ldr	x10, [x19, #16]
	add	x25, x10, #2
	str	x25, [x19, #16]
	ldr	w13, [x9, #8]
	add	x23, x21, x13
	b.hs	.Ljs_BB5_30
	lsr	w9, w8, #17
	mov	w10, #1
	lsl	w10, w10, w9
	cmp	w9, #2
	mov	w9, #8
	csel	w9, w9, w10, hi
	cmp	w9, #1
	b.hi	.Ljs_BB5_33
	mov	x11, xzr
	mov	x10, xzr
	mov	x12, x9
.Ljs_BB5_26:
	ldrb	w13, [x23], #1
	subs	x12, x12, #1
	lsl	x13, x13, x11
	add	x11, x11, #8
	orr	x10, x13, x10
	b.ne	.Ljs_BB5_26
	tbz	w8, #16, .Ljs_BB5_29
.Ljs_BB5_28:
	lsl	w11, w9, #3
	mov	x13, #-1
	sub	w12, w11, #1
	lsl	x11, x13, x11
	lsr	x12, x10, x12
	orr	x11, x10, x11
	tst	w12, #0x1
	csel	x11, x10, x11, eq
	cmp	w9, #8
	csel	x10, x11, x10, lo
.Ljs_BB5_29:
	cmp	x10, #0
	mov	x0, x19
	cset	w9, mi
	ands	w2, w9, w8, lsr #16
	cneg	x1, x10, ne
	bl	.Ljs_decimal
	cbz	w0, .Ljs_BB5_9
	b	.Ljs_BB5_63
.Ljs_BB5_30:
	cmp	w28, #10
	b.eq	.Ljs_BB5_8
	cmp	w28, #9
	str	x24, [sp, #8]
	b.ne	.Ljs_BB5_36
	ldrb	w24, [x23, #16]
	b	.Ljs_BB5_37
.Ljs_BB5_33:
	add	x14, x21, #1
	mov	x10, xzr
	mov	x11, xzr
	and	x12, x9, #0xe
	add	x13, x14, x13
	mov	w14, #8
.Ljs_BB5_34:
	ldurb	w15, [x13, #-1]
	ldrb	w16, [x13], #2
	sub	x17, x14, #8
	subs	x12, x12, #2
	lsl	x15, x15, x17
	lsl	x16, x16, x14
	add	x14, x14, #16
	orr	x10, x15, x10
	orr	x11, x16, x11
	b.ne	.Ljs_BB5_34
	orr	x10, x11, x10
	tbnz	w8, #16, .Ljs_BB5_28
	b	.Ljs_BB5_29
.Ljs_BB5_36:
	mov	w24, #1
.Ljs_BB5_37:
	add	x0, x23, #8
	bl	.Ljs_get64
	tst	w24, #0xff
	ccmp	w28, #9, #0, eq
	cset	w8, eq
	cmn	x0, #1
	b.eq	.Ljs_BB5_43
	cbnz	w8, .Ljs_BB5_43
	sub	w8, w24, #3
	and	w8, w8, #0xff
	cmp	w8, #1
	b.hi	.Ljs_BB5_47
	ldr	x8, [x19, #8]
	cmp	w24, #3
	add	x0, x22, #12
	mov	w1, #34
	sub	x8, x8, x25
	b.ne	.Ljs_BB5_57
	ldr	x24, [sp, #8]
	cmp	x8, #4
	b.lo	.Ljs_BB5_61
	ldr	x10, [x19]
	mov	w13, #116
	mov	w9, #101
	mov	w8, #117
	mov	w11, #114
	mov	w12, #1
	strb	w13, [x10, x25]
	mov	w13, #2
	mov	w14, #3
	b	.Ljs_BB5_45
.Ljs_BB5_43:
	ldr	x8, [x19, #8]
	add	x0, x22, #12
	mov	w1, #34
	sub	x8, x8, x25
	cmp	x8, #4
	b.lo	.Ljs_BB5_61
	ldr	x9, [x19]
	ldr	x24, [sp, #8]
	mov	w8, #108
	mov	w11, #117
	mov	w12, #1
	mov	w13, #2
	mov	w10, #110
	strb	w10, [x9, x25]
	mov	w14, #3
	mov	w9, #108
.Ljs_BB5_45:
	mov	w15, #4
.Ljs_BB5_46:
	ldr	x16, [x19]
	ldr	x17, [x19, #16]
	mov	w10, wzr
	add	x16, x16, x17
	strb	w11, [x16, x12]
	ldr	x11, [x19]
	ldr	x12, [x19, #16]
	add	x11, x11, x12
	strb	w8, [x11, x13]
	ldr	x8, [x19]
	ldr	x11, [x19, #16]
	add	x8, x8, x11
	strb	w9, [x8, x14]
	ldr	x8, [x19, #16]
	add	x8, x8, x15
	str	x8, [x19, #16]
	b	.Ljs_BB5_10
.Ljs_BB5_47:
	ldr	x8, [x23]
	tbnz	x8, #63, .Ljs_BB5_3
	ldr	x2, [x23, #8]
	tbnz	x2, #63, .Ljs_BB5_3
	ldr	x9, [x19, #32]
	subs	x9, x9, x8
	b.lo	.Ljs_BB5_3
	cmp	x2, x9
	b.hi	.Ljs_BB5_3
	sub	w9, w24, #5
	cmp	w9, #2
	b.lo	.Ljs_BB5_55
	cmp	w24, #2
	b.eq	.Ljs_BB5_55
	cmp	w24, #1
	b.ne	.Ljs_BB5_3
	ldr	x9, [x19, #24]
	mov	x0, x19
	add	x1, x9, x8
	bl	.Ljs_quote
	cbz	w0, .Ljs_BB5_56
	b	.Ljs_BB5_63
.Ljs_BB5_55:
	ldr	x9, [x19, #24]
	mov	x0, x19
	mov	w3, w24
	add	x1, x9, x8
	bl	.Ljs_verbatim
	cbnz	w0, .Ljs_BB5_63
.Ljs_BB5_56:
	ldr	x24, [sp, #8]
	b	.Ljs_BB5_9
.Ljs_BB5_57:
	ldr	x24, [sp, #8]
	cmp	x8, #5
	b.lo	.Ljs_BB5_61
	ldr	x8, [x19]
	mov	w9, #102
	mov	w13, #97
	mov	w12, #2
	mov	w14, #4
	mov	w15, #5
	strb	w9, [x8, x25]
	mov	w9, #101
	mov	w8, #115
	ldr	x10, [x19]
	ldr	x11, [x19, #16]
	add	x10, x10, x11
	mov	w11, #108
	strb	w13, [x10, #1]
	mov	w13, #3
	b	.Ljs_BB5_46
.Ljs_BB5_59:
	ldr	x8, [x19, #16]
.Ljs_BB5_60:
	ldr	x9, [x19, #8]
	cmp	x9, x8
	b.ne	.Ljs_BB5_65
.Ljs_BB5_61:
	mov	w8, #28
.Ljs_BB5_62:
	str	x8, [x19, #40]
.Ljs_BB5_63:
	mov	w0, #1
.Ljs_BB5_64:
	ldp	x20, x19, [sp, #96]
	ldp	x22, x21, [sp, #80]
	ldp	x24, x23, [sp, #64]
	ldp	x26, x25, [sp, #48]
	ldp	x28, x27, [sp, #32]
	ldp	x29, x30, [sp, #16]
	add	sp, sp, #112
	ret
.Ljs_BB5_65:
	ldr	x9, [x19]
	mov	w10, #125
	mov	w0, wzr
	strb	w10, [x9, x8]
	ldr	x8, [x19, #16]
	add	x8, x8, #1
	str	x8, [x19, #16]
	b	.Ljs_BB5_64
.Ljs_func_end5:
.Ljs_string:
	sub	sp, sp, #112
	ldp	x8, x9, [x0, #8]
	stp	x29, x30, [sp, #16]
	stp	x28, x27, [sp, #32]
	add	x29, sp, #16
	stp	x26, x25, [sp, #48]
	add	x8, x8, #1
	stp	x24, x23, [sp, #64]
	cmp	x8, x9
	stp	x22, x21, [sp, #80]
	stp	x20, x19, [sp, #96]
	str	x8, [x0, #8]
	b.hs	.Ljs_BB6_73
	mov	x16, #8193
	mov	x19, xzr
	mov	x20, xzr
	sub	x21, x29, #4
	add	x14, x1, #1
	mov	w15, #8
	movk	x16, #1024, lsl #48
	mov	w17, #12
	mov	w5, #10
	mov	w6, #13
	mov	w7, #9
	mov	w22, #128
	mov	w23, #160
	mov	w24, #191
	mov	w25, #159
	mov	w27, #144
	mov	w28, #143
	b	.Ljs_BB6_4
.Ljs_BB6_2:
	cmp	x20, #0
	csel	x8, x9, xzr, eq
	add	x19, x19, x8
.Ljs_BB6_3:
	ldp	x8, x9, [x0, #8]
	cmp	x8, x9
	b.hs	.Ljs_BB6_73
.Ljs_BB6_4:
	ldr	x10, [x0]
	add	x10, x10, x8
	ldrb	w12, [x10]
	cmp	w12, #34
	b.eq	.Ljs_BB6_78
	cmp	w12, #31
	b.ls	.Ljs_BB6_73
	cmp	w12, #92
	b.ne	.Ljs_BB6_18
	sub	x9, x9, x8
	cmp	x9, #1
	b.ls	.Ljs_BB6_73
	ldrb	w9, [x10, #1]
	add	x8, x8, #2
	str	x8, [x0, #8]
	cmp	w9, #101
	b.le	.Ljs_BB6_20
	cmp	w9, #113
	b.le	.Ljs_BB6_26
	cmp	w9, #114
	b.eq	.Ljs_BB6_37
	cmp	w9, #116
	b.eq	.Ljs_BB6_36
	cmp	w9, #117
	b.ne	.Ljs_BB6_73
	mov	x28, x1
	add	x1, sp, #8
	mov	x24, x14
	mov	x25, x2
	mov	w23, w4
	mov	x22, x3
	mov	x27, x0
	bl	.Ljs_hex4
	cbnz	w0, .Ljs_BB6_76
	ldr	w26, [sp, #8]
	mov	w9, #55296
	and	w8, w26, #0xfffffc00
	cmp	w8, w9
	b.eq	.Ljs_BB6_62
	mov	w9, #56320
	mov	x0, x27
	cmp	w8, w9
	b.eq	.Ljs_BB6_83
	mov	x3, x22
	mov	w4, w23
	mov	x2, x25
	mov	x1, x28
	cmp	w26, #127
	b.hi	.Ljs_BB6_69
	mov	x16, #8193
	sturb	w26, [x29, #-4]
	mov	w9, #1
	mov	x14, x24
	mov	w15, #8
	movk	x16, #1024, lsl #48
	mov	w17, #12
	mov	w5, #10
	mov	w6, #13
	mov	w7, #9
	mov	w22, #128
	mov	w23, #160
	mov	w24, #191
	mov	w25, #159
	mov	w27, #144
	mov	w28, #143
	b	.Ljs_BB6_40
.Ljs_BB6_18:
	tbnz	w12, #7, .Ljs_BB6_23
	add	x8, x8, #1
	sturb	w12, [x29, #-4]
	str	x8, [x0, #8]
	b	.Ljs_BB6_39
.Ljs_BB6_20:
	sub	w8, w9, #34
	cmp	w8, #58
	b.hi	.Ljs_BB6_34
	lsr	x8, x16, x8
	tbz	w8, #0, .Ljs_BB6_34
	sturb	w9, [x29, #-4]
	b	.Ljs_BB6_39
.Ljs_BB6_23:
	sub	w11, w12, #194
	sub	x9, x9, x8
	cmp	w11, #29
	b.hi	.Ljs_BB6_29
	cmp	x9, #1
	b.ls	.Ljs_BB6_79
	mov	w12, wzr
	mov	w13, #1
	mov	w9, #2
	b	.Ljs_BB6_57
.Ljs_BB6_26:
	cmp	w9, #102
	b.eq	.Ljs_BB6_38
	cmp	w9, #110
	b.ne	.Ljs_BB6_73
	sturb	w5, [x29, #-4]
	b	.Ljs_BB6_39
.Ljs_BB6_29:
	and	w13, w12, #0xf0
	cmp	w13, #224
	b.ne	.Ljs_BB6_51
	cmp	x9, #3
	b.lo	.Ljs_BB6_79
	cmp	w12, #224
	ldrb	w9, [x10, #1]
	csel	w13, w23, w22, eq
	cmp	w12, #237
	csel	w12, w25, w24, eq
	cmp	w13, w9
	b.hi	.Ljs_BB6_79
	cmp	w12, w9
	b.lo	.Ljs_BB6_79
	mov	w12, #1
	mov	w13, #2
	mov	w9, #3
	b	.Ljs_BB6_57
.Ljs_BB6_34:
	cmp	w9, #98
	b.ne	.Ljs_BB6_73
	sturb	w15, [x29, #-4]
	b	.Ljs_BB6_39
.Ljs_BB6_36:
	sturb	w7, [x29, #-4]
	b	.Ljs_BB6_39
.Ljs_BB6_37:
	sturb	w6, [x29, #-4]
	b	.Ljs_BB6_39
.Ljs_BB6_38:
	sturb	w17, [x29, #-4]
.Ljs_BB6_39:
	mov	w9, #1
.Ljs_BB6_40:
	cbz	x1, .Ljs_BB6_2
	sub	x8, x2, x19
	cmp	x8, x9
	b.hs	.Ljs_BB6_44
	cbz	w4, .Ljs_BB6_81
	mov	w20, #1
	b	.Ljs_BB6_3
.Ljs_BB6_44:
	cmp	x9, #4
	b.hs	.Ljs_BB6_46
	mov	x8, xzr
	b	.Ljs_BB6_49
.Ljs_BB6_46:
	and	x8, x9, #0x4
	add	x10, x14, x19
	orr	x11, x21, #0x1
	and	x12, x9, #0x4
.Ljs_BB6_47:
	ldur	w13, [x11, #-1]
	subs	x12, x12, #4
	add	x11, x11, #4
	stur	w13, [x10, #-1]
	add	x10, x10, #4
	b.ne	.Ljs_BB6_47
	cmp	x8, x9
	b.eq	.Ljs_BB6_2
.Ljs_BB6_49:
	add	x11, x8, x19
	add	x10, x21, x8
	sub	x8, x9, x8
	add	x11, x1, x11
.Ljs_BB6_50:
	ldrb	w12, [x10], #1
	subs	x8, x8, #1
	strb	w12, [x11], #1
	b.ne	.Ljs_BB6_50
	b	.Ljs_BB6_2
.Ljs_BB6_51:
	cmp	x9, #4
	b.lo	.Ljs_BB6_79
	sub	w9, w12, #245
	cmn	w9, #5
	b.lo	.Ljs_BB6_79
	cmp	w12, #240
	ldrb	w9, [x10, #1]
	csel	w13, w27, w22, eq
	cmp	w12, #244
	csel	w12, w28, w24, eq
	cmp	w13, w9
	b.hi	.Ljs_BB6_79
	cmp	w12, w9
	b.lo	.Ljs_BB6_79
	ldrsb	w9, [x10, #2]
	cmn	w9, #65
	b.gt	.Ljs_BB6_79
	mov	w12, wzr
	mov	w13, #3
	mov	w9, #4
.Ljs_BB6_57:
	ldrsb	w13, [x10, x13]
	cmn	w13, #65
	b.gt	.Ljs_BB6_79
	ldrh	w13, [x10]
	cmp	w11, #30
	sturh	w13, [x29, #-4]
	b.lo	.Ljs_BB6_61
	ldrb	w11, [x10, #2]
	sturb	w11, [x29, #-2]
	tbnz	w12, #0, .Ljs_BB6_61
	ldrb	w10, [x10, #3]
	sturb	w10, [x29, #-1]
.Ljs_BB6_61:
	add	x8, x8, x9
	str	x8, [x0, #8]
	b	.Ljs_BB6_40
.Ljs_BB6_62:
	ldp	x8, x9, [x27, #8]
	mov	x0, x27
	sub	x9, x9, x8
	cmp	x9, #2
	b.lo	.Ljs_BB6_83
	ldr	x9, [x0]
	add	x9, x9, x8
	ldrb	w10, [x9]
	cmp	w10, #92
	b.ne	.Ljs_BB6_83
	ldrb	w9, [x9, #1]
	cmp	w9, #117
	b.ne	.Ljs_BB6_83
	add	x8, x8, #2
	add	x1, sp, #4
	str	x8, [x0, #8]
	bl	.Ljs_hex4
	cbnz	w0, .Ljs_BB6_76
	ldr	w8, [sp, #4]
	sub	w9, w8, #14, lsl #12
	cmn	w9, #1025
	b.ls	.Ljs_BB6_85
	add	w8, w8, w26, lsl #10
	mov	w9, #9216
	mov	x16, #8193
	movk	w9, #64672, lsl #16
	mov	x0, x27
	mov	x3, x22
	add	w26, w8, w9
	mov	w4, w23
	mov	x2, x25
	mov	x1, x28
	mov	x14, x24
	mov	w15, #8
	movk	x16, #1024, lsl #48
	mov	w17, #12
	mov	w5, #10
	mov	w6, #13
	mov	w7, #9
	mov	w22, #128
	mov	w23, #160
	mov	w24, #191
	mov	w25, #159
	mov	w27, #144
	mov	w28, #143
	str	w26, [sp, #8]
.Ljs_BB6_68:
	lsr	w8, w26, #18
	mov	w9, #128
	mov	w10, #128
	mov	w11, #128
	bfxil	w9, w26, #12, #6
	bfxil	w10, w26, #6, #6
	bfxil	w11, w26, #0, #6
	orr	w8, w8, #0xf0
	sturb	w8, [x29, #-4]
	sturb	w9, [x29, #-3]
	mov	w9, #4
	sturb	w10, [x29, #-2]
	sturb	w11, [x29, #-1]
	b	.Ljs_BB6_40
.Ljs_BB6_69:
	mov	x16, #8193
	cmp	w26, #2047
	mov	x14, x24
	mov	w15, #8
	movk	x16, #1024, lsl #48
	mov	w17, #12
	mov	w5, #10
	mov	w6, #13
	mov	w7, #9
	mov	w22, #128
	mov	w23, #160
	mov	w25, #159
	mov	w27, #144
	mov	w28, #143
	b.hi	.Ljs_BB6_71
	lsr	w8, w26, #6
	mov	w9, #128
	mov	w24, #191
	bfxil	w9, w26, #0, #6
	orr	w8, w8, #0xc0
	sturb	w8, [x29, #-4]
	sturb	w9, [x29, #-3]
	mov	w9, #2
	b	.Ljs_BB6_40
.Ljs_BB6_71:
	lsr	w8, w26, #16
	mov	w24, #191
	cbnz	w8, .Ljs_BB6_68
	lsr	w8, w26, #12
	mov	w9, #128
	mov	w10, #128
	bfxil	w9, w26, #6, #6
	bfxil	w10, w26, #0, #6
	orr	w8, w8, #0xe0
	sturb	w8, [x29, #-4]
	sturb	w9, [x29, #-3]
	mov	w9, #3
	sturb	w10, [x29, #-2]
	b	.Ljs_BB6_40
.Ljs_BB6_73:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB6_76
	mov	w8, #22
.Ljs_BB6_75:
	str	x8, [x0, #48]
.Ljs_BB6_76:
	mov	w0, #1
.Ljs_BB6_77:
	ldp	x20, x19, [sp, #96]
	ldp	x22, x21, [sp, #80]
	ldp	x24, x23, [sp, #64]
	ldp	x26, x25, [sp, #48]
	ldp	x28, x27, [sp, #32]
	ldp	x29, x30, [sp, #16]
	add	sp, sp, #112
	ret
.Ljs_BB6_78:
	add	x8, x8, #1
	cmp	x20, #0
	str	x8, [x0, #8]
	mov	w0, wzr
	csinv	x8, x19, xzr, eq
	str	x8, [x3]
	b	.Ljs_BB6_77
.Ljs_BB6_79:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB6_76
	mov	w8, #84
	b	.Ljs_BB6_75
.Ljs_BB6_81:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB6_76
	mov	w8, #28
	b	.Ljs_BB6_75
.Ljs_BB6_83:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB6_76
.Ljs_BB6_84:
	mov	w8, #22
	mov	w0, #1
	str	x8, [x27, #48]
	b	.Ljs_BB6_77
.Ljs_BB6_85:
	ldr	x8, [x27, #48]
	cbnz	x8, .Ljs_BB6_76
	b	.Ljs_BB6_84
.Ljs_func_end6:
.Ljs_number:
	ldp	x9, x12, [x0, #8]
	mov	w8, #1
	str	wzr, [x2]
	str	w8, [x3]
	cmp	x9, x12
	mov	x11, x9
	b.hs	.Ljs_BB7_3
	ldr	x8, [x0]
	mov	x11, x9
	ldrb	w8, [x8, x9]
	cmp	w8, #45
	b.ne	.Ljs_BB7_3
	mov	w8, #1
	add	x11, x9, #1
	str	w8, [x2]
	str	x11, [x0, #8]
.Ljs_BB7_3:
	cmp	x11, x12
	b.hs	.Ljs_BB7_45
	ldr	x10, [x0]
	ldrb	w8, [x10, x11]
	cmp	w8, #48
	b.ne	.Ljs_BB7_6
	add	x11, x11, #1
	mov	x8, xzr
	mov	w13, #1
	str	x11, [x0, #8]
	cmp	x11, x12
	b.lo	.Ljs_BB7_12
	b	.Ljs_BB7_17
.Ljs_BB7_6:
	sub	w8, w8, #49
	cmp	w8, #8
	b.hi	.Ljs_BB7_45
	mov	x14, #-3689348814741910324
	mov	w13, wzr
	mov	x8, xzr
	movk	x14, #52429
	mov	w15, #10
.Ljs_BB7_8:
	ldrb	w16, [x10, x11]
	sub	w16, w16, #48
	cmp	w16, #9
	b.hi	.Ljs_BB7_11
	mvn	x17, x16
	madd	x16, x8, x15, x16
	add	x11, x11, #1
	str	x11, [x0, #8]
	umulh	x17, x17, x14
	cmp	x8, x17, lsr #3
	csel	x8, x8, x16, hi
	csinc	w13, w13, wzr, ls
	cmp	x12, x11
	b.ne	.Ljs_BB7_8
	mov	x11, x12
.Ljs_BB7_11:
	cmp	w13, #0
	cset	w13, eq
	cmp	x11, x12
	b.hs	.Ljs_BB7_17
.Ljs_BB7_12:
	ldrb	w14, [x10, x11]
	cmp	w14, #46
	b.ne	.Ljs_BB7_17
	add	x11, x11, #1
	str	wzr, [x3]
	cmp	x11, x12
	str	x11, [x0, #8]
	b.hs	.Ljs_BB7_45
	ldrb	w14, [x10, x11]
	sub	w14, w14, #48
	cmp	w14, #9
	b.hi	.Ljs_BB7_45
.Ljs_BB7_15:
	ldrb	w14, [x10, x11]
	sub	w14, w14, #48
	cmp	w14, #9
	b.hi	.Ljs_BB7_17
	add	x11, x11, #1
	cmp	x12, x11
	str	x11, [x0, #8]
	b.ne	.Ljs_BB7_15
	b	.Ljs_BB7_27
.Ljs_BB7_17:
	cmp	x11, x12
	b.hs	.Ljs_BB7_28
	ldrb	w14, [x10, x11]
	and	w14, w14, #0xffffffdf
	cmp	w14, #69
	b.ne	.Ljs_BB7_28
	add	x14, x11, #1
	str	wzr, [x3]
	cmp	x14, x12
	str	x14, [x0, #8]
	b.hs	.Ljs_BB7_23
	ldrb	w15, [x10, x14]
	cmp	w15, #45
	b.eq	.Ljs_BB7_22
	cmp	w15, #43
	b.ne	.Ljs_BB7_23
.Ljs_BB7_22:
	add	x14, x11, #2
	str	x14, [x0, #8]
.Ljs_BB7_23:
	cmp	x14, x12
	b.hs	.Ljs_BB7_45
	ldrb	w11, [x10, x14]
	sub	w11, w11, #48
	cmp	w11, #9
	b.hi	.Ljs_BB7_45
.Ljs_BB7_25:
	ldrb	w11, [x10, x14]
	sub	w11, w11, #48
	cmp	w11, #9
	b.hi	.Ljs_BB7_78
	add	x14, x14, #1
	cmp	x12, x14
	str	x14, [x0, #8]
	b.ne	.Ljs_BB7_25
.Ljs_BB7_27:
	mov	x11, x12
.Ljs_BB7_28:
	cbz	w13, .Ljs_BB7_31
.Ljs_BB7_29:
	ldr	w12, [x2]
	cbz	w12, .Ljs_BB7_49
	sub	x12, x8, #1
	tbz	x12, #63, .Ljs_BB7_49
.Ljs_BB7_31:
	str	wzr, [x3]
.Ljs_BB7_32:
	ldrb	w12, [x10, x9]
	sub	x14, x11, x9
	cmp	w12, #45
	cset	w12, eq
	cmp	x14, x12
	b.ls	.Ljs_BB7_74
	add	x15, x9, x12
	sub	x17, x9, x11
	mov	w5, wzr
	mov	w3, wzr
	mov	x13, xzr
	add	x15, x10, x15
	neg	x16, x12
	add	x17, x17, #1
	mov	x2, x12
	b	.Ljs_BB7_35
.Ljs_BB7_34:
	add	x15, x15, #1
	sub	x16, x16, #1
	mov	w5, w4
.Ljs_BB7_35:
	ldrb	w6, [x15]
	sub	w4, w6, #58
	cmn	w4, #11
	b.hi	.Ljs_BB7_39
	cmp	w6, #46
	b.ne	.Ljs_BB7_50
	cmp	x17, x16
	b.eq	.Ljs_BB7_56
	add	x2, x2, #1
	mov	w4, #1
	b	.Ljs_BB7_34
.Ljs_BB7_39:
	cmp	w5, #0
	cset	w4, ne
	cbnz	w3, .Ljs_BB7_43
	cmp	w6, #48
	b.ne	.Ljs_BB7_43
	cmp	w5, #0
	cset	w5, ne
	cmp	x17, x16
	b.eq	.Ljs_BB7_74
	mov	w3, wzr
	sub	x13, x13, x5
	add	x2, x2, #1
	b	.Ljs_BB7_34
.Ljs_BB7_43:
	eor	w3, w5, #0x1
	cmp	x17, x16
	add	x13, x13, x3
	b.eq	.Ljs_BB7_57
	add	x2, x2, #1
	mov	w3, #1
	b	.Ljs_BB7_34
.Ljs_BB7_45:
	ldr	x8, [x0, #48]
	cbz	x8, .Ljs_BB7_47
.Ljs_BB7_46:
	mov	w0, #1
	ret
.Ljs_BB7_47:
	mov	w8, #22
.Ljs_BB7_48:
	str	x8, [x0, #48]
	mov	w0, #1
	ret
.Ljs_BB7_49:
	ldr	w12, [x3]
	cbnz	w12, .Ljs_BB7_74
	b	.Ljs_BB7_32
.Ljs_BB7_50:
	cbz	w3, .Ljs_BB7_74
	ldrb	w17, [x15, #1]
	mov	w2, #45
	cmp	w17, #43
	ccmp	w17, w2, #4, ne
	mov	w2, #1
	cinc	x3, x2, eq
	sub	x2, x3, x16
	cmp	x2, x14
	b.hs	.Ljs_BB7_58
	add	x15, x15, x3
	mov	w3, #51711
	mov	x16, xzr
	movk	w3, #15258, lsl #16
	mov	w4, #10
	b	.Ljs_BB7_54
.Ljs_BB7_53:
	add	x2, x2, #1
	add	x15, x15, #1
	cmp	x2, x14
	b.hs	.Ljs_BB7_59
.Ljs_BB7_54:
	cmp	x16, x3
	b.gt	.Ljs_BB7_53
	ldrb	w5, [x15]
	madd	x16, x16, x4, x5
	sub	x16, x16, #48
	b	.Ljs_BB7_53
.Ljs_BB7_56:
	cbz	w3, .Ljs_BB7_74
.Ljs_BB7_57:
	mov	x14, xzr
	b	.Ljs_BB7_60
.Ljs_BB7_58:
	mov	x16, xzr
.Ljs_BB7_59:
	cmp	w17, #45
	cneg	x14, x16, eq
.Ljs_BB7_60:
	add	x13, x14, x13
	cmp	x13, #309
	b.ne	.Ljs_BB7_73
	add	x9, x9, x12
	mov	x13, xzr
	mov	w14, wzr
	sub	x11, x9, x11
	add	x10, x10, x9
	adr	x9, .Ljs_LIMIT
	b	.Ljs_BB7_64
.Ljs_BB7_62:
	cmp	w12, #46
	b.ne	.Ljs_BB7_75
.Ljs_BB7_63:
	adds	x11, x11, #1
	b.hs	.Ljs_BB7_75
.Ljs_BB7_64:
	ldrb	w12, [x10], #1
	sub	w15, w12, #58
	cmn	w15, #11
	b.ls	.Ljs_BB7_62
	cbnz	w14, .Ljs_BB7_68
	cmp	w12, #48
	b.ne	.Ljs_BB7_68
	mov	w14, wzr
	b	.Ljs_BB7_63
.Ljs_BB7_68:
	cmp	x13, #308
	b.hi	.Ljs_BB7_70
	ldrb	w14, [x9, x13]
	b	.Ljs_BB7_71
.Ljs_BB7_70:
	mov	w14, #48
.Ljs_BB7_71:
	cmp	w14, w12
	b.ne	.Ljs_BB7_79
	add	x13, x13, #1
	mov	w14, #1
	b	.Ljs_BB7_63
.Ljs_BB7_73:
	b.gt	.Ljs_BB7_80
.Ljs_BB7_74:
	mov	w0, wzr
	str	x8, [x1]
	ret
.Ljs_BB7_75:
	cmp	x13, #308
	b.hi	.Ljs_BB7_80
.Ljs_BB7_76:
	ldrb	w10, [x9, x13]
	cmp	w10, #48
	b.ne	.Ljs_BB7_74
	add	x13, x13, #1
	cmp	x13, #309
	b.ne	.Ljs_BB7_76
	b	.Ljs_BB7_80
.Ljs_BB7_78:
	mov	x11, x14
	cbnz	w13, .Ljs_BB7_29
	b	.Ljs_BB7_31
.Ljs_BB7_79:
	b.hs	.Ljs_BB7_74
.Ljs_BB7_80:
	ldr	x8, [x0, #48]
	cbnz	x8, .Ljs_BB7_46
	mov	w8, #34
	b	.Ljs_BB7_48
.Ljs_func_end7:
.Ljs_hex4:
	ldp	x8, x9, [x0, #8]
	sub	x9, x9, x8
	cmp	x9, #4
	b.hs	.Ljs_BB8_3
.Ljs_BB8_1:
	ldr	x8, [x0, #48]
	cbz	x8, .Ljs_BB8_5
	mov	w0, #1
	ret
.Ljs_BB8_3:
	ldr	x9, [x0]
	add	x12, x9, x8
	ldrb	w9, [x12]
	sub	w10, w9, #48
	cmp	w10, #10
	b.hs	.Ljs_BB8_6
	mov	w10, #-48
	b	.Ljs_BB8_10
.Ljs_BB8_5:
	mov	w8, #22
	str	x8, [x0, #48]
	mov	w0, #1
	ret
.Ljs_BB8_6:
	sub	w10, w9, #97
	cmp	w10, #6
	b.hs	.Ljs_BB8_8
	mov	w10, #-87
	b	.Ljs_BB8_10
.Ljs_BB8_8:
	sub	w10, w9, #65
	cmp	w10, #6
	b.hs	.Ljs_BB8_1
	mov	w10, #-55
.Ljs_BB8_10:
	ldrb	w11, [x12, #1]
	sub	w13, w11, #48
	cmp	w13, #10
	b.hs	.Ljs_BB8_12
	mov	w13, #-48
	b	.Ljs_BB8_16
.Ljs_BB8_12:
	sub	w13, w11, #97
	cmp	w13, #6
	b.hs	.Ljs_BB8_14
	mov	w13, #-87
	b	.Ljs_BB8_16
.Ljs_BB8_14:
	sub	w13, w11, #65
	cmp	w13, #5
	b.hi	.Ljs_BB8_1
	mov	w13, #-55
.Ljs_BB8_16:
	ldrb	w14, [x12, #2]
	sub	w15, w14, #48
	cmp	w15, #10
	b.hs	.Ljs_BB8_18
	mov	w15, #-48
	b	.Ljs_BB8_22
.Ljs_BB8_18:
	sub	w15, w14, #97
	cmp	w15, #6
	b.hs	.Ljs_BB8_20
	mov	w15, #-87
	b	.Ljs_BB8_22
.Ljs_BB8_20:
	sub	w15, w14, #65
	cmp	w15, #5
	b.hi	.Ljs_BB8_1
	mov	w15, #-55
.Ljs_BB8_22:
	ldrb	w12, [x12, #3]
	sub	w16, w12, #48
	cmp	w16, #10
	b.hs	.Ljs_BB8_24
	mov	w16, #-48
	b	.Ljs_BB8_28
.Ljs_BB8_24:
	sub	w16, w12, #97
	cmp	w16, #6
	b.hs	.Ljs_BB8_26
	mov	w16, #-87
	b	.Ljs_BB8_28
.Ljs_BB8_26:
	sub	w16, w12, #65
	cmp	w16, #5
	b.hi	.Ljs_BB8_1
	mov	w16, #-55
.Ljs_BB8_28:
	add	w9, w10, w9
	add	w10, w13, w11
	add	x8, x8, #4
	lsl	w9, w9, #8
	str	x8, [x0, #8]
	mov	w0, wzr
	add	w9, w9, w10, lsl #4
	add	w10, w15, w14
	add	w9, w10, w9
	add	w10, w16, w12
	add	w9, w10, w9, lsl #4
	str	w9, [x1]
	ret
.Ljs_func_end8:
.Ljs_append:
	ldp	x8, x10, [x0, #32]
	sub	x9, x2, x1
	sub	x8, x8, x10
	cmp	x9, x8
	b.ls	.Ljs_BB9_3
	ldr	x8, [x0, #48]
	cbz	x8, .Ljs_BB9_8
	mov	w0, #1
	ret
.Ljs_BB9_3:
	cmp	x2, x1
	b.eq	.Ljs_BB9_7
	mov	x8, xzr
.Ljs_BB9_5:
	ldr	x10, [x0]
	ldr	x11, [x0, #24]
	ldr	x12, [x0, #40]
	ldrb	w10, [x10, x1]
	add	x1, x1, #1
	add	x11, x11, x12
	cmp	x2, x1
	strb	w10, [x11, x8]
	add	x8, x8, #1
	b.ne	.Ljs_BB9_5
	ldr	x10, [x0, #40]
.Ljs_BB9_7:
	stp	x10, x9, [x3]
	ldr	x10, [x0, #40]
	add	x9, x10, x9
	str	x9, [x0, #40]
	mov	w0, wzr
	ret
.Ljs_BB9_8:
	mov	w8, #28
	str	x8, [x0, #48]
	mov	w0, #1
	ret
.Ljs_func_end9:
.Ljs_get64:
	ldr	x0, [x0]
	ret
.Ljs_func_end10:
.Ljs_decimal:
	sub	sp, sp, #32
	add	x9, sp, #11
	mov	x10, #-3689348814741910324
	mov	x8, xzr
	add	x9, x9, #20
	movk	x10, #52429
	mov	w11, #10
.Ljs_BB11_1:
	umulh	x12, x1, x10
	cmp	x1, #9
	lsr	x12, x12, #3
	msub	w13, w12, w11, w1
	mov	x1, x12
	orr	w13, w13, #0x30
	strb	w13, [x9, x8]
	sub	x8, x8, #1
	b.hi	.Ljs_BB11_1
	cbz	w2, .Ljs_BB11_4
	add	w8, w8, #20
	add	x9, sp, #11
	mov	w11, #45
	sxtw	x10, w8
	strb	w11, [x9, x10]
	b	.Ljs_BB11_5
.Ljs_BB11_4:
	add	x10, x8, #21
	add	w8, w8, #21
.Ljs_BB11_5:
	mov	w9, #21
	ldp	x12, x11, [x0, #8]
	sub	w9, w9, w8
	sxtw	x9, w9
	sub	x12, x12, x11
	cmp	x12, x9
	b.hs	.Ljs_BB11_7
	mov	w8, #28
	str	x8, [x0, #40]
	mov	w8, #1
	b	.Ljs_BB11_12
.Ljs_BB11_7:
	cmp	w8, #21
	b.eq	.Ljs_BB11_11
	add	x11, sp, #11
	mov	x8, xzr
	add	x10, x11, x10
.Ljs_BB11_9:
	ldr	x11, [x0]
	ldr	x12, [x0, #16]
	ldrb	w13, [x10, x8]
	add	x11, x11, x12
	strb	w13, [x11, x8]
	add	x8, x8, #1
	cmp	x9, x8
	b.ne	.Ljs_BB11_9
	ldr	x11, [x0, #16]
.Ljs_BB11_11:
	add	x9, x11, x9
	mov	w8, wzr
	str	x9, [x0, #16]
.Ljs_BB11_12:
	mov	w0, w8
	add	sp, sp, #32
	ret
.Ljs_func_end11:
.Ljs_quote:
	ldp	x9, x8, [x0, #8]
	cmp	x9, x8
	b.ne	.Ljs_BB12_2
	mov	w8, #28
	str	x8, [x0, #40]
	mov	w0, #1
	ret
.Ljs_BB12_2:
	stp	x20, x19, [sp, #-16]!
	ldr	x9, [x0]
	mov	w10, #34
	strb	w10, [x9, x8]
	ldr	x8, [x0, #16]
	add	x3, x8, #1
	str	x3, [x0, #16]
	cbz	x2, .Ljs_BB12_48
	mov	x8, xzr
	mov	w9, #128
	mov	w10, #160
	mov	w11, #191
	mov	w12, #159
	mov	w13, #144
	mov	w14, #143
	mov	w15, #92
	mov	w16, #117
	mov	w17, #48
	b	.Ljs_BB12_6
.Ljs_BB12_4:
	mov	x3, x4
.Ljs_BB12_5:
	ldr	x5, [x0, #16]
	add	x8, x3, x8
	cmp	x8, x2
	add	x3, x5, x4
	str	x3, [x0, #16]
	b.hs	.Ljs_BB12_48
.Ljs_BB12_6:
	add	x5, x1, x8
	ldrsb	w6, [x5]
	and	w4, w6, #0xff
	tbnz	w6, #31, .Ljs_BB12_12
	cmp	w4, #11
	b.le	.Ljs_BB12_15
	cmp	w4, #33
	b.gt	.Ljs_BB12_24
	cmp	w4, #12
	b.eq	.Ljs_BB12_41
	cmp	w4, #13
	b.ne	.Ljs_BB12_26
	mov	w4, #114
	b	.Ljs_BB12_43
.Ljs_BB12_12:
	sub	w6, w4, #194
	sub	x7, x2, x8
	cmp	w6, #29
	b.hi	.Ljs_BB12_19
	cmp	x7, #1
	b.ls	.Ljs_BB12_51
	mov	w7, wzr
	mov	w19, #1
	mov	w4, #2
	b	.Ljs_BB12_35
.Ljs_BB12_15:
	cmp	w4, #8
	b.eq	.Ljs_BB12_40
	cmp	w4, #9
	b.eq	.Ljs_BB12_42
	cmp	w4, #10
	b.ne	.Ljs_BB12_26
	mov	w4, #110
	b	.Ljs_BB12_43
.Ljs_BB12_19:
	and	w19, w4, #0xf0
	cmp	w19, #224
	b.ne	.Ljs_BB12_29
	cmp	x7, #3
	b.lo	.Ljs_BB12_51
	cmp	w4, #224
	ldrb	w7, [x5, #1]
	csel	w19, w10, w9, eq
	cmp	w4, #237
	csel	w4, w12, w11, eq
	cmp	w19, w7
	b.hi	.Ljs_BB12_51
	cmp	w4, w7
	b.lo	.Ljs_BB12_51
	mov	w7, #1
	mov	w19, #2
	mov	w4, #3
	b	.Ljs_BB12_35
.Ljs_BB12_24:
	cmp	w4, #34
	b.eq	.Ljs_BB12_43
	cmp	w4, #92
	b.eq	.Ljs_BB12_43
.Ljs_BB12_26:
	ldr	x5, [x0, #8]
	cmp	w4, #31
	b.hi	.Ljs_BB12_46
	sub	x5, x5, x3
	cmp	x5, #6
	b.lo	.Ljs_BB12_49
	ldr	x5, [x0]
	strb	w15, [x5, x3]
	ldr	x3, [x0]
	ldr	x5, [x0, #16]
	add	x3, x3, x5
	strb	w16, [x3, #1]
	ldr	x3, [x0]
	ldr	x5, [x0, #16]
	add	x3, x3, x5
	strb	w17, [x3, #2]
	ldr	x3, [x0]
	ldr	x5, [x0, #16]
	add	x3, x3, x5
	strb	w17, [x3, #3]
	lsr	w3, w4, #4
	ldr	x5, [x0]
	ldr	x6, [x0, #16]
	orr	w3, w3, #0x30
	add	x5, x5, x6
	strb	w3, [x5, #4]
	and	w3, w4, #0xf
	orr	w4, w4, #0x30
	ldr	x5, [x0]
	ldr	x6, [x0, #16]
	add	w7, w3, #87
	cmp	w3, #10
	csel	w3, w4, w7, lo
	add	x4, x5, x6
	strb	w3, [x4, #5]
	mov	w4, #6
	b	.Ljs_BB12_45
.Ljs_BB12_29:
	cmp	x7, #4
	b.lo	.Ljs_BB12_51
	sub	w7, w4, #245
	cmn	w7, #5
	b.lo	.Ljs_BB12_51
	cmp	w4, #240
	ldrb	w7, [x5, #1]
	csel	w19, w13, w9, eq
	cmp	w4, #244
	csel	w4, w14, w11, eq
	cmp	w19, w7
	b.hi	.Ljs_BB12_51
	cmp	w4, w7
	b.lo	.Ljs_BB12_51
	ldrsb	w4, [x5, #2]
	cmn	w4, #65
	b.gt	.Ljs_BB12_51
	mov	w7, wzr
	mov	w19, #3
	mov	w4, #4
.Ljs_BB12_35:
	ldrsb	w19, [x5, x19]
	cmn	w19, #64
	b.ge	.Ljs_BB12_51
	ldr	x19, [x0, #8]
	sub	x3, x19, x3
	cmp	x4, x3
	b.hi	.Ljs_BB12_49
	ldr	x3, [x0]
	ldr	x19, [x0, #16]
	cmp	w6, #30
	ldrb	w20, [x5]
	strb	w20, [x3, x19]
	ldr	x3, [x0]
	ldr	x19, [x0, #16]
	ldrb	w20, [x5, #1]
	add	x3, x3, x19
	strb	w20, [x3, #1]
	b.lo	.Ljs_BB12_4
	ldr	x3, [x0]
	ldr	x6, [x0, #16]
	ldrb	w19, [x5, #2]
	add	x3, x3, x6
	strb	w19, [x3, #2]
	tbnz	w7, #0, .Ljs_BB12_4
	ldr	x3, [x0]
	ldr	x6, [x0, #16]
	ldrb	w5, [x5, #3]
	add	x3, x3, x6
	strb	w5, [x3, #3]
	b	.Ljs_BB12_4
.Ljs_BB12_40:
	mov	w4, #98
	b	.Ljs_BB12_43
.Ljs_BB12_41:
	mov	w4, #102
	b	.Ljs_BB12_43
.Ljs_BB12_42:
	mov	w4, #116
.Ljs_BB12_43:
	ldr	x5, [x0, #8]
	sub	x5, x5, x3
	cmp	x5, #2
	b.lo	.Ljs_BB12_49
	ldr	x5, [x0]
	strb	w15, [x5, x3]
	ldr	x3, [x0]
	ldr	x5, [x0, #16]
	add	x3, x3, x5
	strb	w4, [x3, #1]
	mov	w4, #2
.Ljs_BB12_45:
	mov	w3, #1
	b	.Ljs_BB12_5
.Ljs_BB12_46:
	cmp	x5, x3
	b.eq	.Ljs_BB12_49
	ldr	x5, [x0]
	strb	w4, [x5, x3]
	mov	w4, #1
	b	.Ljs_BB12_45
.Ljs_BB12_48:
	ldr	x8, [x0, #8]
	cmp	x8, x3
	b.ne	.Ljs_BB12_50
.Ljs_BB12_49:
	mov	w8, #28
	b	.Ljs_BB12_52
.Ljs_BB12_50:
	ldr	x9, [x0]
	mov	w10, #34
	strb	w10, [x9, x3]
	ldr	x9, [x0, #16]
	add	x9, x9, #1
	str	x9, [x0, #16]
	mov	w0, wzr
	ldp	x20, x19, [sp], #16
	ret
.Ljs_BB12_51:
	mov	w8, #84
.Ljs_BB12_52:
	str	x8, [x0, #40]
	mov	w0, #1
	ldp	x20, x19, [sp], #16
	ret
.Ljs_func_end12:
.Ljs_verbatim:
	sub	sp, sp, #368
	stp	x28, x21, [sp, #336]
	mov	x21, x1
	stp	x20, x19, [sp, #352]
	mov	x20, x2
	mov	x19, x0
	stp	x29, x30, [sp, #320]
	add	x29, sp, #320
	stp	x1, xzr, [sp, #8]
	stp	x2, xzr, [sp, #24]
	stp	xzr, xzr, [sp, #40]
	str	xzr, [sp, #56]
	cbz	x2, .Ljs_BB13_2
	ldrb	w8, [x21]
	b	.Ljs_BB13_3
.Ljs_BB13_2:
	mov	w8, #-1
.Ljs_BB13_3:
	and	w9, w3, #0xff
	cmp	w9, #5
	b.eq	.Ljs_BB13_6
	cmp	w9, #2
	b.ne	.Ljs_BB13_7
	sub	w9, w8, #58
	cmn	w9, #10
	mov	w9, #45
	ccmp	w8, w9, #4, lo
	b.eq	.Ljs_BB13_8
	b	.Ljs_BB13_12
.Ljs_BB13_6:
	cmp	w8, #123
	b.eq	.Ljs_BB13_8
	b	.Ljs_BB13_12
.Ljs_BB13_7:
	cmp	w8, #91
	b.ne	.Ljs_BB13_12
.Ljs_BB13_8:
	add	x0, sp, #8
	mov	w1, wzr
	bl	.Ljs_skip
	cbnz	w0, .Ljs_BB13_12
	ldr	x8, [sp, #16]
	cmp	x8, x20
	b.ne	.Ljs_BB13_12
	ldp	x9, x8, [x19, #8]
	sub	x9, x9, x8
	cmp	x20, x9
	b.ls	.Ljs_BB13_15
	mov	w8, #28
	b	.Ljs_BB13_13
.Ljs_BB13_12:
	mov	w8, #22
.Ljs_BB13_13:
	str	x8, [x19, #40]
	mov	w0, #1
.Ljs_BB13_14:
	ldp	x20, x19, [sp, #352]
	ldp	x28, x21, [sp, #336]
	ldp	x29, x30, [sp, #320]
	add	sp, sp, #368
	ret
.Ljs_BB13_15:
	cbz	x20, .Ljs_BB13_19
	mov	x8, xzr
.Ljs_BB13_17:
	ldr	x9, [x19]
	ldr	x10, [x19, #16]
	ldrb	w11, [x21, x8]
	add	x9, x9, x10
	strb	w11, [x9, x8]
	add	x8, x8, #1
	cmp	x20, x8
	b.ne	.Ljs_BB13_17
	ldr	x8, [x19, #16]
.Ljs_BB13_19:
	mov	w0, wzr
	add	x8, x8, x20
	str	x8, [x19, #16]
	b	.Ljs_BB13_14
.Ljs_func_end13:
	.text
.Ljs_LIMIT:
	.asciz	"179769313486231580793728971405303415079934132710037826936173778980444968292764750946649017977587207096330286416692887910946555547851940402630657488671505820681908902000708383676273854845817711531764475730270069855571366959622842914819860834936475292719074168444365510704342711559699508093042880177904174497792"
.balign 4
