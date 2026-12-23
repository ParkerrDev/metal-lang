# ---- storage
NT = 65536
NN = 65536
src = octets(1048580)
srcn = 0
tk = words(NT)
tv = words(NT)
tl = words(NT)
tn = 0
nmat = words(8192)
nmlen = words(8192)
nmn = 0
hsh = words(16384)
eline = 0

# Names met first, in this order, so their numbers are constants.
KEYS = "if else while for return count sum max min any all by abs task short proc let var buf match len argc arg parse64 putnum write main text i64 fail words a"
K_IF = 0
K_ELSE = 1
K_WHILE = 2
K_FOR = 3
K_RETURN = 4
K_COUNT = 5
K_SUM = 6
K_MAX = 7
K_MIN = 8
K_ANY = 9
K_ALL = 10
K_BY = 11
K_ABS = 12
K_TASK = 13
K_SHORT = 14
K_PROC = 15
K_LET = 16
K_VAR = 17
K_BUF = 18
K_MATCH = 19
K_LEN = 20
K_ARGC = 21
K_ARG = 22
K_PARSE = 23
K_PUTNUM = 24
K_WRITE = 25
K_MAIN = 26
K_TEXT = 27
K_I64 = 28
K_FAIL = 29
K_WORDS = 30
KN = 31

TNUM = 1
TNAME = 2


def letter(c):
    return c >= 97 and c <= 122 or c >= 65 and c <= 90 or c == 95


def intern(pos, n):
    """The number of the name pos src[pos:pos+n]."""
    global nmn
    h = 0
    i = 0
    while i < n:
        h = (h * 31 + src[pos + i]) & 16383
        i += 1
    while hsh[h]:
        k = hsh[h] - 1
        if nmlen[k] == n:
            i = 0
            while i < n and src[nmat[k] + i] == src[pos + i]:
                i += 1
            if i == n:
                return k
        h = (h + 1) & 16383
    if nmn >= 8192:
        stop("E02 too many names")
    hsh[h] = nmn + 1
    nmat[nmn] = pos
    nmlen[nmn] = n
    nmn += 1
    return nmn - 1


def lex(i, end):
    """Tokens of src[i:end]. In a thick block `#` is the text length and only // starts a comment."""
    global tn, eline
    line = 1
    thick = 0
    head = 0
    first = 1
    while i < end:
        c = src[i]
        if c == 10:
            line += 1
            i += 1
            first = 1
            if head == 2:
                thick = 1
                head = 0
            continue
        if c == 32 or c == 9 or c == 13:
            i += 1
            continue
        d = src[i + 1]
        if c == 47 and d == 47 or c == 35 and not thick:
            while i < end and src[i] != 10:
                i += 1
            continue
        eline = line
        if tn >= NT - 2:
            stop("E02 source has too many tokens")
        tl[tn] = line
        if c >= 48 and c <= 57:
            v = 0
            while src[i] >= 48 and src[i] <= 57:
                if v > 922337203685477580 or v == 922337203685477580 and src[i] > 55:
                    stop("E13 integer literal out of range")
                v = v * 10 + src[i] - 48
                i += 1
            if letter(src[i]):
                stop("E02 malformed number")
            tk[tn] = TNUM
            tv[tn] = v
        elif letter(c):
            pos = i
            while letter(src[i]) or src[i] >= 48 and src[i] <= 57:
                i += 1
            tk[tn] = TNAME
            tv[tn] = intern(pos, i - pos)
            if first and tv[tn] == K_SHORT:
                head = 1
        else:
            if c < 33 or c > 126:
                stop("E02 unexpected byte in source")
            if c == 125 and first:
                thick = 0
            if c == 123 and head == 1:
                head = 2
            two = 0
            if d == 61 and (c == 61 or c == 33 or c == 60 or c == 62 or c == 43 or c == 45 or c == 42 or c == 47 or c == 37):
                two = 1
            if c == d and (c == 38 or c == 124 or c == 43 or c == 45 or c == 46):
                two = 1
            i += 1
            if two:
                c |= d << 8
                i += 1
                if c == 0x2e2e and src[i] == 61:
                    c = 0x3d2e2e
                    i += 1
            tk[tn] = c
        tn += 1
        first = 0


# ---- nodes
NUM = 1
VAR = 2
ADD = 3
SUB = 4
MUL = 5
DIV = 6
MOD = 7
NEG = 8
ABS = 9
CMP = 10
AND = 11
OR = 12
NOT = 13
COND = 14
BYTE = 15
TAB = 16
BUF = 17
SEQ = 18
QUANT = 19
CALL = 20
PARSE = 21
PUTNUM = 22
ARGC = 23
MATCH = 24
B2I = 25
SET = 32
OPS = 33
CNT = 34
TSET = 35
BSET = 36
IF = 37
WHILE = 38
FOR = 39
RET = 40
FOLDQ = 41
EXPR = 42
GETARG = 43
WRITE = 44
ARM = 45
MAX = 46
MIN = 47
GUARD = 48

