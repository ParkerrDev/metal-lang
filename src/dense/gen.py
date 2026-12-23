# ---- machine code. Branch bytes stay out of the buffer until their sizes are known.
code = octets(1048576)
cn = 0
NB = 65536
bat = words(NB)
bkind = words(NB)
blab = words(NB)
bn = 0
lat = words(NB)
lbn = words(NB)
ln = 9
JMP = 16
CALLS = 17
REL4 = 19
WORD2 = 20
TRAP = 0
# Labels with fixed numbers.
L_SCAN = 1
L_PARSE = 2
L_PUT = 3
L_WRITE = 4
L_ZERO = 5
L_EXIT = 6
L_MAIN = 7
L_MASK = 8
busy = 0
starved = 0
frame = 0
slots = 0
spills = 0
spilled = 0
mbase = 0
mindex = 0
mscale = 0
mdisp = 0
simm = 0
px = 0
py = 0
pbase = words(NP)
psink = words(NP)
tail = 0
used = 0
turn = 0
qhit = 0
flagr = -1
flagn = 0
flagw = 0
rcn = 0
rcv = words(64)
rcl = words(64)
# Operands besides registers 0 to 15.
SLOT = 16
ARGN = 200
MEMO = 300
IMM = 400


def b1(x):
    global cn
    if cn >= 1048000:
        stop("E07 image is too large")
    code[cn] = x & 255
    cn += 1


def b4(x):
    b1(x)
    b1(asr(x, 8))
    b1(asr(x, 16))
    b1(asr(x, 24))


def b8(x):
    b4(x)
    b4(asr(x, 32))


def label():
    global ln
    if ln >= NB:
        stop("E07 image is too large")
    lat[ln] = -1
    ln += 1
    return ln - 1


# The code position up to which rax and rdx still hold dqx/dqy and dqx%dqy.
dqp = -1
dqx = 0
dqy = 0
# The variable an update divides.
dqo = -1


def here(l):
    global flagr, dqp
    lat[l] = cn
    lbn[l] = bn
    flagr = -1
    dqp = -1


def branch_to(kind, l):
    global bn
    if bn >= NB:
        stop("E07 image is too large")
    bat[bn] = cn
    bkind[bn] = kind
    blab[bn] = l
    bn += 1


def trap(c):
    branch_to(c, TRAP)


def tiny(x):
    return x >= -128 and x <= 127


def opcode(op):
    if op > 255:
        b1(op >> 8)
    b1(op)


def mem(op, w, r, low):
    """An instruction with register field r and the operand mbase+mindex*2^mscale+mdisp.
    low marks a byte register."""
    x = w << 3 | (r >> 3) << 2 | mbase >> 3
    if mindex >= 0:
        x |= (mindex >> 3) << 1
    if x or low and r >= 4:
        b1(0x40 | x)
    opcode(op)
    b = mbase & 7
    m = 0 if mdisp == 0 and b != 5 else 1 if tiny(mdisp) else 2
    if mindex >= 0:
        b1(m << 6 | (r & 7) << 3 | 4)
        b1(mscale << 6 | (mindex & 7) << 3 | b)
    elif b == 4:
        b1(m << 6 | (r & 7) << 3 | 4)
        b1(0x20 | b)
    else:
        b1(m << 6 | (r & 7) << 3 | b)
    if m == 1:
        b1(mdisp)
    if m == 2:
        b4(mdisp)


def at_mem(b, i, s, d):
    global mbase, mindex, mscale, mdisp
    mbase = b
    mindex = i
    mscale = s
    mdisp = d


def ins(op, w, r, m):
    """An instruction with register field r and operand m."""
    if m == MEMO:
        mem(op, w, r, 0)
        return
    if m >= SLOT:
        if m != ARGN and m - SLOT >= spilled:
            stop("E99 variable has no place")
        at_mem(RSP, -1, 0, frame if m == ARGN else spills + (m - SLOT) * 8)
        mem(op, w, r, 0)
        return
    x = w << 3 | (r >> 3) << 2 | m >> 3
    if x:
        b1(0x40 | x)
    opcode(op)
    b1(0xc0 | (r & 7) << 3 | m & 7)


def insb(op, r, m):
    """The same for byte registers. r is an opcode extension when op is a one-operand form."""
    x = (r >> 3) << 2 | m >> 3
    if x or r >= 4 or m >= 4:
        b1(0x40 | x)
    opcode(op)
    b1(0xc0 | (r & 7) << 3 | m & 7)


A_ADD = 0
A_OR = 1
A_ADC = 2
A_SBB = 3
A_AND = 4
A_SUB = 5
A_XOR = 6
A_CMP = 7


def alui(op, w, d, x):
    """d op= x for a register, slot or memory operand d."""
    if (op == A_ADD or op == A_SUB) and (x == 1 or x == -1):
        ins(0xff, w, (x == 1) != (op == A_ADD), d)
        return
    if op == A_ADD and x == 128:
        op = A_SUB
        x = -128
    if tiny(x):
        ins(0x83, w, op, d)
        b1(x)
    elif d == RAX:
        if w:
            b1(0x48)
        b1(op * 8 + 5)
        b4(x)
    else:
        ins(0x81, w, op, d)
        b4(x)


def alu(op, w, d, s):
    """Register d op= operand s. The flags then describe d, unless this compares."""
    global flagr, flagn, flagw
    if s == IMM:
        alui(op, w, d, simm)
    else:
        ins(op * 8 + 3, w, d, s)
    if op != A_CMP:
        flagr = d
        flagn = cn
        flagw = w


def move(d, s, w):
    """Copy between registers, or a register and a slot. Slots hold 64 bits."""
    if d == s:
        return
    if d >= SLOT:
        ins(0x89, 1, s, d)
    else:
        ins(0x8b, w, d, s)


def number(d, x):
    """d = x for all 64 bits. The flags are lost."""
    if x == 0:
        ins(0x33, 0, d, d)
    elif tiny(x) and not turn:
        b1(0x6a)
        b1(x)
        if d >= 8:
            b1(0x41)
        b1(0x58 | d & 7)
    elif x > 0 and x < 1 << 32:
        if d >= 8:
            b1(0x41)
        b1(0xb8 | d & 7)
        b4(x)
    elif small(x):
        ins(0xc7, 1, 0, d)
        b4(x)
    else:
        b1(0x49 if d >= 8 else 0x48)
        b1(0xb8 | d & 7)
        b8(x)


def shift(op, w, d, x):
    """op is 4 for left, 5 for right and 7 for right with sign."""
    global flagr, flagn, flagw
    if x == 1:
        ins(0xd1, w, op, d)
    else:
        ins(0xc1, w, op, d)
        b1(x)
    flagr = -1


# ---- registers
def reg_of(v):
    return vreg[cur * 64 + v]


def occ(m):
    """The registers of the variables in m."""
    r = 0
    v = 0
    while v < pvars[cur]:
        if (m >> v) & 1 and vreg[cur * 64 + v] < 16:
            r |= 1 << vreg[cur * 64 + v]
        v += 1
    return r


def free(r, m):
    return not ((occ(m) | busy) >> r) & 1


def take_reg(r):
    global used
    if r < 16:
        used |= 1 << r
    return r


def pick(m, avoid):
    """A register for a temporary while the variables in m are live."""
    global starved
    taken = occ(m) | busy | avoid | 1 << RSP
    if cur != pn - 1:
        taken |= HIGHSAVED
    r = 0
    while r < 16:
        if not (taken >> r) & 1:
            return take_reg(r)
        r += 1
    starved = 1
    return RAX


def dest(want, m):
    """want if it is free while m is live, or a temporary."""
    if want >= 0 and free(want, m):
        return want
    return pick(m, 0)


def ext(n):
    """The register of n needs its sign copied to the upper half to count as 64 bits."""
    if nlo[n] >= 0 or wide(n) or nk[n] == NUM:
        return 0
    return not (nk[n] == VAR and cls(na[n]) == 2)


def fin(n, r, want, w):
    """The value of n is in r. Bring it to want, and to 64 bits if w."""
    if w and ext(n):
        d = want
        if d < 0:
            d = r if free(r, aft[n]) else pick(aft[n], 0)
        if d == RAX and r == RAX:
            b1(0x48)
            b1(0x98)
        else:
            ins(0x63, 1, d, r)
        return d
    if want >= 0 and want != r:
        move(want, r, wide(n) or nlo[n] < 0 and w)
        return want
    return r


def uses(n):
    """The variables an expression without statements reads."""
    k = nk[n]
    if k == NUM or k == ARGC:
        return 0
    if k == VAR:
        return lv(n)
    if k == BYTE:
        return 3 << na[n] | uses(nb[n])
    if k == TAB or k == BUF:
        return uses(nb[n])
    if k == NEG or k == ABS or k == NOT or k == B2I:
        return uses(na[n])
    if k == COND:
        return uses(na[n]) | uses(nb[n]) | uses(nc[n])
    if k == ADD or k == SUB or k == MUL or k == DIV or k == MOD or k == CMP or k == AND or k == OR:
        return uses(na[n]) | uses(nb[n])
    return (1 << pvars[cur]) - 1


def smash(n):
    """The registers that computing n overwrites, apart from free ones."""
    k = nk[n]
    if leaf(n):
        return 0
    if k == SEQ or k == QUANT:
        return smashes(na[n])
    if k == BYTE or k == TAB or k == BUF:
        return smash(nb[n])
    if k == NEG or k == ABS or k == NOT or k == B2I:
        return smash(na[n])
    if k == COND:
        return smash(na[n]) | smash(nb[n]) | smash(nc[n])
    if k == DIV or k == MOD:
        a = na[n]
        m = smash(a) | smash(nb[n])
        return m | 5 if spoils(plan(k, nlo[a], nhi[a], nb[n], a)) else m
    if k == ADD or k == SUB or k == MUL or k == CMP or k == AND or k == OR:
        return smash(na[n]) | smash(nb[n])
    return 0xfff


def smashes(n):
    m = 0
    while n:
        k = nk[n]
        if k == SET or k == OPS or k == CNT or k == FOR:
            m |= occ(1 << na[n]) | smash(nb[n])
        if k == OPS and (nv[n] == DIV or nv[n] == MOD):
            m |= 5 if spoils(plan(nv[n], nc[n], nd[n], nb[n], 0)) else 0
        if k == FOR:
            m |= smashes(nd[n])
        if k == TSET or k == BSET:
            m |= smash(nb[n]) | smash(nc[n])
        if k == IF:
            m |= smash(na[n]) | smashes(nb[n]) | smashes(nc[n])
        if k == WHILE:
            m |= smash(na[n]) | smashes(nb[n])
        if k == RET or k == FOLDQ or k == EXPR or k == GUARD:
            m |= smash(na[n])
        if k == GETARG:
            m |= 0xfff
        n = nx[n]
    return m


