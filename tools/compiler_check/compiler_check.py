#!/usr/bin/env python3
"""compiler_check.py - compile C/C++ with every mwccarm and compare functions against the ROM (relocations masked).

  compiler_check.py matrix  SRC... [-f "FLAGS"] [-c VER,VER]   version x function table (uses // MATCH lines)
  compiler_check.py diff    SRC SYMBOL [-c VER] [-f FLAGS]      side by side disassembly of one MATCH
  compiler_check.py search  SRC... [-c VER,..] [-f FLAGS] [-r LO-HI]  auto-locate every compiled function in main

Annotations in sources:
  // MATCH <symbol-substring-or-mangled> <module>:<hexaddr>
  // FLAGS <extra per-file flags>          e.g. // FLAGS -thumb
"""
import sys, os, re, subprocess, hashlib, argparse, struct, pathlib
from concurrent.futures import ThreadPoolExecutor
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
import capstone

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUT = ROOT / 'build/compiler_check'
VERS = ['1.2/b56','1.2/base','1.2/sp2','1.2/sp2p3','1.2/sp3','1.2/sp4',
        '2.0/base','2.0/sp1','2.0/sp1p2','2.0/sp1p5','2.0/sp1p6','2.0/sp1p7','2.0/sp2','2.0/sp2p2','2.0/sp2p3','2.0/sp2p4',
        'dsi/1.1','dsi/1.1p1','dsi/1.2','dsi/1.2p1','dsi/1.2p2','dsi/1.3','dsi/1.3p1','dsi/1.6sp1','dsi/1.6sp2']
BUILD = {'1.2/b56':'56','1.2/base':'72','1.2/sp2':'79','1.2/sp2p3':'82','1.2/sp3':'84','1.2/sp4':'87','2.0/base':'114','2.0/sp1':'123',
         '2.0/sp1p2':'126','2.0/sp1p5':'131','2.0/sp1p6':'133','2.0/sp1p7':'134','2.0/sp2':'136','2.0/sp2p2':'137','2.0/sp2p3':'138','2.0/sp2p4':'139',
         'dsi/1.1':'1018','dsi/1.1p1':'1024','dsi/1.2':'1026','dsi/1.2p1':'1027','dsi/1.2p2':'1028','dsi/1.3':'1034','dsi/1.3p1':'1036','dsi/1.6sp1':'1051','dsi/1.6sp2':'1051b'}
FLAGS = '-O4,p -enum int -char signed -str reuse,pool -proc arm946e -gccext,on -fp soft -inline noauto -ipa file -Cpp_exceptions off -RTTI on -interworking -w off -sym on -gccinc -nolink -msgstyle gcc'

# ---------- ROM side
_mods = {}
def modules():
    if _mods: return _mods
    a9 = ROOT/'extract/usa/arm9'
    _mods['main'] = (0x02000000, (a9/'arm9.bin').read_bytes())
    _mods['itcm'] = (0x01ff8000, (a9/'itcm.bin').read_bytes())
    import yaml
    y = yaml.safe_load((ROOT/'extract/usa/arm9_overlays/overlays.yaml').read_text())
    for o in y['overlays'] if isinstance(y, dict) else y:
        i = o.get('info', o)
        f = ROOT/'extract/usa/arm9_overlays'/('ov%03d.bin' % i['id'])
        if f.exists(): _mods['ov%03d' % i['id']] = (i['base_address'], f.read_bytes())
    return _mods

_syms = {}
def symbols(mod):
    if mod not in _syms:
        c = ROOT/'config/usa/arm9'
        p = c/'symbols.txt' if mod == 'main' else (c/'overlays'/mod if mod[:2] == 'ov' else c/mod)/'symbols.txt'
        d = {}
        for m in re.finditer(r'^(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+).*?\) addr:0x([0-9a-f]+)', p.read_text(), re.M):
            d[int(m[4], 16)] = (m[1], m[2], int(m[3], 16))
        _syms[mod] = d
    return _syms[mod]

def rom(mod, addr, size):
    b, d = modules()[mod]; return d[addr-b:addr-b+size]

# ---------- compiler side
def compile_(src, ver, flags):
    src = pathlib.Path(src).resolve(); text = src.read_text(errors='replace')
    m = re.search(r'^// FLAGS (.*)$', text, re.M)
    fl = flags + (' ' + m[1].strip() if m else '')
    if src.suffix == '.cpp' and '-lang' not in fl: fl += ' -lang=c++'
    if src.suffix == '.c' and '-lang' not in fl: fl += ' -lang=c'
    fl += ' -i ' + str(src.parent)
    h = hashlib.md5((text + fl + ver).encode()).hexdigest()[:12]
    o = OUT/ver.replace('/','_')/(src.stem + '-' + h + '.o'); o.parent.mkdir(parents=True, exist_ok=True)
    log = o.with_suffix('.log')
    if not o.exists() and not (log.exists() and log.stat().st_size):
        r = subprocess.run([str(ROOT/'wibo'), str(ROOT/'tools/mwccarm'/ver/'mwccarm.exe'), *fl.split(), '-c', str(src), '-o', str(o)],
                           capture_output=True, text=True, errors='replace', cwd=HERE)
        if r.returncode or not o.exists(): log.write_text((r.stdout + r.stderr) or 'failed')
    return o if o.exists() else None