INT = 0
BOOL = 1
TXT = 2
VOID = 3

nk = words(NN)
na = words(NN)
nb = words(NN)
nc = words(NN)
nd = words(NN)
nv = words(NN)
nx = words(NN)
nl = words(NN)
ty = words(NN)
nn = 1

# ---- procedures. Variables of procedure p are p*64 .. p*64+61.
NP = 1024
pname = words(NP)
pbody = words(NP)
pvars = words(NP)
pargs = words(NP)
psites = words(NP)
psite = words(NP)
ptab = words(NP)
pn = 0
cur = 0
vname = words(65536)
vty = words(65536)
vmut = words(65536)
# ---- globals
gname = words(64)
gsize = words(64)
goff = words(64)
bclear = 0
gn = 0

at = 0
lim = 0
dense = 0
txname = -1
tbname = -1
tbsize = 0
txslot = -1
opened = 0
result = 0
lastreg = -1


def node(k, a, b, c, v):
    global nn
    if nn >= NN:
        stop("E02 procedure is too large")
    n = nn
    nn += 1
    nk[n] = k
    na[n] = a
    nb[n] = b
    nc[n] = c
    nv[n] = v
    nl[n] = eline
    if k == CMP or k == AND or k == OR or k == NOT or k == QUANT:
        ty[n] = BOOL
    return n


def num(v):
    return node(NUM, 0, 0, 0, v)


def peek(k):
    global eline
    if at + k >= lim:
        return 0
    if not k:
        eline = tl[at]
    return tk[at + k]


def word(k):
    """The name number at the cursor plus k, or -1."""
    if at + k < lim and tk[at + k] == TNAME:
        return tv[at + k]
    return -1


def take(c):
    global at
    if peek(0) != c:
        stop("E02 unexpected token")
    at += 1


def got(c):
    global at
    if peek(0) == c:
        at += 1
        return 1
    return 0


def key(k):
    global at
    if peek(0) and word(0) == k:
        at += 1
        return 1
    return 0


def newvar(name, t, mut):
    v = pvars[cur]
    if v >= 61:
        stop("E09 procedure has too many variables")
    pvars[cur] = v + 1
    vname[cur * 64 + v] = name
    vty[cur * 64 + v] = t
    vmut[cur * 64 + v] = mut
    return v


def find(name):
    v = pvars[cur] - 1
    while v >= 0:
        if vname[cur * 64 + v] == name:
            return v
        v -= 1
    return -1


def one(name):
    """The letter of a one-letter register name, or 0."""
    if name >= 0 and nmlen[name] == 1:
        c = src[nmat[name]]
        if c >= 97 and c <= 122 and name != txname and name != tbname:
            return c
    return 0


def reg(name):
    """A register is bound on its first mention, in letter order."""
    c = one(name)
    if not c:
        stop("E02 short procedure expects a register from a to z")
    v = find(name)
    if v >= 0:
        return v
    d = 97
    while d < c:
        v = pvars[cur] - 1
        while v >= 0 and not (vname[cur * 64 + v] >= 0 and nmlen[vname[cur * 64 + v]] == 1 and src[nmat[vname[cur * 64 + v]]] == d):
            v -= 1
        if v < 0 and not (txname >= 0 and src[nmat[txname]] == d and nmlen[txname] == 1 or tbname >= 0 and src[nmat[tbname]] == d and nmlen[tbname] == 1):
            stop("E02 short procedure must bind the lowest free register")
        d += 1
    return newvar(name, INT, 1)


# What vmut says of a loop's register: it is counting, or its last loop is over.
COUNTING = 2
COUNTED = 3


# The registers of the open loop statements. Those from rbase on are inside the innermost reduction.
lopen = words(256)
lsp = 0
rbase = 0


def enter(n):
    """The body of the loop statement n begins."""
    global lsp
    if lsp > 250:
        stop("E09 loops nest too deeply")
    lopen[lsp] = na[n]
    lopen[lsp + 1] = na[nd[n]] if nd[n] else na[n]
    lsp += 2


def closing():
    """A bare expression comes after every loop statement that is still open."""
    i = rbase
    while i < lsp:
        vmut[cur * 64 + lopen[i]] = COUNTED
        i += 1