# ---- expressions
def adr(n):
    """Check the index of the byte or word at n and point the memory operand at it."""
    global busy
    k = nk[n]
    e = na[n]
    ok = sure(n)
    split(nb[n], ok)
    t = gterm
    d = gdisp
    b = RSP
    s = 0
    size = 0
    if k == BYTE:
        b = reg_of(e)
    elif k == TAB or k == TSET:
        size = tbsize
        s = 2 if esz[cur] == 4 else 3
        d <<= s
    else:
        size = gsize[e]
        d += goff[e]
    r = -1
    if t:
        r = ev(t, -1, not ok and wide(t))
    held = busy
    if r >= 0:
        busy |= 1 << r
    if not ok:
        w = wide(t)
        if k == BYTE:
            alu(A_CMP, w, r, reg_of(e + 1))
        else:
            alui(A_CMP, w, r, size)
        trap(3)
    if b >= SLOT:
        r2 = pick(aft[t] if t else aft[n], 0)
        move(r2, b, 1)
        b = r2
    busy = held
    at_mem(b, r, s, d)


def src2(y, w):
    """The second operand of an instruction."""
    global simm
    k = nk[y]
    if k == NUM and small(nv[y]):
        simm = nv[y]
        return IMM
    if k == VAR and reg_of(na[y]) >= SLOT and not (w and ext(y)):
        return reg_of(na[y])
    if k == TAB and (not w or esz[cur] == 8):
        adr(y)
        return MEMO
    if k == ARGC:
        return ARGN
    return ev(y, -1, w)


def pair(x, y, w):
    """Both operands in registers px and py."""
    global px, py, busy
    held = busy
    if leaf(x) and not leaf(y):
        b = ev(y, -1, w)
        busy |= 1 << b
        a = ev(x, -1, w)
    else:
        a = -1
        if smash(y):
            a = pick(aft[x], smash(y))
        a = ev(x, a, w)
        busy |= 1 << a
        b = ev(y, -1, w)
    busy = held
    px = a
    py = b


def address(d, w):
    ins2 = 0x8d
    mem(ins2, w, d, 0)


def total_of(n, want):
    """A sum that one address computes."""
    global busy
    w = wide(n)
    b = lbase
    i = lindex
    s = lscale
    c = ldisp
    if not i:
        r = ev(b, -1, w)
        d = want
        if d < 0:
            d = r if free(r, aft[n]) else pick(aft[n], 0)
        if d == r:
            alui(A_ADD, w, d, c)
            flags(d, w)
        else:
            at_mem(r, -1, 0, c)
            address(d, w)
        return d
    pair(b, i, w)
    b = px
    i = py
    d = want
    if d < 0:
        d = b if free(b, aft[n]) else i if free(i, aft[n]) else pick(aft[n], 0)
    if s == 0 and c == 0 and (d == b or d == i):
        alu(A_ADD, w, d, i if d == b else b)
        return d
    if s == 0 and b & 7 == 5 and c == 0:
        b = py
        i = px
    at_mem(b, i, s, c)
    address(d, w)
    return d


def flags(d, w):
    """The flags describe d."""
    global flagr, flagn, flagw
    flagr = d
    flagn = cn
    flagw = w


def math(n, want):
    """Sum, difference or product, with an overflow check unless the range rules it out."""
    global busy
    k = nk[n]
    x = na[n]
    y = nb[n]
    w = wide(n)
    out = aft[n]
    if k == ADD and lea(n):
        return total_of(n, want)
    if k == MUL and nk[y] == NUM and small(nv[y]):
        return times(n, want)
    if leaf(x) and not leaf(y) and k != SUB:
        x = nb[n]
        y = na[n]
    op = 0x0faf if k == MUL else A_SUB * 8 + 3 if k == SUB else 3
    if leaf(x) and not leaf(y):
        # x - y with y computed first.
        r = ev(y, -1, w)
        if noov(n) and free(r, out):
            ins(0xf7, w, 3, r)
            held = busy
            busy |= 1 << r
            alu(A_ADD, w, r, src2(x, w))
            busy = held
            return r
        held = busy
        busy |= 1 << r
        d = dest(want, out)
        s = ev(x, d, w)
        ins(op, w, d, r)
        busy = held
    else:
        keep = out | (lv(y) if leaf(y) else 0)
        if leaf(x):
            r = ev(x, -1, w)
            if k != SUB and nk[y] == VAR and reg_of(na[y]) < 16 and not (w and ext(y)) and (want == reg_of(na[y]) or want < 0 and not free(r, keep)) and free(reg_of(na[y]), out | lv(x)):
                y = na[n]
                r = reg_of(na[nb[n]])
                keep = out | lv(y)
            if want >= 0 and free(want, keep):
                d = want
            elif free(r, keep):
                d = r
            else:
                d = pick(keep, 0)
            move(d, r, w or nlo[x] >= 0 and wide(x))
        else:
            d = -1
            if smash(y):
                d = pick(aft[x], smash(y))
            elif want >= 0 and free(want, aft[x]):
                d = want
            r = ev(x, d, w)
            d = r
            if not free(r, keep):
                d = dest(want, keep)
                move(d, r, w)
        held = busy
        busy |= 1 << d
        s = src2(y, w)
        if s == IMM:
            alu(A_SUB if k == SUB else A_ADD, w, d, IMM)
        else:
            ins(op, w, d, s)
        busy = held
    if not noov(n):
        trap(0)
    elif k != MUL and (w or not wide(x) and not wide(y)):
        flags(d, w)
    else:
        flags(-1, w)
    return d


def log2(x):
    s = 0
    while (1 << s) < x:
        s += 1
    return s


def times(n, want):
    """A product with a constant."""
    w = wide(n)
    c = nv[nb[n]]
    r = ev(na[n], -1, w)
    d = want
    if d < 0:
        d = r if free(r, aft[n]) else pick(aft[n], 0)
    if noov(n) and (c == 3 or c == 5 or c == 9):
        at_mem(r, r, 1 if c == 3 else 2 if c == 5 else 3, 0)
        address(d, w)
        return d
    if noov(n) and c == 2 and d != r:
        at_mem(r, r, 0, 0)
        address(d, w)
        return d
    if noov(n) and c > 0 and not c & (c - 1):
        move(d, r, w)
        if c > 1:
            shift(4, w, d, log2(c))
        return d
    if tiny(c):
        ins(0x6b, w, d, r)
        b1(c)
    else:
        ins(0x69, w, d, r)
        b4(c)
    if not noov(n):
        trap(0)
    return d


def divide(k, lo, hi, x, y, r, want, out, w):
    """r holds the dividend, whose node is x if there is one. The quotient or remainder goes
    to want or to a temporary. w asks for 64 bits if it can be negative."""
    global busy
    how = plan(k, lo, hi, y, x)
    big = hi > 2147483647 or lo < -2147483648
    c = nv[y]
    m = mmul
    s = mshift
    held = busy
    if how == D_DIV and dqp == cn and nk[y] == VAR and na[y] == dqy and (nk[x] == VAR and na[x] == dqx if x else dqo == dqx):
        used_ad()
        return RDX if k == MOD else RAX
    if how == D_AND or how == D_SHIFT:
        d = want
        if d < 0:
            d = r if free(r, out) else pick(out, 0)
        if how == D_AND:
            c -= 1
            if c == 255:
                insb(0x0fb6, d, r)
                return d
            move(d, r, 0 if small(c) else 1)
            if small(c):
                alui(A_AND, 0, d, c)
                flags(d, 0)
            else:
                shift(4, 1, d, 64 - log2(c + 1))
                shift(5, 1, d, 64 - log2(c + 1))
        else:
            big = big or c > 2147483647
            move(d, r, big)
            shift(5, big, d, log2(c))
        return d
    if how == D_STEP:
        keep = out | (lv(y) if nk[y] == VAR else 0)
        d = want if want >= 0 and free(want, keep) else r if free(r, keep) else pick(keep, 0)
        move(d, r, big)
        busy |= 1 << d
        t = pick(keep, 0)
        if nk[y] == NUM:
            at_mem(d, -1, 0, 0 - c)
            address(t, big)
            alui(A_CMP, big, d, c)
        else:
            move(t, d, big)
            alu(A_SUB, big, t, src2(y, big))
        ins(0x0f43, big, d, t)
        busy = held
        return d
    if how == D_BIAS:
        # Rounding down becomes rounding to zero after adding c-1 to a negative dividend.
        busy |= 1 << r
        t = pick(out, 0)
        z = 63 if big else 31
        move(t, r, big)
        if c > 2:
            shift(7, big, t, z)
        shift(5, big, t, z + 1 - log2(c))
        busy |= 1 << t
        if k == DIV:
            alu(A_ADD, big, t, r)
            shift(7, big, t, log2(c))
            busy = held
            return t
        busy = held | 1 << t
        d = want if want >= 0 and free(want, out) else r if free(r, out) else pick(out, 0)
        at_mem(r, t, 0, 0)
        address(d, big)
        alui(A_AND, 0, d, c - 1)
        alu(A_SUB, 0, d, t)
        busy = held
        return d
    if how == D_MAGIC and k == MOD and lo < 0 and hi <= 64 * c and c < 1 << 30 and turn:
        # The dividend is most often small already.
        busy |= 1 << r
        t = pick(out, 0)
        busy = held | 1 << t
        d = want if want >= 0 and free(want, out) else r if free(r, out) else pick(out, 0)
        f = label()
        e = label()
        alui(A_CMP, 0, r, 2 * c)
        branch_to(2, f)
        busy = held
        x = divide_by_product(k, lo, r, c, m, s, d, out, w)
        move(d, x, w)
        branch_to(JMP, e)
        here(f)
        move(d, r, 0)
        at_mem(d, -1, 0, 0 - c)
        address(t, 0)
        alui(A_CMP, 0, d, c)
        ins(0x0f43, 0, d, t)
        here(e)
        busy = held
        return d
    if how == D_MAGIC:
        return divide_by_product(k, lo, r, c, m, s, want, out, w)
    if how == D_HIGH or how == D_SIGN:
        return divide_high(k, lo, r, c, m, s, want, out, w)
    return hardware(k, lo, hi, x, y, r, want, out)


def divide_by_product(k, lo, r, c, m, s, want, out, w):
    """The quotient is the top of a product that fits 64 bits."""
    global busy
    held = busy
    if 1:
        busy |= 1 << r
        t = pick(out, 0)
        if small(m):
            ins(0x6b if tiny(m) else 0x69, 1, t, r)
            if tiny(m):
                b1(m)
            else:
                b4(m)
        else:
            number(t, m)
            ins(0x0faf, 1, t, r)
        shift(7 if lo < 0 else 5, 1, t, s)
        busy |= 1 << t
        if lo < 0:
            d = pick(out, 0)
            move(d, r, 1)
            shift(5, 1, d, 63)
            alu(A_ADD, 1, t, d)
        busy = held
        return left(k, r, t, c, want, out, w and lo < 0)


