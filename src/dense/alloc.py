# ---- operand shapes. Liveness and code generation ask these same questions, so a value
# stays in its register until the instruction that reads it.
RAX = 0
RCX = 1
RDX = 2
RBX = 3
RSP = 4
RBP = 5
RSI = 6
RDI = 7

aft = words(NN)
ig = words(64)
noreg = words(64)
wt = words(64)
vreg = words(65536)
forced = words(64)
pref = words(64 * 16)
pva = words(4096)
pvb = words(4096)
pvw = words(4096)
npv = 0
clob = words(NP)
esz = words(NP)
depth = 0
qout = 0
lbase = 0
lindex = 0
lscale = 0
ldisp = 0
gterm = 0
gdisp = 0
mmul = 0
mshift = 0


def wide(n):
    """The value needs 64 bits."""
    return nlo[n] < -2147483648 or nhi[n] > 2147483647


def noov(n):
    """The operation at n cannot overflow."""
    return nlo[n] > 0 - SAT and nhi[n] < SAT


def cls(v):
    """0 for a nonnegative variable of 31 bits, 1 for one of 32 bits, 2 for 64 bits."""
    v += cur * 64
    if vl[v] >= 0 and vh[v] <= 2147483647:
        return 0
    return 1 if vl[v] >= -2147483648 and vh[v] <= 2147483647 else 2


def leaf(n):
    return nk[n] == VAR or nk[n] == NUM or nk[n] == ARGC


def lv(n):
    """The variables a leaf reads."""
    if nk[n] == VAR:
        return (3 if ty[n] == TXT else 1) << na[n]
    return 0


def linear(n, s):
    """Add s times n to base + index*2^scale + disp, if one address can hold it."""
    global lbase, lindex, lscale, ldisp
    k = nk[n]
    if k == NUM:
        ldisp += nv[n] * s
        return small(ldisp)
    if k == ADD and noov(n):
        return linear(na[n], s) and linear(nb[n], s)
    if k == MUL and noov(n) and nk[nb[n]] == NUM and nv[nb[n]] > 0:
        c = nv[nb[n]] * s
        if c == 2 or c == 4 or c == 8:
            return linear(na[n], c)
    if s == 1 and not lbase:
        lbase = n
        return 1
    if lindex:
        return 0
    lindex = n
    lscale = 0 if s == 1 else 1 if s == 2 else 2 if s == 4 else 3
    return 1


def lea(n):
    """n is a sum that one address computes."""
    global lbase, lindex, lscale, ldisp
    lbase = 0
    lindex = 0
    lscale = 0
    ldisp = 0
    if nk[n] != ADD or not noov(n) or not linear(n, 1):
        return 0
    if not lbase and lscale == 1 and nk[lindex] == VAR:
        # 2x+c is x+x+c.
        lbase = lindex
        lscale = 0
    return lbase


def lea2(n):
    """The update n adds a scaled or shifted sum to its variable in one instruction."""
    global lbase, lindex, lscale, ldisp
    lbase = 1
    lindex = 0
    lscale = 0
    ldisp = 0
    return nv[n] == ADD and noov(n) and not leaf(nb[n]) and linear(nb[n], 1) and lindex and (lscale or ldisp)


def split(n, sure):
    """An index as a register term and a displacement. An unproved index stays whole."""
    global gterm, gdisp
    gterm = n
    gdisp = 0
    if not sure:
        return
    if nk[n] == NUM:
        gterm = 0
        gdisp = nv[n]
    elif nk[n] == ADD and nk[nb[n]] == NUM and noov(n) and nlo[na[n]] >= 0 and small(nv[nb[n]]):
        gterm = na[n]
        gdisp = nv[nb[n]]


def sure(n):
    """The index of the byte or word read or written at n needs no check."""
    i = nb[n]
    k = nk[n]
    if k == BYTE:
        return nlo[i] >= 0 and nsy[i] <= -1 and na[n] + 1 == lenslot
    return nlo[i] >= 0 and nhi[i] < (tbsize if k == TAB or k == TSET else gsize[na[n]])


# Ways to divide.
D_AND = 1
D_SHIFT = 2
D_MAGIC = 3
D_HIGH = 4
D_DIV = 5
D_STEP = 6
# The dividend can be negative and wide.
D_BIAS = 7
D_SIGN = 8


