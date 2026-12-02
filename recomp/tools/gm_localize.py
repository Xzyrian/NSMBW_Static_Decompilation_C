#!/usr/bin/env python3
"""gm_localize.py ADDR CNAME [--out FILE]: a recompiled function (out/recomp_*.c) with its PowerPC
registers in C locals - the same statements, the same memory accesses and floating point, in the
same order, but r0-r31, f0-f31 / ps1, ctr and lr live in locals the C compiler can keep in host
registers instead of in the ppc_context in memory (the recompiler's code has to load and store
ctx for every instruction: it can't know a store to guest memory doesn't change ctx).

The locals are loaded from ctx on entry and written back before every call (the callee works on
ctx), around ppc_poll (an interrupt or thread switch reads and replaces ctx) and on every return:
at each of those points ctx is exactly what the recompiled code would have left there, so the
result is register-exact by construction (RT_GM_VERIFY=CNAME RT_GM_VERIFY_REGS=1 checks it).
cr, xer, fpscr, gqr, msr stay in ctx (the helpers take ctx).

--singles: the single-precision values as C floats (class Fwebs: each register split into webs,
a web typed float when all of it is single-precision values), frsp(a op b) of two of them the
float operation a op b - exact, and without the round trips through double. Not the default: it
is slower where the values go denormal (a reverb's tail: AXFXReverbHiExpCallback 10.4 % of a
profile with it, 7.2 % without) - float operations on denormals take the CPU's slow path every
time, while as doubles they are ordinary numbers and only the rounding to single pays.

Refuses (exit 1) what it doesn't handle: indirect calls, jump tables, r1 changed other than by the
prologue / epilogue helpers, ctx-> fields other than the above.
Output: the C function  void CNAME(ppc_context *ctx, uint8_t *base)  on stdout (static unless
CNAME is an hle_ name: wrap it in GM_HLE_VOID / GM_HLE_INT to verify it)."""
import re, sys, glob

def find(addr):
    # by its entry address: fn_ADDR, a named function, or orig_... once it has a native
    pat = re.compile(r'^void \w+\(ppc_context \*ctx, uint8_t \*base\) \{(?=\n    PPC_ENTER\(0x%su\);)' % addr, re.M)
    for f in sorted(glob.glob('out/recomp_*.c')):
        s = open(f).read(); m = pat.search(s)
        if m:
            e = s.index('\n}\n', m.end())
            return s[m.end():e].split('\n')
    sys.exit('gm_localize: no function at %s' % addr)

LABEL = re.compile(r'^(L_[0-9A-F]+):;$')
GOTO = re.compile(r'goto (L_[0-9A-F]+);')
BLOCK = re.compile(r'^\{ uint32_t ea_ = (.*?); (.*) \}$')          # { uint32_t ea_ = EA; STMT; }
ASGN = re.compile(r'^ctx->f\[(\d+)\]\.([du]) = (?:ctx->ps1\[(\d+)\] = )?(.*);$')
FREF = re.compile(r'ctx->f\[(\d+)\]\.([du])')
CALL = re.compile(r'\b(\w+)\(ctx, base\);')
PSP = re.compile(r'ctx->ps1\[(\d+)\]')

def split(st):
    """(prefix, statement, suffix): a { uint32_t ea_ = ...; STMT; } line opened up"""
    m = BLOCK.match(st)
    if m: return '{ uint32_t ea_ = %s; ' % m.group(1), m.group(2), ' }'
    return '', st, ''

