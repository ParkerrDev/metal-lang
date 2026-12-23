# ---- rewrites of the tree that need the ranges. Each keeps every result and every trap.
changed = 0


def plain(n):
    """An expression that is cheap to repeat and cannot trap."""
    k = nk[n]
    if k == NUM or k == VAR and ty[n] == INT:
        return 1
    return k == ADD and noov(n) and plain(na[n]) and plain(nb[n])


def twin(n):
    """A copy of a plain expression."""
    if nk[n] == ADD:
        return node(ADD, twin(na[n]), twin(nb[n]), 0, 0)
    m = node(nk[n], na[n], 0, 0, nv[n])
    ty[m] = ty[n]
    return m


def var_of(v):
    m = node(VAR, v, 0, 0, 0)
    ty[m] = vty[cur * 64 + v]
    return m


def parts(n):
    """Which of na, nb and nc of an expression hold expressions: bits 0 to 2."""
    k = nk[n]
    if k == ADD or k == SUB or k == MUL or k == DIV or k == MOD or k == CMP or k == AND or k == OR:
        return 3
    if k == NEG or k == ABS or k == NOT or k == B2I or k == PARSE:
        return 1
    if k == COND:
        return 7
    if k == BYTE or k == TAB or k == BUF or k == SEQ:
        return 2
    return 0


def calm(n):
    """The expression always finishes and has no early way out."""
    k = nk[n]
    if k == CALL or k == MATCH or k == PUTNUM or k == WRITE or k == PARSE:
        return 0
    if (k == SEQ or k == QUANT) and not quiet(na[n], k == QUANT):
        return 0
    p = parts(n)
    return (not p & 1 or calm(na[n])) and (not p & 2 or calm(nb[n])) and (not p & 4 or calm(nc[n]))


def quiet(n, inner):
    """The statements always finish, and the only early way out is a trap. inner allows the
    exits of a search that is part of an expression."""
    while n:
        k = nk[n]
        if k == RET or k == EXPR or k == GETARG or k == FOLDQ and not inner:
            return 0
        if k == WHILE and (not nv[n] or not calm(na[n]) or not quiet(nb[n], inner)):
            return 0
        if k == IF and (not calm(na[n]) or not quiet(nb[n], inner) or not quiet(nc[n], inner)):
            return 0
        if k == FOR and (not calm(nb[n]) or not calm(nc[n]) or not quiet(nd[n], inner)):
            return 0
        if (k == SET or k == OPS or k == CNT) and not calm(nb[n]):
            return 0
        if k == TSET and (not calm(nb[n]) or not calm(nc[n])):
            return 0
        if (k == FOLDQ or k == GUARD) and not calm(na[n]):
            return 0
        n = nx[n]
    return 1


reach = 0


def offset(i, v):
    """k if the index i is v+k, or -1."""
    if nk[i] == VAR and na[i] == v:
        return 0
    if nk[i] == ADD and nk[na[i]] == VAR and na[na[i]] == v and nk[nb[i]] == NUM:
        return nv[nb[i]]
    return -1


def touch(i, v):
    global reach
    if nlo[i] >= 0 and nhi[i] >= tbsize:
        reach = most(reach, offset(i, v))


def touches(n, v):
    """The table words v+k that the expression n always reads without a proof."""
    k = nk[n]
    if k == TAB:
        touch(nb[n], v)
    p = parts(n)
    if p & 1:
        touches(na[n], v)
    if p & 2 and k != AND and k != OR and k != COND and k != SEQ:
        touches(nb[n], v)


def always(n, v):
    """The same for statements."""
    while n:
        k = nk[n]
        if k == SET or k == OPS or k == CNT:
            touches(nb[n], v)
        if k == TSET:
            touch(nb[n], v)
            touches(nb[n], v)
            touches(nc[n], v)
        if k == IF:
            touches(na[n], v)
        n = nx[n]


def runs(n, outer):
    """The body of loop n runs at least once whenever the loop is reached."""
    e = nb[n]
    c = nc[n]
    more = nv[n] & 1
    if nlo[c] + more > nhi[e]:
        return 1
    return outer and nk[e] == VAR and na[e] == na[outer] and nk[c] == VAR and nk[nc[outer]] == VAR and na[c] == na[nc[outer]] and (nv[outer] & 1) <= more


def unless_idle(n, outer, g):
    """The condition g, needed only if loop n runs."""
    if runs(n, outer):
        return g
    return node(OR, node(CMP, twin(nc[n]), twin(nb[n]), 0, LT if nv[n] & 1 else LE), g, 0, 0)


