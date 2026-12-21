import json,sys,itertools,math
import pcbnew
from pcbnew import FromMM, ToMM
FP="C:/Program Files/KiCad/10.0/share/kicad/footprints/"
D=json.load(open("platine.json"))
PH="Connector_PinHeader_2.54mm:PinHeader_%s_P2.54mm_%s"
RAD="Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P%s_Vertical"
CFG={ # ref: (footprint, symbol, value)
 "J1":(PH%("1x02","Vertical"),"Connector_Generic:Conn_01x02","USB 5V Eingang"),
 "F1":(RAD%"5.08mm","Device:Polyfuse","RGEF400"),
 "D2":("Diode_THT:D_DO-15_P5.08mm_Vertical_CathodeUp","Device:D_Zener","SA5.0A"),
 "C1":("Capacitor_THT:CP_Radial_D8.0mm_P3.50mm","Device:C_Polarized","1000uF"),
 "C4":("Capacitor_THT:CP_Radial_D8.0mm_P3.50mm","Device:C_Polarized","1000uF"),
 "C2":("Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P5.00mm","Device:C","100nF"),
 "C3":("Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P5.00mm","Device:C","100nF"),
 "U1":("Package_DIP:DIP-14_W7.62mm","74xx:74LS125","74AHCT125"),
 "R1":(RAD%"2.54mm","Device:R","330R"),"R3":(RAD%"2.54mm","Device:R","1k"),"R4":(RAD%"2.54mm","Device:R","2k"),"R5":(RAD%"2.54mm","Device:R","22k"),
 "D1":("Diode_THT:D_DO-41_SOD81_P5.08mm_Vertical_CathodeUp","Device:D_Schottky","1N5819"),
 "LED":(PH%("1x03","Vertical"),"Connector_Generic:Conn_01x03","LED-Streifen"),
 "J4":(PH%("1x04","Horizontal"),"Connector_Generic:Conn_01x04","ARGB-Eingang (Pin 3 fehlt)"),
 "J5":(PH%("1x02","Vertical"),"Connector_Generic:Conn_01x02","FSR"),
 "J6":("Package_DIP:DIP-6_W7.62mm","Connector_Generic:Conn_02x03_Odd_Even","INMP441"),
 "J7":(PH%("1x10","Vertical"),"Connector_Generic:Conn_01x10","ESP"),
 "J8":(PH%("1x04","Vertical"),"Connector_Generic:Conn_01x04","SHT31"),
 "J9":(PH%("1x02","Vertical"),"Connector_Generic:Conn_01x02","I2C vom ESP"),
}
def ident(names): return {n:str(i+1) for i,n in enumerate(names)}
WANT={"J1":ident(["GND","VIN"]),"F1":ident(["1","2"]),"D2":{"K":"1","A":"2"},"D1":{"K":"1","A":"2"},"C1":{"+":"1","-":"2"},"C4":{"+":"1","-":"2"},
"C2":ident(["1","2"]),"C3":ident(["1","2"]),"U1":ident([str(i) for i in range(1,15)]),"R1":ident(["1","2"]),"R3":ident(["1","2"]),"R4":ident(["1","2"]),"R5":ident(["1","2"]),
"LED":ident(["5V","GND","DIN"]),"J4":{"5V":"1","D":"2","G":"4"},"J5":ident(["3V3","FSR"]),"J6":ident(["LR","WS","SCK","SD","VDD","GND"]),
"J7":ident([str(i) for i in range(1,11)]),"J8":ident(["3V3","GND","SCL","SDA"]),"J9":ident(["SCL","SDA"])}
groups={}
for n,p in D["pads"].items(): r,pin=n.split(".",1); groups.setdefault(r,{})[pin]=p
out={}
for ref,(fpn,sym,val) in CFG.items():
    lib,name=fpn.split(":"); fp=pcbnew.FootprintLoad(FP+lib+".pretty",name)
    assert fp,fpn
    gen=groups[ref]; best=None
    for rot in (0,90,180,270):
        fp.SetOrientationDegrees(rot); fp.SetPosition(pcbnew.VECTOR2I(0,0))
        lp={pd.GetNumber():(ToMM(pd.GetPosition().x),ToMM(pd.GetPosition().y)) for pd in fp.Pads()}
        gk=list(gen.items()); g0=gk[0]
        for ln,lpos in lp.items():
            tx=g0[1]["x"]-lpos[0]; ty=-g0[1]["y"]-lpos[1]
            mp={};dev=0;ok=True;used=set()
            for gn,gp in gk:
                c=[(math.hypot(gp["x"]-(pp[0]+tx),-gp["y"]-(pp[1]+ty)),k) for k,pp in lp.items() if k not in used]
                d,k=min(c)
                if d>0.3: ok=False;break
                mp[gn]=k;used.add(k);dev=max(dev,d)
            if ok and mp==WANT[ref] and (best is None or dev<best[0]-1e-9): best=(dev,rot,tx,ty,mp)
    assert best,ref
    out[ref]=dict(fp=fpn,sym=sym,val=val,rot=best[1],tx=best[2],ty=best[3],map=best[4],dev=round(best[0],3))
    print(ref,fpn.split(":")[1],"rot",best[1],"maxabw",round(best[0],3),best[4])
json.dump(out,open("fit.json","w"),indent=1)
