#!/usr/bin/env python3
"""tools/coverage/wrap_gen.py OUTDIR - wrappers that count every call into an hle_ function (a native,
a transliteration, a port hook) for a coverage build: the linker's --wrap sends the recompiled chunks'
calls of hle_<name> to __wrap_hle_<name>, which counts the function's address and calls the real one.
(The old-style GM_HLE natives don't pass through gm_verify, so RT_GM_VERIFY=orig doesn't run their
PowerPC originals and PPC_ENTER never counts them.) Writes OUTDIR/cov_wrap.c and OUTDIR/cov_wrap.flags."""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
out = sys.argv[1]
t = open(os.path.join(ROOT, 'out', 'recomp_table.c')).read()
t = t[:t.index('ppc_func_names')]
ents = re.findall(r'\{ 0x([0-9A-F]{8})u, (hle_[A-Za-z0-9_]+) \}', t)
with open(os.path.join(out, 'cov_wrap.c'), 'w') as c, open(os.path.join(out, 'cov_wrap.flags'), 'w') as f:
    c.write('#include <stdint.h>\nextern uint32_t ppc_cov[0x400000];\n')
    seen = set()
    for a, h in ents:
        if h in seen: continue
        seen.add(h)
        c.write('void __real_%s(void *, void *);\nvoid __wrap_%s(void *c, void *b) { ppc_cov[(0x%su >> 4) & 0x3FFFFFu]++; __real_%s(c, b); }\n' % (h, h, a, h))
        f.write('-Wl,--wrap=%s\n' % h)
print(len(seen), 'wrappers')
