#!/usr/bin/env python3
# pixdiff.py A_DIR B_DIR : compare same-named PNGs; prints per-file differing pixel count / max channel delta. exit 1 if any differ.
import sys,os,glob
import numpy as np
from PIL import Image
a,b=sys.argv[1:3]; bad=0; n=0
for f in sorted(glob.glob(a+'/*.png')):
    g=os.path.join(b,os.path.basename(f))
    if not os.path.exists(g): print("MISSING",g); bad+=1; continue
    x=np.asarray(Image.open(f).convert('RGB')).astype(int); y=np.asarray(Image.open(g).convert('RGB')).astype(int)
    n+=1
    if x.shape!=y.shape: print("SIZE",os.path.basename(f),x.shape,y.shape); bad+=1; continue
    d=np.abs(x-y).max(axis=2); c=int((d>0).sum())
    print("%-28s %s  diff_px=%d max=%d"%(os.path.basename(f),"SAME" if c==0 else "DIFF",c,int(d.max())))
    bad+= c>0
print("files=%d differing=%d"%(n,bad)); sys.exit(1 if bad else 0)