def funcs(o):
    """{symbol: (mode, bytes, {off: (type, symname, addend)})}"""
    e = ELFFile(open(o, 'rb')); st = e.get_section_by_name('.symtab'); res = {}
    rel = {}
    for s in e.iter_sections():
        if isinstance(s, RelocationSection):
            d = rel.setdefault(s['sh_info'], {})
            for r in s.iter_relocations():
                sy = st.get_symbol(r['r_info_sym'])
                nm = sy.name or e.get_section(sy['st_shndx']).name if isinstance(sy['st_shndx'], int) else sy.name
                d[r['r_offset']] = (r['r_info_type'], nm, r.entry.get('r_addend', 0))
    maps = {}
    for sy in st.iter_symbols():
        if sy.name in ('$a','$t'): maps.setdefault(sy['st_shndx'], []).append((sy['st_value'], sy.name[1]))
    for sy in st.iter_symbols():
        if sy['st_info']['type'] != 'STT_FUNC' or not isinstance(sy['st_shndx'], int) or not sy['st_size']: continue
        v = sy['st_value']; thumb = v & 1; v &= ~1
        mm = [x for x in sorted(maps.get(sy['st_shndx'], [])) if x[0] <= v]
        if mm and mm[-1][1] == 't': thumb = 1
        data = e.get_section(sy['st_shndx']).data()[v:v+sy['st_size']]
        rr = {k-v: x for k, x in rel.get(sy['st_shndx'], {}).items() if v <= k < v+sy['st_size']}
        res[sy.name] = ('thumb' if thumb else 'arm', data, rr)
    return res

def bl_target(mode, addr, w):
    if mode == 'arm':
        x = struct.unpack('<I', w)[0]; off = x & 0xffffff
        if off & 0x800000: off -= 1<<24
        t = addr + 8 + off*4
        if x>>28 == 15: t += (x>>24 & 1)*2
        return t
    a, b = struct.unpack('<HH', w); off = ((a & 0x7ff) << 12) | ((b & 0x7ff) << 1)
    if off & 0x400000: off -= 1<<23
    t = addr + 4 + off
    return t & ~3 if (b >> 11) == 0x1d else t

BL = {1, 10, 28, 29}   # PC24, THM_PC22, CALL, JUMP24
KNOWN = {}   # mangled name -> address, from "// SYM name hexaddr" annotations
def load_known(src):
    for m in re.finditer(r'^// SYM (\S+) (?:0x)?([0-9a-fA-F]+)', pathlib.Path(src).read_text(errors='replace'), re.M): KNOWN[m[1]] = int(m[2], 16)

def compare(f, mod, addr, strict=True):
    """-> (ok, ndiff_bytes, bad_relocs)"""
    mode, data, rr = f; sym = symbols(mod).get(addr)
    size = sym[2] if sym else len(data)
    r = rom(mod, addr, max(size, len(data)))
    a, b = bytearray(data), bytearray(r[:len(data)])
    bad = 0
    for o, (t, nm, add) in rr.items():
        w = bytes(b[o:o+4])
        m = re.search(r'_([0-9a-f]{8})(?![0-9a-f])', nm)
        if t in BL:
            tgt = bl_target(mode, addr+o, w)
        else:
            tgt = struct.unpack('<I', w)[0] - add if len(w) == 4 else 0
        want = KNOWN.get(nm, int(m[1], 16) if m else None)
        if strict and want is not None and (tgt & ~1) != want: bad += 1
        if t in BL and mode == 'arm' and len(w) == 4:   # keep condition (blx has 0xF)
            if w[3] >> 4 not in (0xF, a[o+3] >> 4) or w[3] >> 1 & 7 != 5: bad += 1
        a[o:o+4] = b'\0'*4; b[o:o+4] = b'\0'*4
    n = sum(x != y for x, y in zip(a, b))
    # length check: the compiled function must end on a symbol start or on zero padding before one
    # (dsd sometimes splits an unreachable trailing epilogue into its own symbol)
    end = addr + len(data); st = symbols(mod)
    if len(data) != size and end not in st:
        nxt = min((x for x in st if x > addr), default=end)
        tail = rom(mod, end, max(nxt - end, 0))
        n += abs(len(data) - size) if (len(data) > size or any(tail)) else 0
    if sym and sym[1] != mode: n += 1000
    return n == 0 and bad == 0, n, bad