def divide_high(k, lo, r, c, m, s, want, out, w):
    """The quotient is the upper half of a 128-bit product."""
    if (k == MOD or lo < 0) and (r == RAX or r == RDX):
        t = pick(out, 5)
        move(t, r, 1)
        r = t
    if r == RAX:
        number(RDX, m)
        ins(0xf7, 1, 4, RDX)
    else:
        number(RAX, m)
        ins(0xf7, 1, 5 if lo < 0 else 4, r)
    used_ad()
    if lo < 0:
        # As a signed number the multiplier is 2^64 too small.
        alu(A_ADD, 1, RDX, r)
        if s:
            shift(7, 1, RDX, s)
        move(RAX, r, 1)
        shift(5, 1, RAX, 63)
        alu(A_ADD, 1, RDX, RAX)
    elif s:
        shift(5, 1, RDX, s)
    return left(k, r, RDX, c, want, out, w and lo < 0)


def used_ad():
    take_reg(RAX)
    take_reg(RDX)


def left(k, r, q, c, want, out, w):
    """The quotient q, or the dividend r less q times c."""
    global busy
    if k == DIV:
        return q
    ins(0x6b if tiny(c) else 0x69, w, q, q)
    if tiny(c):
        b1(c)
    else:
        b4(c)
    held = busy
    busy |= 1 << q
    d = want if want >= 0 and free(want, out) else r if free(r, out) else pick(out, 0)
    move(d, r, w)
    ins(A_SUB * 8 + 3, w, d, q)
    busy = held
    return d


def hardware(k, lo, hi, x, y, r, want, out):
    """Divide with the processor's instruction. rax and rdx are free."""
    global busy, dqp, dqx, dqy
    w = hi > 2147483647 or lo < -2147483648 or wide(y)
    held = busy
    busy |= 1 << r
    if nk[y] == NUM:
        s = pick(out, 5)
        number(s, nv[y])
    else:
        s = ev(y, -1, w)
        if s == RAX or s == RDX:
            t = pick(out, 5)
            move(t, s, w)
            s = t
    used_ad()
    plus = lo >= 0 and nlo[y] >= 0
    if nlo[y] <= 0 and nhi[y] >= 0:
        ins(0x85, w, s, s)
        trap(4)
    move(RAX, r, w)
    busy = held
    done = 0
    if plus:
        if k == MOD and x and nk[x] == ADD:
            done = label()
            alu(A_CMP, w, RAX, s)
            branch_to(2, done)
        ins(0x33, 0, RDX, RDX)
        ins(0xf7, w, 6, s)
    else:
        if lo <= 0 - SAT and nlo[y] <= -1:
            # The one quotient that does not fit.
            alui(A_CMP, 1, s, -1)
            done = label()
            t = label()
            branch_to(5, t)
            ins(0xf7, 1, 3, RAX)
            trap(0)
            if k == MOD:
                ins(0x33, 0, RAX, RAX)
            branch_to(JMP, done)
            here(t)
        if w:
            b1(0x48)
        b1(0x99)
        ins(0xf7, w, 7, s)
    if k == MOD and done:
        move(RAX, RDX, 1)
    if done:
        here(done)
        return RAX
    if nk[y] == VAR and (nk[x] == VAR if x else dqo >= 0):
        dqx = na[x] if x else dqo
        dqy = na[y]
        dqp = cn
    return RDX if k == MOD else RAX


def halves_of(n):
    """The comparison n is one of a remainder x%y, whose quotient stays in rax."""
    x = na[n]
    if nk[n] != CMP or nk[x] != MOD or nk[na[x]] != VAR or nk[nb[x]] != VAR or nk[nb[n]] != NUM or not small(nv[nb[n]]):
        return 0
    x = na[x]
    y = nb[na[n]]
    return plan(MOD, nlo[x], nhi[x], y, x) == D_DIV and not (nlo[x] <= 0 - SAT and nlo[y] <= -1)


def ev(n, want, w):
    """The value of n in want, or anywhere if want is -1. With w all 64 bits count."""
    global busy
    k = nk[n]
    out = aft[n]
    if k == NUM:
        d = want if want >= 0 else pick(out, 0)
        number(d, nv[n])
        return d
    if k == VAR:
        r = reg_of(na[n])
        if r >= SLOT:
            d = want if want >= 0 else pick(out, 0)
            if w and ext(n):
                ins(0x63, 1, d, r)
            else:
                move(d, r, 1)
            return d
        return fin(n, r, want, w)
    if k == ARGC:
        d = want if want >= 0 else pick(out, 0)
        ins(0x8b, 0, d, ARGN)
        return d
    if k == ADD or k == SUB or k == MUL:
        return fin(n, math(n, want), want, w)
    if k == DIV or k == MOD:
        x = na[n]
        y = nb[n]
        r = want
        if r < 0 or not free(r, aft[x]):
            r = -1
        if smash(y) and not leaf(x):
            r = pick(aft[x], smash(y))
        if nk[x] == VAR or nk[y] != NUM:
            r = -1 if leaf(x) else r
        if leaf(x) and not leaf(y) and (nk[x] != VAR or reg_of(na[x]) >= SLOT or ext(x)):
            r = pick(aft[x] | uses(y), smash(y))
        v = ev(x, r, 1)
        return fin(n, divide(k, nlo[x], nhi[x], x, y, v, want, out, w), want, w)
    if k == NEG:
        v = wide(n)
        r = ev(na[n], -1, v)
        d = want if want >= 0 else r if free(r, out) else pick(out, 0)
        move(d, r, v)
        ins(0xf7, v, 3, d)
        if not noov(n):
            trap(0)
        return fin(n, d, want, w)
    if k == ABS:
        v = wide(n)
        r = ev(na[n], -1, v)
        held = busy
        busy |= 1 << r
        d = dest(want, out)
        busy = held
        move(d, r, v)
        ins(0xf7, v, 3, d)
        if not noov(n):
            trap(0)
        ins(0x0f48, v, d, r)
        return fin(n, d, want, w)
    if k == BYTE or k == BUF:
        adr(n)
        d = want if want >= 0 else pick(out, 0)
        mem(0x0fb6, 0, d, 0)
        return d
    if k == TAB:
        adr(n)
        d = want if want >= 0 else pick(out, 0)
        if esz[cur] == 4 and w and nlo[n] < 0:
            mem(0x63, 1, d, 0)
        else:
            mem(0x8b, esz[cur] == 8, d, 0)
        return d
    if k == SEQ:
        gs(na[n])
        return ev(nb[n], want, w)
    if k == COND or k == B2I:
        return either_of(n, want, w)
    if k == CALL:
        call_args(na[n])
        branch_to(CALLS, pbase[nv[n]])
        used_mask(clob[nv[n]])
        return fin(n, RAX, want, w)
    if k == PARSE:
        e = na[n]
        if nk[e] == SEQ:
            gs(na[e])
            e = nb[e]
        move(RDI, reg_of(na[e]), 1)
        branch_to(CALLS, L_PARSE)
        used_mask(R_PARSE)
        return fin(n, RAX, want, w)
    if k == PUTNUM:
        return put_number(n, want)
    if k == MATCH:
        return fin(n, select(n), want, w)
    if k == WRITE:
        write_out(n)
        return RAX
    stop("E99 no code for expression")


def used_mask(m):
    global used
    used |= m


def either_of(n, want, w):
    """A choice between two values."""
    global busy
    c = na[n]
    out = aft[n]
    w = w or wide(n)
    if nk[n] == B2I and nk[c] == CMP:
        s = compare_code(c)
        d = dest(want, out)
        insb(0x0f90 + s, 0, d)
        insb(0x0fb6, d, d)
        return fin(n, d, want, 0)
    # Neither the condition nor an arm may lose a variable that shares the register.
    if want >= 0 and free(want, out):
        d = want
    else:
        d = pick(out, 0)
    f = label()
    e = label()
    jcond(c, 0, f)
    if nk[n] == B2I:
        number(d, 1)
    else:
        ev(nb[n], d, w and nlo[n] < 0 or wide(n))
    branch_to(JMP, e)
    here(f)
    if nk[n] == B2I:
        number(d, 0)
    else:
        ev(nc[n], d, w and nlo[n] < 0 or wide(n))
    here(e)
    if want >= 0 and d != want:
        move(want, d, 1)
        return want
    return d


# ---- conditions
def unsign(c):
    """The unsigned form of a condition."""
    if c == LT:
        return 2
    if c == GE:
        return 3
    if c == LE:
        return 6
    if c == GT:
        return 7
    return c


def octet(n):
    return nlo[n] >= 0 and nhi[n] <= 255


def inverse(d):
    """The number that times the odd number d is 1 modulo 2^64."""
    x = d
    i = 0
    while i < 5:
        x = mul64(x, 2 - mul64(d, x))
        i += 1
    return x


def multiple(n, v):
    """Test x%d==v without dividing: x-v is a multiple k*d exactly if (x-v)/d modulo a power
    of two is at most the largest k there can be. Below or equal then means yes."""
    global busy
    x = na[n]
    d = nv[nb[n]]
    lo = nlo[x]
    hi = nhi[x]
    if d < 3 or not d & (d - 1) or d >= 1 << 31 or v < 0 or v >= d or hi < v:
        return 0
    z = 0
    while not d & 1:
        d >>= 1
        z += 1
    if lo < 0 and v == 0 and z:
        return 0
    w = hi > 2147483647 or lo < -2147483648
    if lo < 0 and not w:
        return 0
    if hi >= SAT:
        hi = 9223372036854775807
    r = ev(x, -1, w)
    held = busy
    busy |= 1 << r
    t = pick(aft[x], 0)
    m = inverse(d)
    top = (hi - v) // nv[nb[n]]
    if v:
        at_mem(r, -1, 0, 0 - v)
        address(t, w)
        r = t
    if w:
        busy |= 1 << t
        u = pick(aft[x], 0)
        number(u, m)
        ins(0x0faf, 1, u, r)
        if v == 0 and lo < 0:
            number(t, top)
            alu(A_ADD, 1, u, t)
            top = 2 * top
        if z:
            ror(1, u, z)
        if small(top):
            alui(A_CMP, 1, u, top)
        else:
            number(t, top)
            alu(A_CMP, 1, u, t)
    else:
        ins(0x69, 0, t, r)
        b4(m)
        if z:
            ror(0, t, z)
        alui(A_CMP, 0, t, top)
    busy = held
    return 1


