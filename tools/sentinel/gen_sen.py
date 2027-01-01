# gen_sen.py: phase-2 Sentinel tables from COTA (dump.json) -> C headers
import json, pickle, sys, numpy as np
sys.path.insert(0,'/workspace/sentinel')
D=json.load(open('/workspace/sentinel/dump.json'))
M=pickle.load(open('/workspace/sentinel/match.pkl','rb'))
import cota_lib as CL
from dump import le16, les16, le32
# COTA pic addr -> MvC2 sprite when identical and same anchor
c2m={}
for mv,(iou,ca,off) in M.items():
    if iou>=0.97 and tuple(off)==(0,0) and ca not in c2m: c2m[ca]=mv
# (mvc2 group, no, cota group, no, S, A, R, template group, no)   S/A/R None: COTA timing
T=[   # best-of (min startup, max active, min recovery) vs the MvC2 move with the same DRAWING (counterpart), Dec 31; no match = COTA timing
 (7,0, 7,0, 7,12,12),     # s.LP: Build 17, 12 active frames split as MvC2 s.MP's two hits (slp_split below)
 (8,0, 8,0, 4,3,18),
 (8,1, 8,1, 11,14,30),      # s.MK: the launcher, COTA's 17 pictures
 (8,2, 8,2, 13,8,24),       # s.HK
 (9,0, 15,0, 7,12,12),    # c.LP: Build 22 (the user's call), as s.LP: 12 active frames split as MvC2 s.MP's two hits (slp_split below)
 (10,0, 16,0, 6,3,15),
 (10,1, 16,1, 9,9,16),
 (10,2, 16,2, 12,26,22),
 (11,0, 17,0, 8,3,18), (11,3, 17,3, 8,3,18),
 (11,1, 17,1, 11,7,19), (11,4, 17,4, 11,7,19),
 (11,2, 17,2, 12,9,24), (11,5, 17,2, 12,9,24),   # COTA's j.HP is 17,2 from any jump (02BE72); 17,5 is not Sentinel's
 (12,0, 18,0, 8,3,20), (12,3, 18,3, 8,3,20),
 (12,1, 18,1, 6,5,21), (12,4, 18,1, 6,5,21),   # j.MK is 18,1 from any jump (02BEF8); 18,4 is not his
 (12,2, 18,2, 10,8,29), (12,5, 18,2, 10,8,29),  # j.HK is 18,2 from any jump (02BFCC); 18,5 is down + HK
 (20,0, 8,1, 11,14,30),     # df+HK (pl34_upper): the same launcher
]
# new anims in Char_Extra (20): the dives, COTA timing, j.HP's frames as template
# (group, place, COTA group, no, template group, no, kind, loop)  kind 0 attack, 1 body without attack, 2 effect that hits, 3 effect for show
NEW=[ (20,2, 22,25, 11,2, 0, None),  # air d+MP
      (20,3, 22,35, 11,2, 0, 1),     # air d+HP: loops until it lands
      (7,1, 7,1, 7,1, 1, None),      # s.MP: the missiles
      (9,1, 15,1, 9,1, 1, None),     # c.MP
      (20,4, 22,18, 9,2, 1, None),   # c.HP: the missile
      (20,5, 22,19, 7,1, 1, None), (20,6, 22,20, 7,1, 1, None), (20,7, 22,21, 7,1, 1, None),   # s.MP fired again, the press, the end
      (20,8, 22,22, 9,1, 1, None), (20,9, 22,23, 9,1, 1, None), (20,10, 22,24, 9,1, 1, None),  # and crouching
      (21,31, 12,166, 21,26, 2, 1), (21,32, 12,167, 21,26, 2, 1),   # the MP missiles
      (21,33, 12,165, 21,26, 2, 0),  # the HP missile
      (21,34, 12,208, 21,26, 3, None),  # smoke
      (21,35, 12,204, 21,26, 3, None),  # the big explosion
      (21,36, 12,207, 21,26, 2, None),  # a grenade
      (21,37, 12,139, 21,26, 3, None), (21,38, 12,140, 21,26, 3, None),  # steam, left and right
      (20,11, 11,0, 7,1, 1, None),   # the MP throw (COTA's), on the ground
      (20,12, 11,22, 7,1, 1, None),  # and in the air
      (21,9, 12,195, 21,9, 5, 0),    # the Rocket Punch's fist at its angles: COTA's pictures, this game's boxes (kind 5)
      (21,13, 12,196, 21,13, 5, 0),
      (21,5, 12,194, 21,5, 5, 0),     # Build 15: the medium's fist, COTA's straight one (was this game's own)
      (21,39, 12,224, 21,26, 3, None), (21,40, 12,225, 21,26, 3, None), (21,41, 12,226, 21,26, 3, None),  # sparks when hit
      (21,42, 11,23, 21,26, 3, None),  # the win pose's oval
      # Build 14: the HP throw's fist (COTA 11,25-30 frame 18; objects read off the recomp's RAM): before it turns 12,174 /
      # 175 / 177 (straight / down / up), the fist 12,194 / 195 / 196, the links 12,197 / 198 / 199. Show only (shl34_05)
      (21,43, 12,174, 21,26, 3, None), (21,44, 12,175, 21,26, 3, None), (21,45, 12,177, 21,26, 3, None),
      (21,46, 12,194, 21,26, 3, None), (21,47, 12,195, 21,26, 3, None), (21,48, 12,196, 21,26, 3, None),
      (21,49, 12,197, 21,26, 3, None), (21,50, 12,198, 21,26, 3, None), (21,51, 12,199, 21,26, 3, None),
      # COTA's air command kicks (its dispatch at 02BED6 and 02BFAA): up + MK 22,0, down + MK 22,1, forward or back + MK 22,2,
      # COTA's timing, j.MK's MvC2 frames as template; down + HK 18,5 (kind 2: no template sound, COTA's 0x17b from the code)
      (20,13, 22,0, 12,1, 0, None), (20,14, 22,1, 12,1, 0, None), (20,15, 22,2, 12,1, 0, None),
      (20,16, 18,5, 12,2, 2, None),
]
OWN={ (21,31):0x8003, (21,32):0x8003, (21,33):0x8003 }   # without the zip: the drone's bomb; the rest nothing (0x7fff)
AMAP=json.load(open('/workspace/sentinel/anim_map.json'))
def counterpart(cg,cn):
    """the MvC2 normal (groups 7-12) whose pictures are COTA's cg,cn (anim_map.json, best overlap, 0.4 or more)"""
    best=None
    cg,cn={(17,3):(17,0),(17,4):(17,1),(18,3):(18,0)}.get((cg,cn),(cg,cn))   # the second jump set's copies: identical frames
    for e in AMAP:
        if 7<=e['g']<=12 and (e['cg'],e['ci'])==(cg,cn) and e['jac']>=0.4 and (best is None or e['jac']>best['jac']): best=e
    return (best['g'],best['i'],best['jac']) if best else None