def counter(name):
    """The register of a loop header. It has no other use in the procedure."""
    k = pvars[cur]
    v = reg(name)
    if v < k and vmut[cur * 64 + v] != COUNTED:
        stop("E02 a loop needs a register of its own")
    vmut[cur * 64 + v] = COUNTED
    return v


def readable(v):
    if vmut[cur * 64 + v] == COUNTED:
        stop("E02 a loop register has no value outside its loop")
    return v


def writable(v):
    if vmut[cur * 64 + v] >= COUNTING:
        stop("E02 a loop register is read-only")
    return v


def need(n, t):
    if ty[n] != t:
        if t == BOOL:
            stop("E12 expected a condition")
        stop("E12 expected an integer")
    return n


def cat(p, q):
    """Statement list p then q."""
    if not p:
        return q
    n = p
    while nx[n]:
        n = nx[n]
    nx[n] = q
    return p


def small(v):
    return v > -2147483648 and v < 2147483648


def binary(k, a, b):
    need(a, INT)
    need(b, INT)
    if nk[a] == NUM and nk[b] == NUM and small(nv[a]) and small(nv[b]):
        x = nv[a]
        y = nv[b]
        if k == ADD:
            return num(x + y)
        if k == SUB:
            return num(x - y)
        if k == MUL:
            return num(x * y)
    if k == SUB and nk[b] == NUM:
        nv[b] = 0 - nv[b]
        k = ADD
    if nk[a] == NUM and (k == ADD or k == MUL):
        n = a
        a = b
        b = n
    return node(k, a, b, 0, 0)


def expr():
    c = either()
    if peek(0) == 63:
        take(63)
        need(c, BOOL)
        a = expr()
        take(58)
        b = expr()
        if ty[a] == BOOL:
            a = truth(a)
        if ty[b] == BOOL:
            b = truth(b)
        need(a, INT)
        need(b, INT)
        if nk[a] == NUM and nk[b] == NUM and nv[a] == 1 and nv[b] == 0:
            return truth(c)
        if nk[a] == NUM and nk[b] == NUM and nv[a] == 0 and nv[b] == 1:
            return truth(node(NOT, c, 0, 0, 0))
        return node(COND, c, a, b, 0)
    return c


def truth(c):
    return node(B2I, c, 0, 0, 0)


def either():
    e = both()
    while peek(0) == 0x7c7c:
        take(0x7c7c)
        need(e, BOOL)
        e = node(OR, e, need(both(), BOOL), 0, 0)
    return e


def both():
    e = compare()
    while peek(0) == 0x2626:
        take(0x2626)
        need(e, BOOL)
        e = node(AND, e, need(compare(), BOOL), 0, 0)
    return e


# Conditions use the processor's numbers: a condition and its negation differ in bit 0.
EQ = 4
NE = 5
LT = 12
GE = 13
LE = 14
GT = 15


def compare():
    global at
    e = total()
    t = peek(0)
    c = 0
    if t == 0x3d3d:
        c = EQ
    elif t == 0x3d21:
        c = NE
    elif t == 60:
        c = LT
    elif t == 62:
        c = GT
    elif t == 0x3d3c:
        c = LE
    elif t == 0x3d3e:
        c = GE
    if not c:
        return e
    at += 1
    need(e, INT)
    b = need(total(), INT)
    if nk[e] == NUM:
        n = e
        e = b
        b = n
        c = mirror(c)
    return node(CMP, e, b, 0, c)


def mirror(c):
    """The condition for swapped operands."""
    if c == LT:
        return GT
    if c == GT:
        return LT
    if c == LE:
        return GE
    if c == GE:
        return LE
    return c


def total():
    e = product()
    while peek(0) == 43 or peek(0) == 45:
        k = ADD if got(43) else SUB
        if k == SUB:
            take(45)
        e = binary(k, e, product())
    return e


def product():
    e = unary()
    while 1:
        if got(42):
            k = MUL
        elif got(47):
            k = DIV
        elif got(37):
            k = MOD
        else:
            return e
        e = binary(k, e, unary())


def unary():
    if got(45):
        e = need(unary(), INT)
        if nk[e] == NUM:
            nv[e] = 0 - nv[e]
            return e
        return node(NEG, e, 0, 0, 0)
    if got(33):
        return node(NOT, need(unary(), BOOL), 0, 0, 0)
    return atom()


def variable(v):
    n = node(VAR, v, 0, 0, 0)
    ty[n] = vty[cur * 64 + v]
    return n


def index():
    """`.i` with a bare register or number, or `[expr]`."""
    if dense and got(46):
        if peek(0) == TNUM:
            return atom()
        n = word(0)
        take(TNAME)
        return variable(readable(reg(n)))
    take(91)
    e = need(expr(), INT)
    take(93)
    return e


