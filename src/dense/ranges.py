# ---- ranges. The state maps each variable to lo..hi and to an upper bound relative to the
# text length. It also says where the value came from: a value that one of the variables in
# LN had at the head of the innermost loop, or one in BL..BH stored since, and then a
# change of DL..DH. SAT stands for no bound.
SAT = 1 << 62
MAXTEXT = 131071
LO = 0
HI = 64
SY = 128
DL = 192
DH = 256
# Up to four facts x+y <= len+s and x+y <= h.
BL = 320
BH = 384
LN = 448
FX = 512
FY = 516
FS = 520
FH = 524
DEAD = 528
FRAME = 529
FRAMES = 200
st = words(FRAME * FRAMES)
fr = 1
# Only the last pass over a loop records what its variables can hold.
rec = 1

nlo = words(NN)
nhi = words(NN)
nsy = words(NN)
nm = words(NN)
vl = words(65536)
vh = words(65536)
prl = words(NP)
prh = words(NP)
rl = 0
rh = 0
rs = 0
qframe = 0
nvars = 0
lenslot = -1


def push():
    global fr
    if fr >= FRAMES:
        stop("E09 procedure nests too deeply")
    fr += 1
    return fr - 1


def copy(d, s):
    d *= FRAME
    s *= FRAME
    b = 0
    while b < FX:
        i = 0
        while i < nvars:
            st[d + b + i] = st[s + b + i]
            i += 1
        b += 64
    while b < FRAME:
        st[d + b] = st[s + b]
        b += 1


def swap(d):
    """Exchange the current state with frame d."""
    d *= FRAME
    i = 0
    while i < FRAME:
        x = st[i]
        st[i] = st[d + i]
        st[d + i] = x
        i += 1


def least(a, b):
    return a if a < b else b


def most(a, b):
    return a if a > b else b


def caplow(x):
    """A lower bound. SAT itself stands for no upper bound, so no lower bound reaches it."""
    return SAT - 1 if x >= SAT else 0 - SAT if x <= 0 - SAT else x


def caphigh(x):
    return SAT if x >= SAT else 1 - SAT if x <= 0 - SAT else x


def addlow(a, b):
    """A lower bound of a sum. Either side can be a constant of any size."""
    if a <= 0 - SAT or b <= 0 - SAT:
        return 0 - SAT
    return caplow(least(a, SAT - 1) + least(b, SAT - 1))


def addhigh(a, b):
    if a >= SAT or b >= SAT:
        return SAT
    return caphigh(most(a, 1 - SAT) + most(b, 1 - SAT))


