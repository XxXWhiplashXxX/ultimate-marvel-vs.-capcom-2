
import zipfile, struct, json, sys, re
def le16(b,o): return b[o]|b[o+1]<<8
def les16(b,o): v=le16(b,o); return v-65536 if v>=32768 else v
def le32(b,o): return struct.unpack_from('<I',b,o)[0]
# ---------- CPS2 ----------
CFG={'cota':dict(set='xmcota',prog=["xmne.03f","xmne.04f","xmne.05b","xmn.06a","xmn.07a","xmn.08a","xmn.09a","xmne.10b"],fmt=8,dir=0xc14ea,hb=0xc1538,hit=0xc156c,n=13)}
def num_match(n,num):
    d=n.rfind('.')
    if d<0 or d+3>len(n): return False
    if not (n[d+1].isdigit() and n[d+2].isdigit()): return False
    if int(n[d+1:d+3])!=num: return False
    return all(c.isalpha() for c in n[d+3:])
def load_cps2(path,key):
    C=CFG[key]; z=zipfile.ZipFile(path); names={i.filename.split('/')[-1].lower():i.filename for i in z.infolist()}
    prog=bytearray(0x400000)
    for k,w in enumerate(C['prog']):
        got=w if w in names else next((n for n in names if num_match(n,3+k)),None)
        b=z.read(names[got])
        for i in range(0,len(b)-1,2):
            a=k*0x80000+i
            if a+1<len(prog): prog[a]=b[i+1]; prog[a+1]=b[i]
    return C,bytes(prog)
class Cps:
    def __init__(s,C,prog): s.C=C; s.p=prog
    def u16(s,a): return (s.p[a]<<8|s.p[a+1]) if a+2<=len(s.p) else 0
    def s16(s,a): v=s.u16(a); return v-65536 if v>=32768 else v
    def u32(s,a): return ((s.u16(a)<<16)|s.u16(a+2))&0xffffff
    def off(s,a): return s.s16(a) if s.C['fmt']==8 else s.u16(a)
    def count(s,base,cap):
        i=0; mn=1<<30
        while i*2<mn and i<cap:
            o=s.off(base+2*i)
            if o>0: mn=min(mn,o)
            i+=1
        return i
    def sprite_ok(s,sp):
        if not sp: return True
        if sp<0x400 or sp+10>len(s.p): return False
        pp=s.u32(sp+6); return s.u16(sp)<256 and 0x400<=pp<len(s.p)
    def box(s,hb,kind,id_,out):
        id_&=0x1fff
        if not id_ or not hb: return
        b=hb+8*id_
        x=dict(k=kind,x=s.s16(b),w=s.s16(b+2),y=s.s16(b+4),h=s.s16(b+6),id=id_)
        if x['w'] or x['h']: out.append(x)
    def load(s,cid):
        p=s.p; dp=s.u32(s.C['dir']+4*cid); hb=s.u32(s.C['hb']+4*cid)
        ng=s.count(dp,64); gts=[dp+s.off(dp+2*g) for g in range(ng)]; starts=sorted(set(gts))
        groups=[]
        for g in range(ng):
            gt=gts[g]; nx=[x for x in starts if x>gt]; lim=(nx[0]-gt)//2 if nx else 400
            na=min(lim,s.count(gt,400)); anims=[]
            for n in range(na):
                a=gt+s.off(gt+2*n); fr=[]; good=False; q=a
                for k in range(300):
                    if q+8>len(p): break
                    rec=s.u32(q); sp=s.u32(rec)
                    if not s.sprite_ok(sp) or rec+32>len(p): break
                    boxes=[]
                    a1=s.s16(rec+16); a2=s.s16(rec+18)
                    for j in range(3): s.box(hb,'hurt',s.s16(rec+20+2*j),boxes)
                    s.box(hb,'atk',a1,boxes)
                    if a2>0: s.box(hb,'atk',a2,boxes)
                    if a2<0: s.box(hb,'throw',a2,boxes)
                    fr.append(dict(spr=sp,rec=rec,dur=p[q+7],raw=p[q:q+8].hex(),recraw=p[rec:rec+32].hex(),boxes=boxes,addr=q))
                    if p[q+6]&0x80: good=True; break
                    q+=8
                if good and fr: anims.append(dict(group=g,index=n,addr=a,frames=fr))
            groups.append(anims)
        return groups
    def hit_rows(s,cid):
        st=s.u32(s.C['hit']+4*cid); end=st+32*200
        for i in range(s.C['n']):
            q=s.u32(s.C['hit']+4*i)
            if st<q<end: end=q
        return [s.p[a:a+32].hex() for a in range(st,end,32)]