def ror(w, d, x):
    ins(0xc1, w, 1, d)
    b1(x)


def compare_code(n):
    """Compare and return the condition code for the comparison n."""
    global busy
    x = na[n]
    y = nb[n]
    c = nv[n]
    w = wide(x) or wide(y)
    if nk[y] == NUM:
        v = nv[y]
        if nlo[x] >= 0:
            if v == 1 and (c == GE or c == LT):
                v = 0
                c = NE if c == GE else EQ
            elif v == 0 and (c == GT or c == LE):
                c = NE if c == GT else EQ
        if nk[x] == MOD and (c == EQ or c == NE) and nk[nb[x]] == NUM:
            r = multiple(x, v)
            if r:
                return 6 if c == EQ else 7
        if v == 0 or v == 1 and nk[x] == MOD and nv[nb[x]] == 2 and nlo[na[x]] >= 0:
            if nk[x] == MOD and nk[nb[x]] == NUM and nv[nb[x]] > 1 and not nv[nb[x]] & (nv[nb[x]] - 1) and nv[nb[x]] <= 256 and (c == EQ or c == NE) and nk[na[x]] != BYTE:
                r = ev(na[x], -1, 0)
                if r == RAX:
                    b1(0xa8)
                else:
                    insb(0xf6, 0, r)
                b1(nv[nb[x]] - 1)
                return c ^ v
        if nk[x] == BYTE and v >= 0 and v <= 255:
            adr(x)
            mem(0x80, 0, 7, 0)
            b1(v)
            return unsign(c)
        if nk[x] == TAB and small(v):
            adr(x)
            alui(A_CMP, esz[cur] == 8, MEMO, v)
            return c
        if nk[x] == VAR and reg_of(na[x]) >= SLOT and small(v) and not (w and ext(x)):
            alui(A_CMP, w, reg_of(na[x]), v)
            return c
        r = ev(x, -1, w)
        if v == 0:
            if not (flagr == r and flagn == cn and flagw == w):
                ins(0x85, w, r, r)
            return c
        if small(v):
            alui(A_CMP, w, r, v)
            return c
        held = busy
        busy |= 1 << r
        t = pick(aft[x], 0)
        number(t, v)
        busy = held
        ins(0x3b, w, r, t)
        return c
    # What y may assume can come from a check in x, so x goes first unless it has none.
    if nk[y] == BYTE and octet(x) and not inside(y) or nk[x] == BYTE and octet(y) and not inside(y) and (sure(x) and smooth(nb[x]) or leaf(y)):
        if nk[y] != BYTE:
            # The byte stays in memory.
            t = x
            x = y
            y = t
            c = mirror(c)
        if leaf(x) and not leaf(y) and nk[x] != NUM:
            adr(y)
            r = reg_of(na[x])
            if r < SLOT:
                mem(0x3a, 0, r, 1)
                return unsign(c)
            held = busy
            busy |= 1 << mbase | (1 << mindex if mindex >= 0 else 0)
            t = pick(aft[y], 0)
            busy = held
            b = mbase
            i = mindex
            s = mdisp
            move(t, r, 0)
            at_mem(b, i, 0, s)
            mem(0x3a, 0, t, 1)
            return unsign(c)
        r = ev(x, pick(aft[x] | uses(y), smash(y)), 0)
        held = busy
        busy |= 1 << r
        adr(y)
        mem(0x3a, 0, r, 1)
        busy = held
        return unsign(c)
    if nk[x] == TAB and nk[y] == VAR and reg_of(na[y]) < SLOT and (esz[cur] == 8 or not w) and not (w and ext(y)):
        adr(x)
        mem(0x39, w, reg_of(na[y]), 0)
        return c
    held = busy
    if leaf(x) and not leaf(y) and not (nk[y] == TAB and not inside(y)):
        r = ev(y, -1, w)
        busy |= 1 << r
        s = src2(x, w)
        busy = held
        alu(A_CMP, w, r, s)
        return mirror(c)
    t = -1
    if smash(y) or leaf(x) and nk[x] == VAR and reg_of(na[x]) >= SLOT:
        t = pick(aft[x] | uses(y), smash(y))
    r = ev(x, t, w)
    busy |= 1 << r
    s = src2(y, w)
    busy = held
    alu(A_CMP, w, r, s)
    return c


def jcond(n, sense, l):
    """Jump to l if the condition n has the truth value sense."""
    global qhit, turn
    k = nk[n]
    if k == CMP:
        c = compare_code(n)
        branch_to(c if sense else c ^ 1, l)
        return
    if k == NOT:
        jcond(na[n], not sense, l)
        return
    if k == AND or k == OR:
        if span(n, sense, l):
            return
        if (k == AND) == (sense == 0):
            jcond(na[n], sense, l)
            jcond(nb[n], sense, l)
            return
        s = label()
        jcond(na[n], not sense, s)
        jcond(nb[n], sense, l)
        here(s)
        return
    if k == QUANT:
        held = qhit
        hit = nv[n] == 0
        s = 0
        if hit != sense:
            s = label()
            qhit = s
        else:
            qhit = l
        gs(na[n])
        qhit = held
        if s:
            branch_to(JMP, l)
            here(s)
        return
    stop("E99 no code for condition")


def span(n, sense, l):
    """lo<=x&&x<=hi for constants is one unsigned comparison."""
    a = na[n]
    b = nb[n]
    if nk[n] != AND or nk[a] != CMP or nk[b] != CMP or nk[na[a]] != VAR or nk[na[b]] != VAR or na[na[a]] != na[na[b]] or nk[nb[a]] != NUM or nk[nb[b]] != NUM:
        return 0
    if reg_of(na[na[a]]) >= SLOT or wide(na[a]) or not small(nv[nb[a]]) or not small(nv[nb[b]]):
        return 0
    if nv[a] == LT or nv[a] == LE:
        a = nb[n]
        b = na[n]
    if nv[a] != GE and nv[a] != GT or nv[b] != LE and nv[b] != LT:
        return 0
    lo = nv[nb[a]] + (nv[a] == GT)
    hi = nv[nb[b]] - (nv[b] == LT)
    if lo > hi:
        return 0
    t = pick(aft[na[nb[n]]] | lv(na[a]), 0)
    at_mem(reg_of(na[na[a]]), -1, 0, 0 - lo)
    address(t, 0)
    alui(A_CMP, 0, t, hi - lo)
    branch_to(6 if sense else 7, l)
    return 1


# ---- statements
def gs(n):
    while n:
        one_statement(n)
        n = nx[n]


def halves_kept(n):
    """After v=x/y or v+=x/y the remainder is still in rdx, and the other way round."""
    global dqp
    v = na[n]
    e = nb[n]
    r = reg_of(v)
    if (nk[e] == DIV or nk[e] == MOD) and nk[na[e]] == VAR and nk[nb[e]] == VAR and na[na[e]] == dqx and na[nb[e]] == dqy and dqp >= 0 and r != RAX and r != RDX and r < SLOT and v != dqx and v != dqy and (nk[n] == SET or nv[n] == ADD or nv[n] == SUB) and cn - dqp < 8:
        dqp = cn
    else:
        dqp = -1


def one_statement(n):
    global turn, busy, dqp, dqx, dqy
    k = nk[n]
    v = na[n]
    e = nb[n]
    if k == SET:
        assign_to(v, e, aft[n])
        halves_kept(n)
        return
    if k == OPS:
        operate(n)
        halves_kept(n)
        return
    if k == CNT:
        count_if(n)
        return
    if k == TSET or k == BSET:
        store_at(n)
        return
    if k == IF:
        if nk[nb[n]] == RET and nk[na[nb[n]]] == NUM and not nc[n]:
            jcond(na[n], 1, constant(nv[na[nb[n]]]))
            return
        if choose(n):
            return
        f = label()
        jcond(na[n], 0, f)
        if halves_of(na[n]) and dqp >= 0 and cn - dqp < 8:
            dqp = cn
        gs(nb[n])
        if nc[n]:
            t = label()
            if not ends(nb[n]):
                branch_to(JMP, t)
            here(f)
            gs(nc[n])
            here(t)
        else:
            here(f)
        return
    if k == WHILE:
        t = label()
        f = label()
        branch_to(JMP, f)
        here(t)
        turn += 1
        if halves_of(na[n]):
            dqx = na[na[na[na[n]]]]
            dqy = na[nb[na[na[n]]]]
            dqp = cn
        gs(nb[n])
        here(f)
        jcond(na[n], 1, t)
        turn -= 1
        return
    if k == FOR:
        count_up(n)
        return
    if k == RET:
        give(v)
        return
    if k == FOLDQ:
        jcond(v, not nv[n], qhit)
        return
    if k == EXPR:
        ev(v, -1, 0)
        return
    if k == GUARD:
        jcond(v, 0, TRAP)
        return
    if k == GETARG:
        get_text(n)
        return
    stop("E99 no code for statement")


def assign_to(v, e, out):
    """v = e"""
    r = reg_of(v)
    w = cls(v) == 2
    if not wt[v]:
        return
    if r < SLOT:
        ev(e, r, w)
        return
    d = ev(e, -1, 1)
    move(r, d, 1)


def operate(n):
    """v op= e"""
    global busy, dqo
    v = na[n]
    e = nb[n]
    k = nv[n]
    r = reg_of(v)
    out = aft[n]
    w = wide(n) or nlo[n] < 0 and cls(v) == 2
    held = busy
    home = r
    if r >= SLOT:
        if (k == ADD or k == SUB) and nk[e] == NUM and small(nv[e]):
            alui(A_ADD if k == ADD else A_SUB, 1, r, nv[e])
            if not noov(n):
                trap(0)
            return
        r = pick(out | uses(e), smash(e))
        move(r, home, 1)
        busy |= 1 << r
        w = w or cls(v) == 2 and nlo[n] < 0
    if k == ADD and lea2(n):
        i = lindex
        s = lscale
        c = ldisp
        i = ev(i, -1, w)
        at_mem(r, i, s, c)
        address(r, w)
    elif k == DIV or k == MOD:
        if ext_old(n, v):
            ins(0x63, 1, r, r)
        dqo = v
        d = divide(k, nc[n], nd[n], 0, e, r, r, out & ~(1 << v), w)
        dqo = -1
        if nlo[n] < 0 and cls(v) == 2 and not wide(n):
            ins(0x63, 1, r, d)
        else:
            move(r, d, w or wide(n))
    elif k == MAX or k == MIN:
        if not w and (wide(e) or nc[n] < -2147483648 or nd[n] > 2147483647):
            w = 1
            if ext_old(n, v):
                ins(0x63, 1, r, r)
        s = src2(e, w)
        if s == IMM:
            s = pick(out, 0)
            number(s, simm)
        alu(A_CMP, w, r, s)
        ins(0x0f4c if k == MAX else 0x0f4f, w, r, s)
    elif k == MUL and nk[e] == NUM and small(nv[e]):
        scale(n, r, w)
    else:
        s = src2(e, w)
        if k == MUL:
            ins(0x0faf, w, r, s)
        else:
            alu(A_ADD if k == ADD else A_SUB, w, r, s)
        if not noov(n):
            trap(0)
        elif k != MUL and (w or not wide(e) and nc[n] >= -2147483648 and nd[n] <= 2147483647):
            flags(r, w)
    if home != r:
        move(home, r, 1)
    busy = held