def join(d, s):
    """Frame d covers both."""
    d *= FRAME
    s *= FRAME
    if st[s + DEAD]:
        return
    if st[d + DEAD]:
        copy(d // FRAME, s // FRAME)
        return
    i = 0
    while i < nvars:
        st[d + LO + i] = least(st[d + LO + i], st[s + LO + i])
        st[d + HI + i] = most(st[d + HI + i], st[s + HI + i])
        st[d + SY + i] = most(st[d + SY + i], st[s + SY + i])
        st[d + DL + i] = least(st[d + DL + i], st[s + DL + i])
        st[d + DH + i] = most(st[d + DH + i], st[s + DH + i])
        st[d + BL + i] = least(st[d + BL + i], st[s + BL + i])
        st[d + BH + i] = most(st[d + BH + i], st[s + BH + i])
        st[d + LN + i] |= st[s + LN + i]
        i += 1
    i = 0
    while i < 4:
        if st[d + FX + i] != st[s + FX + i] or st[d + FY + i] != st[s + FY + i]:
            st[d + FX + i] = -1
        st[d + FS + i] = most(st[d + FS + i], st[s + FS + i])
        st[d + FH + i] = most(st[d + FH + i], st[s + FH + i])
        i += 1


def forget(v):
    """Drop the facts that mention v."""
    i = 0
    while i < 4:
        if st[FX + i] == v or st[FY + i] == v:
            st[FX + i] = -1
        i += 1


def assign(v, lo, hi, sy):
    lo = caplow(lo)
    hi = caphigh(hi)
    forget(v)
    st[LO + v] = lo
    st[HI + v] = hi
    st[SY + v] = caphigh(sy)
    v += cur * 64
    if rec:
        vl[v] = least(vl[v], lo)
        vh[v] = most(vh[v], hi)


def moved(v, lo, hi):
    """v changed by lo..hi."""
    st[DL + v] = addlow(st[DL + v], lo)
    st[DH + v] = addhigh(st[DH + v], hi)


def reset(v, lo, hi):
    """v now holds a value in lo..hi that has nothing to do with its old one."""
    st[LN + v] = 0
    st[DL + v] = 0
    st[DH + v] = 0
    st[BL + v] = caplow(lo)
    st[BH + v] = caphigh(hi)


lm = 0
ll = 0
lh = 0
bl = 0
bh = 0


def lineage(e):
    """Where the value of the expression e came from."""
    global lm, ll, lh, bl, bh
    k = nk[e]
    if k == SEQ:
        lineage(nb[e])
    elif k == VAR or k == TAB:
        v = na[e]
        lm = st[LN + v]
        ll = st[DL + v]
        lh = st[DH + v]
        bl = st[BL + v]
        bh = st[BH + v]
    elif k == ADD:
        lineage(na[e])
        ll = addlow(ll, nlo[nb[e]])
        lh = addhigh(lh, nhi[nb[e]])
    else:
        lm = 0
        ll = 0
        lh = 0
        bl = nlo[e]
        bh = nhi[e]


def inherit(v):
    """v takes the lineage just computed."""
    st[LN + v] = lm
    st[DL + v] = ll
    st[DH + v] = lh
    st[BL + v] = bl
    st[BH + v] = bh


def blend(v):
    """v kept its value or took the one whose lineage was just computed."""
    st[LN + v] |= lm
    st[DL + v] = least(st[DL + v], ll)
    st[DH + v] = most(st[DH + v], lh)
    st[BL + v] = least(st[BL + v], bl)
    st[BH + v] = most(st[BH + v], bh)


def moves(d, s, v):
    """Take the lineage of v from frame offset s."""
    st[d + DL + v] = st[s + DL + v]
    st[d + DH + v] = st[s + DH + v]
    st[d + BL + v] = st[s + BL + v]
    st[d + BH + v] = st[s + BH + v]
    st[d + LN + v] = st[s + LN + v]


def arith(k, a1, a2, a3, b1, b2, b3):
    """The range of a op b in rl, rh, rs."""
    global rl, rh, rs
    rs = SAT
    if k == ADD:
        rl = addlow(a1, b1)
        rh = addhigh(a2, b2)
        rs = least(addhigh(a3, b2), addhigh(b3, a2))
    elif k == SUB:
        rl = addlow(a1, 0 - b2)
        rh = addhigh(a2, 0 - b1)
        rs = addhigh(a3, 0 - b1)
    elif k == MUL:
        p = satmul(a1, b1)
        q = satmul(a1, b2)
        r = satmul(a2, b1)
        s = satmul(a2, b2)
        rl = least(least(p, q), least(r, s))
        rh = most(most(p, q), most(r, s))
    elif k == DIV:
        rl = least(least(a1, 0 - a2), 0)
        rh = most(most(a2, 0 - a1), 0)
        if a1 >= 0 and b1 >= 0:
            d = most(b1, 1)
            rl = 0
            rh = a2 if a2 >= SAT else a2 // d if a2 > 0 else 0
            rs = a3
            if b2 < SAT and a1 < SAT and b2 > 0:
                rl = a1 // b2
        elif b1 >= 1:
            rl = a1 if a1 <= 0 - SAT else quot(a1, b1) if a1 < 0 else 0
            rh = a2 if a2 >= SAT else quot(a2, b1) if a2 > 0 else 0
    elif k == MOD:
        m = most(b2, 0 - b1)
        if m < SAT:
            m -= 1
        rl = 0 if a1 >= 0 else most(a1, 0 - m)
        rh = 0 if a2 <= 0 else least(a2, m)
        if a1 >= 0:
            rs = a3
            if b1 >= 0:
                rs = least(rs, addhigh(b3, -1))
    elif k == MAX:
        rl = most(a1, b1)
        rh = most(a2, b2)
        rs = most(a3, b3)
    elif k == MIN:
        rl = least(a1, b1)
        rh = least(a2, b2)
        rs = least(a3, b3)


def note(n):
    global rl, rh, rs
    rl = caplow(rl)
    rh = caphigh(rh)
    rs = caphigh(rs)
    nlo[n] = rl
    nhi[n] = rh
    nsy[n] = rs


def bounds(n, size):
    """After a check the index is inside. size 0 means the text length."""
    if size:
        refine(n, 0, size - 1, SAT)
    else:
        refine(n, 0, SAT, -1)


def rng(n):
    """Evaluate n: its range goes to rl, rh, rs and to the node."""
    global rl, rh, rs, qframe
    k = nk[n]
    if k == NUM:
        rl = nv[n]
        rh = rl
        rs = rl
    elif k == VAR:
        v = na[n]
        rl = st[LO + v]
        rh = st[HI + v]
        rs = least(st[SY + v], rh)
    elif k == ADD or k == SUB or k == MUL or k == DIV or k == MOD:
        a = na[n]
        b = nb[n]
        rng(a)
        rng(b)
        arith(k, nlo[a], nhi[a], nsy[a], nlo[b], nhi[b], nsy[b])
        if k == SUB and nk[a] == VAR and nk[b] == VAR and since[na[a]] == na[b] + 1:
            rl = most(rl, 0)
        if k == ADD and nk[a] == VAR and nk[b] == VAR:
            i = 0
            while i < 4:
                if st[FX + i] == na[a] and st[FY + i] == na[b] or st[FX + i] == na[b] and st[FY + i] == na[a]:
                    rs = least(rs, st[FS + i])
                    rh = least(rh, st[FH + i])
                i += 1
        if k == MUL and nk[a] == VAR and nk[b] == VAR and na[a] == na[b]:
            v = na[a]
            rl = 0 if rl < 0 else rl
            if rh >= SAT:
                st[LO + v] = most(st[LO + v], -3037000499)
                st[HI + v] = least(st[HI + v], 3037000499)
    elif k == NEG:
        rng(na[n])
        x = rl
        rl = 0 - rh
        rh = 0 - x
        rs = SAT
    elif k == ABS:
        rng(na[n])
        rh = most(rh, 0 - rl)
        rl = 0 if nlo[na[n]] < 0 else rl
        rs = SAT
    elif k == COND:
        f = cond(na[n])
        rng(nb[n])
        swap(f)
        rng(nc[n])
        join(0, f)
        pop()
        a = nb[n]
        b = nc[n]
        rl = least(nlo[a], nlo[b])
        rh = most(nhi[a], nhi[b])
        rs = most(nsy[a], nsy[b])
    elif k == B2I or k == CMP or k == AND or k == OR or k == NOT:
        f = cond(na[n] if k == B2I else n)
        join(0, f)
        pop()
        rl = 0
        rh = 1
        rs = SAT
    elif k == BYTE:
        rng(nb[n])
        bounds(nb[n], 0 if na[n] + 1 == lenslot else MAXTEXT)
        rl = 1
        rh = 255
        rs = SAT
    elif k == TAB:
        rng(nb[n])
        bounds(nb[n], tbsize)
        rl = st[LO + na[n]]
        rh = st[HI + na[n]]
        rs = SAT
    elif k == BUF:
        rng(nb[n])
        bounds(nb[n], gsize[na[n]])
        rl = 0
        rh = 255
        rs = SAT
    elif k == SEQ:
        listed(na[n])
        rng(nb[n])
    elif k == QUANT:
        held = qframe
        s = push()
        copy(s, 0)
        qframe = push()
        st[qframe * FRAME + DEAD] = 1
        listed(na[n])
        join(0, qframe)
        m = changes(na[n])
        v = 0
        while v < nvars:
            moves(0, s * FRAME, v)
            if (m >> v) & 1:
                reset(v, st[LO + v], st[HI + v])
            v += 1
        pop()
        pop()
        qframe = held
        rl = 0
        rh = 1
        rs = SAT
    elif k == CALL:
        a = na[n]
        while a:
            rng(na[a])
            a = nx[a]
        rl = prl[nv[n]]
        rh = prh[nv[n]]
        rs = SAT
    elif k == PARSE:
        rng(na[n])
        rl = 0 - SAT
        rh = SAT
        rs = SAT
    elif k == PUTNUM:
        rng(na[n])
        rng(nb[n])
        bounds(na[n], gsize[nv[n]])
        rl = most(nlo[na[n]], 0) + 1
        rh = least(gsize[nv[n]], addhigh(nhi[na[n]], 20))
        rs = SAT
    elif k == ARGC:
        rl = 0
        rh = 0x7fffffff
        rs = SAT
    elif k == MATCH:
        rng(na[n])
        f = push()
        copy(f, 0)
        g = push()
        rng(nc[n])
        copy(g, 0)
        lo = rl
        hi = rh
        a = nb[n]
        while a:
            copy(0, f)
            rng(na[a])
            lo = least(lo, rl)
            hi = most(hi, rh)
            join(g, 0)
            a = nx[a]
        copy(0, g)
        pop()
        pop()
        rl = lo
        rh = hi
        rs = SAT
    elif k == WRITE:
        rng(na[n])
        rng(nb[n])
        rng(nc[n])
        rl = 0
        rh = 0
    else:
        stop("E99 unknown expression")
    note(n)


def pop():
    global fr
    fr -= 1


def refine(n, lo, hi, sy):
    """The value of n is also in lo..hi and at most len+sy."""
    k = nk[n]
    if k == ADD and nk[nb[n]] == NUM and nk[na[n]] == VAR:
        c = 0 - nv[nb[n]]
        lo = addlow(lo, c)
        hi = addhigh(hi, c)
        sy = addhigh(sy, c)
        n = na[n]
        k = VAR
    lo = caplow(lo)
    hi = caphigh(hi)
    sy = caphigh(sy)
    if k == VAR:
        v = na[n]
        st[LO + v] = most(st[LO + v], lo)
        st[HI + v] = least(st[HI + v], hi)
        st[SY + v] = least(st[SY + v], sy)
        if st[LO + v] > st[HI + v]:
            st[DEAD] = 1
    if k == ADD and nk[na[n]] == VAR and nk[nb[n]] == VAR:
        fact(na[na[n]], na[nb[n]], sy, hi)


# since[v] is one more than the variable that the loop counter v started from.
since = words(64)


def fact(x, y, sy, hi):
    """x+y is at most hi and at most len+sy."""
    i = 0
    while i < 3 and st[FX + i] >= 0 and not (st[FX + i] == x and st[FY + i] == y):
        i += 1
    if st[FX + i] != x or st[FY + i] != y:
        st[FX + i] = x
        st[FY + i] = y
        st[FS + i] = SAT
        st[FH + i] = SAT
    st[FS + i] = least(st[FS + i], sy)
    st[FH + i] = least(st[FH + i], hi)


def relate(n, c):
    """The comparison n holds with condition c."""
    a = na[n]
    b = nb[n]
    if c == LT or c == LE:
        d = -1 if c == LT else 0
        refine(a, 0 - SAT, addhigh(nhi[b], d), addhigh(nsy[b], d))
        refine(b, addlow(nlo[a], 0 - d), SAT, SAT)
    elif c == GT or c == GE:
        d = -1 if c == GT else 0
        refine(b, 0 - SAT, addhigh(nhi[a], d), addhigh(nsy[a], d))
        refine(a, addlow(nlo[b], 0 - d), SAT, SAT)
    elif c == EQ:
        refine(a, nlo[b], nhi[b], nsy[b])
        refine(b, nlo[a], nhi[a], nsy[a])
    elif nk[b] == NUM:
        if nlo[a] == nv[b]:
            refine(a, nlo[a] + 1, SAT, SAT)
        if nhi[a] == nv[b]:
            refine(a, 0 - SAT, nhi[a] - 1, SAT)


def cond(n):
    """Evaluate a condition. The state is the one where it holds, and the frame returned
    has the one where it fails."""
    k = nk[n]
    if k == CMP:
        rng(na[n])
        rng(nb[n])
        f = push()
        copy(f, 0)
        relate(n, nv[n])
        swap(f)
        relate(n, nv[n] ^ 1)
        swap(f)
        return f
    if k == AND:
        f = cond(na[n])
        g = cond(nb[n])
        join(f, g)
        pop()
        return f
    if k == OR:
        f = cond(na[n])
        swap(f)
        g = cond(nb[n])
        join(0, f)
        copy(f, g)
        pop()
        return f
    if k == NOT:
        f = cond(na[n])
        swap(f)
        return f
    rng(n)
    f = push()
    copy(f, 0)
    return f


def trips(n, base):
    """How often a loop on condition n can start, given the change per turn."""
    k = nk[n]
    if k == AND:
        return least(trips(na[n], base), trips(nb[n], base))
    if k != CMP:
        return SAT
    a = na[n]
    b = nb[n]
    c = 0
    if nk[a] == ADD and nk[nb[a]] == NUM:
        c = nv[nb[a]]
        a = na[a]
    if nk[a] == ADD and nk[na[a]] == VAR and nk[nb[a]] == VAR:
        v = na[na[a]]
        w = na[nb[a]]
    elif nk[a] == VAR:
        v = na[a]
        w = -1
    else:
        return SAT
    k = nv[n]
    # The left side starts at x or above and grows by d or more, or the mirror image.
    if k == LT or k == LE:
        x = st[base + LO + v]
        d = st[DL + v]
        if w >= 0:
            x = addlow(x, st[base + LO + w])
            d = addlow(d, st[DL + w])
        if d >= 1 and nhi[b] < SAT and x > 0 - SAT and unset(v) and (w < 0 or unset(w)):
            return addhigh(most(0, addhigh(nhi[b] - x, 0 - c)) // d, 2)
    if k == GT or k == GE:
        x = st[base + HI + v]
        d = st[DH + v]
        if w >= 0:
            x = addhigh(x, st[base + HI + w])
            d = addhigh(d, st[DH + w])
        if d <= -1 and nlo[b] > 0 - SAT and x < SAT and unset(v) and (w < 0 or unset(w)):
            return addhigh(most(0, addhigh(x - nlo[b], c)) // (0 - d), 2)
    return SAT


def unset(v):
    """In this pass v only moved."""
    return st[BL + v] > st[BH + v] and st[LN + v] == 1 << v


def halves(n, body):
    """while x>0 {... x/=k ...} turns at most 64 times."""
    k = nk[n]
    if k == AND:
        return halves(na[n], body) or halves(nb[n], body)
    if k != CMP or nk[na[n]] != VAR or nlo[nb[n]] < 0 or nv[n] != GT:
        return 0
    v = na[na[n]]
    seen = 0
    while body:
        if nk[body] == OPS and na[body] == v and nv[body] == DIV and nk[nb[body]] == NUM and nv[nb[body]] >= 2 and not seen:
            seen = 1
        elif (changes_of(body) >> v) & 1:
            return 0
        body = nx[body]
    return seen


def lap(n, head):
    """One turn of loop n from the state in frame head. The result is the state at the end
    of the body. For a while loop the frame returned has the state in which it stops."""
    out = 0
    copy(0, head)
    v = 0
    while v < nvars:
        st[DL + v] = 0
        st[DH + v] = 0
        st[BL + v] = SAT
        st[BH + v] = 0 - SAT
        st[LN + v] = 1 << v
        v += 1
    if nk[n] == FOR:
        v = na[n]
        assign(v, nlo[n], nhi[n], nsy[n])
        if nlo[n] > nhi[n]:
            st[DEAD] = 1
        c = nc[n]
        e = nb[n]
        if nk[c] == VAR:
            i = 0
            while i < 4:
                # x+bound has a limit, so x+counter has it too.
                x = -1
                if st[FX + i] == na[c]:
                    x = st[FY + i]
                elif st[FY + i] == na[c]:
                    x = st[FX + i]
                if x >= 0 and x != v:
                    c = (nv[n] & 1) - 1
                    fact(x, v, addhigh(st[FS + i], c), addhigh(st[FH + i], c))
                    break
                i += 1
        since[v] = na[e] + 1 if nk[e] == VAR and not (nm[n] >> na[e]) & 1 else 0
        listed(nd[n])
        since[v] = 0
    else:
        out = cond(na[n])
        listed(nb[n])
    return out


gm = 0
gdl = 0
gdh = 0
gbl = 0
gbh = 0


def family(v):
    """Everything the value of v can come from over any number of turns, from the state at
    the end of one: the head values of the variables in gm or a stored one in gbl..gbh,
    changed by gdl..gdh in each turn."""
    global gm, gdl, gdh, gbl, gbh
    gm = 0
    gdl = st[DL + v]
    gdh = st[DH + v]
    gbl = st[BL + v]
    gbh = st[BH + v]
    todo = st[LN + v]
    while todo:
        u = 0
        while not (todo >> u) & 1:
            u += 1
        gm |= 1 << u
        gdl = least(gdl, st[DL + u])
        gdh = most(gdh, st[DH + u])
        gbl = least(gbl, st[BL + u])
        gbh = most(gbh, st[BH + u])
        todo = (todo | st[LN + u]) & ~gm


def settle(n, mode, b0, h0, turns):
    """Compare the state at the end of a turn with the one at its head. A side is covered by
    the value itself, or by what the value can come from plus a bounded step for every turn.
    Mode 0 grows the head and mode 2 shrinks it. The result tells whether the head covers
    the end in modes 0 and 1, and whether anything shrank in mode 2."""
    ok = mode != 2
    if st[DEAD]:
        return ok
    mod = nm[n]
    v = 0
    while v < nvars:
        if (mod >> v) & 1 and not (nk[n] == FOR and v == na[n]):
            family(v)
            x = least(st[b0 + LO + v], gbl)
            z = most(st[b0 + HI + v], gbh)
            u = 0
            while gm >> u:
                if (gm >> u) & 1:
                    x = least(x, st[b0 + LO + u])
                    z = most(z, st[b0 + HI + u])
                u += 1
            x = addlow(x, satmul(turns, least(gdl, 0)))
            z = addhigh(z, satmul(turns, most(gdh, 0)))
            y = most(least(st[b0 + LO + v], st[LO + v]), x)
            if y < st[h0 + LO + v] and mode != 2:
                ok = 0
                if not mode:
                    st[h0 + LO + v] = y if pace < 3 else 0 - SAT if pace > 6 else x
            if y > st[h0 + LO + v] and mode == 2:
                ok = 1
                st[h0 + LO + v] = y
            y = least(most(st[b0 + HI + v], st[HI + v]), z)
            if y > st[h0 + HI + v] and mode != 2:
                ok = 0
                if not mode:
                    st[h0 + HI + v] = y if pace < 3 else SAT if pace > 6 else z
            if y < st[h0 + HI + v] and mode == 2:
                ok = 1
                st[h0 + HI + v] = y
            y = most(st[b0 + SY + v], st[SY + v])
            if y > st[h0 + SY + v] and mode != 2:
                ok = 0
                if not mode:
                    st[h0 + SY + v] = y if pace < 3 else SAT
            if y < st[h0 + SY + v] and mode == 2:
                ok = 1
                st[h0 + SY + v] = y
        v += 1
    return ok


pace = 0


def turned(n, out, b0, turns):
    """The number of turns of loop n after a lap."""
    if nk[n] == FOR:
        return turns
    turns = trips(na[n], b0)
    if turns > 64 and halves(na[n], nb[n]):
        turns = 64
    pop()
    return turns


def around(n):
    """A loop. Grow the state at its head until it covers the state after a turn, then
    shrink it while it still does. Only then do its nodes and variables keep their ranges."""
    global rec, pace
    k = nk[n]
    turns = SAT
    step = nv[n] >> 1
    if k == FOR:
        rng(nb[n])
        x = rl
        rng(nc[n])
        nlo[n] = x
        nhi[n] = rh if nv[n] & 1 else addhigh(rh, -1)
        nsy[n] = rs if nv[n] & 1 else addhigh(rs, -1)
        if x > 0 - SAT and nhi[n] < SAT:
            turns = most(0, nhi[n] - x) // step + 1
        e = nd[n]
        still[n] = 0
        if e and nk[e] == SET and nk[nb[e]] == BYTE:
            e = nx[e]
        if e and not nx[e] and (nk[e] == CNT or nk[e] == IF or nk[e] == FOLDQ or nk[e] == OPS):
            still[n] = fixed(na[e] if nk[e] == IF or nk[e] == FOLDQ else nb[e], na[n])
        after(n)
    nm[n] = changes_of(n)
    s0 = push()
    head = push()
    keep = push()
    copy(s0, 0)
    v = 0
    while v < nvars:
        if (nm[n] >> v) & 1:
            forget(v)
        v += 1
    copy(head, 0)
    b0 = s0 * FRAME
    h0 = head * FRAME
    held = rec
    rec = 0
    t = 0
    ok = 0
    while not ok:
        turns = turned(n, lap(n, head), b0, turns)
        pace = t
        ok = settle(n, 0, b0, h0, turns)
        t += 1
        if t > 80:
            stop("E99 range analysis did not settle")
    t = 0
    while t < 4:
        copy(keep, head)
        if not settle(n, 2, b0, h0, turns):
            break
        turns = turned(n, lap(n, head), b0, turns)
        t += 1
        if not settle(n, 1, b0, h0, turns):
            copy(head, keep)
            break
    rec = held
    out = lap(n, head)
    if k == WHILE:
        turns = trips(na[n], b0)
        if turns > 64 and halves(na[n], nb[n]):
            turns = 64
        nv[n] = turns < SAT
    # What the head can hold, and the movement over all turns for the loop around this one.
    dead = st[DEAD]
    k0 = keep * FRAME
    v = 0
    while v < nvars:
        moves(k0, b0, v)
        if (nm[n] >> v) & 1:
            y = cur * 64 + v
            if rec and not (k == FOR and v == na[n]):
                vl[y] = least(vl[y], st[h0 + LO + v])
                vh[y] = most(vh[y], st[h0 + HI + v])
            if not dead:
                family(v)
                u = 0
                while gm >> u:
                    if (gm >> u) & 1:
                        st[k0 + LN + v] |= st[b0 + LN + u]
                        st[k0 + DL + v] = least(st[k0 + DL + v], st[b0 + DL + u])
                        st[k0 + DH + v] = most(st[k0 + DH + v], st[b0 + DH + u])
                        st[k0 + BL + v] = least(st[k0 + BL + v], st[b0 + BL + u])
                        st[k0 + BH + v] = most(st[k0 + BH + v], st[b0 + BH + u])
                    u += 1
                st[k0 + BL + v] = least(st[k0 + BL + v], gbl)
                st[k0 + BH + v] = most(st[k0 + BH + v], gbh)
                st[k0 + DL + v] = addlow(least(st[k0 + DL + v], 0), satmul(turns, least(gdl, 0)))
                st[k0 + DH + v] = addhigh(most(st[k0 + DH + v], 0), satmul(turns, most(gdh, 0)))
        v += 1
    copy(0, head)
    if k == WHILE:
        copy(0, out)
        pop()
    v = 0
    while v < nvars:
        moves(0, k0, v)
        v += 1
    if k == FOR:
        after(n)
    pop()
    pop()
    pop()


def after(n):
    """The counter of a finished loop."""
    i = na[n]
    assign(i, nlo[n], addhigh(nhi[n], nv[n] >> 1), SAT)
    reset(i, st[LO + i], st[HI + i])


def dry(n):
    """Reading everything in the expression n now, before any condition in it is known,
    touches only mapped memory: the text with 15 bytes after its end and 16 before it, or
    the table."""
    k = nk[n]
    if k == NUM or k == VAR:
        return 1
    if k == BYTE or k == TAB:
        i = nb[n]
        c = 0
        if nk[i] == ADD and nk[nb[i]] == NUM:
            c = nv[nb[i]]
            i = na[i]
        if nk[i] == NUM:
            return k == TAB and nv[i] >= 0 and nv[i] < tbsize
        if nk[i] != VAR or st[LO + na[i]] < 0 or vh[cur * 64 + na[i]] > 2147483647 or vl[cur * 64 + na[i]] < 0:
            return 0
        i = na[i]
        if k == TAB:
            return st[LO + i] + c >= 0 and st[HI + i] + c < tbsize
        return na[n] + 1 == lenslot and st[LO + i] + c >= -16 and st[SY + i] + c <= 15
    if k == ADD or k == SUB or k == MUL or k == DIV or k == MOD or k == CMP or k == AND or k == OR:
        return dry(na[n]) and dry(nb[n])
    if k == NEG or k == ABS or k == NOT:
        return dry(na[n])
    return 0


def dry_list(n):
    while n:
        k = nk[n]
        if k == SET or k == OPS:
            if not dry(nb[n]):
                return 0
        elif k == TSET:
            i = nb[n]
            if nk[i] != VAR or not dry(nc[n]) or st[LO + na[i]] < 0 or st[HI + na[i]] >= tbsize:
                return 0
        else:
            return 0
        n = nx[n]
    return 1


# What a counted loop reads that does not depend on its counter may be read before it.
still = words(NN)


def fixed(n, v):
    """Everything the expression n reads without the counter v is mapped now."""
    k = nk[n]
    if k == BYTE and not (uses(nb[n]) >> v) & 1:
        return dry(n)
    if k == CMP or k == AND or k == OR or k == ADD or k == SUB:
        return fixed(na[n], v) and fixed(nb[n], v)
    return k != NOT and k != ABS or fixed(na[n], v)


def late_index(n):
    """The index of the store n is one variable, or one plus a number, that the value does
    not change. Then the value comes first and its checks help the index."""
    i = nb[n]
    if nk[i] == ADD and nk[nb[i]] == NUM:
        i = na[i]
    return nk[i] == NUM or nk[i] == VAR and not (inside(nc[n]) >> na[i]) & 1


def changes_of(n):
    """What one statement can write."""
    x = nx[n]
    nx[n] = 0
    m = changes(n)
    nx[n] = x
    return m


def listed(n):
    """Run a statement list."""
    global rl, rh, rs
    while n:
        k = nk[n]
        v = na[n]
        if k == SET:
            e = nb[n]
            rng(e)
            note(n)
            lineage(e)
            assign(v, nlo[n], nhi[n], nsy[n])
            inherit(v)
            if nk[e] == SUB and nk[na[e]] == VAR and na[na[e]] == lenslot and nk[nb[e]] == VAR and na[nb[e]] != v:
                fact(na[nb[e]], v, 0, MAXTEXT)
        elif k == OPS:
            e = nb[n]
            rng(e)
            arith(nv[n], st[LO + v], st[HI + v], least(st[SY + v], st[HI + v]), nlo[e], nhi[e], nsy[e])
            note(n)
            # The old value's range, for the code generator.
            nc[n] = st[LO + v]
            nd[n] = st[HI + v]
            assign(v, rl, rh, rs)
            if nv[n] == ADD:
                moved(v, nlo[e], nhi[e])
            elif nv[n] == SUB:
                moved(v, 0 - nhi[e], 0 - nlo[e])
            elif nv[n] == MAX or nv[n] == MIN:
                lineage(e)
                blend(v)
            else:
                reset(v, rl, rh)
        elif k == CNT:
            f = cond(nb[n])
            join(0, f)
            pop()
            rl = st[LO + v]
            rh = addhigh(st[HI + v], 1)
            rs = addhigh(least(st[SY + v], st[HI + v]), 1)
            note(n)
            assign(v, rl, rh, rs)
            moved(v, 0, 1)
        elif k == TSET:
            i = nb[n]
            e = nc[n]
            if late_index(n):
                rng(e)
                rng(i)
            else:
                rng(i)
                rng(e)
            bounds(i, tbsize)
            lo = st[LO + v]
            hi = st[HI + v]
            if nv[n]:
                arith(nv[n], lo, hi, SAT, nlo[e], nhi[e], SAT)
            else:
                rl = nlo[e]
                rh = nhi[e]
            rs = SAT
            note(n)
            if nv[n] == ADD:
                moved(v, least(nlo[e], 0), most(nhi[e], 0))
            else:
                if nv[n]:
                    rl = most(rl, 0 - SAT)
                    st[BL + v] = least(st[BL + v], rl)
                    st[BH + v] = most(st[BH + v], rh)
                    st[DL + v] = least(st[DL + v], 0)
                    st[DH + v] = most(st[DH + v], 0)
                else:
                    lineage(e)
                    blend(v)
            assign(v, least(lo, nlo[n]), most(hi, nhi[n]), SAT)
        elif k == BSET:
            rng(nb[n])
            rng(nc[n])
            bounds(nb[n], gsize[v])
        elif k == IF:
            nv[n] = dry(na[n]) and dry_list(nb[n]) and dry_list(nc[n])
            f = cond(na[n])
            listed(nb[n])
            swap(f)
            listed(nc[n])
            join(0, f)
            pop()
        elif k == WHILE or k == FOR:
            around(n)
        elif k == RET:
            rng(na[n])
            if not st[DEAD]:
                prl[cur] = least(prl[cur], rl)
                prh[cur] = most(prh[cur], rh)
            st[DEAD] = 1
        elif k == FOLDQ:
            f = cond(na[n])
            if not nv[n]:
                swap(f)
            join(qframe, f)
            pop()
        elif k == EXPR:
            rng(na[n])
        elif k == GUARD:
            cond(na[n])
            pop()
        elif k == GETARG:
            rng(nb[n])
            assign(v + 1, 0, MAXTEXT, SAT)
            reset(v + 1, 0, MAXTEXT)
        else:
            stop("E99 unknown statement")
        n = nx[n]


def ranges(p):
    """Analyse procedure p. Registers start at zero."""
    global cur, nvars, fr, lenslot
    cur = p
    nvars = pvars[p]
    fr = 1
    prl[p] = SAT
    prh[p] = 0 - SAT
    # Upper bounds relative to a length speak of the first text.
    lenslot = -1
    v = 0
    while v < nvars:
        x = v < pargs[p]
        st[LO + v] = 0 - SAT if x else 0
        st[HI + v] = SAT if x else 0
        st[SY + v] = SAT if x else 0
        if x and v and vty[p * 64 + v - 1] == TXT:
            st[LO + v] = 0
            st[HI + v] = MAXTEXT
            st[SY + v] = SAT if lenslot >= 0 else 0
            lenslot = v if lenslot < 0 else lenslot
        vl[p * 64 + v] = st[LO + v]
        vh[p * 64 + v] = st[HI + v]
        st[DL + v] = 0
        st[DH + v] = 0
        st[BL + v] = SAT
        st[BH + v] = 0 - SAT
        st[LN + v] = 1 << v
        since[v] = 0
        v += 1
    i = 0
    while i < 4:
        st[FX + i] = -1
        st[FY + i] = -1
        st[FS + i] = SAT
        st[FH + i] = SAT
        i += 1
    st[DEAD] = 0
    listed(pbody[p])
    if prl[p] > prh[p]:
        prl[p] = 0
        prh[p] = 0