def plan(k, lo, hi, y, x):
    """How to compute a value in lo..hi divided by node y. x is the dividend's node or 0."""
    global mmul, mshift
    if nk[y] == NUM and nv[y] > 1:
        d = nv[y]
        if lo >= 0 and not d & (d - 1):
            return D_AND if k == MOD else D_SHIFT
        if k == MOD and lo >= 0 and hi < 2 * d and d < 1 << 30:
            return D_STEP
        big = most(hi, 0 - lo)
        if d < 1 << 31 and big < SAT // d // 2:
            # The smallest shift whose rounding error stays below one part in d.
            s = 1
            while s < 62:
                m = (1 << s) // d + 1
                if (m * d - (1 << s)) * big < 1 << s and (1 << s) > d:
                    if satmul(m, big) < SAT:
                        mmul = m
                        mshift = s
                        return D_MAGIC
                    break
                s += 1
        if d < 1 << 31 and lo < 0 and not d & (d - 1):
            return D_BIAS
        if d < 1 << 31:
            high(d)
            return D_HIGH if lo >= 0 else D_SIGN
    if k == MOD and x and nk[x] == ADD and lo >= 0 and nsy[na[x]] <= -1 and nsy[nb[x]] <= -1 and nk[y] == VAR and na[y] == lenslot:
        return D_STEP
    return D_DIV


def high(d):
    """The multiplier ceil(2^(64+s)/d) for a dividend below 2^63, by long division."""
    global mmul, mshift
    s = 0
    while (2 << s) < d:
        s += 1
    q = 0
    r = 1
    i = 0
    while i < 64 + s:
        q = shl(q, 1)
        r *= 2
        if r >= d:
            q += 1
            r -= d
        i += 1
    mmul = wrap(q + 1)
    mshift = s


def mention(n):
    if nk[n] == VAR:
        v = na[n]
        wt[v] += 1 << (3 * least(depth, 6))
        if ty[n] == TXT:
            wt[v + 1] += 1 << (3 * least(depth, 6))


def like(v, w, x):
    """v and w would like one register."""
    global npv
    if npv < 4096:
        pva[npv] = v
        pvb[npv] = w
        pvw[npv] = x << (3 * least(depth, 6))
        npv += 1


def define(v, out, same):
    """v is written while the variables in out are live. same may share its register."""
    m = out & ~(1 << v)
    if same >= 0:
        m &= ~(1 << same)
    ig[v] |= m
    w = 0
    while m >> w:
        if (m >> w) & 1:
            ig[w] |= 1 << v
        w += 1


def bar(m, regs):
    """The variables in m stay out of regs."""
    w = 0
    while m >> w:
        if (m >> w) & 1:
            noreg[w] |= regs
        w += 1


def two(x, y, out):
    """Operands x then y, read together by an instruction after which out is live."""
    m = out
    if x and leaf(x):
        m |= lv(x)
        mention(x)
    if y and leaf(y):
        m |= lv(y)
        mention(y)
    if x and leaf(x):
        aft[x] = m
    if y and leaf(y):
        aft[y] = m
    if y and not leaf(y):
        m = lx(y, m)
    if x and not leaf(x):
        m = lx(x, m)
    return m


def spoils(how):
    """The division needs rax and rdx."""
    return how == D_HIGH or how == D_SIGN or how == D_DIV


def divides(k, lo, hi, x, y, out):
    """Registers that a division spoils."""
    how = plan(k, lo, hi, y, x)
    if spoils(how):
        bar(out, 5)
    if how == D_DIV:
        bar(lv(y), 5)
    if (how == D_HIGH and k == MOD or how == D_SIGN) and x:
        bar(lv(x), 5)


R_PARSE = 0xc7
R_PUTNUM = 0x1c7
R_WRITE = 0xfc7
R_SCAN = 0xc3


def args(a, out):
    """The arguments of a call in list a."""
    m = out
    b = a
    while b:
        if leaf(na[b]):
            m |= lv(na[b])
            mention(na[b])
        b = nx[b]
    return args2(a, m)


def args2(a, m):
    if not a:
        return m
    e = na[a]
    m2 = args2(nx[a], m)
    if leaf(e):
        aft[e] = m2
        return m2
    return lx(e, m2)


def uniform(n):
    """Every arm of a match calls a procedure with the same variables."""
    a = nb[n]
    p = na[a]
    while a:
        e = na[a]
        if nk[e] != CALL:
            return 0
        x = na[e]
        y = na[p]
        while x and y:
            if nk[na[x]] != VAR or nk[na[y]] != VAR or na[na[x]] != na[na[y]] or ty[na[x]] != ty[na[y]]:
                return 0
            x = nx[x]
            y = nx[y]
        if x or y:
            return 0
        a = nx[a]
    return 1