# ---------- MvC2 ----------
def meltw(src,start,avail):
    d=[]; s=start; end=start+avail; flag=0; fbit=0
    def w():
        nonlocal s
        if s+2>end: return 0
        v=src[s]|src[s+1]<<8; s+=2; return v
    while s<end and len(d)<(16<<20):
        if not fbit: flag=w(); fbit=0x8000
        if flag&fbit:
            a=w()
            if a>>11: l=a>>11; a&=0x7ff
            else: l=w()
            if not a:
                if not l: break
                d.extend([0]*l)
            else:
                if a>len(d): break
                for k in range(l): d.append(d[len(d)-a])
        else: d.append(w())
        fbit>>=1
    return struct.pack('<%dH'%len(d),*d)
def load_mvc2(path,cid,names):
    z=zipfile.ZipFile(path); nm={i.filename.split('/')[-1].lower():i.filename for i in z.infolist()}
    ic11=z.read(nm['epr-23085a.ic11'])  # 0x250000 table lives in ic11 (0..0x400000)
    img=bytearray(ic11[:0x800000])
    top=0x250000; off=struct.unpack_from('<i',img,top+4*cid)[0]
    A=meltw(img,top+off,0x400000-min(0x400000,top+off))
    ca=le32(A,0); fb=le32(A,4); hb=le32(A,8)
    ofs=0x200 if cid==0x34 else 0x100
    groups=[]
    def boxes_of(row):
        r=fb+16*row; out=[]
        if r+16>len(A): return out
        v=[les16(A,r+2*i) for i in range(8)]
        def bx(k,i):
            i&=0x1fff
            if not i: return
            b=hb+8*i
            if b+8>len(A): return
            x=dict(k=k,x=les16(A,b),w=les16(A,b+2),y=les16(A,b+4),h=les16(A,b+6),id=i)
            if x['w'] or x['h']: out.append(x)
        for i in range(2,5): bx('hurt',v[i])
        if v[5]>0: bx('hurt',v[5])
        bx('atk',v[0])
        if v[1]>0: bx('atk',v[1])
        if v[1]<0: bx('throw',v[1])
        bx('catch',v[6]); return out
    for g,(gname,anames) in enumerate(names):
        gt=ca+le32(A,ca+ofs+4*g); anims=[]
        for n,s in enumerate(anames):
            eff=s.startswith('!'); start=ca+le32(A,gt+4*n); fs=8 if eff else 20; p=start; fr=[]; loop=-1
            for k in range(400):
                if p+fs>len(A): break
                f=A[p:p+fs]
                e=dict(dur=f[2],spr=le16(f,4),se=f[12],flag=f[10],raw=f.hex(),addr=p-ca)
                if not eff: e['boxrow']=le16(f,18); e['boxes']=boxes_of(e['boxrow'])
                fr.append(e)
                if f[3]&0x80:
                    lo=ca+le32(A,p+fs); idx=lo-start
                    if idx>=0 and idx%fs==0 and idx//fs<=k: loop=idx//fs
                    break
                p+=fs
            anims.append(dict(group=g,index=n,name=s.lstrip('!'),effect=eff,frames=fr,loop=loop,addr=start-ca))
        groups.append(dict(name=gname,anims=anims))
    p3=le32(A,12); p4=le32(A,16); end=p4 if p3<p4<=len(A) else len(A)
    rows=[A[p:p+28].hex() for p in range(p3,end-27,28)][:512]
    return groups,rows
if __name__=="__main__":
    src=open('/workspace/sentinel/fgdv/src/mvc2_names.h').read()
    grp=re.search(r'static const NmGroup nm_34\[\]=\{(.*?)\};',src).group(1)
    names=[]
    for gname,cnt,arr in re.findall(r'\{"([^"]*)",(\d+),(nm_34_\d+)\}',grp):
        a=re.search(r'static const char\*const '+arr+r'\[\]=\{(.*?)\};',src).group(1)
        names.append((gname,re.findall(r'"([^"]*)"',a)))
    g2,r2=load_mvc2('/workspace/sentinel/roms/mvsc2.zip',0x34,names)
    C,prog=load_cps2('/workspace/sentinel/roms/xmcota.zip','cota'); cp=Cps(C,prog)
    g1=cp.load(9); r1=cp.hit_rows(9)
    json.dump(dict(mvc2=g2,mvc2_rows=r2,cota=g1,cota_rows=r1),open('/workspace/sentinel/dump.json','w'))
    print('mvc2 groups',len(g2),sum(len(g['anims']) for g in g2),'rows',len(r2))
    print('cota groups',len(g1),[len(g) for g in g1],'rows',len(r1))
