"""Schnitt durch den Kabelkanal (x = 0,37 mm) als SVG aus den STL-Dateien Saeule v27 B und Auflage v16 (Ordner stl/).
Aufruf: python3 gen_kanal_svg.py stl bilder/schnitt_kabelkanal.svg  (danach z. B. mit Edge/Chrome headless als PNG rendern)."""
import struct,sys,math
STL=sys.argv[1]; OUT=sys.argv[2]
def tris(p):
    b=open(p,"rb").read(); n=struct.unpack("<I",b[80:84])[0]
    for t in range(n):
        f=struct.unpack_from("<12f",b,84+t*50); yield f[3:6],f[6:9],f[9:12]
X0=0.37
def slice_loops(p):
    segs=[]
    for a,b,c in tris(p):
        pts=[]
        for u,v in ((a,b),(b,c),(c,a)):
            du,dv=u[0]-X0,v[0]-X0
            if (du<0)!=(dv<0) and du!=dv:
                t=du/(du-dv); pts.append((u[1]+t*(v[1]-u[1]),u[2]+t*(v[2]-u[2])))
        if len(pts)==2 and pts[0]!=pts[1]: segs.append(pts)
    key=lambda q:(round(q[0],3),round(q[1],3))
    adj={}
    for i,(p,q) in enumerate(segs):
        adj.setdefault(key(p),[]).append(i); adj.setdefault(key(q),[]).append(i)
    used=[False]*len(segs); loops=[]
    for i in range(len(segs)):
        if used[i]: continue
        used[i]=True; p,q=segs[i]; loop=[p,q]; end=key(q)
        while True:
            nxt=[j for j in adj.get(end,[]) if not used[j]]
            if not nxt: break
            j=nxt[0]; used[j]=True; a,b=segs[j]
            if key(a)==end: loop.append(b); end=key(b)
            else: loop.append(a); end=key(a)
        loops.append(loop)
    return loops
def simplify(l,eps=0.01):
    out=[l[0]]
    for i in range(1,len(l)-1):
        x0,y0=out[-1]; x1,y1=l[i]; x2,y2=l[i+1]
        if abs((x1-x0)*(y2-y0)-(y1-y0)*(x2-x0))/max(1e-9,math.hypot(x2-x0,y2-y0))>eps: out.append(l[i])
    out.append(l[-1]); return out
Y0,Y1,Z0,Z1=6.0,58.0,198.0,252.0; S=18.0
W=int((Y1-Y0)*S); H=int((Z1-Z0)*S)
def P(y,z): return "%.1f,%.1f"%((y-Y0)*S,(Z1-z)*S)
def path(loops):
    d=""
    for l in loops:
        l=simplify(l); d+="M"+" L".join(P(*q) for q in l)+" Z "
    return d
sa=slice_loops(STL+"/Saeule_v27_B_Rauten.stl"); au=slice_loops(STL+"/Auflage_v16.stl")
svg=['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 %d %d" width="%d" height="%d" font-family="Segoe UI, Arial, sans-serif">'%(W,H,W,H),
'<rect width="100%" height="100%" fill="#fff"/>',
'<path d="%s" fill="#5b5b60" fill-rule="evenodd" stroke="#222" stroke-width="1"/>'%path(sa),
'<path d="%s" fill="#a9a9b0" fill-rule="evenodd" stroke="#222" stroke-width="1"/>'%path(au)]
def txt(y,z,t,anchor="start",size=13,col="#b00020"): svg.append('<text x="%.1f" y="%.1f" font-size="%d" fill="%s" text-anchor="%s">%s</text>'%((y-Y0)*S,(Z1-z)*S,size,col,anchor,t))
txt(34,228.0,"Schnitt x = 0 durch den Kabelkanal",size=15,col="#111")
txt(34,226.0,"Säule v27 B (dunkel), Auflage v16 (hell)",size=13,col="#111")
txt(34,224.0,"Maße in mm. Rechts = Display-Seite (+y).",size=12,col="#333")
# Kanalbreite senkrecht: Bogen R6,97 um die Lippe (y 17,97 / z 206) und Rampe 39,7 Grad
cy,cz,R=17.97,206.0,6.97
a=math.radians(200)  # Pfeil quer durch den Bogen unten links
def arrow(y0,z0,y1,z1,label,dy=0.3,dz=0.3):
    svg.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="#b00020" stroke-width="1.6"/>'%((y0-Y0)*S,(Z1-z0)*S,(y1-Y0)*S,(Z1-z1)*S))
    for (ya,za) in ((y0,z0),(y1,z1)):
        svg.append('<circle cx="%.1f" cy="%.1f" r="2.6" fill="#b00020"/>'%((ya-Y0)*S,(Z1-za)*S))
    txt((y0+y1)/2+dy,(z0+z1)/2+dz,label)
arrow(11.0,203.0,16.55,203.0,"5,57",dy=-1.2,dz=-1.3)
# senkrecht zur Rampe
arrow(13.5153,211.3606,17.0741,207.0766,"5,57",dy=0.5,dz=0.4)
txt(34,221.0,"Kanalbreite senkrecht überall 5,57:",col="#333",size=12)
txt(34,219.4,"unten Bogen R 6,97 um die Lippe R 1,4,",col="#333",size=12)
txt(34,217.8,"oben Rampe 39,7° parallel zur hinteren Schräge",col="#333",size=12)
txt(34,216.2,"Auflage-Schacht 4,0 tief (y 19,5 bis 23,5)",col="#333",size=12)
svg.append('</svg>')
open(OUT,"w",encoding="utf8").write("\n".join(svg))
print("loops",len(sa),len(au),W,H)