MAPREP=[]
SNDREP=[]
# Build 14 (the sound audit): the template's frame sounds off: crouching down / standing up (COTA silent), the walks (the stomp
# from s_pl34.c on COTA's frame, one before the step's picture), the dives (their whoosh / drop sound from the code)
SECLR={(3,0),(3,2),(0,2),(0,8),(0,3),(0,9),(20,2),(20,3)}
WHOOSH=0x25                 # MvC2 Sentinel's whoosh (the se byte of 8,1 / 11,2 / 12,x)
COTA_WHOOSH=(6,1)           # COTA frame sound nibbles 6 (0x17a, on j.HP where MvC2 has 0x25) and 1 (0x140, c.MK/c.HK where MvC2 has 0x25)
def isatk(f): return any(b['k']=='atk' for b in f['boxes'])
def phases(frs,atk):
    a=[i for i,f in enumerate(frs) if atk(f)]
    if not a: return [list(range(len(frs))),[],[]]
    return [list(range(a[0])), list(range(a[0],a[-1]+1)), list(range(a[-1]+1,len(frs)))]
def alloc(durs,total):
    n=len(durs)
    if n==0 or total<=0: return []
    if total<n:   # keep total frames, evenly, always the last
        keep=sorted(set(int(round((k+1)*n/total))-1 for k in range(total)))
        return [(i,1) for i in keep]
    s=sum(durs); raw=[d*total/s for d in durs]; b=[max(1,int(r)) for r in raw]
    while sum(b)>total:
        j=max(range(n),key=lambda i:(b[i]-raw[i]) if b[i]>1 else -9); b[j]-=1
    while sum(b)<total:
        j=max(range(n),key=lambda i:raw[i]-b[i]); b[j]+=1
    return list(enumerate(b))
pool=[]; poolix={}
def box(b):
    k=(b['x'],b['w'],b['y'],b['h'])
    if k not in poolix: poolix[k]=len(pool); pool.append(k)
    return poolix[k]