def ext_old(n, v):
    """The old value of v in the update n is negative and has only 32 good bits."""
    return nc[n] < 0 and cls(v) < 2


def scale(n, r, w):
    c = nv[nb[n]]
    if noov(n) and c == 2:
        alu(A_ADD, w, r, r)
    elif noov(n) and (c == 3 or c == 5 or c == 9):
        at_mem(r, r, 1 if c == 3 else 2 if c == 5 else 3, 0)
        address(r, w)
    elif noov(n) and c > 0 and not c & (c - 1):
        shift(4, w, r, log2(c))
    else:
        ins(0x6b if tiny(c) else 0x69, w, r, r)
        if tiny(c):
            b1(c)
        else:
            b4(c)
        if not noov(n):
            trap(0)


def count_if(n):
    """if c v++"""
    v = na[n]
    c = nb[n]
    r = reg_of(v)
    w = wide(n) or nlo[n] < 0 and cls(v) == 2
    if nk[c] == CMP and noov(n):
        s = compare_code(c)
        if s == 2:
            alui(A_ADC, w, r, 0)
        elif s == 3:
            alui(A_SBB, w, r, -1)
        else:
            t = pick(aft[n] | 1 << v, 0)
            insb(0x0f90 + s, 0, t)
            insb(0x0fb6, t, t)
            ins(1, w, t, r)
        return
    f = label()
    jcond(c, 0, f)
    alui(A_ADD, w, r, 1)
    if not noov(n):
        trap(0)
    here(f)


def store_at(n):
    """t[i] op= e, or one byte of a buffer."""
    global busy
    k = nk[n]
    e = nc[n]
    op = nv[n]
    w = k == TSET and esz[cur] == 8
    held = busy
    r = -1
    first = not leaf(e)
    far = w or (op == MAX or op == MIN) and wide(e)
    if first and late_index(n):
        r = ev(e, -1, far)
        busy |= 1 << r
        adr(n)
    elif first:
        # Index first. It must survive the value.
        adr_held(n, e)
        b = mbase
        i = mindex
        s = mscale
        c = mdisp
        r = ev(e, -1, far)
        busy |= 1 << r
        at_mem(b, i, s, c)
    else:
        adr(n)
        if nk[e] == VAR:
            b = mbase
            i = mindex
            s = mscale
            c = mdisp
            busy |= 1 << b | (1 << i if i >= 0 else 0)
            r = ev(e, -1, far)
            busy |= 1 << r
            at_mem(b, i, s, c)
        elif not small(nv[e]) or op == MUL or op == MAX or op == MIN or op == DIV or op == MOD:
            b = mbase
            i = mindex
            s = mscale
            c = mdisp
            busy |= 1 << b | (1 << i if i >= 0 else 0)
            r = pick(aft[n], 0)
            number(r, nv[e])
            busy |= 1 << r
            at_mem(b, i, s, c)
    if k == BSET:
        if r < 0:
            mem(0xc6, 0, 0, 0)
            b1(nv[e])
        else:
            mem(0x88, 0, r, 1)
    elif not op:
        if r < 0:
            mem(0xc7, w, 0, 0)
            b4(nv[e])
        else:
            mem(0x89, w, r, 0)
    elif op == ADD or op == SUB:
        if r < 0:
            alui(A_ADD if op == ADD else A_SUB, w, MEMO, nv[e])
        else:
            mem(1 if op == ADD else 0x29, w, r, 0)
        if not noov(n):
            trap(0)
    elif op == MAX or op == MIN:
        t = pick(aft[n], 0)
        if wide(e) and not w:
            mem(0x63, 1, t, 0)
            ins(0x3b, 1, t, r)
        else:
            mem(0x8b, w, t, 0)
            ins(0x3b, w, t, r)
        ins(0x0f4c if op == MAX else 0x0f4f, w, t, r)
        mem_again(w, t)
    elif op == MUL:
        mem(0x0faf, w, r, 0)
        if not noov(n):
            trap(0)
        mem(0x89, w, r, 0)
    else:
        stop("E09 a table word takes = += -= *= max= and min=")
    busy = held


def mem_again(w, t):
    mem(0x89, w, t, 0)


def term(n):
    """The part of an index that needs a register, or a number."""
    split(nb[n], sure(n))
    return gterm if gterm else nb[n]


def adr_held(n, e):
    """The address for the store n, in registers that computing e leaves alone."""
    global busy
    adr(n)
    i = mindex
    if i >= 0 and (smash(e) >> i & 1 or not free(i, aft[term(n)])):
        t = pick(aft[term(n)] | uses(e), smash(e))
        b = mbase
        s = mscale
        c = mdisp
        move(t, i, 1)
        at_mem(b, t, s, c)
        i = t
    busy |= 1 << mbase | (1 << i if i >= 0 else 0)


def count_up(n):
    """for v = lo to hi"""
    global turn, busy
    v = na[n]
    e = nb[n]
    c = nc[n]
    step = nv[n] >> 1
    more = nv[n] & 1
    r = reg_of(v)
    w = cls(v) == 2 or wide(c) or wide(e)
    if wide(e) and r < SLOT:
        ev(e, r, 1)
    else:
        assign_to(v, e, aft[n])
    top = label()
    test = label()
    end = label()
    if lanes(n):
        return
    if not nlo[c] + more > nhi[e]:
        branch_to(JMP, test)
    here(top)
    turn += 1
    gs(nd[n])
    turn -= 1
    alui(A_ADD, w, r, step)
    if nhi[n] >= SAT:
        # The last turn was the last number.
        branch_to(0, end)
    here(test)
    s = src2(c, w)
    if s == IMM:
        alui(A_CMP, w, r, simm)
    elif r >= SLOT:
        if s >= SLOT:
            t = pick(aft[n], 0)
            move(t, s, 1)
            s = t
        ins(0x39, w, s, r)
    else:
        alu(A_CMP, w, r, s)
    branch_to(LE if more else LT, top)
    here(end)


def constant(x):
    """The label of code at the end of the procedure that returns x."""
    global rcn
    i = 0
    while i < rcn:
        if rcv[i] == x:
            return rcl[i]
        i += 1
    if rcn >= 64:
        stop("E09 procedure returns too many constants")
    rcv[rcn] = x
    rcl[rcn] = label()
    rcn += 1
    return rcl[rcn - 1]


def give(e):
    """Return the value e."""
    if nk[e] == COND or nk[e] == B2I:
        f = label()
        if nk[e] == B2I:
            jcond(na[e], 0, constant(0))
            number(RAX, 1)
            leave()
            return
        if nk[nc[e]] == NUM:
            jcond(na[e], 0, constant(nv[nc[e]]))
            give(nb[e])
            return
        if nk[nb[e]] == NUM:
            jcond(na[e], 1, constant(nv[nb[e]]))
            give(nc[e])
            return
        jcond(na[e], 0, f)
        give(nb[e])
        here(f)
        give(nc[e])
        return
    if nk[e] == NUM:
        branch_to(JMP, constant(nv[e]))
        return
    ev(e, RAX, 1)
    leave()


def leave():
    take_reg(RAX)
    if frame or cur == pn - 1:
        branch_to(JMP, tail)
    else:
        b1(0xc3)


# ---- calls and the driver's operations
mvd = words(32)
mvs = words(32)
mvn = 0


def arrange():
    """Do the register moves mvd[i] = mvs[i] at once. No target is a slot of another."""
    global mvn
    while mvn:
        i = 0
        while i < mvn:
            j = 0
            while j < mvn and (j == i or mvs[j] != mvd[i]):
                j += 1
            if j == mvn:
                break
            i += 1
        if i < mvn:
            move(mvd[i], mvs[i], 1)
            mvn -= 1
            mvd[i] = mvd[mvn]
            mvs[i] = mvs[mvn]
        elif mvd[0] == mvs[0]:
            mvn -= 1
            mvd[0] = mvd[mvn]
            mvs[0] = mvs[mvn]
        else:
            # Only cycles are left. Swap two registers and rename their readers.
            a = mvd[0]
            b = mvs[0]
            ins(0x87, 1, a, b)
            i = 0
            while i < mvn:
                if mvs[i] == a:
                    mvs[i] = b
                elif mvs[i] == b:
                    mvs[i] = a
                i += 1


def queue(d, s):
    global mvn
    if d != s:
        mvd[mvn] = d
        mvs[mvn] = s
        mvn += 1


def call_args(a):
    """Put the arguments in list a into their registers."""
    global busy
    held = busy
    b = a
    i = 0
    while b:
        e = na[b]
        if nk[e] == VAR and not ext(e):
            queue(argreg(nv[b]), reg_of(na[e]))
            if ty[e] == TXT:
                queue(argreg(nv[b] + 1), reg_of(na[e] + 1))
        else:
            r = ev(e, pick(aft[e], late(nx[b])), 1)
            busy |= 1 << r
            queue(argreg(nv[b]), r)
        i += 1
        b = nx[b]
    arrange()
    busy = held


def late(a):
    m = 0
    while a:
        m |= smash(na[a])
        a = nx[a]
    return m


def argmask(p):
    m = 0
    i = 0
    while i < pargs[p] or i < 2 and psink[p]:
        m |= 1 << argreg(i)
        i += 1
    return m


def select(n):
    """match e { 0 => a, 1 => b, ... } jumps or calls through a table of offsets."""
    global busy, turn
    e = na[n]
    count = nv[n]
    w = wide(e)
    same = uniform(n)
    a = nb[n]
    avoid = argmask(nv[na[a]]) if same else 0
    r = ev(e, pick(aft[e], avoid) if leaf(e) else -1, w)
    if avoid >> r & 1:
        t = pick(aft[e], avoid)
        move(t, r, w)
        r = t
    alui(A_CMP, w, r, count)
    other = label()
    done = label()
    table = label()
    branch_to(3, other)
    held = busy
    busy |= 1 << r
    t = pick(aft[e], avoid)
    b1(0x48 | (t >> 3) << 2)
    b1(0x8d)
    b1((t & 7) << 3 | 5)
    branch_to(REL4, table)
    at_mem(t, r, 1, 0)
    mem(0x0fbf, 1, r, 0)
    alu(A_ADD, 1, r, t)
    if same:
        call_args(na[na[a]])
        ins(0xff, 0, 2, r)
        busy = held
        branch_to(JMP, done)
    else:
        ins(0xff, 0, 4, r)
        busy = held
    if tabn + count > 4096:
        stop("E09 match has too many arms")
    queue_table(table, count)
    while a:
        if same:
            table_arm(pbase[nv[na[a]]])
            used_mask(clob[nv[na[a]]])
        else:
            t = label()
            table_arm(t)
            here(t)
            ev(na[a], RAX, 1)
            branch_to(JMP, done)
        a = nx[a]
    take_reg(RAX)
    here(other)
    ev(nc[n], RAX, 1)
    here(done)
    return RAX