def table():
    """The scratch table's contents live in a variable that never gets a register."""
    if ptab[cur] < 0:
        ptab[cur] = newvar(-1, VOID, 0)
    return ptab[cur]


def atom():
    global at
    t = peek(0)
    if t == TNUM:
        at += 1
        return num(tv[at - 1])
    if got(40):
        e = expr()
        take(41)
        return e
    if t == 35 and dense:
        at += 1
        return variable(txslot + 1)
    if t != TNAME:
        stop("E02 expected an expression")
    name = tv[at]
    if name == K_ABS and peek(1) == 40:
        at += 2
        e = need(expr(), INT)
        take(41)
        return node(ABS, e, 0, 0, 0)
    if name == K_MATCH:
        return choice()
    if dense:
        if name >= K_COUNT and name <= K_ALL and name != K_MIN:
            return reduction()
        if name == txname:
            at += 1
            return node(BYTE, txslot, index(), 0, 0)
        if name == tbname:
            at += 1
            v = table()
            return node(TAB, v, index(), 0, 0)
    if peek(1) == 40:
        return call()
    if dense:
        at += 1
        return variable(readable(reg(name)))
    at += 1
    v = find(name)
    if v >= 0:
        if vty[cur * 64 + v] == TXT and peek(0) == 91:
            return node(BYTE, v, index(), 0, 0)
        return variable(v)
    g = 0
    while g < gn:
        if gname[g] == name:
            return node(BUF, g, index(), 0, 0)
        g += 1
    stop("E17 unknown name")


def call():
    global at
    name = tv[at]
    at += 2
    n = 0
    if name == K_LEN:
        g = 0
        while g < gn:
            if word(0) == gname[g] and peek(1) == 41:
                at += 2
                return num(gsize[g])
            g += 1
        e = expr()
        if ty[e] != TXT or nk[e] != VAR:
            stop("E12 expected a text")
        n = variable(na[e] + 1)
    elif name == K_ARGC:
        n = node(ARGC, 0, 0, 0, 0)
    elif name == K_ARG:
        e = need(expr(), INT)
        v = newvar(-1, TXT, 0)
        newvar(-1, INT, 0)
        n = node(SEQ, node(GETARG, v, e, 0, 0), variable(v), 0, 0)
        ty[n] = TXT
    elif name == K_PARSE:
        e = expr()
        if ty[e] != TXT:
            stop("E12 expected a text")
        n = node(PARSE, e, 0, 0, 0)
    elif name == K_PUTNUM:
        g = storage()
        take(44)
        a = need(expr(), INT)
        take(44)
        b = need(expr(), INT)
        n = node(PUTNUM, a, b, 0, g)
    elif name == K_WRITE:
        a = need(expr(), INT)
        take(44)
        g = storage()
        take(44)
        b = need(expr(), INT)
        take(44)
        c = need(expr(), INT)
        n = node(WRITE, a, b, c, g)
        ty[n] = VOID
    else:
        p = 0
        while p < pn and pname[p] != name:
            p += 1
        if p >= pn or p == cur:
            stop("E17 unknown procedure")
        n = node(CALL, 0, 0, 0, p)
        i = 0
        while i < pargs[p]:
            if i:
                take(44)
            e = expr()
            if ty[e] != vty[p * 64 + i]:
                stop("E12 argument has the wrong type")
            # An argument can sit in one list only, so wrap a shared node.
            na[n] = cat(na[n], node(ARM, e, 0, 0, i))
            i += 2 if ty[e] == TXT else 1
        psites[p] += 1
        psite[p] = n
    take(41)
    return n


def storage():
    global at
    g = 0
    while g < gn:
        if word(0) == gname[g]:
            at += 1
            return g
        g += 1
    stop("E17 unknown buffer")


def choice():
    """match e { 0: a, 1: b, _: c }"""
    global at
    at += 1
    e = need(expr(), INT)
    n = node(MATCH, e, 0, 0, 0)
    last = 0
    take(123)
    while not got(125):
        v = -1
        if peek(0) == TNUM:
            v = tv[at]
            at += 1
        else:
            if peek(0) != TNAME or nmlen[tv[at]] != 1 or src[nmat[tv[at]]] != 95:
                stop("E02 match expects a number or _")
            at += 1
        take(58)
        a = node(ARM, need(expr(), INT), 0, 0, v)
        if v < 0:
            if nc[n]:
                stop("E02 match has two default arms")
            nc[n] = na[a]
        else:
            if v != nv[n]:
                stop("E09 match arms count up from 0")
            nv[n] += 1
            if last:
                nx[last] = a
            else:
                nb[n] = a
            last = a
        if not got(44):
            take(125)
            break
    if not nc[n] or not nb[n]:
        stop("E02 match needs a numbered arm and a default arm")
    return n