fbs=[]; fbix={}
def mkfb(cf,tkey):
    atk=[box(b) for b in cf['boxes'] if b['k']=='atk']
    hurt=[box(b) for b in cf['boxes'] if b['k']=='hurt']
    v=[atk[0] if atk else -2, atk[1] if len(atk)>1 else -1,
       hurt[0] if hurt else -2, hurt[1] if len(hurt)>1 else -2, hurt[2] if len(hurt)>2 else -2, hurt[3] if len(hurt)>3 else -2]
    k=tuple(v)+tkey
    if k not in fbix: fbix[k]=len(fbs); fbs.append(k)
    return fbix[k]
sprs=[]; sprix={}
def spr_of(ca,own,fy=0):
    if not fy and ca in c2m: return c2m[ca]
    key=(ca,fy)
    if key not in sprix: sprix[key]=len(sprs); sprs.append([ca,own,fy])
    return 0x7600+sprix[key]
frames=[]; anims=[]
# the walks: this game's stomp (frames 2 and 7, sound 31) on COTA's footstep frames (forward 3 and 11, back 8 and 22)
ANCH={ (0,2):[(3,2),(11,7)], (0,8):[(3,2),(11,7)], (0,3):[(8,2),(22,7)], (0,9):[(8,2),(22,7)] }
# the user's rule (23:55): a move MvC2 has (the T list: its normals and air normals, df+HK) hits and is hit with MvC2's own
# boxes, attack and body, on the best-of timing with COTA's pictures: each phase (startup, active, recovery) of the
# MvC2 animation is spread by time over the same phase here. s.MK, df+HK (and the assist and variable counter, which use
# s.MK's animation) take MvC2's s.HK launcher (8,2), the user's call (23:50)
def mvc2_phase_frames(tg,tn):
    fr=D['mvc2'][tg]['anims'][tn]['frames']; ph=phases(fr,isatk); out=[]
    for p in range(3):
        o=[]
        for i in ph[p]: o+=[i]*max(1,fr[i]['dur'])
        out.append(o)
    return (tg,tn,out)