# Tables of labels to place after the code: a label, a count, then the arms.
tab = words(8192)
tabn = 0


def table_arm(l):
    global tabn
    tab[tabn] = l
    tabn += 1


def queue_table(l, n):
    table_arm(l)
    table_arm(n)


def place_tables():
    i = 0
    while i < tabn:
        here(tab[i])
        n = tab[i + 1]
        t = i
        i += 2
        while n:
            branch_to(WORD2, tab[i])
            bext[bn - 1] = tab[t]
            i += 1
            n -= 1


bext = words(NB)


def get_text(n):
    """v = arg(e): its address and its length."""
    v = na[n]
    e = nb[n]
    if nk[e] == NUM:
        alui(A_CMP, 1, ARGN, nv[e])
        trap(LE)
        at_mem(RSP, -1, 0, frame + 8 + nv[e] * 8)
    else:
        r = ev(e, -1, 1)
        ins(0x3b, 1, r, ARGN)
        trap(3)
        at_mem(RSP, r, 3, frame + 8)
    mem(0x8b, 1, RDI, 0)
    if wt[v + 1]:
        branch_to(CALLS, L_SCAN)
        used_mask(R_SCAN)
        queue(reg_of(v + 1), RSI)
    if reg_of(v) != RDI:
        queue(reg_of(v), RDI)
    arrange()


def put_number(n, want):
    """putnum(buffer, at, value) gives the place after the digits."""
    global busy
    g = nv[n]
    o = na[n]
    held = busy
    q = smash(o)
    if q:
        r = ev(nb[n], pick(aft[nb[n]], q), 1)
        busy |= 1 << r
        s = ev(o, RCX, 1)
        move(RAX, r, 1)
    else:
        ev(nb[n], RAX, 1)
        busy |= 1 << RAX
        s = ev(o, -1 if nk[o] == VAR and reg_of(na[o]) < SLOT else RCX, 1)
    if nlo[o] < 0 or nhi[o] > gsize[g]:
        alui(A_CMP, 1, s, gsize[g])
        trap(7)
    at_mem(RSP, s, 0, goff[g])
    address(RDI, 1)
    number(RSI, gsize[g])
    alu(A_SUB, 0, RSI, s)
    lost = R_PUTNUM >> s & 1
    if lost:
        if s > 7:
            b1(0x41)
        b1(0x50 + (s & 7))
    branch_to(CALLS, L_PUT)
    used_mask(R_PUTNUM)
    if lost:
        s = RCX
        b1(0x58 + s)
    busy = held
    alu(A_ADD, 0, RAX, s)
    return fin(n, RAX, want, 0)


def write_out(n):
    """write(file, buffer, start, count)"""
    g = nv[n]
    s = nb[n]
    c = nc[n]
    if nk[na[n]] != NUM or nk[s] != NUM or nv[s] < 0 or nv[s] > gsize[g]:
        stop("E09 write takes a number for the file and the start")
    room = gsize[g] - nv[s]
    ev(c, RDX, 1)
    if nlo[c] < 0 or nhi[c] > room:
        alui(A_CMP, 1, RDX, room)
        trap(7)
    at_mem(RSP, -1, 0, goff[g] + nv[s])
    address(RSI, 1)
    number(RDI, nv[na[n]])
    branch_to(CALLS, L_WRITE)
    used_mask(R_WRITE)


# ---- procedures
def sink():
    """A procedure whose only call passes parse64(x) can take x and parse it on entry. Then
    all arms of the driver's match pass the same argument."""
    n = 1
    while n < nn:
        if nk[n] == CALL and na[n]:
            a = na[n]
            p = nv[n]
            e = na[a]
            if psites[p] == 1 and pargs[p] == 1 and nk[e] == PARSE and nk[na[e]] == VAR:
                na[a] = na[e]
                psink[p] = 1
        n += 1


def compile_proc():
    """Code for the current procedure."""
    global busy, starved, frame, slots, spills, spilled, tail, used, turn, rcn, mvn
    main = cur == pn - 1
    busy = 0
    turn = 0
    rcn = 0
    mvn = 0
    used = 0
    slots = 0
    if ptab[cur] >= 0:
        v = cur * 64 + ptab[cur]
        esz[cur] = 4 if vl[v] >= -2147483648 and vh[v] <= 2147483647 else 8
        slots = (tbsize * esz[cur] + 63) // 64 * 64
    v = 0
    s = 0
    while v < pvars[cur]:
        if vty[cur * 64 + v] != VOID and vreg[cur * 64 + v] >= 16 and wt[v]:
            vreg[cur * 64 + v] = 16 + s
            s += 1
        v += 1
    spills = slots
    spilled = s
    frame = slots + s * 8
    if main:
        v = 0
        while v < gn:
            goff[v] = frame
            frame += (gsize[v] + 7) // 8 * 8
            v += 1
        if bclear:
            frame = (frame + 63) // 64 * 64
            slots = frame
    tail = L_EXIT if main else label()
    here(L_MAIN if main else pbase[cur])
    if frame:
        alui(A_SUB, 1, RSP, frame)
    if ptab[cur] >= 0 or (main and bclear):
        number(RAX, slots)
        branch_to(CALLS, L_ZERO)
        used_mask(1)
    if psink[cur]:
        branch_to(CALLS, L_PARSE)
        used_mask(R_PARSE)
        if entry & 1:
            move(reg_of(0), RAX, 1)
    else:
        v = 0
        while v < pargs[cur]:
            if (entry >> v) & 1:
                queue(reg_of(v), argreg(v))
            v += 1
        arrange()
    # Registers that are read before they are written start at zero.
    v = pargs[cur]
    while v < pvars[cur]:
        if (entry >> v) & 1 and vty[cur * 64 + v] != VOID:
            if reg_of(v) >= SLOT:
                ins(0xc7, 1, 0, reg_of(v))
                b4(0)
            else:
                number(reg_of(v), 0)
        v += 1
    v = 0
    while v < pvars[cur]:
        if vty[cur * 64 + v] != VOID and wt[v]:
            take_reg(reg_of(v))
        v += 1
    gs(pbody[cur])
    v = 0
    while v < rcn:
        here(rcl[v])
        number(RAX, rcv[v])
        if v == rcn - 1:
            finish()
        else:
            leave()
        v += 1
    if not rcn:
        finish()


def finish():
    """The end of a procedure. A jump to the next byte goes away."""
    global bn
    if frame and cur != pn - 1:
        if bn and bat[bn - 1] == cn and bkind[bn - 1] == JMP and blab[bn - 1] == tail:
            bn -= 1
            l = ln - 1
            while l > 8 and l > ln - 4096:
                if lat[l] == cn and lbn[l] > bn:
                    lbn[l] = bn
                l -= 1
        here(tail)
        alui(A_ADD, 1, RSP, frame)
        b1(0xc3)
    elif cur == pn - 1:
        branch_to(JMP, tail)
    elif rcn:
        b1(0xc3)


def forced_out():
    """Too few registers: the least used variable moves to the frame."""
    b = -1
    v = 0
    while v < pvars[cur]:
        if vty[cur * 64 + v] != VOID and vreg[cur * 64 + v] < 16 and wt[v] and (b < 0 or wt[v] < wt[b]):
            b = v
        v += 1
    if b < 0:
        stop("E09 procedure needs too many registers")
    forced[b] = 1


def translate():
    """Compile every procedure, callees first."""
    global cur, starved, cn, bn, ln, tabn
    sink()
    p = 0
    while p < pn:
        pbase[p] = label()
        p += 1
    p = 0
    while p < pn:
        ranges(p)
        improve(p)
        v = 0
        while v < 64:
            forced[v] = 0
            v += 1
        while 1:
            allocate()
            starved = 0
            c = cn
            b = bn
            l = ln
            t = tabn
            compile_proc()
            if not starved:
                break
            forced_out()
            cn = c
            bn = b
            ln = l
            tabn = t
        clob[p] = used | argmask(p) | 1
        p += 1
    place_tables()


# ---- the image
IMG = 1048576
img = octets(IMG)
imn = 0
bsz = words(NB)
bpos = words(NB)


def base_size(k):
    if k == CALLS:
        return 5
    if k == REL4:
        return 4
    return 2


def address_of(l):
    """The place of label l. bpos[i] is the number of branch bytes before branch i."""
    return lat[l] + bpos[lbn[l]]


def relax():
    """Every jump starts short and grows until all of them reach."""
    i = 0
    while i < bn:
        bsz[i] = base_size(bkind[i])
        i += 1
    more = 1
    while more:
        more = 0
        s = 0
        i = 0
        while i < bn:
            bpos[i] = s
            s += bsz[i]
            i += 1
        bpos[bn] = s
        i = 0
        while i < bn:
            k = bkind[i]
            if bsz[i] == 2 and k <= JMP:
                d = address_of(blab[i]) - (bat[i] + bpos[i] + 2)
                if not tiny(d):
                    bsz[i] = 5 if k == JMP else 6
                    more = 1
            i += 1


def o1(x):
    global imn
    if imn >= IMG:
        stop("E07 image is too large")
    img[imn] = x & 255
    imn += 1


def o4(x):
    o1(x)
    o1(asr(x, 8))
    o1(asr(x, 16))
    o1(asr(x, 24))


def o8(x):
    o4(x)
    o4(asr(x, 32))


def lay():
    """Copy the code with its branches in place."""
    i = 0
    b = 0
    while i < cn or b < bn:
        if b < bn and bat[b] == i:
            k = bkind[b]
            d = address_of(blab[b])
            if k == WORD2:
                d -= address_of(bext[b])
                if d < -32768 or d > 32767:
                    stop("E07 image is too large")
                o1(d)
                o1(asr(d, 8))
            else:
                d -= i + bpos[b] + bsz[b]
                if k == CALLS:
                    o1(0xe8)
                    o4(d)
                elif k == REL4:
                    o4(d)
                elif bsz[b] == 2:
                    o1(0xeb if k == JMP else 0x70 + k)
                    o1(d)
                elif k == JMP:
                    o1(0xe9)
                    o4(d)
                else:
                    o1(0x0f)
                    o1(0x80 + k)
                    o4(d)
            b += 1
        else:
            o1(code[i])
            i += 1