# ---- loops. A header gives a FOR node whose bound is a number or a variable the body keeps.
def header():
    global at
    a = word(0)
    take(TNAME)
    v = counter(a)
    w = -1
    if got(44):
        a = word(0)
        take(TNAME)
        w = counter(a)
        if w == v:
            stop("E02 a loop needs two different registers")
    take(61)
    n = node(FOR, v, 0, 0, 2)
    if txname >= 0 and word(0) == txname and peek(1) != 46 and peek(1) != 91:
        at += 1
        i = v
        if w < 0:
            w = v
            i = newvar(-1, INT, 0)
        na[n] = i
        nb[n] = num(0)
        nc[n] = variable(txslot + 1)
        nd[n] = node(SET, w, node(BYTE, txslot, variable(i), 0, 0), 0, 0)
        vmut[cur * 64 + v] = COUNTING
        vmut[cur * 64 + w] = COUNTING
        return n
    if w >= 0:
        stop("E02 a pair of registers walks a text")
    lo = need(total(), INT)
    more = 0
    if peek(0) == 0x2e2e or peek(0) == 0x3d2e2e:
        more = peek(0) == 0x3d2e2e
        at += 1
        hi = need(total(), INT)
    else:
        hi = lo
        lo = num(0)
    step = 1
    if key(K_BY):
        step = tv[at]
        take(TNUM)
        if step < 1 or step > 1000000:
            stop("E02 a loop step is a number from 1 to 1000000")
    nb[n] = lo
    nc[n] = hi
    nv[n] = step * 2 + more
    vmut[cur * 64 + v] = COUNTING
    return n


def loop(n, body):
    """Attach the body and keep the bound in a variable of its own if the body could change it."""
    vmut[cur * 64 + na[n]] = COUNTED
    if nd[n]:
        vmut[cur * 64 + na[nd[n]]] = COUNTED
    nd[n] = cat(nd[n], body)
    c = nc[n]
    if nk[c] == NUM or nk[c] == VAR and not (changes(nd[n]) >> na[c]) & 1 and na[c] != na[n]:
        return n
    h = newvar(-1, INT, 0)
    nc[n] = variable(h)
    return cat(node(SET, h, c, 0, 0), n)


def changes(n):
    """The set of variables a statement list can write."""
    m = 0
    while n:
        k = nk[n]
        if k == SET or k == OPS or k == CNT or k == TSET:
            m |= 1 << na[n]
        if k == GETARG:
            m |= 3 << na[n]
        if k == SET or k == OPS or k == CNT or k == RET or k == EXPR or k == FOLDQ or k == GUARD:
            m |= inside(nb[n] if k == SET or k == OPS or k == CNT else na[n])
        if k == TSET or k == BSET:
            m |= inside(nb[n]) | inside(nc[n])
        if k == IF:
            m |= inside(na[n]) | changes(nb[n]) | changes(nc[n])
        if k == WHILE:
            m |= inside(na[n]) | changes(nb[n])
        if k == FOR:
            m |= 1 << na[n] | inside(nb[n]) | changes(nd[n])
        n = nx[n]
    return m


def inside(n):
    """The variables an expression writes: those of its reductions."""
    k = nk[n]
    if k == SEQ or k == QUANT:
        return changes(na[n]) | (inside(nb[n]) if k == SEQ else 0)
    if k == NUM or k == VAR or k == ARGC:
        return 0
    if k == BYTE or k == TAB or k == BUF:
        return inside(nb[n])
    m = 0
    if k == CALL:
        a = na[n]
        while a:
            m |= inside(na[a])
            a = nx[a]
        return m
    if k == MATCH:
        a = nb[n]
        while a:
            m |= inside(na[a])
            a = nx[a]
        return m | inside(na[n]) | inside(nc[n])
    m = inside(na[n])
    if k == ADD or k == SUB or k == MUL or k == DIV or k == MOD or k == CMP or k == AND or k == OR or k == COND or k == PUTNUM or k == WRITE:
        m |= inside(nb[n])
    if k == COND or k == WRITE:
        m |= inside(nc[n])
    return m


def reduction():
    """count, sum and max build the ordinary loop. any and all leave it early."""
    global at
    k = tv[at]
    at += 1
    acc = -1
    if k == K_COUNT or k == K_SUM or k == K_MAX:
        acc = newvar(-1, INT, 0)
    n = header()
    body = links(k, acc)
    body = loop(n, body)
    if acc < 0:
        return node(QUANT, body, 0, 0, k == K_ALL)
    return node(SEQ, cat(node(SET, acc, num(0), 0, 0), body), variable(acc), 0, 0)