def guards(n, outer):
    """A counted loop whose last turn would overrun the table traps before its first turn.
    Nobody can see the difference, and the checks inside are then proved."""
    global reach, changed
    head = n
    last = 0
    while n:
        k = nk[n]
        if k == IF or k == WHILE:
            nb[n] = guards(nb[n], 0)
            within(na[n])
        if k == IF:
            nc[n] = guards(nc[n], 0)
        if k == SET or k == OPS or k == CNT or k == TSET:
            within(nb[n])
        if k == TSET:
            within(nc[n])
        if k == RET or k == FOLDQ or k == EXPR:
            within(na[n])
        if k == FOR:
            nd[n] = guards(nd[n], n)
            if quiet(nd[n], 0) and plain(nb[n]) and nk[nc[n]] == VAR:
                g = 0
                if nv[n] >> 1 == 1:
                    reach = -1
                    always(nd[n], na[n])
                    if reach >= 0:
                        g = node(CMP, twin(nc[n]), num(tbsize - reach - (nv[n] & 1)), 0, LE)
                        g = node(GUARD, unless_idle(n, outer, g), 0, 0, 0)
                m = nd[n]
                b = 0
                c = changes_of(n)
                while m:
                    x = nx[m]
                    if nk[m] == GUARD and not uses(na[m]) & c:
                        if b:
                            nx[b] = x
                        else:
                            nd[n] = x
                        na[m] = unless_idle(n, outer, na[m])
                        nx[m] = g
                        g = m
                    else:
                        b = m
                    m = x
                if g:
                    changed = 1
                    if last:
                        nx[last] = g
                    else:
                        head = g
                    while nx[g]:
                        g = nx[g]
                    nx[g] = n
        last = n
        n = nx[n]
    return head


def within(n):
    """Do it in the loops of an expression."""
    k = nk[n]
    if k == SEQ or k == QUANT:
        na[n] = guards(na[n], 0) if stage == 0 else rework(na[n])
    p = parts(n)
    if p & 1:
        within(na[n])
    if p & 2:
        within(nb[n])
    if p & 4:
        within(nc[n])


stage = 0
swapped = 0


def swap_reads(n, v, k, h):
    """Replace table reads at v+k in the expression n by the variable h."""
    global swapped
    if nk[n] == TAB and nk[nb[n]] != NUM and sure(n) and offset2(nb[n], v) == k + 1000000:
        nk[n] = VAR
        na[n] = h
        nb[n] = 0
        ty[n] = INT
        swapped = 1
        return
    p = parts(n)
    if p & 1:
        swap_reads(na[n], v, k, h)
    if p & 2:
        swap_reads(nb[n], v, k, h)
    if p & 4:
        swap_reads(nc[n], v, k, h)


def offset2(i, v):
    """k+1000000 if the index i is v+k for a number k, or 0."""
    if nk[i] == VAR and na[i] == v:
        return 1000000
    if nk[i] == ADD and nk[na[i]] == VAR and na[na[i]] == v and nk[nb[i]] == NUM and nv[nb[i]] > -100000 and nv[nb[i]] < 100000:
        return nv[nb[i]] + 1000000
    return 0


def carry(n):
    """t[c]=e at the end of a turn is what t[c-1] reads in the next. Keep it in a variable.
    The result is a statement to run before the loop, or 0."""
    global changed, swapped
    v = na[n]
    s = nd[n]
    if nv[n] >> 1 != 1 or not s or not plain(nb[n]) or pvars[cur] > 58:
        return 0
    m = nd[n]
    last = 0
    s = 0
    while m:
        k = nk[m]
        if k == FOR or k == WHILE or k == RET or k == FOLDQ:
            return 0
        if s:
            # Nothing after the store may look at the table.
            if k != SET and k != OPS and k != CNT or sees(nb[m]):
                return 0
        elif k == TSET:
            s = m
        elif (changes_of(m) >> ptab[cur]) & 1:
            return 0
        else:
            last = m
        m = nx[m]
    if not s or nv[s] or not sure(s) or not offset2(nb[s], v) or not last:
        return 0
    k = offset2(nb[s], v) - 1000001
    e = nb[n]
    if nlo[e] + k < 0 or nhi[e] + k >= tbsize:
        return 0
    h = newvar(-1, INT, 1)
    swapped = 0
    m = nd[n]
    while m != s:
        if nk[m] == IF:
            carry_if(m, v, k, h)
        elif nk[m] == SET or nk[m] == OPS or nk[m] == CNT:
            swap_reads(nb[m], v, k, h)
        m = nx[m]
    swap_reads(nc[s], v, k, h)
    if not swapped:
        return 0
    changed = 1
    m = node(SET, h, nc[s], 0, 0)
    nx[last] = m
    nx[m] = s
    nc[s] = var_of(h)
    i = twin(e)
    if k:
        i = binary(ADD, i, num(k))
    return node(SET, h, node(TAB, ptab[cur], i, 0, 0), 0, 0)


