# shared readers for the phase-2 generator: COTA sprites with palette lines, MvC2 Sentinel sprites with lines
import zipfile, struct, json, numpy as np, sys, functools
sys.path.insert(0,'/workspace/sentinel')
from dump import load_cps2, Cps, num_match, le16, les16, le32
Z='/workspace/sentinel/roms/'
C,prog=load_cps2(Z+'xmcota.zip','cota'); cp=Cps(C,prog)
YB=cp.u16(0xc151e+9*2)
PBASE=12
_gfx=None
def gfx():
    global _gfx
    if _gfx is not None: return _gfx
    z=zipfile.ZipFile(Z+'xmcota.zip'); nm={i.filename.split('/')[-1].lower():i.filename for i in z.infolist()}
    order=[13,15,17,19,14,16,18,20]; parts=[]
    for o in order:
        n='xmn.%dm'%o if 'xmn.%dm'%o in nm else next(k for k in nm if num_match(k,o))
        parts.append(np.frombuffer(z.read(nm[n]),dtype=np.uint8))
    each=len(parts[0]); g=np.zeros(each*8,dtype=np.uint8)
    for h in range(2):
        o=g[h*each*4:(h+1)*each*4].reshape(-1,8)
        for f in range(4):
            pw=parts[h*4+f].reshape(-1,2); o[:,f*2]=pw[:,0]; o[:,f*2+1]=pw[:,1]
    q=g.view(np.uint64)
    def unsh(b):
        n=len(b)
        if n==2: return b
        h=n//2; r=np.concatenate([unsh(b[:h].copy()),unsh(b[h:].copy())])
        t=r[h//2:h].copy(); r[h//2:h]=r[h:h+h//2]; r[h:h+h//2]=t; return r
    bank=0x200000//8
    for i in range(0,len(q),bank): q[i:i+bank]=unsh(q[i:i+bank].copy())
    _gfx=g; return g
BITS=np.array([0x80>>i for i in range(8)],dtype=np.uint8)
def tile(code):
    g=gfx(); t=g[code*128:(code+1)*128].reshape(16,2,4); out=np.zeros((16,16),dtype=np.uint8)
    for h in range(2):
        for pl in range(4):
            out[:,h*8:(h+1)*8]|=((t[:,h,pl][:,None]&BITS[None,:])!=0).astype(np.uint8)<<pl
    return out
def pieces(sp):
    out=[]
    if not sp: return out
    cnt=cp.u16(sp); typ=cp.u16(sp+2)
    # type 4 is drawn as the others with pieces (COTA's effects: smoke, the missile's blast, sparks)
    attr=0
    if typ==0: attr=cp.u16(sp+4); pp=cp.u32(sp+6); a=sp+10
    else: cnt=cp.u16(sp+4)+1; pp=cp.u32(sp+6); a=sp+10
    if cnt>256: return out
    mode=cp.u16(pp); pp+=2; x=y=0
    def s8(a): v=prog[a]; return v-256 if v>127 else v
    for k in range(cnt):
        if mode==0 or k==0: x+=cp.s16(pp); y+=cp.s16(pp+2); pp+=4
        else: x+=s8(pp); y+=s8(pp+1); pp+=2
        if typ==0: code=cp.u16(a); at=attr; a+=2
        else: code=cp.u16(a); at=cp.u16(a+2); a+=4
        out.append((x,y,code,at))
    return out
@functools.lru_cache(None)
def co_render(sp):
    """pixels: (line<<4)|pen with line = COTA attr&0x1f (raw), pen 0..14; 0xffff none"""
    ps=pieces(sp)
    if not ps: return None
    x0=min(p[0] for p in ps); y0=min(p[1] for p in ps)
    x1=max(p[0]+(((p[3]>>8)&15)+1)*16 for p in ps); y1=max(p[1]+(((p[3]>>12)&15)+1)*16 for p in ps)
    img=np.full((y1-y0,x1-x0),0xffff,dtype=np.uint16); nt=len(gfx())//128
    for (px,py,code,at) in reversed(ps):
        nx=((at>>8)&15)+1; ny=((at>>12)&15)+1; fx=at&0x20; fy=at&0x40; line=at&0x1f
        base=code+((YB&0x6000)<<3)
        for j in range(ny):
            for i in range(nx):
                c=(base+i+16*j) if (fx or fy) else ((base&~0xf)+((base+i)&0xf)+16*j)
                if c>=nt: continue
                t=tile(c)
                if fx: t=t[:,::-1]
                if fy: t=t[::-1,:]
                ii=nx-1-i if fx else i; jj=ny-1-j if fy else j
                X=px-x0+ii*16; Y=py-y0+jj*16; reg=img[Y:Y+16,X:X+16]; m=t!=15
                reg[m]=(line<<4)|t[m]
    return dict(px=img,ox=-x0,oy=-y0)
# ---- MvC2 Sentinel file ----
zz=zipfile.ZipFile(Z+'mvsc2.zip'); nm2={i.filename.split('/')[-1].lower():i.filename for i in zz.infolist()}
_big=zz.read(nm2['mpr-23056.ic25s'])+zz.read(nm2['mpr-23057.ic26'])
_a0=0x5348c20-0x4800000; F=_big[_a0:_a0+1204544]; del _big
CELLS=le32(F,0); SPRS=le32(F,4); COLS=le32(F,8)
NSPR=le32(F,SPRS)//4
def lz_unpack(src,o,size):
    dst=bytearray(size); s=o; n=0; flag=0; bit=0; L=len(src)
    while n<size and s<L:
        if not bit:
            flag=src[s]; s+=1; bit=0x80
            if s>=L: break
        if flag&bit:
            c=src[s]; s+=1; cnt=(c&15)+2; back=(c>>4)+1
            for k in range(cnt):
                if n>=size: break
                dst[n]=dst[n-back] if n>=back else 0; n+=1
        else: dst[n]=src[s]; s+=1; n+=1
        bit>>=1
    return dst
def _tw(x,y):
    r=0
    for k in range(7): r|=((y>>k)&1)<<(2*k)|((x>>k)&1)<<(2*k+1)
    return r
TW=np.array([[_tw(x,y) for x in range(128)] for y in range(128)],dtype=np.int64)
@functools.lru_cache(None)
def cell(no):
    o=CELLS+le32(F,CELLS+4*no)
    if o+4>len(F): return None
    dw,dh,tw_,th=F[o]*8,F[o+1]*8,F[o+2]*8,F[o+3]*8
    raw=np.frombuffer(bytes(lz_unpack(F,o+4,tw_*th//2)),dtype=np.uint8)
    nib=np.empty(len(raw)*2,dtype=np.uint8); nib[0::2]=raw&15; nib[1::2]=raw>>4
    s=min(tw_,th); px=np.zeros((th,tw_),dtype=np.uint8)
    if s>0:
        ys,xs=np.mgrid[0:th,0:tw_]; blk=(ys//s) if tw_<=th else (xs//s)
        idx=blk*s*s+TW[ys%s,xs%s]; px=nib[np.clip(idx,0,len(nib)-1)]
    return (dw,dh,tw_,th,px)
@functools.lru_cache(None)
def mv_render(spr):
    """pixels (line<<4)|v, v 1..15; 0xffff none"""
    if spr>=NSPR: return None
    p=SPRS+le32(F,SPRS+4*spr); cnt=le16(F,p); p+=2; ox=oy=0; pcs=[]
    for k in range(cnt):
        ox-=les16(F,p); oy-=les16(F,p+2); at=le16(F,p+4); c=le16(F,p+6); p+=8
        cl=cell(c)
        if not cl or not cl[0] or not cl[1]: continue
        pcs.append((ox,oy,at,cl))
    if not pcs: return None
    x0=min(p[0] for p in pcs); y0=min(p[1] for p in pcs); x1=max(p[0]+p[3][0] for p in pcs); y1=max(p[1]+p[3][1] for p in pcs)
    img=np.full((y1-y0,x1-x0),0xffff,dtype=np.uint16)
    for (x,y,at,(dw,dh,tw_,th,px)) in pcs:
        line=(at&0x3ff)>>4
        for yy in range(dh):
            ry=dh-1-yy if at&0x4000 else yy
            sy=th-1-ry
            if sy<0 or sy>=th: continue
            row=px[sy]
            for xx in range(dw):
                sx=dw-1-xx if at&0x8000 else xx
                if sx>=tw_: continue
                v=row[sx]
                if v: img[y-y0+yy,x-x0+xx]=(line<<4)|v
    return dict(px=img,ox=-x0,oy=-y0)
def mv_colors(idx=0):
    return [[le16(F,COLS+2*(idx*0x80+l*16+v)) for v in range(16)] for l in range(8)]
def co_colors(idx=0, lines=4):
    pa=cp.u32(0x3362+4*9)+0x80*idx
    return [[cp.u16(pa+32*l+2*v) for v in range(15)] for l in range(lines)]