def links(k, acc):
    global result, rbase
    if key(K_FOR):
        n = header()
        return loop(n, links(k, acc))
    if key(K_IF):
        c = need(expr(), BOOL)
        return node(IF, c, links(k, acc), 0, 0)
    take(58)
    held = rbase
    rbase = lsp
    body = rows(1)
    rbase = held
    e = result
    result = 0
    if not e:
        stop("E02 a reduction ends in a value")
    if k == K_COUNT:
        return cat(body, node(CNT, acc, need(e, BOOL), 0, 0))
    if k == K_SUM:
        return cat(body, node(OPS, acc, need(e, INT), 0, ADD))
    if k == K_MAX:
        return cat(body, node(OPS, acc, need(e, INT), 0, MAX))
    return cat(body, node(FOLDQ, need(e, BOOL), 0, 0, k == K_ALL))


def rows(colon):
    """Dense statements. A bare expression is the value of the innermost reduction
    or of the procedure, so it ends every body open inside that."""
    global opened
    out = 0
    opened += colon
    while not result and peek(0) and peek(0) != 125 and peek(0) != 41 and word(0) != K_ELSE:
        if peek(0) == 59:
            if opened:
                break
            take(59)
            continue
        if out and ends(out):
            stop("E77 unreachable statement")
        out = cat(out, dstatement())
    opened -= colon
    return out


def body():
    global opened
    if got(58):
        n = rows(1)
        if not result:
            got(59)
        return n
    if got(123):
        held = opened
        opened = 0
        n = rows(0)
        opened = held
        take(125)
        return n
    n = dstatement()
    if not n:
        stop("E02 expected a statement")
    return n


def update():
    """The assignment operator at the cursor: 0 none, 1 plain, a node kind, -ADD or -SUB for a step."""
    t = peek(0)
    if t == 61:
        return 1
    if t == 0x3d2b:
        return ADD
    if t == 0x3d2d:
        return SUB
    if t == 0x3d2a:
        return MUL
    if t == 0x3d2f:
        return DIV
    if t == 0x3d25:
        return MOD
    if t == 0x2b2b:
        return 0 - ADD
    if t == 0x2d2d:
        return 0 - SUB
    if t == TNAME and peek(1) == 61:
        if tv[at] == K_MAX:
            return MAX
        if tv[at] == K_MIN:
            return MIN
    return 0


def store(kind, v, i, op):
    """The rest of `place op value`. kind is SET, TSET or BSET."""
    global at
    at += 1
    if op == MAX or op == MIN:
        take(61)
    if op < 0:
        op = 0 - op
        e = num(1)
    else:
        e = expr()
        if ty[e] == BOOL and dense:
            e = truth(e)
        need(e, INT)
    if op == SUB and nk[e] == NUM:
        op = ADD
        nv[e] = 0 - nv[e]
    if op == 1:
        op = 0
    if kind != SET:
        return node(kind, v, i, e, op)
    if op:
        return node(OPS, v, e, 0, op)
    # x = x op e is x op= e
    k = nk[e]
    if (k == ADD or k == SUB or k == MUL or k == DIV or k == MOD) and nk[na[e]] == VAR and na[na[e]] == v:
        return node(OPS, v, nb[e], 0, k)
    return node(SET, v, e, 0, 0)


def dstatement():
    global at, result, lastreg, nn, lsp
    name = word(0)
    if key(K_RETURN):
        e = expr()
        if ty[e] == BOOL:
            e = truth(e)
        return node(RET, need(e, INT), 0, 0, 0)
    if key(K_WHILE):
        c = need(expr(), BOOL)
        return node(WHILE, c, body(), 0, 0)
    if key(K_FOR):
        n = header()
        enter(n)
        b = body()
        lsp -= 2
        return loop(n, b)
    if key(K_IF):
        c = need(expr(), BOOL)
        a = body()
        b = 0
        if not result and key(K_ELSE):
            b = body()
        return branch(c, a, b)
    if name >= 0 and name == tbname:
        save = at
        m = nn
        at += 1
        v = table()
        i = index()
        op = update()
        if op:
            return store(TSET, v, i, op)
        at = save
        nn = m
    elif one(name):
        at += 1
        op = update()
        if op:
            v = writable(reg(name))
            # x=y=e assigns from the right.
            if op == 1 and one(word(1)) and peek(2) == 61:
                at += 1
                n = dstatement()
                w = lastreg
                lastreg = v
                return cat(n, node(SET, v, variable(w), 0, 0))
            n = store(SET, v, 0, op)
            lastreg = v
            return n
        at -= 1
    closing()
    result = expr()
    if ty[result] == VOID:
        n = node(EXPR, result, 0, 0, 0)
        result = 0
        return n
    return 0


