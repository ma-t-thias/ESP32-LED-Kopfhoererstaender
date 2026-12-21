import json,re,uuid,sys,os
SYM="C:/Program Files/KiCad/10.0/share/kicad/symbols/"
fit=json.load(open("fit.json")); D=json.load(open("platine.json"))
dest=sys.argv[1]; proj="Platine_v2"
def block(text,i):
    d=0;j=i
    while True:
        c=text[j]
        if c=='(': d+=1
        elif c==')':
            d-=1
            if d==0: return text[i:j+1]
        j+=1
libs={}
def getsym(lib,name):
    t=libs.setdefault(lib,open(SYM+lib+".kicad_sym",encoding="utf-8").read())
    i=t.index('\t(symbol "%s"\n'%name)+1
    b=block(t,i)
    return b
def pins(b):
    out={}  # unit -> list of (number,x,y,ang)
    for m in re.finditer(r'\(symbol "[^"]*?_(\d+)_(\d+)"',b):
        u=int(m[1]); sb=block(b,m.start())
        for p in re.finditer(r'\(pin (\w+) (\w+)\s+\(at ([-\d.]+) ([-\d.]+) ([-\d.]+)\)\s+\(length ([\d.]+)\).*?\(number "([^"]+)"',sb,re.S):
            out.setdefault(u,[]).append((p[7],float(p[3]),float(p[4]),float(p[5])))
    return out