def matches(src):
    load_known(src)
    return [(m[1], m[2], int(m[3], 16)) for m in re.finditer(r'^// MATCH (\S+) (\w+):(?:0x)?([0-9a-f]+)', pathlib.Path(src).read_text(), re.M)]

def pick(fs, name):
    if name in fs: return fs[name]
    c = [k for k in fs if name in k]
    return fs[min(c, key=len)] if c else None

def dis(mode, data, addr=0):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if mode == 'thumb' else capstone.CS_MODE_ARM); md.skipdata = True
    return ['%-7s %s' % (i.mnemonic, i.op_str) for i in md.disasm(data, addr)]

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd'); ap.add_argument('src', nargs='+'); ap.add_argument('-c'); ap.add_argument('-f', default=FLAGS); ap.add_argument('-a', default='', help='append flags')
    ap.add_argument('-r', default='02000000-0214bb80'); a = ap.parse_args()
    vers = a.c.split(',') if a.c else VERS; fl = a.f + ' ' + a.a
    if a.cmd == 'matrix':
        with ThreadPoolExecutor(16) as ex:
            jobs = {(s, v): ex.submit(compile_, s, v, fl) for s in a.src for v in vers}
        print('%-46s %s' % ('', ' '.join('%4s' % BUILD[v][-4:] for v in vers))); tot = dict.fromkeys(vers, 0); n = 0
        for s in a.src:
            for name, mod, addr in matches(s):
                row = []; n += 1
                for v in vers:
                    o = jobs[s, v].result()
                    if not o: row.append('ERR'); continue
                    f = pick(funcs(o), name)
                    if not f: row.append('-'); continue
                    ok, d, bad = compare(f, mod, addr); tot[v] += ok; row.append('OK' if ok else ('r%d' % bad if d == 0 else str(min(d, 9999))))
                print('%-46s %s' % ((f'{mod}:{addr:08x} ' + name)[:46], ' '.join('%4s' % x for x in row)))
        print('%-46s %s' % ('TOTAL of %d' % n, ' '.join('%4d' % tot[v] for v in vers)))
    elif a.cmd == 'diff':
        src, name = a.src; v = a.c or '2.0/sp1p5'; o = compile_(src, v, fl)
        if not o: 
            for l in OUT.glob(v.replace('/','_') + '/' + pathlib.Path(src).stem + '-*.log'): print(l.read_text()[-1500:])
            return
        fs = funcs(o); f = pick(fs, name); _, mod, addr = next(m for m in matches(src) if name in m[0] or m[0] in name)
        import difflib
        sz = symbols(mod)[addr][2]; A = dis(f[0], rom(mod, addr, sz), 0); B = dis(f[0], f[1], 0)
        rl = {o_: r[1] for o_, r in f[2].items()}
        print(compare(f, mod, addr), 'len', len(f[1]), sz)
        A = [re.sub(r'^(blx?)\s+#.*', r'bl', x) for x in A]; B = [re.sub(r'^(blx?)\s+#.*', r'bl', x) for x in B]
        for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, False).get_opcodes():
            for k in range(max(i2-i1, j2-j1)):
                x = A[i1+k] if i1+k < i2 else ''; y = B[j1+k] if j1+k < j2 else ''
                print('%s %-44s | %s' % (' ' if t == 'equal' else '*', x, y))
    elif a.cmd == 'search':
        lo, hi = (int(x, 16) for x in a.r.split('-')); idx = {}
        for ad, (n, m, sz) in symbols('main').items():
            if lo <= ad < hi: idx.setdefault((m, sz), []).append(ad)
        with ThreadPoolExecutor(16) as ex:
            jobs = {(s, v): ex.submit(compile_, s, v, fl) for s in a.src for v in vers}
        for s in a.src:
            for v in vers:
                o = jobs[s, v].result()
                if not o: print(s, v, 'ERR'); continue
                hits = []; miss = []
                fs = funcs(o)
                for nme, f in fs.items():
                    c = [ad for d in (0, 2) for ad in idx.get((f[0], len(f[1])+d), []) if compare(f, 'main', ad, False)[0]]
                    (hits if c else miss).append((nme, c, len(f[1])))
                print(f'{pathlib.Path(s).name} {v}: {len(hits)}/{len(fs)}')
                if len(vers) == 1:
                    for h in hits: print('   ', h[0], h[2], ' '.join('%08x' % x for x in h[1][:6]))
                    print('    MISS', ' '.join(f'{x[0]}:{x[2]:x}' for x in miss))
if __name__ == '__main__': main()