def branch(c, a, b):
    """if c x++ counts, and if e>x x=e is a maximum."""
    if a and not b and not nx[a]:
        if nk[a] == OPS and nv[a] == ADD and nk[nb[a]] == NUM and nv[nb[a]] == 1:
            return node(CNT, na[a], c, 0, 0)
    return node(IF, c, a, b, 0)


def dproc():
    """One line of a dense block."""
    global lim, txslot, opened, result, lastreg, lsp, rbase
    lsp = 0
    rbase = 0
    name = word(0)
    start = at
    end = at
    s = 0
    while end < tn and tl[end] == tl[start]:
        if txname >= 0 and end > start and (tk[end] == 35 or tk[end] == TNAME and tv[end] == txname):
            s = 1
        end += 1
    take(TNAME)
    proc(name)
    lim = end
    opened = 0
    result = 0
    lastreg = -1
    txslot = -1
    if peek(0) == 40 and tl[at] == tl[start] and named():
        take(40)
        while not got(41):
            n = word(0)
            take(TNAME)
            if n == txname:
                txslot = newvar(n, TXT, 0)
                newvar(-1, INT, 0)
            else:
                v = reg(n)
            if not got(44):
                take(41)
                break
    elif s:
        txslot = newvar(txname, TXT, 0)
        newvar(-1, INT, 0)
    else:
        reg(letter_a())
    pargs[cur] = pvars[cur]
    if s and txslot < 0:
        stop("E02 short procedure must list its text")
    b = rows(0)
    if at < lim:
        stop("E02 unexpected token in a short procedure")
    if result:
        if ty[result] == BOOL:
            result = truth(result)
        b = cat(b, node(RET, need(result, INT), 0, 0, 0))
    elif not ends(b):
        if lastreg < 0:
            stop("E72 short procedure has no result")
        b = cat(b, node(RET, variable(lastreg), 0, 0, 0))
    pbody[cur] = b
    lim = tn


def named():
    """A parameter list holds only names, so ( starts one here if it closes over names."""
    k = 1
    while peek(k) == TNAME and (one(word(k)) or word(k) == txname):
        k += 1
        if peek(k) == 44:
            k += 1
    return peek(k) == 41 and k > 1


def letter_a():
    """The name number of `a`. The keyword text ends in a spare a."""
    return KN


def ends(n):
    """The list always returns."""
    while n:
        if nk[n] == RET:
            return 1
        if nk[n] == IF and ends(nb[n]) and nc[n] and ends(nc[n]):
            return 1
        n = nx[n]
    return 0


def proc(name):
    global pn, cur
    p = 0
    while p < pn:
        if pname[p] == name:
            stop("E15 duplicate name or shadowing")
        p += 1
    if pn >= NP:
        stop("E09 too many procedures")
    if name < KN and name != K_MAIN:
        stop("E08 reserved procedure name")
    cur = pn
    pn += 1
    pname[cur] = name
    ptab[cur] = -1


# ---- ordinary procedures
def block():
    """Braced statements. Names declared inside end with it."""
    take(123)
    base = pvars[cur]
    out = 0
    while not got(125):
        if not peek(0):
            stop("E02 unexpected end of source")
        if out and ends(out):
            stop("E77 unreachable statement")
        out = cat(out, statement())
    v = base
    while v < pvars[cur]:
        vname[cur * 64 + v] = -1
        v += 1
    return out


def statement():
    global at
    name = word(0)
    if key(K_RETURN):
        e = need(expr(), INT)
        take(59)
        return node(RET, e, 0, 0, 0)
    if key(K_WHILE):
        c = need(expr(), BOOL)
        return node(WHILE, c, block(), 0, 0)
    if key(K_IF):
        c = need(expr(), BOOL)
        a = block()
        b = 0
        if key(K_ELSE):
            b = statement() if word(0) == K_IF else block()
        return branch(c, a, b)
    if name == K_LET or name == K_VAR:
        at += 1
        n = word(0)
        take(TNAME)
        if find(n) >= 0:
            stop("E15 duplicate name or shadowing")
        take(61)
        e = expr()
        take(59)
        if ty[e] == TXT:
            if nk[e] != SEQ or name == K_VAR:
                stop("E09 a text name binds arg(i) with let")
            v = newvar(n, TXT, 0)
            newvar(-1, INT, 0)
            na[na[e]] = v
            return na[e]
        need(e, INT)
        v = newvar(n, INT, name == K_VAR)
        return node(SET, v, e, 0, 0)
    if peek(0) != TNAME:
        stop("E02 expected a statement")
    if peek(1) == 40:
        e = expr()
        take(59)
        if ty[e] != VOID:
            stop("E12 a call used as a statement returns no value")
        return node(EXPR, e, 0, 0, 0)
    at += 1
    v = find(name)
    if v >= 0:
        if not vmut[cur * 64 + v]:
            stop("E65 name is immutable")
        op = update()
        if not op or op == MAX or op == MIN or op < 0:
            stop("E02 expected an assignment")
        n = store(SET, v, 0, op)
        take(59)
        return n
    g = 0
    while g < gn:
        if gname[g] == name:
            i = index()
            if peek(0) != 61:
                stop("E02 expected an assignment")
            n = store(BSET, g, i, 1)
            take(59)
            return n
        g += 1
    stop("E17 unknown name")