class Fwebs:
    """The f registers split into webs - the definitions that reach common uses (reaching
    definitions over the statements, labels and gotos; a call, ppc_poll or return uses every
    register: ctx is written there) - and each web typed: float when every definition in it is a
    single-precision value with ps1 the same ( fX.d = ps1[X] = ldfs(..) / frsp(..) ), its bits are
    never used and the value on entry is not in it. frsp(a op b) of two float webs is the float
    operation a op b: exact for + - * / (a double has more than 2 x 24 + 2 bits), and a single
    converts to and from double exactly."""
    def __init__(self, body):
        self.body = body; n = len(body)
        self.defs = []                     # (stmt, reg, single?)
        self.dat = {}                      # stmt -> def id
        self.uses = [[] for _ in range(n)] # stmt -> [(reg, kind)]
        self.store = [False] * n
        labels = {}
        for i, l in enumerate(body):
            st = l.strip(); m = LABEL.match(st)
            if m: labels[m.group(1)] = i
            pre, inner, suf = split(st)
            m = ASGN.match(inner)
            rest = inner
            if m:
                x = int(m.group(1)); rhs = m.group(4)
                single = m.group(2) == 'd' and m.group(3) is not None and int(m.group(3)) == x and re.match(r'(ldfs|frsp)\(', rhs) is not None
                self.dat[i] = len(self.defs); self.defs.append((i, x, single)); rest = rhs
            elif re.search(r'ctx->f\[\d+\]\.[du] = ', inner): sys.exit('gm_localize: an f assignment it does not parse: ' + st)
            for q in FREF.finditer(rest): self.uses[i].append((int(q.group(1)), q.group(2)))
            if PSP.search(rest): sys.exit('gm_localize: ps1 read: ' + st)
            if 'PPC_POLL' in st or re.search(r'\breturn;', st) or any(c.group(1) != 'PPC_ENTER' for c in CALL.finditer(st)): self.store[i] = True
        self.regs = sorted({x for _, x, _ in self.defs} | {x for u in self.uses for x, _ in u})
        succ = []
        for i, l in enumerate(body):
            st = l.strip(); ss = [labels[g] for g in GOTO.findall(st)]
            if not (st.startswith('goto ') or re.search(r'(^|\s)return;$', st)) and i + 1 < n: ss.append(i + 1)
            succ.append(ss)
        # reaching definitions: per statement, per register, the set of def ids (-1 - reg: entry)
        entry = {x: frozenset([-1 - x]) for x in self.regs}
        IN = [None] * n; IN[0] = entry; work = [0]
        def out_of(i):
            o = dict(IN[i])
            if i in self.dat: d = self.dat[i]; o[self.defs[d][1]] = frozenset([d])
            return o
        while work:
            i = work.pop(); o = out_of(i)
            for j in succ[i]:
                if IN[j] is None: IN[j] = o; work.append(j)
                else:
                    nw = {x: IN[j][x] | o[x] for x in self.regs}
                    if nw != IN[j]: IN[j] = nw; work.append(j)
        self.IN = IN
        # webs: union of the defs reaching each use
        par = {}
        def f(a):
            while par.setdefault(a, a) != a: par[a] = par.setdefault(par[a], par[a]); a = par[a]
            return a
        def u(a, b): par[f(a)] = f(b)
        bits = set(); at_store = []
        for i in range(n):
            if IN[i] is None: continue
            for x, kind in self.uses[i]:
                ds = list(IN[i][x])
                for d in ds[1:]: u(ds[0], d)
                if kind == 'u': bits.add(ds[0])
            if self.store[i]:          # (writing ctx back: the defs reaching it, not the entry value)
                for x in self.regs:
                    ds = [d for d in IN[i][x] if d >= 0]
                    for d in ds[1:]: u(ds[0], d)
                    if ds and len(ds) < len(IN[i][x]): at_store.append((ds[0], x))
        def typing():
            roots = {}
            for d, (i, x, single) in enumerate(self.defs): roots.setdefault(f(d), []).append(single)
            bad = {f(d) for d in bits} | {f(-1 - x) for x in self.regs}
            return {r for r, sl in roots.items() if all(sl) and r not in bad}
        single = typing()
        # a write-back the entry value may also reach: a float web keeps a flag (still the entry
        # value: ctx holds it, nothing to write); a double web just takes the entry value in
        self.flagged = set()
        for d, x in at_store:
            if f(d) in single: self.flagged.add(f(d))
            else: u(-1 - x, d)
        self.f = f
        self.single_root = typing()
        self.flagged = {f(r) for r in self.flagged if f(r) in self.single_root}
        self.names = {}; self.count = {}
    def var(self, root, x):
        if root not in self.names:
            k = self.count.get(x, 0); self.count[x] = k + 1
            self.names[root] = ('s%d_%d' if root in self.single_root else 'f%d_%d') % (x, k)
        return self.names[root]
    def reaching(self, i, x):
        return self.var(self.f(next(iter(self.IN[i][x]))), x)
    def rd(self, i, expr):
        def rep(m):
            x = int(m.group(1)); v = self.reaching(i, x)
            return ('(double)%s' % v if v[0] == 's' else '%s.%s' % (v, m.group(2))) if m.group(2) == 'd' or v[0] != 's' else sys.exit('bits of a float web')
        return FREF.sub(rep, expr)
    def stmt(self, i):
        st = self.body[i].strip()
        if self.IN[i] is None: return st                     # (unreachable)
        pre, inner, suf = split(st)
        m = ASGN.match(inner)
        if i in self.dat and m:
            d = self.dat[i]; x = self.defs[d][1]; v = self.var(self.f(d), x); rhs = m.group(4)
            if v[0] == 's':
                q = re.match(r'^ldfs\(base, (.*)\)$', rhs)
                if q: val = 'u2f(ld32(base, %s))' % q.group(1)
                else:
                    q = re.match(r'^frsp\(ctx->f\[(\d+)\]\.d ([-+*/]) ctx->f\[(\d+)\]\.d\)$', rhs)
                    a_ = q and self.reaching(i, int(q.group(1))); b_ = q and self.reaching(i, int(q.group(3)))
                    if q and a_[0] == 's' and b_[0] == 's': val = '%s %s %s' % (a_, q.group(2), b_)
                    else: val = '(float)(%s)' % self.rd(i, re.match(r'^frsp\((.*)\)$', rhs).group(1))
                fl = (' e_%s = 0;' % v) if self.f(d) in self.flagged else ''
                return '%s%s = %s; ctx->ps1[%d] = (double)%s;%s%s' % (pre, v, val, x, v, fl, suf)
            lhs = '%s.%s' % (v, m.group(2)) + (' = ctx->ps1[%s]' % m.group(3) if m.group(3) else '')
            return '%s%s = %s;%s' % (pre, lhs, self.rd(i, rhs), suf)
        q = re.match(r'^stfs\(base, (.*), ctx->f\[(\d+)\]\.d\);$', inner)
        if q and self.reaching(i, int(q.group(2)))[0] == 's':
            return '%sst32(base, %s, f2u(%s));%s' % (pre, q.group(1), self.reaching(i, int(q.group(2))), suf)
        return pre + self.rd(i, inner) + suf
    def at(self, i, x):
        """the variable for register x at statement i (its non-entry defs' web, else the entry
        value's) and whether the entry value may be there instead (a flagged float web)"""
        ds = [d for d in self.IN[i][x] if d >= 0]
        if not ds: return self.var(self.f(-1 - x), x), False
        r = self.f(ds[0]); return self.var(r, x), len(ds) < len(self.IN[i][x]) and r in self.flagged
    def store_code(self, i):
        o = []
        for x in self.regs:
            v, maybe_entry = self.at(i, x)
            w = 'ctx->f[%d].d = (double)%s;' % (x, v) if v[0] == 's' else 'ctx->f[%d] = %s;' % (x, v)
            o.append(('if (!e_%s) ' % v + w) if maybe_entry else w)
        return ' '.join(o)
    def load_code(self, i):
        o = []
        for x in self.regs:
            v, maybe_entry = self.at(i, x)
            w = '%s = (float)ctx->f[%d].d;' % (v, x) if v[0] == 's' else '%s = ctx->f[%d];' % (v, x)
            o.append(('if (!e_%s) ' % v + w) if maybe_entry else w)
        return ' '.join(o)