def lx(n, out):
    """Backward over an expression whose result is complete when out is live."""
    global qout
    aft[n] = out
    k = nk[n]
    if leaf(n):
        mention(n)
        return out | lv(n)
    if k == ADD and lea(n):
        x = lbase
        y = lindex
        return two(x, y, out)
    if k == DIV or k == MOD:
        a = na[n]
        divides(k, nlo[a], nhi[a], a, nb[n], out)
        if leaf(a) and nk[a] == VAR and plan(k, nlo[a], nhi[a], nb[n], a) == D_DIV:
            pref[na[a] * 16] += 2
        return two(a, nb[n], out)
    if k == ADD or k == SUB or k == MUL or k == CMP:
        return two(na[n], nb[n], out)
    if k == NEG or k == ABS:
        return two(na[n], 0, out)
    if k == AND or k == OR:
        m = lx(nb[n], out)
        return lx(na[n], out | m)
    if k == NOT or k == B2I:
        return lx(na[n], out)
    if k == COND:
        m = arm(nb[n], out)
        m |= arm(nc[n], out)
        return lx(na[n], m)
    if k == BYTE:
        split(nb[n], sure(n))
        v = na[n]
        x = 1 << (3 * least(depth, 6))
        wt[v] += x
        m = 1 << v
        if not sure(n):
            m |= 2 << v
            wt[v + 1] += x
        return two(gterm, 0, out | m)
    if k == TAB or k == BUF:
        split(nb[n], sure(n))
        return two(gterm, 0, out)
    if k == SEQ:
        m = out | lv(nb[n])
        aft[nb[n]] = m
        mention(nb[n])
        return ls(na[n], m)
    if k == QUANT:
        held = qout
        qout = out
        m = ls(na[n], out)
        qout = held
        return m
    if k == CALL:
        bar(out, clob[nv[n]])
        return args(na[n], out)
    if k == PARSE:
        bar(out, R_PARSE)
        e = na[n]
        if nk[e] == VAR:
            v = na[e]
            m = out | 1 << v
            wt[v] += 1
            pref[v * 16 + RDI] += 4
        else:
            v = na[nb[e]]
            wt[v] += 1
            pref[v * 16 + RDI] += 4
            m = ls(na[e], out | 1 << v)
        return m
    if k == PUTNUM:
        x = na[n]
        m = out | lv(x)
        if leaf(x):
            bar(lv(x), R_PUTNUM)
        bar(out, R_PUTNUM)
        return two(nb[n], x, out)
    if k == MATCH:
        bar(out, 1)
        m = arm(nc[n], out)
        a = nb[n]
        if uniform(n):
            while a:
                bar(out, clob[nv[na[a]]])
                a = nx[a]
            m |= args(na[na[nb[n]]], out)
        else:
            while a:
                m |= arm(na[a], out)
                a = nx[a]
        return two(na[n], 0, m)
    if k == WRITE:
        bar(out, R_WRITE)
        m = two(nc[n], 0, out)
        m = two(nb[n], 0, m)
        return two(na[n], 0, m)
    stop("E99 unknown expression")


def arm(n, out):
    """An expression computed on one branch."""
    if leaf(n):
        aft[n] = out | lv(n)
        mention(n)
        return aft[n]
    return lx(n, out)


def ls(n, out):
    """Backward over a statement list."""
    if not n:
        return out
    return lstatement(n, ls(nx[n], out))


