import json,sys,os
import pcbnew
from pcbnew import VECTOR2I, FromMM
D=json.load(open(sys.argv[1])); dest=sys.argv[2]; name="Platine_v2"
os.makedirs(dest,exist_ok=True)
mm=FromMM
def P(x,y): return VECTOR2I(mm(x),mm(-y))     # KiCad y nach unten: y = -y_generator
b=pcbnew.CreateEmptyBoard()
b.SetCopperLayerCount(2)
ds=b.GetDesignSettings()
ds.m_MinClearance=mm(0.3); ds.m_TrackMinWidth=mm(0.3); ds.m_CopperEdgeClearance=mm(0.5)
ds.m_HoleToHoleMin=mm(0.25); ds.m_MinThroughDrill=mm(0.3)
ds.SetAuxOrigin(VECTOR2I(0,0))
# Netze
nets={}
def net(n):
    if not n: return None
    if n not in nets:
        ni=pcbnew.NETINFO_ITEM(b,"/"+n,len(nets)+1); b.Add(ni); nets[n]=ni
    return nets[n]
for p in D["pads"].values(): net(p["net"])
for t in D["tracks"]+D["top_tracks"]: net(t[0])
# Umriss
pts=D["OUTLINE"]
for i,(x,y) in enumerate(pts):
    x2,y2=pts[(i+1)%len(pts)]
    s=pcbnew.PCB_SHAPE(b); s.SetShape(pcbnew.SHAPE_T_SEGMENT); s.SetLayer(pcbnew.Edge_Cuts); s.SetWidth(mm(0.1))
    s.SetStart(P(x,y)); s.SetEnd(P(x2,y2)); b.Add(s)
# Bauteile: Bibliotheks-Footprints, Pad-Lage/Bohrung/Groesse exakt wie im Generator, Netze aus dem Schaltplan-Netlist
import re,math
FPD="C:/Program Files/KiCad/10.0/share/kicad/footprints/"
fit=json.load(open(sys.argv[3])); UU=json.load(open(sys.argv[4])); NET=open(sys.argv[5],encoding="utf-8").read()
nl={}
for blk in re.split(r'\(net\s+\(code',NET)[1:]:
    nm=re.search(r'\(name "([^"]*)"\)',blk)[1]
    for n in re.finditer(r'\(node\s+\(ref "([^"]+)"\)\s+\(pin "([^"]+)"\)',blk): nl[(n[1],n[2])]=nm
print("Netlist-Pins:",len(nl))
bad=[]
for ref,f in fit.items():
    r2="J_LED" if ref=="LED" else ref
    lib,nm=f["fp"].split(":"); fp=pcbnew.FootprintLoad(FPD+lib+".pretty",nm)
    fp.SetOrientationDegrees(f["rot"]); fp.SetPosition(P(0,0)); fp.SetPosition(VECTOR2I(mm(f["tx"]),mm(f["ty"])))
    fp.SetReference(r2); fp.SetValue(f["val"]); fp.SetPath(pcbnew.KIID_PATH("/"+UU["uids"][ref]))
    inv={v:k for k,v in f["map"].items()}
    for pd in list(fp.Pads()):
        num=pd.GetNumber()
        if num not in inv: fp.Remove(pd); continue
        p=D["pads"][ref+"."+inv[num]]
        pd.SetPosition(P(p["x"],p["y"])); d=p["d"]
        pd.SetSize(VECTOR2I(mm(d),mm(d))) if p["shape"]!="oval" else pd.SetSize(VECTOR2I(mm(d),mm(d+0.7)))
        pd.SetDrillSize(VECTOR2I(mm(p["drill"]),mm(p["drill"])))
        nn=nl.get((r2,num))
        if nn and not nn.startswith("unconnected"):
            nm2=nn.lstrip("/")
            if nm2!=(p["net"] or ""): bad.append((ref,inv[num],nm2,p["net"]))
            pd.SetNet(nets[nm2])
    b.Add(fp)
print("Netz-Abweichungen Schaltplan/Generator:",bad)
# Befestigungsloecher M2,5 (NPTH)
for i,(x,y) in enumerate(D["MOUNT"]):
    fp=pcbnew.FOOTPRINT(b); fp.SetReference(f"H{i+1}"); fp.SetValue("M2.5 NPTH"); fp.SetPosition(P(x,y))
    fp.Reference().SetVisible(False); fp.Value().SetVisible(False)
    pd=pcbnew.PAD(fp); pd.SetAttribute(pcbnew.PAD_ATTRIB_NPTH); pd.SetShape(pcbnew.PAD_SHAPE_CIRCLE)
    pd.SetSize(pcbnew.VECTOR2I(mm(D["MOUNT_DRILL"]),mm(D["MOUNT_DRILL"]))); pd.SetDrillSize(pcbnew.VECTOR2I(mm(D["MOUNT_DRILL"]),mm(D["MOUNT_DRILL"])))
    pd.SetLayerSet(pcbnew.PAD.UnplatedHoleMask()); pd.SetPosition(P(x,y)); fp.Add(pd); b.Add(fp)
# Bahnen
def tracks(lst,layer):
    for n,w,pl in lst:
        for (x1,y1),(x2,y2) in zip(pl,pl[1:]):
            t=pcbnew.PCB_TRACK(b); t.SetLayer(layer); t.SetWidth(mm(w)); t.SetStart(P(x1,y1)); t.SetEnd(P(x2,y2)); t.SetNet(nets[n]); b.Add(t)
tracks(D["tracks"],pcbnew.B_Cu); tracks(D["top_tracks"],pcbnew.F_Cu)
# Masseflaeche unten
z=pcbnew.ZONE(b); z.SetLayer(pcbnew.B_Cu); z.SetNet(nets["GND"])
z.SetLocalClearance(mm(D["CLEAR"])); z.SetMinThickness(mm(0.4)); z.SetThermalReliefGap(mm(0.45)); z.SetThermalReliefSpokeWidth(mm(0.8))
z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL); z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
inset=D["EDGE"]
ol=z.Outline(); ol.NewOutline()
from math import hypot
xs=[p[0] for p in pts]; ys=[p[1] for p in pts]
x0,x1,y0,y1=min(xs)+inset,max(xs)-inset,min(ys)+inset,max(ys)-inset
for x,y in [(x0,y0),(x1,y0),(x1,y1),(x0,y1)]: ol.Append(mm(x),mm(-y))
b.Add(z)
# Keepout um Befestigungsloecher (Kupfer-Freiraum r 2,4)
for x,y in D["MOUNT"]:
    k=pcbnew.ZONE(b); k.SetIsRuleArea(True); k.SetDoNotAllowZoneFills(True); k.SetDoNotAllowTracks(True); k.SetDoNotAllowVias(True); k.SetDoNotAllowPads(False)
    k.SetLayerSet(pcbnew.LSET.AllCuMask()); o=k.Outline(); o.NewOutline()
    import math
    for a in range(24): o.Append(mm(x+2.4*math.cos(a*math.pi/12)),mm(-y+2.4*math.sin(a*math.pi/12)))
    b.Add(k)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcb=os.path.join(dest,name+".kicad_pcb"); pcbnew.SaveBoard(pcb,b); print("gespeichert",pcb)