def crc_byte(c, x):
    c ^= x
    i = 0
    while i < 8:
        c = c >> 1 ^ (0x82f63b78 if c & 1 else 0)
        i += 1
    return c


def fold(n):
    """The multiplier that moves a CRC past n bytes: x^(8n-33) mod P, bits reversed."""
    k = 1
    i = 8 * n - 33
    while i:
        k *= 2
        if k >> 32:
            k ^= 0x11edc6f41
        i -= 1
    r = 0
    while i < 32:
        r = r << 1 | k & 1
        k >>= 1
        i += 1
    return r


def patch(i, n, x):
    while n:
        img[i] = x & 255
        x = asr(x, 8)
        i += 1
        n -= 1


def seal():
    """The ELF header, the trailer and the checksum in three lanes."""
    global imn
    while (imn + 4) % 24:
        o1(0)
    o4(0x314e524b)
    n = imn // 3
    size = imn + 4
    patch(0, 8, 0x10102464c457f)
    patch(16, 8, 0x1003e0003)
    patch(24, 8, HEAD + RT_START)
    patch(32, 8, 64)
    patch(52, 8, 0x100380040)
    patch(64, 8, 0x500000001)
    patch(96, 8, size)
    patch(104, 8, size)
    patch(112, 8, 4096)
    patch(HEAD + RT_LANE, 4, n)
    patch(HEAD + RT_FOLD, 8, fold(2 * n))
    patch(HEAD + RT_FOLD + 8, 8, fold(n))
    c = 0xffffffff
    i = 0
    while i < imn:
        c = crc_byte(c, img[i])
        i += 1
    o4(c ^ 0xffffffff)


HEAD = 120


def image():
    """The whole program: header, support code, procedures, tables."""
    global imn, cn
    place_support()
    translate()
    relax()
    imn = 0
    lay()
    seal()


# ---- choices without a jump
cmps = words(4)
cmpn = 0


def chain(c):
    """Collect the comparisons of a conjunction in cmps."""
    global cmpn
    if nk[c] == AND:
        return chain(na[c]) and chain(nb[c])
    if nk[c] != CMP or cmpn >= 3 or not smooth(na[c]) or not smooth(nb[c]):
        return 0
    cmps[cmpn] = c
    cmpn += 1
    return 1


def smooth(n):
    """Code for the expression n has no trap, no jump and no slow division."""
    k = nk[n]
    if k == NUM or k == VAR:
        return 1
    if k == ADD or k == SUB or k == MUL:
        return noov(n) and smooth(na[n]) and smooth(nb[n])
    if k == NEG or k == ABS:
        return noov(n) and smooth(na[n])
    if k == BYTE or k == TAB:
        return sure(n) and smooth(nb[n])
    if k == MOD and nk[nb[n]] == NUM and nlo[na[n]] >= 0:
        return smooth(na[n]) and plan(MOD, nlo[na[n]], nhi[na[n]], nb[n], na[n]) == D_AND
    return 0


def varied(n):
    """The comparison depends on data rather than on a loop counter."""
    k = nk[n]
    if k == BYTE or k == TAB:
        return 1
    if k == ADD or k == SUB or k == MUL or k == CMP or k == MOD:
        return varied(na[n]) or varied(nb[n])
    return 0


def arm_ok(a, v):
    if not a or nx[a] or nk[a] != SET and nk[a] != OPS or na[a] != v or not smooth(nb[a]):
        return 0
    return nk[a] == SET or (nv[a] == ADD or nv[a] == SUB) and noov(a)


def arm_value(a, w, fresh):
    """The value an arm would store, in a register of its own if fresh."""
    v = na[a]
    e = nb[a]
    r = reg_of(v)
    if nk[a] == SET:
        if fresh and nk[e] == VAR:
            t = pick(aft[a], 0)
            return ev(e, t, w)
        return ev(e, -1, w)
    if nk[e] == NUM and small(nv[e]):
        t = pick(aft[a], 0)
        at_mem(r, -1, 0, nv[e] if nv[a] == ADD else 0 - nv[e])
        address(t, w)
        return t
    s = ev(e, -1, w)
    held(s)
    if nv[a] == ADD:
        t = s if own(s, a) else pick(aft[a], 0)
        at_mem(r, s, 0, 0)
        address(t, w)
        return t
    t = pick(aft[a], 0)
    move(t, r, w)
    alu(A_SUB, w, t, s)
    return t


def held(r):
    global busy
    busy |= 1 << r


def own(r, a):
    """The register r belongs to no variable that is still read."""
    return not ((occ(aft[a] | uses(nb[a]) | 1 << na[a]) | barred) >> r) & 1


barred = 0


def choose(n):
    """if c v=e else v=f, or if c t[i]=e, by conditional moves. It pays when the outcome of
    the condition is hard to predict."""
    global cmpn, busy, barred
    a = nb[n]
    b = nc[n]
    if not turn or not nv[n] or not a or nx[a] or b and nx[b]:
        return 0
    cmpn = 0
    if not chain(na[n]):
        return 0
    m = cmpn
    i = 0
    while i < m and not varied(cmps[i]):
        i += 1
    if i == m:
        return 0
    if nk[a] == TSET and not b and not nv[a] and m == 1 and sure(a) and smooth(nc[a]) and esz[cur] == 4:
        before = busy
        busy |= occ(uses(na[n]) | uses(nb[a]) | uses(nc[a]))
        s = ev(nc[a], -1, 0)
        held(s)
        t = pick(aft[n], 0)
        held(t)
        adr(a)
        mem(0x8b, 0, t, 0)
        c = compare_code(cmps[0])
        ins(0x0f40 + c, 0, t, s)
        adr(a)
        mem(0x89, 0, t, 0)
        busy = before
        return 1
    v = na[a]
    if nk[a] == TSET or not arm_ok(a, v) or b and not arm_ok(b, v) or reg_of(v) >= SLOT:
        return 0
    before = busy
    barred = occ(uses(na[n]) | uses(nb[a]) | 1 << v | (uses(nb[b]) if b else 0))
    busy |= barred
    w = cls(v) == 2
    r = reg_of(v)
    t = arm_value(a, w, b or m > 1)
    held(t)
    u = r
    if b:
        u = arm_value(b, w, 0)
        held(u)
    i = 0
    while i < m:
        c = compare_code(cmps[i])
        i += 1
        if i == m and not b:
            ins(0x0f40 + c, w, r, t)
        else:
            ins(0x0f40 + (c ^ 1), w, t, u)
    if b:
        move(r, t, w)
    busy = before
    return 1


# ---- sixteen bytes at a time
xinv = 0
xfree = 0
xkeep = 0
xreg = words(NN)


def sse(p, op, r, m):
    """An instruction on xmm registers with prefix p."""
    b1(p)
    ins(0x0f00 | op, 0, r, m)


# The variable that a loop over bytes gives each byte, and the byte.
hbyte = -1
hnode = 0
# How many registers keep constant bytes, and whether the first turn is special.
xcount = 0
xfirst = 0


def feed(n):
    """The byte that the operand n reads."""
    return hnode if nk[n] == VAR and na[n] == hbyte else n


def stream(n, v, loop):
    """The byte s[v+k], one per turn."""
    n = feed(n)
    if nk[n] != BYTE or not sure(n) or na[n] + 1 != lenslot or not offset2(nb[n], v):
        return 0
    k = offset2(nb[n], v) - 1000000
    return nlo[loop] + k >= -16 and nsy[loop] + k <= 0 and nlo[loop] >= 0


def level(n, v, loop):
    """A byte that stays the same over the loop."""
    k = nk[n]
    if k == NUM:
        return nv[n] >= 0 and nv[n] <= 255
    if (uses(n) & changes_of(loop)):
        return 0
    if k == VAR:
        return octet(n)
    return k == BYTE and sure(n) and smooth(nb[n])


def opening(c, v, loop):
    """The condition c tells the first turn from the others: 1 if it holds then, else 2."""
    a = na[c]
    b = nb[c]
    k = nv[c]
    if nk[c] != CMP or nk[a] != VAR or na[a] != v or nk[b] != NUM or nk[nb[loop]] != NUM:
        return 0
    x = nv[b] - nv[nb[loop]]
    if x == 0 and (k == EQ or k == LE) or x == 1 and k == LT:
        return 1
    return 2 if x == 0 and (k == NE or k == GT) or x == 1 and k == GE else 0


def pairable(a, b, v, loop):
    global xcount
    if not stream(a, v, loop):
        t = a
        a = b
        b = t
    if not stream(a, v, loop):
        return 0
    if stream(b, v, loop):
        return 1
    xcount += 1
    return level(b, v, loop)


def wideable(c, v, loop):
    """Sixteen turns of the condition c can be tested at once."""
    global xfirst
    if nk[c] == AND or nk[c] == OR:
        return wideable(na[c], v, loop) and wideable(nb[c], v, loop)
    if nk[c] != CMP:
        return 0
    if opening(c, v, loop):
        xfirst = 1
        return 1
    return pairable(na[c], nb[c], v, loop)


def spread(c, v, loop):
    """Fill registers with the constant bytes of the condition c."""
    global xkeep
    if nk[c] == ABS:
        c = na[c]
    if nk[c] != CMP and nk[c] != SUB:
        spread(na[c], v, loop)
        spread(nb[c], v, loop)
        return
    if opening(c, v, loop):
        return
    n = nb[c]
    if stream(n, v, loop):
        n = na[c]
        if stream(n, v, loop):
            return
    if nk[n] == NUM:
        t = pick(aft[loop] | xuses, 0)
        number32(t, nv[n] * 0x1010101)
    else:
        r = ev(n, -1, 0)
        t = r if free(r, aft[loop] | xuses) else pick(aft[loop] | xuses, 0)
        ins(0x69, 0, t, r)
        b4(0x1010101)
    xkeep -= 1
    xreg[n] = xkeep
    sse(0x66, 0x6e, xkeep, t)
    sse(0x66, 0x70, xkeep, xkeep)
    b1(0)


def number32(d, x):
    if d >= 8:
        b1(0x41)
    b1(0xb8 | d & 7)
    b4(x)


# The variables a wide loop still reads.
xuses = 0


def lane(n, v, loop, e, r):
    """The operand n as a register that must not change."""
    global xfree
    if stream(n, v, loop):
        n = feed(n)
        x = xfree
        xfree += 1
        b1(0xf3)
        at_mem(e, r, 0, offset2(nb[n], v) - 1000000)
        mem(0x0f6f, 0, x, 0)
        return x
    return xreg[n]


