#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Dumps a MP5 message file (messdata_eng.bin / board.dat / mini.dat) as text, one line per message:  DDDD:NNNN  text.
Codes are shown as {14:n} (icon), {28:n} (colour), {30:n}, {31:n} (inserted message); 10 = \\n.
With --msgfix also prints the port's rewrite (applies port/config/mp5_msgfix.c rules via the host helper if built).
usage: dump_mess.py FILE [--grep REGEX]"""
import sys, struct, re
SPECIAL = {16:' ',10:'\n',130:',',133:'.',194:'!',195:'?',92:"'",61:'-',60:'+',123:':',95:'/',93:'(',94:')',126:'&',124:'%',135:'#',134:'_',91:'"'}
def r32(d,o): return struct.unpack('>I',d[o:o+4])[0]
def msgs(d):
    nd=r32(d,0); base=4
    for dr in range(nd):
        ds=base+r32(d,base+4*dr)
        nm=r32(d,ds); mb=ds+4
        for n in range(nm):
            mo=mb+r32(d,mb+4*n)+4
            e=d.index(b'\0',mo)
            yield dr,n,d[mo:e]
def dec(b):
    out=[];i=0
    while i<len(b):
        c=b[i]
        if c in (14,28,30,31):
            out.append('{%d:%d}'%(c,b[i+1]));i+=2;continue
        if c in SPECIAL: out.append(SPECIAL[c] if c!=10 else '\\n')
        elif 32<=c<127: out.append(chr(c))
        else: out.append('<%d>'%c)
        i+=1
    return ''.join(out)
if __name__=='__main__':
    f=sys.argv[1]; g=None
    if '--grep' in sys.argv: g=re.compile(sys.argv[sys.argv.index('--grep')+1],re.I)
    d=open(f,'rb').read()
    for dr,n,b in msgs(d):
        t=dec(b)
        if g is None or g.search(t): print('%04d:%04d  %s'%(dr,n,t))