BOXSRC={}
def build(mg,mn,cg,cn,S,A,R,tg,tn,kind=0,loop=None,rev=False):
    cfr=D['cota'][cg][cn]['frames']
    if rev: cfr=cfr[::-1]   # played backwards
    tfr=D['mvc2'][tg]['anims'][tn]['frames']
    cph=phases(cfr,isatk); tph=phases(tfr,isatk)
    out=[]
    if S is None:
        sel=[(i,cfr[i]['dur']) for i in range(len(cfr))]; ph=[0 if i in cph[0] else 1 if i in cph[1] else 2 for i in range(len(cfr))]
    else:
        sel=[];ph=[]
        for p,tot in enumerate((S-1,A,R)):
            idx=cph[p]; got=alloc([cfr[i]['dur'] for i in idx],tot)
            for j,d in got: sel.append((idx[j],d)); ph.append(p)
    used=set(); used5=set(); first=len(frames)
    ov=BOXSRC.get((mg,mn)); ptot=[sum(d for (ci,d),q in zip(sel,ph) if q==p) for p in range(3)]; pt=[0,0,0]
    for k,((ci,d),p) in enumerate(zip(sel,ph)):
        tp=tph[p] or tph[1] or tph[0] or tph[2] or [0]
        pos=sum(1 for q in ph[:k] if q==p); cnt=ph.count(p)
        ti=tp[min(len(tp)-1,pos*len(tp)//max(1,cnt))]
        firstuse = ti not in used; used.add(ti)
        if kind==5:
            an=ANCH.get((mg,mn))
            if an:   # pinned: COTA's frame a shows the template's frame b (the walks' steps)
                pts=[(0,0)]+an+[(len(sel),len(tfr))]
                for (a0,b0),(a1,b1) in zip(pts,pts[1:]):
                    if a0<=k<a1: ti=b0+(b1-b0)*(k-a0)//(a1-a0); break
            else: ti=min(len(tfr)-1,k*len(tfr)//len(sel))
            firstuse = ti not in used5; used5.add(ti)   # Build 11: its own set (the phase pass above had filled used, so no frame kept its sound)
        own=tfr[ti]['spr'] if mg!=21 or kind==5 else OWN.get((mg,mn),0x7fff)
        if kind==3: cfr[ci]=dict(cfr[ci],boxes=[])
        cf=cfr[ci]
        bt=-1; fkey=(tg,tn,ti)
        if ov:   # MvC2's own frame box, whole (the C copies its record): the frame at the same time in the same phase
            bg,bn,ovp=ov; src=ovp[p] or ovp[1] or ovp[0] or ovp[2]
            bt=src[min(len(src)-1,pt[p]*len(src)//max(1,ptot[p]))]
            mf=D['mvc2'][bg]['anims'][bn]['frames'][bt]
            cf=dict(cf,boxes=[b for b in mf['boxes'] if b['k'] in ('hurt','atk')])
            fkey=('mv',bg,bn,bt)
            pt[p]+=d
        fy=0
        if (mg,mn)==(20,3):   # COTA 02CAF0/02CB7C: frame flag on -> $4d bit 1 (vertical flip, 013A64), pivot record word +30 & 0xfff (013A70)
            rr=bytes.fromhex(cfr[ci]['recraw']); w30=(rr[30]<<8)|rr[31]
            if int(cfr[ci]['raw'][8:10],16) or int(cfr[ci]['raw'][10:12],16): fy=0x8000|((w30&0xfff) if w30&0x8000 else 0)
        frames.append(dict(ci=ci,fy=fy,se=0,pr=int(cfr[ci]['recraw'][8:10],16),spr=spr_of(cfr[ci]['spr'],own,fy),ctr=d,tmpl=ti,first=1 if firstuse else 0,fb=mkfb(cf,fkey),bt=bt,ph=p,atk=[(b['x'],b['w'],b['y'],b['h']) for b in cf['boxes'] if b['k']=='atk']))
    # COTA loop point for whole-COTA-timing anims: loop to last frame
    if loop=='map':   # the template's loop frame, where its picture now starts
        ml=D['mvc2'][tg]['anims'][tn]['loop']; loop=next((j for j,f in enumerate(frames[first:]) if f['tmpl']>=ml),0)
    anims.append(dict(g=mg,n=mn,tg=tg,tn=tn,first=first,cnt=len(frames)-first,loop=loop if loop is not None else len(frames)-first-1,kind=kind,bg=ov[0] if ov else 0,bn=ov[1] if ov else 0))
    fl=frames[first:]
    if ( kind in (0,4) or (mg,mn)==(20,16) ) and (mg,mn) not in ((20,2),(20,3)):   # 20,16 air d+HK: a normal too (kind 2 only for its codes)
        put=[]
        for i,f in enumerate(D['cota'][cg][cn]['frames']):   # Build 14 (the sound audit): COTA's own whoosh frame first
            if int(f['raw'][0:2],16)&15 in COTA_WHOOSH:
                k=next((k for k,x in enumerate(fl) if x['ci']>=i),None)
                if k is not None: put.append((k,'COTA %d,%d frame %d sound %d'%(cg,cn,i,int(f['raw'][0:2],16)&15)))
        if ov and not put:
            mvfr=D['mvc2'][ov[0]]['anims'][ov[1]]['frames']
            for i,f in enumerate(mvfr):
                if f['se']==WHOOSH:
                    k=next((k for k,x in enumerate(fl) if x['bt']==i),None)
                    if k is None: k=next((k for k,x in enumerate(fl) if x['bt']>i),None)
                    if k is not None: put.append((k,'MvC2 %d,%d frame %d'%(ov[0],ov[1],i)))
        if not put:   # user rule (Dec 31): his whoosh on every normal but the missile / laser moves; neither game has one here -> the first active frame
            k=next((k for k,x in enumerate(fl) if x['ph']==1),None)
            if k is not None: put.append((k,'first active frame (rule: every normal)'))
        if put:
            for x in fl: x['se']=0xff
            for k,_ in put: fl[k]['se']=WHOOSH
        SNDREP.append('%d,%d: %s'%(mg,mn,'; '.join('frame %d <- %s'%(k,w) for k,w in put) if put else 'none in either game (code swing only)'))
    if (mg,mn) in SECLR:   # Build 14: COTA has no frame sound here (the code plays it, on COTA's frame)
        for x in fl: x['se']=0xff
    return fl
rep=[]
for (mg,mn,cg,cn,S,A,R) in T:
    cpt=counterpart(cg,cn)
    if cpt: BOXSRC[(mg,mn)]=mvc2_phase_frames(cpt[0],cpt[1])
    MAPREP.append('%d,%d <- COTA %d,%d: boxes %s'%(mg,mn,cg,cn,'MvC2 %d,%d (overlap %.2f)'%cpt if cpt else "COTA's own"))
    fr=build(mg,mn,cg,cn,S,A,R,mg if mg!=20 else 8,mn if mg!=20 else 2)
    if (mg,mn) in ((8,1),(8,2),(20,0)): anims[-1]['kind']=4   # no MvC2 kick bursts: the grenades are shl34_05's
    # report frame data
    t=0;s=None;a=0
    for f in fr:
        if f['ph']==1:
            s = s or t+1; a+=f['ctr']
        t+=f['ctr']
    rep.append('%d,%d <- COTA %d,%d: startup %s active %d total %d frames %d'%(mg,mn,cg,cn,s,a,t,len(fr)))
for (mg,mn,cg,cn,tg,tn,kind,loop) in NEW:
    if kind==0 and (mg,mn) not in ((20,2),(20,3)):
        cpt=counterpart(cg,cn)
        if cpt: BOXSRC[(mg,mn)]=mvc2_phase_frames(cpt[0],cpt[1])
        MAPREP.append('%d,%d <- COTA %d,%d: boxes %s'%(mg,mn,cg,cn,'MvC2 %d,%d (overlap %.2f)'%cpt if cpt else "COTA's own"))
    fr=build(mg,mn,cg,cn,None,None,None,tg,tn,kind,loop)
    rep.append('%d,%d <- COTA %d,%d (new): %d frames, %d long'%(mg,mn,cg,cn,len(fr),sum(f['ctr'] for f in fr)))
# stage 6: only the pictures (kind 5: this game's boxes and codes). total None: COTA's timing; else this game's length kept
LOOKS=[ (0,0, 0,0, None), (0,1, 0,0, None), (0,4, 0,0, None), (0,5, 0,0, None),   # standing
        (0,2, 0,1, None), (0,3, 0,2, None), (0,8, 0,1, None), (0,9, 0,2, None),   # walking forward (COTA 0,1) and back (COTA's own, 0,2)
        (3,1, 3,1, None),                                                         # crouching
        (2,0, 2,0, 6), (2,1, 2,1, 6),        # the dashes
        (3,0, 3,0, None),                    # crouching down: COTA 3,0 (Build 15; was COTA 4,0, the standing up, so it looked played twice)
        (3,2, 4,0, None),                    # standing up: COTA 4,0, on COTA's timing
        (4,0, 5,0, 8), (4,1, 5,1, 12),       # turning
        (17,0, 19,0, 30),                    # getting up
        (21,22, 23,16, None),                # Sentinel Force's pointing: COTA 23,16 whole (11 frames, 15 long; MvC2 kept 1 picture), then the same 72-frame hold (COTA 02D6D2: $58 = 0x48)
        (18,0, 21,0, 119), (19,0, 21,0, 119),  # the entrance and the win
        # (21,30) the taunt: MvC2's own (COTA has no taunt); was overwritten here with COTA 22,26 cut to 36 frames, which dropped the electricity
]
# the HP throw aimed (COTA 02E45C: stick down / none / up -> $4f 0/2/4 -> 11,26/25/27 ground, 11,29/28/30 air (table 02E490);
# return 23,3/1/5, air 23,9/7/11 (02E52E)). COTA's pictures on this game's throw anims (kind 5: its codes, boxes, timing map)
# Char_Extra 17-19 ground down/forward/up, 20-22 their returns, 23-25 air, 26-28 air returns
AIMS=[(20,17,11,26,21,0),(20,18,11,25,21,0),(20,19,11,27,21,0),(20,20,23,3,21,1),(20,21,23,1,21,1),(20,22,23,5,21,1),
      (20,23,11,29,21,14),(20,24,11,28,21,14),(20,25,11,30,21,14),(20,26,23,9,21,15),(20,27,23,7,21,15),(20,28,23,11,21,15),
      (20,29,11,39,21,0),(20,30,11,40,21,14)]   # the wind-ups (02DAC8 / 02DB2E)
# Rocket Punch launches (COTA 02D75C: anim 23, table 02D774 by strength + air): L 23,2  M 23,0  H 23,4, air 23,8 / 23,6 / 23,10
# (the returns are COTA 23,3/1/5, air 23,9/7/11 (02D7E8), already 20,20..22 and 20,26..28)
AIMS+=[(20,31,23,2,21,0),(20,32,23,0,21,0),(20,33,23,4,21,0),(20,34,23,8,21,14),(20,35,23,6,21,14),(20,36,23,10,21,14)]
for (mg,mn,cg,cn,tg,tn) in AIMS:
    fr=build(mg,mn,cg,cn,None,None,None,tg,tn,5,None)   # holds its last frame (COTA: the fist is out / the return ends)
    rep.append('%d,%d <- COTA %d,%d (aim, template %d,%d): %d frames, %d long, loop %d'%(mg,mn,cg,cn,tg,tn,len(fr),sum(f['ctr'] for f in fr),anims[-1]['loop']))
for (mg,mn,cg,cn,tot) in LOOKS:
    if tot is None: fr=build(mg,mn,cg,cn,None,None,None,mg,mn,5,'map')
    else: fr=build(mg,mn,cg,cn,abs(tot)+1,0,0,mg,mn,5,'map',tot<0)
    rep.append('%d,%d <- COTA %d,%d (look): %d frames, %d long, loop %d'%(mg,mn,cg,cn,len(fr),sum(f['ctr'] for f in fr),anims[-1]['loop']))
# Build 21 (the user's call): Sentinel Force's pointing played once, then the point held to the end of the move. COTA 23,16 ends
# on its point (frame 10, the end flag 0x8001: COTA holds it); here the look had loop 0, so the 15-frame pointing restarted
# about five times during the 72-frame hold. Now it loops on its last frame (holds the point)
_sf=next(x for x in anims if (x['g'],x['n'])==(21,22)); _sf['loop']=_sf['cnt']-1
rep.append('Build 21: 21,22 loop -> %d (hold the point)'%_sf['loop'])
# Build 15 (the user's call, over the newest-game rule): s.LP and c.MK hit with COTA's attack boxes on their active frames
# (COTA's reach the fist and foot drawn: s.LP COTA 7,0 f1 to 189 forward, drawn to 190; MvC2's to 121. c.MK COTA 16,1 to 153,
# drawn to 163; MvC2's to 94). c.HP's missile: on its first frame a box over his arm and the blast (COTA 22,18 f14's new
# pixels: 66..124 forward, 31..99 up; the missile starts at 124, 67), so it hits a foe right in front of him
def set_atk(mg,mn,ks,bl,keep=False):
    a=next(x for x in anims if (x['g'],x['n'])==(mg,mn))
    for k in ks:
        f=frames[a['first']+k]; v=list(fbs[f['fb']])
        old=[pool[i] for i in v[:2] if i>=0]
        ab=[box(dict(x=b[0],w=b[1],y=b[2],h=b[3])) for b in bl]
        if keep: ab=[i for i in v[:1] if i>=0]+ab
        nv=tuple([ab[0], ab[1] if len(ab)>1 else -1]+v[2:6])+('b15',mg,mn,k)
        if nv not in fbix: fbix[nv]=len(fbs); fbs.append(nv)
        f['fb']=fbix[nv]; f['bt']=-1; f['atk']=[pool[i] for i in ab]
        rep.append('Build 15 box %d,%d f%d: %s -> %s'%(mg,mn,k,old,f['atk']))
set_atk(7,0,[1],[(-78,50,-86,14),(-153,36,-61,12)])
set_atk(10,1,[3,4,5],[(-87,66,-44,21)])
set_atk(21,33,[0],[(29,29,2,34)],keep=True)
# Build 16 (the user's call): crouching HK's first hit reaches as far as crouching MK's (153 forward; its own to 94), at its own height
set_atk(10,2,[5],[(-87,66,-32,20)])
# Build 17 (the user's call): s.LP hits twice on vanilla MvC2 s.MP's timing (its 7,1: hit 1 on frames 7-12, no box 13-15, hit 2
# (cg_type 1, HIT_RESET) 16-18). The 12 active frames are cut 6 / 3 / 3 by time, the pictures where they fall; hits 1 and 2 with
# s.LP's Build 15 boxes, the gap none. s_pl34.c starts hit 2 at time 15
def slp_split(mg=7,mn=0):
    a=next(x for x in anims if (x['g'],x['n'])==(mg,mn)); f0=a['first']
    fl=frames[f0:f0+a['cnt']]
    act=[i for i,f in enumerate(fl) if f['ph']==1]
    hv=list(fbs[fl[1]['fb']])[:2]          # the Build 15 boxes (set_atk on frame 1)
    hb=[pool[i] for i in hv if i>=0]
    # Build 19 (the user: animate as MvC2's s.MP, with COTA's pictures): MvC2 s.MP (7,1) is 124 | 132 hit 1 | 125 (whoosh) |
    # 126 hit 2 | 127 128 129 132 131 130. By drawing (overlap at the anchor) these are COTA 7,0 #0 (0.999) | #3 (0.946) |
    # none: MvC2's own "about to fire" frame, closest #3 (0.895) | #1 (0.996) | #2 (0.938), #3 (0.906), #3 (0.945), #3, #4 (0.945),
    # #5 (1.0). Startup and the active 12 follow MvC2's holds exactly (6 | 6 | 3 | 3); the recovery keeps Build 18's 12 frames
    # (COTA's, the best-of rule) in MvC2's picture order #2 #3 #4 #5, then COTA's #6 to stand
    pic={f['ci']:f for f in fl}
    SEG=[(3,'h',0xff)]*6+[(3,'-',WHOOSH)]*3+[(1,'h',0xff)]*3
    new=[]; pos=0
    for i in act:
        f=fl[i]
        for u in range(f['ctr']):
            ci,kind,se=SEG[pos]; seg=(0 if pos<6 else 1 if pos<9 else 2); pos+=1
            if new and new[-1]['_seg']==seg: new[-1]['ctr']+=1; continue
            v=list(fbs[f['fb']])
            v[0],v[1]=(hv[0],hv[1]) if kind=='h' else (-2,-1)
            k=tuple(v)+('b17slp',1 if kind=='-' else 0)
            if k not in fbix: fbix[k]=len(fbs); fbs.append(k)
            nf=dict(f,ctr=1,fb=fbix[k],bt=-1,atk=hb if kind=='h' else [],ci=ci,spr=pic[ci]['spr'],se=se,_seg=seg)
            if seg: nf['first']=0
            new.append(nf)
    for nf in new: del nf['_seg']
    assert pos==12, pos
    rec=[i for i,f in enumerate(fl) if f['ph']==2]
    assert sum(fl[i]['ctr'] for i in rec)==12
    RD={2:2,3:5,4:3,5:1,6:1}
    newr=[dict(fl[i],ctr=RD[fl[i]['ci']],se=0xff) for i in rec]   # Build 22: the one whoosh is before the pop (c.LP's COTA one on its recovery goes)
    assert [f['ci'] for f in newr]==[2,3,4,5,6] and sum(f['ctr'] for f in newr)==12
    lo,hi=f0+act[0],f0+rec[-1]+1; delta=len(new)+len(newr)-(hi-lo)
    frames[lo:hi]=new+newr
    for x in anims:
        if x is not a and x['first']>f0: x['first']+=delta
    a['cnt']+=delta
    if a['loop']>act[-1]: a['loop']+=delta
    rep.append('Build 19/22 %d,%d: %s'%(mg,mn,[(f['ci'],f['ctr'],'hit' if f['atk'] else '-',f['se']) for f in frames[f0:f0+a['cnt']]]))
slp_split(7,0)
slp_split(9,0)   # Build 22: c.LP the same way, COTA 15,0's pictures (the same 7 as 7,0, crouching: #3 arm out, #1 the fist popped)
print('\n'.join(rep)); print('\n'.join(MAPREP)); print('\n'.join(SNDREP))
# rooms
def cota_cells(ca,fy=0):
    r=CL.co_render(ca)
    if r is None: return 0,(0,0,1,1)
    px=r['px']; h,w=px.shape; n=0
    if fy: px=px[::-1]
    valid=px!=0xffff; line=np.where(valid,((px>>4)-12)&15,99)
    for pal in range(4):
        m=line==pal
        for y in range(0,h,32):
            for x in range(0,w,32):
                if m[y:y+32,x:x+32].any(): n+=1
    return n,(-r['ox'],(-(fy&0xfff)-h+r['oy']) if fy else -r['oy'],w,h)
def own_tiles(spr):
    F=CL.F; p=CL.SPRS+le32(F,CL.SPRS+4*spr); cnt=le16(F,p); p+=2; t=0
    for k in range(cnt):
        c=le16(F,p+6); p+=8
        o=CL.CELLS+le32(F,CL.CELLS+4*c); tw=F[o+2]*8; th=F[o+3]*8
        m=min(tw,th)
        if m<=0: continue
        t+= tw*th//64 if m==8 else tw*th//256 if m==16 else tw*th//1024
    return t
# Build 15: the tiles sfa3_spr.c's parts_make really makes of these (the game's log, "has N tiles"): a piece with more than one
# palette line in a 32-dot tile takes a tile for each, so the count above was short and the last tiles ran into the next
# work's (the high fist's last tile drew the first link's picture below the chain)
ROOMFIX={(2451326,0):53,(2449186,0):58,(2594622,0):18,(2563440,0):17,(2563494,0):19,(2570344,0):19,(2572834,0):42,(2600196,0):51,
         (2599652,0):42,(2599100,0):42,(2598548,0):43,(2597014,0):43,(2603134,0):44,(2602558,0):44,(2367592,0):30}
tot=0; rows=[]
for ca,own,fy in sprs:
    n,(x0,y0,w,h)=cota_cells(ca,fy); o=own_tiles(own) if own<0x7000 else 0; tot+=n
    rows.append((ca,x0,y0,w,h,own,max(n,o,ROOMFIX.get((ca,fy),0)),n,o,fy))
print('pool boxes',len(pool),'frame boxes',len(fbs),'frames',len(frames),'new pictures',len(sprs),'cells',tot,'max room',max(r[6] for r in rows))
json.dump(dict(pool=pool,fbs=fbs,frames=frames,anims=anims,sprs=rows),open('/workspace/sentinel/gen_out.json','w'))

# ---- C ----
G=sorted(set(a['g'] for a in anims)); gcnt={gg:max(len(D['mvc2'][gg]['anims']), 1+max(a['n'] for a in anims if a['g']==gg)) for gg in G}
o=['/* mediums mod: Sentinel, X-Men: Children of the Atom\'s (gen_sen.py, from xmcota and this game\'s data). Made, not written */',
 '#define SEN_POOL %d'%len(pool), '#define SEN_FBS %d'%len(fbs), '#define SEN_FRAMES %d'%len(frames), '#define SEN_ANIMS %d'%len(anims), '#define SEN_GROUPS %d'%len(G),
 'static const HIT_BOX sen_pool[SEN_POOL] = {']
o+=['\t{ %d, %d, %d, %d },'%p for p in pool]; o.append('} ;')
o.append('/* a frame box: attack, second attack, three body boxes (-1 the template\'s, -2 none, else sen_pool), and the template frame\'s place */')
o.append('static const struct { Sint16 v[6] ; } sen_fbs[SEN_FBS] = {')
o+=['\t{ { %d, %d, %d, %d, %d, %d } },'%f[:6] for f in fbs]; o.append('} ;')
o.append('/* each frame: drawing, length, the template animation\'s frame it copies, whether it keeps its codes and sound, its frame box */')
o.append('/* bt: the MvC2 frame (of the animation bg, bn) whose whole frame box this frame takes, -1 none (the moves MvC2 has) */')
o.append('static const struct { Uint16 spr ; Uint8 ctr, tmpl, first ; Uint16 fb ; Sint8 bt ; Uint8 se, pr ; } sen_f[SEN_FRAMES] = {   /* pr: COTA\'s draw priority, the frame record\'s byte 4 (COTA 001832 -> $64, compared at 00A5C4) */')
o+=['\t{ 0x%x, %d, %d, %d, %d, %d, %d, %d },'%(f['spr'],f['ctr'],f['tmpl'],f['first'],f['fb'],f.get('bt',-1),f.get('se',0),f['pr']) for f in frames]; o.append('} ;')
o.append('/* each animation: its group and place, the template\'s, its first frame, how many, the frame it loops to */')
o.append('static const struct { Uint8 group, no, tg, tn ; Uint16 first ; Uint8 cnt, loop, kind, bg, bn ; } sen_a[SEN_ANIMS] = {')
o+=['\t{ %d, %d, %d, %d, %d, %d, %d, %d, %d, %d },'%(a['g'],a['n'],a['tg'],a['tn'],a['first'],a['cnt'],a['loop'],a['kind'],a.get('bg',0),a.get('bn',0)) for a in anims]; o.append('} ;')
o.append('static const Uint8 sen_group[SEN_GROUPS][3] = { '+', '.join('{ %d, %d, %d }'%(gg,gcnt[gg],len(D['mvc2'][gg]['anims'])) for gg in G)+' } ;')
o.append('#define SEN_GMAX %d'%max(gcnt.values()))
open('/workspace/sentinel/work/mvc2-mediums-mod/src/mod_sen_data.h','w').write('\n'.join(o)+'\n')
p=['/* mediums mod: Sentinel\'s drawings of X-Men: Children of the Atom (gen_sen.py): the record in its program, the picture\'s',
   '   left top and size from the anchor, this game\'s own drawing without the zip, and the tiles kept for it */',
   '#define COTA_SEN_SPRITES %d'%len(sprs),
   '#define COTA_SEN_SUM 0x%08xu    /* the records\' first five words added up: the set the mod knows */'%(sum(CL.cp.u16(r[0]+k) for r in rows for k in (0,2,4,6,8)) & 0xffffffff),
   'static const struct { uint32_t at ; int16_t x, y ; uint16_t w, h, own, room, fy ; } cota_sen_src[COTA_SEN_SPRITES] = {   /* fy: 0x8000 | pivot, drawn upside down as COTA 013A64 */']
p+=['    { 0x%x, %d, %d, %d, %d, %d, %d, 0x%x },'%(r[0],r[1],r[2],r[3],r[4],r[5],r[6],r[9]) for r in rows]; p.append('};')
open('/workspace/sentinel/work/mvc2-mediums-mod/ports/port/nl/cota_sen.h','w').write('\n'.join(p)+'\n')
print('groups',gcnt)