def oproc():
    """proc name(a, b: text) { ... }"""
    global bclear
    name = word(0)
    take(TNAME)
    proc(name)
    take(40)
    while not got(41):
        n = word(0)
        take(TNAME)
        if find(n) >= 0:
            stop("E15 duplicate name or shadowing")
        if got(58):
            if key(K_TEXT):
                newvar(n, TXT, 0)
                n = -1
            elif not key(K_I64):
                stop("E12 unknown parameter type")
        newvar(n, INT, 0)
        if not got(44):
            take(41)
            break
    pargs[cur] = pvars[cur]
    m = nn
    pbody[cur] = block()
    if not ends(pbody[cur]):
        stop("E72 procedure can end without a result")
    bclear = 0
    n = 0
    while n < gn:
        if not filled(n, m):
            bclear = 1
        n += 1


def filled(g, n):
    """True if the statements from node n on read only bytes of buffer g that they wrote:
    one variable starts at zero, every store goes to it and moves it past the new bytes,
    and write() ends at it."""
    o = -1
    puts = 0
    sets = 0
    first = n
    while n < nn:
        k = nk[n]
        i = -1
        if k == BUF and na[n] == g:
            return 0
        if k == PUTNUM and nv[n] == g:
            i = na[n]
            puts += 1
        elif k == BSET and na[n] == g:
            i = nb[n]
            m = nx[n]
            if nv[n] or not m or nk[m] != OPS or nv[m] != ADD or nk[nb[m]] != NUM or nv[nb[m]] != 1 or nk[i] != VAR or na[i] != na[m]:
                return 0
            sets += 1
        elif k == WRITE and nv[n] == g:
            i = nc[n]
            if nk[nb[n]] != NUM or nv[nb[n]]:
                return 0
        if i >= 0:
            if nk[i] != VAR or (o >= 0 and na[i] != o):
                return 0
            o = na[i]
        n += 1
    n = first
    while n < nn:
        if (nk[n] == SET or nk[n] == OPS) and na[n] == o:
            e = nb[n]
            if nk[n] == OPS:
                sets -= 1
            elif nk[e] == PUTNUM and nv[e] == g:
                puts -= 1
            elif nk[e] != NUM or nv[e]:
                return 0
        n += 1
    return not puts and not sets


def program():
    """task { buf ... short s, t[n] { ... } proc ... }"""
    global lim, dense, txname, tbname, tbsize, gn
    lim = tn
    if not key(K_TASK):
        stop("E09 a text task holds only one task block")
    take(123)
    while not got(125):
        if key(K_BUF):
            if gn >= 64:
                stop("E09 too many buffers")
            gname[gn] = word(0)
            take(TNAME)
            take(91)
            gsize[gn] = tv[at]
            take(TNUM)
            take(93)
            take(59)
            if gsize[gn] < 1 or gsize[gn] > 65536:
                stop("E09 a text task buffer holds 1 to 65536 bytes")
            gn += 1
        elif key(K_SHORT):
            txname = -1
            tbname = -1
            while not got(123):
                n = word(0)
                take(TNAME)
                if got(91):
                    tbname = n
                    tbsize = tv[at]
                    take(TNUM)
                    take(93)
                    if tbsize < 1 or tbsize > 65536:
                        stop("E09 a scratch table holds 1 to 65536 words")
                else:
                    txname = n
                got(44)
            dense = 1
            while peek(0) and peek(0) != 125:
                dproc()
            dense = 0
            take(125)
        elif key(K_PROC):
            oproc()
        else:
            stop("E02 expected buf, short or proc")
    if at < tn:
        stop("E09 a text task ends the source")
    if not pn or pname[pn - 1] != K_MAIN or pargs[pn - 1]:
        stop("E05 a task ends with proc main()")