def test16(c, v, loop, e, r):
    """A register whose bytes are all ones where the condition c holds, or where it fails if
    xinv is set."""
    global xinv, xfree
    k = nk[c]
    if k == AND or k == OR:
        a = test16(na[c], v, loop, e, r)
        i = xinv
        b = test16(nb[c], v, loop, e, r)
        j = xinv
        if k == OR:
            # Compute the negation of a disjunction as a conjunction.
            i ^= 1
            j ^= 1
        if i and j:
            sse(0x66, 0xeb, a, b)
            xinv = 1
        elif i:
            sse(0x66, 0xdf, a, b)
            xinv = 0
        elif j:
            sse(0x66, 0xdf, b, a)
            sse(0x66, 0x6f, a, b)
            xinv = 0
        else:
            sse(0x66, 0xdb, a, b)
            xinv = 0
        if k == OR:
            xinv ^= 1
        xfree = a + 1
        return a
    k = opening(c, v, loop)
    if k:
        a = xfree
        xfree += 1
        sse(0x66, 0x6f, a, FIRST)
        xinv = k == 2
        return a
    x = na[c]
    y = nb[c]
    k = nv[c]
    if not stream(x, v, loop):
        x = nb[c]
        y = na[c]
        k = mirror(k)
    a = lane(x, v, loop, e, r)
    b = lane(y, v, loop, e, r)
    if k == EQ or k == NE:
        sse(0x66, 0x74, a, b)
        xinv = k == NE
    else:
        # x>=y is max(x,y)==x and x<=y is min(x,y)==x.
        t = xfree
        xfree += 1
        sse(0x66, 0x6f, t, a)
        sse(0x66, 0xde if k == GE or k == LT else 0xda, t, b)
        sse(0x66, 0x74, a, t)
        xinv = k == LT or k == GT
    xfree = a + 1
    return a


FIRST = 8
ZEROS = 9
TOTAL = 10


def tail_mask(n):
    """Set xmm7 to ones for the turns that are left. Flags tell of the index after the block."""
    g = pick(aft[n] | xuses, 0)
    b1(0x48 | (g >> 3) << 2)
    b1(0x8d)
    b1((g & 7) << 3 | 5)
    branch_to(REL4, L_MASK)
    b1(0xf3)
    at_mem(g, lindexr, 0, 0)
    mem(0x0f6f, 0, 7, 0)


lindexr = 0
# What a sum adds in each turn besides bytes, and how often it counts them.
xplus = 0
xeach = 0


def addend(e, v, loop):
    """The value e is a byte, the distance of two bytes, or a byte and a number."""
    global xplus, xeach
    k = nk[e]
    xplus = 0
    if (k == ADD or k == SUB) and nk[nb[e]] == NUM and small(nv[nb[e]]) and stream(na[e], v, loop):
        xplus = nv[nb[e]] if k == ADD else 0 - nv[nb[e]]
        return na[e]
    if k == ABS and nk[na[e]] == SUB and pairable(na[na[e]], nb[na[e]], v, loop):
        return e
    return e if stream(e, v, loop) else 0


def lanes(n):
    """A counted loop over a text that counts, adds or looks for the first, 16 bytes a turn."""
    global busy, xfree, xkeep, xinv, hbyte, hnode, xcount, xfirst, xuses, lindexr, xeach
    v = na[n]
    s = nd[n]
    c = nc[n]
    more = nv[n] & 1
    hbyte = -1
    xcount = 0
    xfirst = 0
    if nv[n] >> 1 != 1 or not s or not still[n] or lenslot < 0 or reg_of(v) >= SLOT or cls(v) == 2 or wide(c) or reg_of(lenslot - 1) >= SLOT:
        return 0
    if nx[s]:
        if nk[s] != SET or not stream(nb[s], v, n) or (aft[n] >> na[s]) & 1:
            return 0
        hnode = nb[s]
        hbyte = na[s]
        s = nx[s]
        if nx[s] or nk[s] == OPS and na[s] == hbyte:
            return 0
    k = nk[s]
    x = 0
    acc = -1
    xeach = 1
    if k == CNT:
        x = nb[s]
        acc = s
    elif k == IF and not nc[s] and nb[s] and not nx[nb[s]]:
        x = na[s]
        acc = nb[s]
        if nk[acc] == RET:
            if likely(x, 1) or hbyte >= 0 and (uses(na[acc]) >> hbyte) & 1:
                return 0
            acc = -1
        elif nk[acc] == OPS and nv[acc] == ADD and nk[nb[acc]] == NUM and small(nv[nb[acc]]):
            xeach = nv[nb[acc]]
            if xeach < 0 or xeach > 32767:
                return 0
            k = CNT
        else:
            return 0
    elif k == FOLDQ:
        x = na[s]
        if likely(x, not nv[s]):
            return 0
    elif k == OPS and nv[s] == ADD:
        acc = s
        x = addend(nb[s], v, n)
    if not x or acc >= 0 and (not noov(acc) or reg_of(na[acc]) >= SLOT or acc != s and na[acc] == v):
        return 0
    if k != OPS and not wideable(x, v, n) or xcount > 5:
        return 0
    r = reg_of(v)
    before = busy
    end = label()
    compare_bound(n, r)
    branch_to(GT if more else GE, end)
    xuses = uses(x) | (uses(hnode) if hbyte >= 0 else 0) | 1 << v
    busy |= occ(xuses) | 1 << r
    if acc >= 0:
        busy |= 1 << reg_of(na[acc])
    xkeep = 16
    if k != OPS or nk[x] == ABS:
        spread(x, v, n)
    if k == OPS and xplus:
        g = pick(aft[n] | xuses, 0)
        if nk[c] == NUM:
            number(g, nv[c] + more)
        else:
            move(g, src2(c, 1), 1)
            if more:
                alui(A_ADD, 1, g, 1)
        alu(A_SUB, 1, g, r)
        ins(0x69, 1, g, g)
        b4(xplus)
        alu(A_ADD, cls(na[acc]) == 2, reg_of(na[acc]), g)
    if xfirst:
        g = pick(aft[n] | xuses, 0)
        number(g, 255)
        sse(0x66, 0x6e, FIRST, g)
    # The index runs up to zero from below, so its sign tells when the text ends.
    e = pick(aft[n] | xuses, 0)
    busy |= 1 << e
    if nk[c] == NUM:
        at_mem(reg_of(lenslot - 1), -1, 0, nv[c] + more)
        address(e, 1)
        alui(A_SUB, 1, r, nv[c] + more)
    else:
        b = src2(c, 1)
        if b >= SLOT:
            b = ev(c, e, 1)
        at_mem(reg_of(lenslot - 1), b, 0, more)
        if b == e:
            alu(A_SUB, 1, r, b)
            address(e, 1)
        else:
            address(e, 1)
            alu(A_SUB, 1, r, b)
        if more:
            alui(A_SUB, 1, r, 1)
    top = label()
    lindexr = r
    if acc >= 0:
        add_lanes(n, k, x, v, e, r, acc, top)
    else:
        found = label()
        here(top)
        xfree = 0
        a = test16(x, v, n, e, r)
        g = pick(aft[n] | xuses, 0)
        sse(0x66, 0xd7, g, a)
        if k == FOLDQ and nv[s]:
            xinv ^= 1
        if xinv:
            alui(A_XOR, 0, g, 65535)
        ins(0x85, 0, g, g)
        branch_to(NE, found)
        if xfirst:
            sse(0x66, 0xef, FIRST, FIRST)
        alui(A_ADD, 1, r, 16)
        branch_to(LT, top)
        branch_to(JMP, end)
        here(found)
        ins(0x0fbc, 0, g, g)
        alu(A_ADD, 1, r, g)
        if k == FOLDQ:
            branch_to(LT, qhit)
        else:
            branch_to(GE, end)
            if nk[c] == NUM:
                alui(A_ADD, 1, r, nv[c] + more)
            else:
                alu(A_ADD, 1, r, src2(c, 1))
                if more:
                    alui(A_ADD, 1, r, 1)
            busy = before
            give(na[nb[s]])
    here(end)
    busy = before
    return 1


def add_lanes(n, k, x, v, e, r, acc, top):
    """The loop that adds up lanes, then the total."""
    global xfree
    two = 0
    b = ZEROS
    sse(0x66, 0xef, ZEROS, ZEROS)
    sse(0x66, 0xef, TOTAL, TOTAL)
    here(top)
    xfree = 0
    if k == CNT:
        a = test16(x, v, n, e, r)
        if xinv:
            sse(0x66, 0x74, 7, 7)
            sse(0x66, 0xdf, a, 7)
    elif nk[x] == ABS:
        x = na[x]
        y = nb[x]
        x = na[x]
        if not stream(x, v, n):
            y = x
            x = nb[na[nb[acc]]]
        a = lane(x, v, n, e, r)
        b = lane(y, v, n, e, r)
        if b >= xkeep:
            sse(0x66, 0x6f, 1, b)
            b = 1
        two = 1
    else:
        a = lane(x, v, n, e, r)
    if xfirst:
        sse(0x66, 0xef, FIRST, FIRST)
    full = label()
    alui(A_ADD, 1, r, 16)
    branch_to(LE, full)
    tail_mask(n)
    sse(0x66, 0xdb, a, 7)
    if two:
        sse(0x66, 0xdb, b, 7)
    here(full)
    sse(0x66, 0xf6, a, b)
    sse(0x66, 0xd4, TOTAL, a)
    ins(0x85, 1, r, r)
    branch_to(LT, top)
    sse(0x66, 0x70, a, TOTAL)
    b1(0xee)
    sse(0x66, 0xd4, a, TOTAL)
    g = pick(aft[n] | xuses, 0)
    sse(0x66, 0x7e, a, g)
    if k == CNT:
        # Each match added 255, whose inverse modulo 2^32 is 0xfefefeff.
        ins(0x69, 0, g, g)
        b4(signed4(0xfefefeff * xeach))
    v = na[acc]
    alu(A_ADD, cls(v) == 2, reg_of(v), g)


def signed4(x):
    x &= 0xffffffff
    return x - (1 << 32) if x > 2147483647 else x


def likely(c, sense):
    """The condition c is probably sense in most turns, so the loop ends early."""
    k = nk[c]
    if k == CMP:
        return nv[c] == NE if sense else nv[c] == EQ
    if k == AND or k == OR:
        if (k == AND) == (sense == 1):
            return likely(na[c], sense) and likely(nb[c], sense)
        return likely(na[c], sense) or likely(nb[c], sense)
    return 0


def compare_bound(n, r):
    c = nc[n]
    w = cls(na[n]) == 2 or wide(c) or wide(nb[n])
    s = src2(c, w)
    if s == IMM:
        alui(A_CMP, w, r, simm)
    else:
        alu(A_CMP, w, r, s)