def lstatement(n, out):
    global depth
    aft[n] = out
    k = nk[n]
    v = na[n]
    e = nb[n]
    if k == SET:
        same = -1
        if nk[e] == VAR:
            same = na[e]
            like(v, same, 4)
        elif nk[e] == PARSE or nk[e] == CALL:
            pref[v * 16] += 4
        elif (nk[e] == ADD or nk[e] == SUB or nk[e] == MUL) and nk[na[e]] == VAR:
            like(v, na[na[e]], 1)
        elif (nk[e] == DIV or nk[e] == MOD) and nk[na[e]] == VAR:
            like(v, na[na[e]], 1)
        define(v, out, same)
        wt[v] += 1 << (3 * least(depth, 6))
        return arm(e, out & ~(1 << v))
    if k == OPS or k == CNT:
        define(v, out, -1)
        wt[v] += 2 << (3 * least(depth, 6))
        m = out | 1 << v
        if k == CNT:
            return lx(e, m)
        if nv[n] == DIV or nv[n] == MOD:
            how = plan(nv[n], nc[n], nd[n], e, 0)
            if spoils(how):
                bar(m & ~(1 << v), 5)
                bar(lv(e), 5)
                if how == D_HIGH and nv[n] == MOD or how == D_SIGN:
                    noreg[v] |= 5
        if lea2(n):
            return two(lindex, 0, m)
        return arm(e, m)
    if k == TSET or k == BSET:
        split(e, sure(n))
        return two(gterm, nc[n], out)
    if k == IF:
        m = ls(nb[n], out) | ls(nc[n], out)
        return lx(na[n], m)
    if k == WHILE:
        depth += 1
        m = lx(na[n], out)
        m = lx(na[n], out | ls(nb[n], m))
        ls(nb[n], m)
        depth -= 1
        return m
    if k == FOR:
        depth += 1
        m = out | 1 << v | lv(nc[n])
        m |= ls(nd[n], m)
        ls(nd[n], m)
        mention(nc[n])
        aft[nc[n]] = m
        aft[n] = m
        define(v, m, na[e] if nk[e] == VAR else -1)
        # The step writes it again while the start value may still be needed.
        define(v, m, -1)
        wt[v] += 2 << (3 * least(depth, 6))
        depth -= 1
        if nk[e] == VAR:
            like(v, na[e], 1)
        return arm(e, m & ~(1 << v))
    if k == RET:
        if nk[v] == VAR:
            pref[na[v] * 16] += 2
        return arm(v, 0)
    if k == FOLDQ:
        return lx(v, out | qout)
    if k == EXPR or k == GUARD:
        return lx(v, out)
    if k == GETARG:
        define(v, out | 2 << v, -1)
        define(v + 1, out | 1 << v, -1)
        bar(out & ~(3 << v), R_SCAN)
        pref[v * 16 + RDI] += 4
        pref[v * 16 + 16 + RSI] += 4
        return two(e, 0, out & ~(3 << v))
    stop("E99 unknown statement")


entry = 0
HIGHSAVED = 0xf000


def color():
    """Give each variable a register, the busiest first, or a slot in the frame."""
    n = pvars[cur]
    done = 0
    main = cur == pn - 1
    while 1:
        best = -1
        v = 0
        while v < n:
            if not (done >> v) & 1 and vty[cur * 64 + v] != VOID and (best < 0 or wt[v] > wt[best]):
                best = v
            v += 1
        if best < 0:
            return
        v = best
        done |= 1 << v
        vreg[cur * 64 + v] = 16
        if forced[v] or not wt[v]:
            continue
        taken = noreg[v] | 1 << RSP
        w = 0
        while w < n:
            if (ig[v] >> w) & 1 and (done >> w) & 1 and vreg[cur * 64 + w] < 16:
                taken |= 1 << vreg[cur * 64 + w]
            w += 1
        top = -1
        r = 0
        while r < 16:
            if not (taken >> r) & 1:
                x = pref[v * 16 + r] * 8
                i = 0
                while i < npv:
                    w = -1
                    if pva[i] == v:
                        w = pvb[i]
                    elif pvb[i] == v:
                        w = pva[i]
                    if w >= 0 and (done >> w) & 1 and vreg[cur * 64 + w] == r:
                        x += pvw[i] * 8
                    i += 1
                # A low register saves a prefix byte in 32-bit code.
                x += 40
                if r < 8 and cls(v) < 2:
                    x += 4
                if r == RAX:
                    x -= 6
                if r == RCX or r == RDX:
                    x -= 1
                if (HIGHSAVED >> r) & 1 and not main:
                    x -= 30
                if x > top:
                    top = x
                    vreg[cur * 64 + v] = r
            r += 1


def allocate():
    """Liveness and registers for the current procedure."""
    global npv, depth, entry
    npv = 0
    depth = 0
    v = 0
    while v < 64:
        ig[v] = 0
        noreg[v] = 0
        wt[v] = 0
        v += 1
    v = 0
    while v < 1024:
        pref[v] = 0
        v += 1
    m = (1 << pargs[cur]) - 1
    entry = ls(pbody[cur], 0)
    v = 0
    while v < pvars[cur]:
        if (entry | m) >> v & 1:
            define(v, entry, -1)
        if v < pargs[cur]:
            r = v * 16 + argreg(v)
            pref[r] += 3
        v += 1
    color()


def argreg(i):
    """The register that carries argument word i."""
    if i == 0:
        return RDI
    if i == 1:
        return RSI
    if i == 2:
        return RDX
    if i == 3:
        return RCX
    if i == 4:
        return 8
    if i == 5:
        return 9
    stop("E09 a text task procedure takes at most six words")