def sees(n):
    """The expression n can read the table."""
    k = nk[n]
    if k == NUM or k == VAR or k == ARGC:
        return 0
    if k == TAB or k == SEQ or k == QUANT or not parts(n):
        return 1
    p = parts(n)
    return p & 1 and sees(na[n]) or p & 2 and sees(nb[n]) or p & 4 and sees(nc[n])


def carry_if(m, v, k, h):
    swap_reads(na[m], v, k, h)
    a = nb[m]
    while a:
        if nk[a] == SET or nk[a] == OPS or nk[a] == CNT:
            swap_reads(nb[a], v, k, h)
        a = nx[a]
    a = nc[m]
    while a:
        if nk[a] == SET or nk[a] == OPS or nk[a] == CNT:
            swap_reads(nb[a], v, k, h)
        a = nx[a]


def rising(c, i):
    """c+i, c+i+1 and c+i+2 multiplied."""
    a = binary(MUL, step_of(c, i), step_of(c, i + 1))
    return binary(MUL, a, step_of(c, i + 2))


def step_of(c, i):
    return binary(ADD, var_of(c), num(i)) if i else var_of(c)


def residues(n):
    """for c: v=v*c%d. Residues multiply in any order, so two chains take three factors each.
    The result is a statement list to run before the loop, or 0."""
    global changed
    v = na[n]
    s = nd[n]
    if nv[n] >> 1 != 1 or not s or nx[s] or nk[s] != SET or nk[nb[s]] != MOD or pvars[cur] > 58:
        return 0
    r = na[s]
    m = na[nb[s]]
    d = nb[nb[s]]
    if nk[d] != NUM or nv[d] < 2 or nv[d] > 1 << 30 or nk[m] != MUL or nk[na[m]] != VAR or nk[nb[m]] != VAR:
        return 0
    if na[na[m]] != r or na[nb[m]] != v or nlo[na[m]] < 0 or nhi[na[m]] >= nv[d] or nlo[nb[n]] < 0 or not plain(nb[n]) or not plain(nc[n]):
        return 0
    # The largest factor for which a residue times three factors stays below 2^62.
    k = 1
    while (k + 1) * (k + 1) * (k + 1) < (SAT - 1) // nv[d]:
        k += 1
    if k < 64:
        return 0
    w = newvar(-1, INT, 1)
    more = nv[n] & 1
    a = node(CMP, var_of(v), num(k - 5), 0, LE)
    b = node(CMP, binary(ADD, var_of(v), num(5)), twin(nc[n]), 0, LE if more else LT)
    x = node(SET, r, binary(MOD, binary(MUL, var_of(r), rising(v, 0)), num(nv[d])), 0, 0)
    y = node(SET, w, binary(MOD, binary(MUL, var_of(w), rising(v, 3)), num(nv[d])), 0, 0)
    z = node(OPS, v, num(6), 0, ADD)
    a = node(WHILE, node(AND, a, b, 0, 0), cat(x, cat(y, z)), 0, 0)
    x = node(SET, v, twin(nb[n]), 0, 0)
    y = node(SET, w, num(1), 0, 0)
    z = node(SET, r, binary(MOD, binary(MUL, var_of(r), var_of(w)), num(nv[d])), 0, 0)
    nb[n] = var_of(v)
    changed = 1
    return cat(x, cat(y, cat(a, z)))


def rework(n):
    """The second stage, over statements."""
    head = n
    last = 0
    while n:
        k = nk[n]
        if k == IF or k == WHILE:
            nb[n] = rework(nb[n])
            within(na[n])
        if k == IF:
            nc[n] = rework(nc[n])
        if k == SET or k == OPS or k == CNT or k == TSET:
            within(nb[n])
        if k == TSET:
            within(nc[n])
        if k == RET or k == FOLDQ or k == EXPR:
            within(na[n])
        if k == FOR:
            nd[n] = rework(nd[n])
            g = carry(n) if ptab[cur] >= 0 else 0
            if not g:
                g = residues(n)
            if g:
                if last:
                    nx[last] = g
                else:
                    head = g
                while nx[g]:
                    g = nx[g]
                nx[g] = n
        last = n
        n = nx[n]
    return head


def improve(p):
    """Rewrite procedure p and bring its ranges up to date."""
    global changed, stage
    changed = 0
    stage = 0
    if ptab[p] >= 0:
        pbody[p] = guards(pbody[p], 0)
        if changed:
            ranges(p)
    changed = 0
    stage = 1
    pbody[p] = rework(pbody[p])
    if changed:
        ranges(p)