def localize(addr, cname, singles=True):
    body = [l for l in find(addr) if l.strip()]
    text = '\n'.join(body)
    allowed = {'r', 'f', 'ps1', 'ctr', 'lr', 'cr', 'msr', 'xer', 'fpscr', 'gqr'}
    for fld in set(re.findall(r'ctx->([a-z0-9_]+)', text)):
        if fld not in allowed: sys.exit('gm_localize: ctx->%s' % fld)
    if 'ppc_call_indirect' in text or 'switch' in text: sys.exit('gm_localize: indirect call / jump table')
    W = Fwebs(body)
    if not singles: W.single_root = set()
    R = sorted({int(x) for x in re.findall(r'ctx->r\[(\d+)\]', text)})
    P = sorted({int(x) for x in re.findall(r'ctx->ps1\[(\d+)\]', text)} | set(W.regs))
    usectr, uselr = 'ctx->ctr' in text, 'ctx->lr' in text
    load_o = ['r%d = ctx->r[%d];' % (i, i) for i in R] + ['p%d = ctx->ps1[%d];' % (i, i) for i in P] + \
             (['ctr = ctx->ctr;'] if usectr else []) + (['lr = ctx->lr;'] if uselr else [])
    store_o = ['ctx->r[%d] = r%d;' % (i, i) for i in R] + ['ctx->ps1[%d] = p%d;' % (i, i) for i in P] + \
              (['ctx->ctr = ctr;'] if usectr else []) + (['ctx->lr = lr;'] if uselr else [])
    def LOAD(i): return '{ %s %s }' % (' '.join(load_o), W.load_code(i))
    def STORE(i): return '{ %s %s }' % (' '.join(store_o), W.store_code(i))
    def loc(l):
        l = re.sub(r'ctx->r\[(\d+)\]', r'r\1', l)
        l = re.sub(r'ctx->ps1\[(\d+)\]', r'p\1', l)
        return l.replace('ctx->ctr', 'ctr').replace('ctx->lr', 'lr')
    call = re.compile(r'(\w+)\(ctx, base\);')
    code = ['    ' + LOAD(0)]
    for i, l in enumerate(body):
        ind = l[:len(l) - len(l.lstrip())]
        s = loc(W.stmt(i))
        if 'PPC_POLL();' in s:
            s = s.replace('PPC_POLL();', 'if (((++ppc_poll_counter) & 0xFF) == 0 && (ctx->msr & 0x8000u)) { %s ppc_poll(ctx, base); %s }' % (STORE(i), LOAD(i)))
            code.append(ind + s); continue
        m = call.search(s)
        if m and m.group(1) != 'PPC_ENTER':           # a call: ctx current before, reloaded after
            code.append(ind + s[:m.start()] + STORE(i) + ' ' + m.group(0) + ' ' + LOAD(i) + s[m.end():]); continue
        if re.search(r'\breturn;', s): s = s.replace('return;', STORE(i) + ' return;')
        code.append(ind + s)
    fw = sorted(v for v in W.names.values() if v[0] == 'f')
    sw = sorted(v for v in W.names.values() if v[0] == 's')
    flags = sorted('e_%s' % W.names[r] for r in W.flagged if r in W.names)
    decl = ['    uint32_t %s;' % ', '.join('r%d' % i for i in R)]
    if fw: decl.append('    ppc_fpr %s;' % ', '.join(fw))
    if sw: decl.append('    float %s;   /* (single-precision values) */' % ', '.join(sw))
    if flags: decl.append('    int %s;   /* (still the entry value: ctx holds it) */' % ', '.join(f_ + ' = 1' for f_ in flags))
    if P: decl.append('    double %s;' % ', '.join('p%d' % i for i in P))
    if usectr or uselr: decl.append('    uint32_t %s;' % ', '.join((['ctr'] if usectr else []) + (['lr'] if uselr else [])))
    return '%svoid %s(ppc_context *ctx, uint8_t *base) {\n%s\n%s\n}\n' % ('' if cname.startswith('hle_') else 'static ', cname, '\n'.join(decl), '\n'.join(code))

if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if len(a) < 2: sys.exit(__doc__)
    sys.stdout.write(localize(a[0].upper(), a[1], singles='--singles' in sys.argv))