U=lambda:str(uuid.uuid4())
root=U(); uids={}
lib_syms={}; parts=[]
order=["J1","F1","D2","C1","C4","D1","C2","C3","U1","R1","R3","R4","R5","LED","J4","J5","J6","J7","J8","J9"]
# Raster-Positionen (mm, 2,54-Vielfache) in 5 Spalten
X0,Y0,DX,DY=40.64,40.64,76.2,60.96
for k,ref in enumerate(order):
    f=fit[ref]; lib,name=f["sym"].split(":")
    if f["sym"] not in lib_syms:
        b=getsym(lib,name); b=b.replace('(symbol "%s"'%name,'(symbol "%s"'%f["sym"],1); lib_syms[f["sym"]]=(b,pins(b))
    parts.append((ref,f,X0+(k%5)*DX,Y0+(k//5)*DY))
def eff(sz=1.27,hide=False): return '(effects (font (size %s %s))%s)'%(sz,sz,' (hide yes)' if hide else '')
body=[]; nl=[]
def prop(n,v,x,y,hide=False): return '\t\t(property "%s" "%s" (at %s %s 0) %s)\n'%(n,v,x,y,eff(1.27,hide))
for ref,f,px,py in parts:
    b,pn=lib_syms[f["sym"]]
    inv={v:k for k,v in f["map"].items()}   # Footprint-Pad -> Generator-Pin
    allpins=[p for u in pn for p in pn[u]]
    units=sorted(u for u in pn if u>0) or [1]
    for uk,u in enumerate(units):
        ux=px+uk*30.48 if ref=="U1" else px; uy=py
        sid=U()
        if uk==0: uids[ref]=sid
        multi=len(units)>1
        s='\t(symbol\n\t\t(lib_id "%s")\n\t\t(at %s %s 0)\n\t\t(unit %d)\n\t\t(body_style 1)\n\t\t(exclude_from_sim no)\n\t\t(in_bom yes)\n\t\t(on_board yes)\n\t\t(dnp no)\n\t\t(uuid "%s")\n'%(f["sym"],ux,uy,u,sid)
        s+=prop("Reference",ref if ref!="LED" else "J_LED",ux+2.54,uy-7.62)+prop("Value",f["val"],ux+2.54,uy-10.16)+prop("Footprint",f["fp"],ux,uy,True)+prop("Datasheet","~",ux,uy,True)
        for (num,x,y,ang) in [p for p in pn.get(u,[])]+([p for p in pn.get(0,[])] if False else []):
            s+='\t\t(pin "%s" (uuid "%s"))\n'%(num,U())
        s+='\t\t(instances (project "%s" (path "/%s" (reference "%s") (unit %d))))\n\t)\n'%(proj,root,ref if ref!="LED" else "J_LED",u)
        body.append(s)
        import math
        for (num,x,y,ang) in pn.get(u,[]):
            wx,wy=round(ux+x,2),round(uy-y,2)
            net=None
            if num in inv:
                gp=D["pads"][ref+"."+inv[num]]; net=gp["net"]
            ox,oy={0:(-1,0),180:(1,0),90:(0,1),270:(0,-1)}[int(ang)%360]   # Austritt in Welt-Koordinaten (y nach unten)
            if net is None:
                body.append('\t(no_connect (at %s %s) (uuid "%s"))\n'%(wx,wy,U())); continue
            L=5.08; ex,ey=round(wx+ox*L,2),round(wy+oy*L,2)
            body.append('\t(wire (pts (xy %s %s) (xy %s %s)) (stroke (width 0) (type default)) (uuid "%s"))\n'%(wx,wy,ex,ey,U()))
            la={(1,0):0,(0,-1):90,(-1,0):180,(0,1):270}[(ox,oy)]
            just="left bottom" if la in (0,90) else "right bottom"
            body.append('\t(label "%s" (at %s %s %d) (effects (font (size 1.27 1.27)) (justify %s)) (uuid "%s"))\n'%(net,ex,ey,la,just,U()))

b=getsym("power","PWR_FLAG"); b=b.replace('(symbol "PWR_FLAG"','(symbol "power:PWR_FLAG"',1); lib_syms["power:PWR_FLAG"]=(b,pins(b))
for i,nn in enumerate(["+5V","GND","VIN","VESP"]):
    fx,fy=40.64+i*15.24,200.66
    body.append('\t(symbol\n\t\t(lib_id "power:PWR_FLAG")\n\t\t(at %s %s 0)\n\t\t(unit 1)\n\t\t(body_style 1)\n\t\t(exclude_from_sim no)\n\t\t(in_bom no)\n\t\t(on_board no)\n\t\t(dnp no)\n\t\t(uuid "%s")\n\t\t(property "Reference" "#FLG0%d" (at %s %s 0) %s)\n\t\t(property "Value" "PWR_FLAG" (at %s %s 0) %s)\n\t\t(pin "1" (uuid "%s"))\n\t\t(instances (project "%s" (path "/%s" (reference "#FLG0%d") (unit 1))))\n\t)\n'%(fx,fy,U(),i+1,fx,fy-5.08,eff(1.27,True),fx,fy-2.54,eff(1.27,False),U(),proj,root,i+1))
    body.append('\t(label "%s" (at %s %s 0) (effects (font (size 1.27 1.27)) (justify left bottom)) (uuid "%s"))\n'%(nn,fx,fy,U()))
head='(kicad_sch\n\t(version 20250610)\n\t(generator "eeschema")\n\t(generator_version "10.0")\n\t(uuid "%s")\n\t(paper "A2")\n\t(title_block (title "Platine v2 (Sockel Kopfhoererstaender)") (date "2026-12-21") (comment 1 "Aus gen_platine_v2.py abgeleitet; Schaltplan folgt dem Generator, nicht umgekehrt"))\n\t(lib_symbols\n'%root
ls="".join("\t\t"+b.replace("\n","\n\t\t")+"\n" for b,_ in lib_syms.values())
out=head+ls+"\t)\n"+"".join(body)+'\t(sheet_instances (path "/" (page "1")))\n\t(embedded_fonts no)\n)\n'
open(os.path.join(dest,proj+".kicad_sch"),"w",encoding="utf-8").write(out)
json.dump(dict(root=root,uids=uids),open("uuids.json","w"))
print("Schaltplan",len(out),"Zeichen, Symbole",len(parts))
