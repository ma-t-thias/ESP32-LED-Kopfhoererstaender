#pragma once
// Automatisch erzeugt aus web/index.html mit tools/web2h.py. Nicht von Hand aendern.
#include <Arduino.h>

static const char INDEX_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="LED-Ständer">
<meta name="theme-color" content="#f2f2f7" media="(prefers-color-scheme: light)">
<meta name="theme-color" content="#000000" media="(prefers-color-scheme: dark)">
<meta name="format-detection" content="telephone=no">
<title>LED-Kopfhörerständer Steuerung</title>
<style>
/* Glas-Karten über einem Lichtschein in den aktuellen LED-Farben: die Seite
   wirkt, als läge sie auf dem leuchtenden Ständer. Gruppierte Listen,
   große Überschrift, Schalter und Segmente wie in den Systemeinstellungen.
   Apple Human Interface Guidelines: feste Akzentfarbe (systemBlue) für
   Bedienelemente, LED-Farbe nur für Inhalte (Ein/Aus, Helligkeit, Lichtschein),
   Systemfarben hell/dunkel, Trefferflächen ab 44 pt, Dynamic Type,
   "Bewegung reduzieren", "Transparenz reduzieren" und "Kontrast erhöhen". */
:root{
  --bg:#f2f2f7; --glass:rgba(255,255,255,.66); --glass-hi:rgba(255,255,255,.9);
  --fg:#1c1c1e; --muted:#6e6e73; --sep:rgba(60,60,67,.16); --fill:rgba(120,120,128,.14);
  --green:#34c759; --red:#ff3b30; --orange:#ff9500; --tint:#007aff; --temp:#c93400;
  --acc:#ff7800; --on-acc:#fff; --g1:#ff7800; --g2:#0050ff; --seg-on:#fff;
  --shadow:0 1px 1px rgba(0,0,0,.04),0 8px 24px rgba(0,0,0,.07),0 24px 60px rgba(0,0,0,.06);
  --font:-apple-system,BlinkMacSystemFont,"SF Pro Text","Segoe UI",system-ui,sans-serif;
  --display:-apple-system,BlinkMacSystemFont,"SF Pro Display","Segoe UI",system-ui,sans-serif;
  --r:22px; color-scheme:light;
}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){
  --bg:#000; --glass:rgba(30,30,32,.62); --glass-hi:rgba(255,255,255,.08);
  --fg:#f5f5f7; --muted:#98989f; --sep:rgba(84,84,88,.55); --fill:rgba(118,118,128,.24);
  --green:#30d158; --red:#ff453a; --orange:#ff9f0a; --tint:#0a84ff; --temp:#d9822b; --seg-on:#636366; --shadow:0 1px 0 rgba(255,255,255,.06) inset,0 20px 50px rgba(0,0,0,.5); color-scheme:dark;}}
:root[data-theme="dark"]{
  --bg:#000; --glass:rgba(30,30,32,.62); --glass-hi:rgba(255,255,255,.08);
  --fg:#f5f5f7; --muted:#98989f; --sep:rgba(84,84,88,.55); --fill:rgba(118,118,128,.24);
  --green:#30d158; --red:#ff453a; --orange:#ff9f0a; --tint:#0a84ff; --temp:#d9822b; --seg-on:#636366; --shadow:0 1px 0 rgba(255,255,255,.06) inset,0 20px 50px rgba(0,0,0,.5); color-scheme:dark;}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html{font-size:100%}
@supports (font:-apple-system-body) and (-webkit-touch-callout:none){html{font:-apple-system-body}} /* Dynamic Type nur auf iPhone/iPad, am Mac wäre es 13 px */
html,body{margin:0;min-height:100%;background:var(--bg);color:var(--fg);-webkit-font-smoothing:antialiased;-webkit-text-size-adjust:100%}
body{font:1rem/1.4 var(--font)}
button,input{font:inherit;color:inherit}
/* Kein Doppeltipp-Zoom, kein Markieren oder Kontextmenü beim Halten */
button{touch-action:manipulation;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none}
:focus-visible{outline:3px solid color-mix(in srgb,var(--tint) 70%,transparent);outline-offset:2px}
/* Lichtschein hinter dem Glas */
.ambient{position:fixed;inset:-20%;z-index:0;pointer-events:none;filter:blur(70px);opacity:.55;transition:opacity .6s}
.ambient i{position:absolute;width:60vmax;height:60vmax;border-radius:50%;animation:drift 22s ease-in-out infinite alternate}
.ambient i:nth-child(1){background:var(--g1);left:-5%;top:-10%}
.ambient i:nth-child(2){background:var(--g2);right:-10%;top:25%;animation-delay:-8s}
.ambient i:nth-child(3){background:var(--g1);left:20%;bottom:-25%;opacity:.6;animation-delay:-14s}
.off .ambient{opacity:.08}
@keyframes drift{to{transform:translate(8vmax,6vmax) scale(1.15)}}
.demo{position:relative;z-index:2;font-size:0.8125rem;text-align:center;padding:8px 16px;color:var(--muted)}
.app{position:relative;z-index:1;max-width:1080px;margin:0 auto;padding:8px max(16px,env(safe-area-inset-right)) calc(120px + env(safe-area-inset-bottom)) max(16px,env(safe-area-inset-left));display:grid;gap:20px}
.col{display:grid;gap:20px;align-content:start}
/* Drei Bereiche; Kopf, Streifen und Helligkeit bleiben auf jeder Seite sichtbar */
.view{display:grid;gap:20px;align-items:start}
.view[hidden],.li[hidden],.group[hidden]{display:none}
.view.in{animation:viewIn .32s cubic-bezier(.2,.8,.2,1)}
@keyframes viewIn{from{opacity:0;transform:translateY(10px)}}
@media (min-width:900px){
 .view{grid-template-columns:1fr 1fr;column-gap:28px}
 #v-info{grid-template-columns:minmax(0,640px)}
 .v-licht{grid-template-columns:1fr 340px;grid-template-areas:"pre pre" "fx spd"}
 .a-pre{grid-area:pre}.a-fx{grid-area:fx}.a-spd{grid-area:spd;position:sticky;top:20px;margin-top:29px}
 .v-licht .fx{grid-template-columns:repeat(auto-fill,minmax(150px,1fr))}
}
/* Tab-Leiste unten, schwebend wie in iOS-Apps */
.tabbar{position:fixed;z-index:5;left:50%;bottom:calc(14px + env(safe-area-inset-bottom));transform:translateX(-50%);display:flex;gap:4px;padding:6px;border-radius:999px;width:min(440px,calc(100% - 32px))}
.tabbar{background:color-mix(in srgb,var(--bg) 70%,transparent);backdrop-filter:blur(24px) saturate(1.8);-webkit-backdrop-filter:blur(24px) saturate(1.8)}
.tabbar button{flex:1;display:grid;justify-items:center;gap:2px;border:0;background:none;border-radius:999px;padding:7px 6px 6px;min-height:48px;cursor:pointer;color:var(--muted);font-size:.625rem;font-weight:600;letter-spacing:.01em;transition:background .25s,color .25s}
.tabbar svg{width:25px;height:25px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linejoin:round;stroke-linecap:round}
.tabbar button[aria-selected="true"]{color:var(--tint);background:var(--fill)}
.tabbar button:active{transform:scale(.94)}
header{display:flex;align-items:flex-end;gap:14px;padding-top:12px}
header .txt{flex:1;min-width:0}
header h1{font:700 2.125rem/1.1 var(--display);letter-spacing:-.02em;margin:0;text-wrap:balance}
header .sub{color:var(--muted);font-size:0.875rem;margin-top:4px;font-variant-numeric:tabular-nums}
.power{width:58px;height:58px;border-radius:50%;border:0;background:var(--glass);backdrop-filter:blur(20px) saturate(1.8);-webkit-backdrop-filter:blur(20px) saturate(1.8);box-shadow:var(--shadow);display:grid;place-items:center;cursor:pointer;transition:transform .2s,background .3s,box-shadow .3s}
.power svg{width:26px;height:26px;stroke:var(--muted);stroke-width:2.4;fill:none;stroke-linecap:round}
.power[aria-pressed="true"]{background:var(--acc);box-shadow:0 10px 30px color-mix(in srgb,var(--acc) 55%,transparent),0 0 0 1px rgba(255,255,255,.25) inset}
.power[aria-pressed="true"] svg{stroke:var(--on-acc)}
.power:active{transform:scale(.92)}
.glass{background:var(--glass);backdrop-filter:blur(30px) saturate(1.8);-webkit-backdrop-filter:blur(30px) saturate(1.8);border-radius:var(--r);box-shadow:var(--shadow);border:1px solid var(--glass-hi)}
.group{display:grid;gap:8px}
.group>h2{font-size:0.8125rem;font-weight:600;text-transform:uppercase;letter-spacing:.04em;color:var(--muted);margin:0 0 0 18px}
.pad{padding:16px;display:grid;gap:16px}
/* Live-Streifen mit Spiegelung */
.stage{padding:0;overflow:hidden}
.strip{display:block;width:100%;height:132px;background:radial-gradient(120% 90% at 50% 40%,rgba(255,255,255,.04),transparent),#050507}
.stage .pad{padding-top:14px}
.status{display:flex;flex-wrap:wrap;gap:8px}
.chip{display:inline-flex;align-items:center;gap:6px;border-radius:999px;padding:5px 11px;font-size:0.8125rem;font-weight:500;background:var(--fill)}
.chip i{width:7px;height:7px;border-radius:50%;background:var(--muted)}
.chip.live i{background:var(--green)}
.chip.warn i{background:var(--orange)}
.chip.err{color:var(--red)}.chip.err i{background:var(--red)}
/* Regler wie im Kontrollzentrum */
.ctl{display:grid;gap:6px}
.ctl .lab{display:flex;justify-content:space-between;font-size:0.9375rem}
.ctl .lab output{color:var(--muted);font-variant-numeric:tabular-nums}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:32px;border-radius:16px;background:linear-gradient(90deg,var(--acc) var(--p,50%),var(--fill) var(--p,50%));cursor:pointer;margin:0;box-shadow:inset 0 0 0 1px rgba(0,0,0,.03)}
input[type=range].big{height:48px;border-radius:16px}
input[type=range].tint{background:linear-gradient(90deg,var(--tint) var(--p,50%),var(--fill) var(--p,50%))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:0;height:32px;box-shadow:none}
input[type=range]::-moz-range-thumb{width:0;height:0;border:0}
input[type=range]::-moz-range-track{background:transparent}
input[type=range]:disabled{opacity:.35;cursor:default}
/* Presets */
.presets{-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;display:flex;gap:12px;overflow-x:auto;padding:4px 2px 10px;scroll-snap-type:x mandatory}
.preset{flex:0 0 auto;scroll-snap-align:start;display:grid;justify-items:center;gap:8px;width:76px;border:0;background:none;cursor:pointer;padding:0;font-size:0.8125rem}
.preset .orb{width:64px;height:64px;border-radius:20px;box-shadow:0 8px 20px rgba(0,0,0,.18),inset 0 1px 0 rgba(255,255,255,.45),inset 0 -8px 16px rgba(0,0,0,.18);transition:transform .25s}
.preset.add .orb{background:var(--fill);display:grid;place-items:center;font-size:1.875rem;color:var(--muted);box-shadow:none}
.preset:active .orb{transform:scale(.92)}
/* Effekte als Karten mit Tiefe */
.fx{display:grid;grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:12px;perspective:800px}
.tile{position:relative;border:0;border-radius:18px;padding:0;cursor:pointer;text-align:left;overflow:hidden;display:grid;background:var(--glass);box-shadow:var(--shadow);transform-style:preserve-3d;transition:transform .25s cubic-bezier(.2,.8,.2,1),box-shadow .25s;outline-offset:3px}
.tile canvas{display:block;width:100%;height:46px;background:#050507}
.tile span{padding:9px 12px 11px;font-size:0.9375rem;font-weight:500}
.tile::after{content:"";position:absolute;inset:0;border-radius:inherit;pointer-events:none;background:linear-gradient(135deg,rgba(255,255,255,.22),transparent 40%);opacity:.0;transition:opacity .25s}
@media (hover:hover){.tile:hover::after{opacity:1}}
.tile[aria-pressed="true"]{box-shadow:0 0 0 2.5px var(--tint),0 14px 30px color-mix(in srgb,var(--tint) 30%,transparent)}
.tile[aria-pressed="true"] span::after{content:" ✓"/"";color:var(--tint);font-weight:600}
.tile:active{transform:scale(.96)!important}
/* Farben */
.colors{display:grid;grid-template-columns:auto 1fr;gap:20px;align-items:center}
@media (max-width:440px){.colors{grid-template-columns:1fr;justify-items:center}}
.wheelwrap{position:relative;width:200px;height:200px;border-radius:50%;box-shadow:0 12px 30px rgba(0,0,0,.2),inset 0 0 0 1px rgba(255,255,255,.3)}
.wheel{width:200px;height:200px;border-radius:50%;cursor:crosshair;touch-action:none;display:block}
.knob{position:absolute;width:30px;height:30px;margin:-15px 0 0 -15px;border-radius:50%;border:3px solid #fff;box-shadow:0 2px 8px rgba(0,0,0,.35);pointer-events:none}
.seg{display:grid;grid-auto-flow:column;grid-auto-columns:1fr;background:var(--fill);border-radius:10px;padding:2px;gap:2px}
.seg button{border:0;background:none;border-radius:8px;padding:7px 10px;min-height:32px;cursor:pointer;font-size:0.875rem;font-weight:500;font-variant-numeric:tabular-nums;transition:background .2s,box-shadow .2s}
.seg button[aria-pressed="true"]{background:var(--seg-on);box-shadow:0 3px 8px rgba(0,0,0,.12),0 0 0 .5px rgba(0,0,0,.04)}
.swatches{display:grid;gap:12px;width:100%}
.swrow{display:flex;gap:12px;align-items:center}
.swrow{cursor:pointer}
.swrow input{-webkit-appearance:none;appearance:none;width:44px;height:44px;border:0;padding:0;border-radius:12px;background:none;cursor:pointer;box-shadow:inset 0 1px 0 rgba(255,255,255,.4),0 4px 12px rgba(0,0,0,.15)}
.swrow input::-webkit-color-swatch-wrapper{padding:0}.swrow input::-webkit-color-swatch{border:0;border-radius:12px}.swrow input::-moz-color-swatch{border:0;border-radius:12px}
.swrow span{font-variant-numeric:tabular-nums;color:var(--muted);font-size:0.875rem}
.pals{display:grid;grid-template-columns:repeat(auto-fill,minmax(100px,1fr));gap:10px}
.pal{border:0;border-radius:14px;background:none;padding:0;cursor:pointer;display:grid;gap:6px;text-align:center;font-size:0.8125rem}
.pal{min-height:44px}
.pal i{height:30px;border-radius:10px;box-shadow:inset 0 1px 0 rgba(255,255,255,.35),0 4px 10px rgba(0,0,0,.12);transition:transform .2s}
.pal[aria-pressed="true"] i{box-shadow:0 0 0 2.5px var(--bg),0 0 0 5px var(--tint)}
.pal[aria-pressed="true"]{font-weight:600}
.pal:active i{transform:scale(.95);transition-duration:.08s}
/* Gruppierte Liste */
.list{padding:0;overflow:hidden}
.li{display:grid;grid-template-columns:1fr auto;gap:2px 12px;align-items:center;padding:12px 16px;min-height:52px;position:relative}
.li+.li::before{content:"";position:absolute;top:0;left:16px;right:0;border-top:.5px solid var(--sep)}
.li.stack{grid-template-columns:1fr;gap:10px}
.li small{color:var(--muted);font-size:0.8125rem;grid-column:1}
.li .val{color:var(--muted);font-variant-numeric:tabular-nums}
.li.btn{cursor:pointer;color:var(--red);border:0;background:none;width:100%;text-align:left;border-radius:inherit;font-size:1rem}
.stepper{display:grid;grid-auto-flow:column;align-items:center;background:var(--fill);border-radius:10px}
.stepper button{border:0;background:none;width:48px;min-height:44px;border-radius:10px;font-size:1.375rem;line-height:1;cursor:pointer}
.stepper button+button::before{content:"";position:absolute;left:0;top:12px;bottom:12px;border-left:1px solid var(--sep)}.stepper button+button{position:relative}
.stepper button:active{background:var(--fill)}.stepper button:disabled{opacity:.35;cursor:default}
.switch{position:relative;width:51px;height:31px;border-radius:16px;background:var(--fill);border:0;cursor:pointer;grid-row:1/3;grid-column:2;transition:background .25s}
.switch::after{content:"";position:absolute;top:2px;left:2px;width:27px;height:27px;border-radius:50%;background:#fff;box-shadow:0 3px 8px rgba(0,0,0,.15),0 3px 1px rgba(0,0,0,.06);transition:transform .25s cubic-bezier(.3,.7,.3,1.2)}
.switch[aria-checked="true"]{background:var(--green)}
.switch[aria-checked="true"]::after{transform:translateX(20px)}
.li.btn:active{background:var(--fill)}
/* Verlauf Raumklima: zwei Kurven mit eigener Skala */
.cv{margin:0;display:grid;gap:4px}
.cv figcaption{display:flex;justify-content:space-between;gap:12px;font-size:.875rem;font-variant-numeric:tabular-nums}
.cv figcaption span+span{color:var(--muted)}
.cv.old{opacity:.35}
.cv svg{display:block;width:100%;height:112px;touch-action:pan-y;border-radius:8px}
.cv text{fill:var(--muted);font-size:11px;font-variant-numeric:tabular-nums}
.cv .g{stroke:var(--sep)}.cv .x{stroke:var(--muted);visibility:hidden}
.cv path{fill:none;stroke-width:2;stroke-linejoin:round;stroke-linecap:round}
.cv circle{stroke:var(--bg);stroke-width:2;visibility:hidden}
.spec{display:grid;grid-template-columns:repeat(8,1fr);gap:6px;align-items:end;height:110px}
.spec i{display:block;height:3%;border-radius:5px;background:linear-gradient(to top,var(--tint),var(--green));transition:height .1s linear}
.specL{display:grid;grid-template-columns:repeat(8,1fr);gap:6px;color:var(--muted);font-size:0.6875rem;text-align:center;font-variant-numeric:tabular-nums}
/* Beim Drücken streckt sich der Knopf wie in iOS; Trefferfläche mind. 44 px */
.switch::after{transition:transform .25s cubic-bezier(.3,.7,.3,1.2),width .2s ease-out}
.switch:active::after{width:33px}.switch[aria-checked="true"]:active::after{transform:translateX(14px)}
.switch::before{content:"";position:absolute;inset:-7px -4px}
@media (pointer:coarse){.seg button{min-height:40px}}
input[type=time]{min-height:44px;border:0;background:none;color:var(--muted);font:inherit;text-align:right}
input[type=number]{width:90px;min-height:44px;text-align:right;border:0;background:none;color:var(--muted);font-variant-numeric:tabular-nums;padding:0}
.li.link{color:var(--tint);text-decoration:none;cursor:pointer}
.li.link:focus-visible,.li.more summary:focus-visible,.li.btn:focus-visible{outline-offset:-3px}
.li.link:active,.li.more summary:active{background:var(--fill)}
.li.more{display:block;padding:0}
.li.more summary{list-style:none;display:grid;grid-template-columns:1fr auto;align-items:center;padding:12px 16px;min-height:52px;cursor:pointer}
.li.more summary::-webkit-details-marker{display:none}
.li.more .val,.li.link .val{transition:transform .2s;font-size:1.25rem;line-height:1}
.li.more[open] summary .val{transform:rotate(90deg)}
.li.btn.tint{color:var(--tint)}
#fwName{overflow:hidden;text-overflow:ellipsis;white-space:nowrap;max-width:50vw;font-size:.875rem}
.li.btn:disabled{opacity:.35;cursor:default}
.prog{height:6px;border-radius:3px;background:var(--fill);overflow:hidden}
.prog i{display:block;height:100%;width:0;border-radius:inherit;background:linear-gradient(90deg,var(--red),var(--orange),var(--green),var(--tint));transition:width .2s}
.legal{padding:0 16px 14px;color:var(--muted);font-size:.8125rem;line-height:1.45}
.legal p{margin:0 0 8px}.legal b{color:var(--fg);font-weight:600}
.foot{color:var(--muted);font-size:0.8125rem;margin:0 16px}
@media (prefers-reduced-motion:reduce){*,*::before,*::after{transition:none!important;animation:none!important}}
@media (prefers-reduced-transparency:reduce){
 :root{--glass:#fff}
 .ambient{display:none}
 .glass,.tile,.power,.tabbar{backdrop-filter:none;-webkit-backdrop-filter:none}
 .tile{background:var(--glass)}
 .tabbar{background:var(--bg)}}
@media (prefers-reduced-transparency:reduce) and (prefers-color-scheme:dark){:root:not([data-theme="light"]){--glass:#1c1c1e}}
@media (prefers-contrast:more){
 :root{--muted:#3a3a3c;--sep:rgba(60,60,67,.4)}
 .glass{border-color:var(--sep)}}
@media (prefers-contrast:more) and (prefers-color-scheme:dark){:root:not([data-theme="light"]){--muted:#d1d1d6;--sep:rgba(84,84,88,.9)}}
/* Anmelde-Blatt (Gerätepasswort) */
.sheet{position:fixed;inset:0;z-index:50;display:grid;place-items:center;padding:16px;background:rgba(0,0,0,.45);backdrop-filter:blur(12px);-webkit-backdrop-filter:blur(12px)}
.sheet[hidden]{display:none}
.sheet form{width:100%;max-width:360px}
.sheet h3{margin:0;font-size:1.25rem}
.sheet p{margin:0}
.sheet input{font:inherit;font-size:1.125rem;letter-spacing:.08em;padding:12px;min-height:44px;border-radius:12px;border:1px solid var(--sep);background:var(--fill);color:var(--fg)}
.btnP{font:inherit;font-weight:600;min-height:44px;border-radius:12px;border:0;background:var(--tint);color:#fff;cursor:pointer}
</style></head><body>
<div class="ambient" aria-hidden="true"><i></i><i></i><i></i></div>
<div class="demo" id="demo">Vorschau mit Beispieldaten · steuert keine echten LEDs</div>
<main class="app">
 <header>
  <div class="txt"><h1>LED-Kopfhörer&shy;ständer</h1><div class="sub" id="sub">verbinde …</div></div>
  <button class="power" id="power" type="button" aria-pressed="true" aria-label="LEDs ein- oder ausschalten"><svg viewBox="0 0 24 24"><path d="M12 3v8"/><path d="M6.3 6.8a8 8 0 1 0 11.4 0"/></svg></button>
 </header>

 <section class="glass stage" aria-label="Live-Vorschau">
  <canvas class="strip" id="strip"></canvas>
  <div class="pad">
   <div class="status" id="status"></div>
   <div class="ctl"><div class="lab"><label for="bri">Helligkeit</label><output id="briO"></output></div><input id="bri" class="big" type="range" min="1" max="255"></div>
  </div>
 </section>

 <div class="view v-licht" id="v-licht" role="tabpanel" aria-labelledby="t-licht">
  <div class="group a-pre"><h2>Presets</h2>
   <div class="presets" id="presets"></div>
   <p class="foot">Tippen lädt ein Preset, gedrückt halten oder Rechtsklick löscht es.</p>
  </div>
  <section class="glass pad a-spd">
   <div class="ctl"><div class="lab"><label for="spd">Tempo</label><output id="spdO"></output></div><input id="spd" class="tint" type="range" min="0" max="255"></div>
   <div class="ctl"><div class="lab"><label for="int" id="intL">Intensität</label><output id="intO"></output></div><input id="int" class="tint" type="range" min="0" max="255"></div>
  </section>
  <div class="group a-fx"><h2>Effekt</h2>
   <div class="fx" id="fx"></div>
  </div>
  <div class="group" id="micGroup" hidden><h2>Mikrofon</h2>
   <section class="glass list">
    <div class="li stack"><div class="spec" id="spec" role="img" aria-label="Spektrum des Mikrofons"></div><div class="specL" aria-hidden="true"><span>63</span><span>125</span><span>250</span><span>500</span><span>1k</span><span>2,5k</span><span>6,3k</span><span>15k</span></div><small id="micHint"></small></div>
   </section>
   <p class="foot">Das Spektrum zeigt, was das Mikrofon hört: links tiefe Töne (Bass), rechts hohe, in Hertz. So siehst du, ob die Musik ankommt. Der Effekt „Musik“ folgt der Gesamtlautstärke, mit „Intensität“ stellst du die Empfindlichkeit ein.</p>
  </div>
 </div>

 <div class="view" id="v-farben" role="tabpanel" aria-labelledby="t-farben" hidden>
  <div class="group"><h2>Farben</h2>
   <section class="glass pad">
    <div class="colors">
     <div class="wheelwrap"><canvas class="wheel" id="wheel" width="400" height="400" aria-label="Farbrad"></canvas><span class="knob" id="knob"></span></div>
     <div class="swatches">
      <div class="seg" role="group" aria-label="Farbe wählen"><button id="sw1" type="button" aria-pressed="true">Farbe 1</button><button id="sw2" type="button" aria-pressed="false">Farbe 2</button></div>
      <label class="swrow"><input type="color" id="b1" aria-label="Farbe 1 genau wählen"><span id="h1"></span></label>
      <label class="swrow"><input type="color" id="b2" aria-label="Farbe 2 genau wählen"><span id="h2"></span></label>
     </div>
    </div>
   </section>
  </div>
  <div class="group"><h2>Palette</h2>
   <section class="glass pad"><div class="pals" id="pals"></div></section>
   <p class="foot">Die Palette färbt alle mehrfarbigen Effekte, etwa Konfetti, Plasma oder Meteorregen. „Eigene Farben“ mischt Farbe 1 und Farbe 2.</p>
  </div>
 </div>

 <div class="view" id="v-einst" role="tabpanel" aria-labelledby="t-einst" hidden>
  <div class="col">
   <div class="group"><h2>PC und Mainboard</h2>
    <section class="glass list">
     <div class="li"><span>ASUS Aura über Kabel</span><button class="switch" id="argb" type="button" role="switch" aria-checked="false" aria-label="ASUS Aura übernehmen"></button><small id="argbHint"></small></div>
     <div class="li"><span>PC-Sync per WLAN</span><button class="switch" id="sync" type="button" role="switch" aria-checked="true" aria-label="PC-Sync per WLAN"></button><small>SignalRGB, OpenRGB, Home Assistant</small></div>
    </section>
   </div>
   <div class="group"><h2>Einstellungen</h2>
    <section class="glass list">
     <div class="li"><label for="ma">Stromgrenze</label><span class="val"><input id="ma" type="number" min="200" step="100" inputmode="numeric" enterkeyhint="done"> mA</span></div>
     <div class="li stack"><span id="rotL">Anzeige drehen</span><div class="seg" id="rot" role="group" aria-labelledby="rotL"></div></div>
    </section>
    <p class="foot" id="maHint"></p>
   </div>
   <div class="group"><h2>Effekte beim Wischen</h2>
    <section class="glass list" id="fxm"></section>
    <p class="foot">Am Display des Ständers (Wischen, Tippen oben, Taste) kommen nur die eingeschalteten Effekte dran. Hier in der Weboberfläche bleiben immer alle wählbar. Mindestens ein Effekt bleibt an.</p>
   </div>
   <div class="group"><h2>Nachtmodus</h2>
    <section class="glass list">
     <div class="li"><span>Nachts dimmen</span><button class="switch" id="night" type="button" role="switch" aria-checked="false" aria-label="Nachtmodus"></button><small id="nightHint"></small></div>
     <div class="li"><label for="nFrom">Von</label><input id="nFrom" type="time" step="60"></div>
     <div class="li"><label for="nTo">Bis</label><input id="nTo" type="time" step="60"></div>
     <div class="li stack"><span id="nBriL">Helligkeit nachts</span><div class="seg" id="nBri" role="group" aria-labelledby="nBriL"></div></div>
    </section>
    <p class="foot" id="nightFoot">Die Uhrzeit holt sich der Ständer aus dem Internet (Zeitzone Deutschland). Zu Beginn der Nacht dimmt er langsam herunter; nach dem Zeitfenster gilt wieder die normale Helligkeit. Von und Bis gleich = Nachtmodus wirkungslos.</p>
   </div>
   <div class="group" id="climGroup" hidden><h2>Raumklima</h2>
    <section class="glass list">
     <div class="li"><span>Temperatur</span><span class="val" id="climT"></span></div>
     <div class="li"><span>Luftfeuchte</span><span class="val" id="climH"></span></div>
     <div class="li stack"><span id="climRL">Verlauf</span><div class="seg" id="climR" role="group" aria-labelledby="climRL"></div>
      <figure class="cv"><figcaption><span>Temperatur</span><span aria-live="polite"></span></figcaption><svg id="climCT" role="img" tabindex="0"></svg></figure>
      <figure class="cv"><figcaption><span>Luftfeuchte</span><span aria-live="polite"></span></figcaption><svg id="climCH" role="img" tabindex="0"></svg></figure>
     </div>
     <button class="li btn tint" id="climCsv" type="button">Verlauf als CSV exportieren</button>
     <div class="li"><span>Abgleich</span><div class="stepper" role="group" aria-label="Abgleich der Temperatur"><button id="climDn" type="button" aria-label="0,5 Grad weniger">−</button><button id="climUp" type="button" aria-label="0,5 Grad mehr">+</button></div><small id="climO" aria-live="polite"></small></div>
    </section>
    <p class="foot">Der Sensor sitzt am Ständer und misst durch die Wärme von LEDs und Display oft etwas zu hoch. Vergleiche nach etwa einer Stunde Betrieb mit einem Thermometer daneben und gleiche den Unterschied aus. Die Luftfeuchte wird passend umgerechnet. Den Verlauf merkt sich der Ständer nur, solange er Strom hat.</p>
   </div>
   <div class="group" id="hpGroup" hidden><h2>Kopfhörer</h2>
    <section class="glass list">
     <div class="li"><span>Ohne Kopfhörer dimmen</span><button class="switch" id="hp" type="button" role="switch" aria-checked="false" aria-label="Ohne Kopfhörer dimmen"></button><small id="hpHint"></small></div>
     <div class="li stack"><span id="hpBriL">Helligkeit ohne Kopfhörer</span><div class="seg" id="hpBri" role="group" aria-labelledby="hpBriL"></div></div>
     <div class="li"><span>Nullpunkt</span><span class="val" id="hpZeroV" aria-live="polite">0 mV</span></div>
     <button class="li btn tint" id="hpTare" type="button">Ohne Kopfhörer nullen</button>
     <button class="li btn" id="hpTareDel" type="button" hidden>Nullpunkt löschen</button>
    </section>
    <p class="foot">Ein Drucksensor in der Auflage merkt, ob der Kopfhörer aufliegt. Nimmst du ihn ab, dimmt der Ständer nach 2 Sekunden langsam herunter, legst du ihn zurück, leuchtet er wieder normal. Nur mit der Platine v2 und eingebautem Sensor einschalten. Drückt die Abdeckung schon ohne Kopfhörer auf den Sensor, nimm den Kopfhörer ab und tippe auf „Ohne Kopfhörer nullen“. Der Ständer zieht diesen Wert dann immer ab.</p>
   </div>
  </div>
  <div class="col">
   <div class="group" id="mGroup"><h2>Apple Home · Matter</h2>
    <section class="glass list">
     <div class="li"><span>Matter</span><button class="switch" id="matter" type="button" role="switch" aria-checked="false" aria-label="Matter für Apple Home"></button><small id="matterHint"></small></div>
     <div class="li" id="mCodeRow"><span>Koppel-Code</span><span class="val" id="mCode"></span></div>
     <button class="li btn" id="mUnpair" type="button">Kopplung entfernen</button>
    </section>
    <p class="foot" id="mFoot"></p>
   </div>
   <div class="group"><h2>Zugang</h2>
    <section class="glass list">
     <div class="li"><span>Home Assistant und WLED-App</span><button class="switch" id="wled" type="button" role="switch" aria-checked="false" aria-label="WLED-Schnittstelle ohne Passwort"></button><small>steuern ohne Passwort erlauben</small></div>
     <button class="li btn tint" id="pwChange" type="button">Gerätepasswort ändern</button>
     <button class="li btn tint" id="logout" type="button">In diesem Browser abmelden</button>
    </section>
    <p class="foot">Das Gerätepasswort steht am Ständer: Zahnrad oben rechts → Einrichten (altes 1,3-Zoll-Board: Startanzeige).</p>
   </div>
   <div class="group"><h2>Wartung</h2>
    <section class="glass list">
     <div class="li"><span>Firmware installiert</span><span class="val" id="fwCur">–</span></div>
     <button class="li btn tint" id="fwPick" type="button"><span>Datei wählen</span><span class="val" id="fwName">keine</span></button>
     <input type="file" id="fwFile" accept=".bin" hidden>
     <div class="li stack" id="fwProg" hidden><div class="prog" role="progressbar" aria-label="Fortschritt" aria-valuemin="0" aria-valuemax="100" id="fwBarW"><i id="fwBar"></i></div><small id="fwPct" aria-live="polite"></small></div>
     <button class="li btn tint" id="fwStart" type="button" disabled>Update installieren</button>
    </section>
    <p class="foot" id="fwFoot"></p>
    <section class="glass list" style="margin-top:14px">
     <button class="li btn tint" id="stStart" type="button">Selbsttest starten</button>
     <div class="li" id="stRow" hidden><span>Ergebnis</span><span class="val" id="stRes"></span></div>
     <button class="li btn" id="wifiReset" type="button">WLAN neu einrichten</button>
     <button class="li btn" id="factory" type="button">Werkseinstellungen</button>
    </section>
    <p class="foot" id="stFoot">Selbsttest: Die LEDs leuchten nacheinander rot, grün, blau und weiß, danach läuft ein Lichtpunkt über den Streifen (bitte hinschauen). Dann das Display antippen (altes 1,3-Zoll-Board: entfällt) und die BOOT-Taste drücken. Danach 10&nbsp;s lang den Drucksensor drücken und sprechen oder klatschen, das Display zeigt die Werte als Zahl und Kurve (nur 1,9-Zoll-Board). Der Lagesensor wird selbst geprüft. Das Ergebnis steht am Display, hier und unter Info. Werkseinstellungen löschen alles außer der Seriennummer, auch WLAN und Passwort; am Gerät geht das mit 10&nbsp;s BOOT-Taste.</p>
   </div>
  </div>
 </div>

 <div class="view" id="v-info" role="tabpanel" aria-labelledby="t-info" hidden>
  <div class="col">
   <div class="group"><h2>Gerät</h2>
    <section class="glass list" id="meta"></section>
   </div>
   <div class="group"><h2>Über dieses Projekt</h2>
    <section class="glass list">
     <div class="li"><span>LED-Kopfhörerständer</span><small>© 2026 Matthias Steis</small></div>
     <div class="li"><span>Lizenz</span><span class="val" id="licName"></span></div>
     <a class="li link" href="https://github.com/ma-t-thias/ESP32-LED-Kopfhoererstaender" target="_blank" rel="noopener">Quelltext auf GitHub<span class="val" aria-hidden="true">›</span></a>
     <details class="li more"><summary>Herkunft und Rechtliches<span class="val" aria-hidden="true">›</span></summary>
      <div class="legal">
       <p id="licText"></p>
       <p><b>Ständer:</b> Grundkörper aus „RGB Headphone Stand“ von FaisLeFr (thingiverse.com/thing:4722406), Remix von „Headphone stand (setup themed)“ von NoycePrints (thingiverse.com/thing:3534573), Lizenz Creative Commons Namensnennung – Nicht kommerziell (CC BY-NC). Der Sockel ist verändert, Display-Gehäuse und Platine sind neu (Matthias Steis).</p>
       <p><b>Verwendete Software:</b> FastLED (MIT) · GFX Library for Arduino von moononournation, auf Basis Adafruit GFX (BSD) · ArduinoJson von Benoît Blanchon (MIT) · Arduino-Core für ESP32 von Espressif (LGPL-2.1) · ESP-IDF und Matter-SDK (Apache-2.0). Die Lizenztexte stehen im Projekt in THIRD_PARTY_NOTICES.md. Der vollständige Quelltext ist öffentlich, so lässt sich die Firmware auch mit einer geänderten Fassung des Arduino-Cores neu bauen (LGPL).</p>
       <p><b>Kompatibilität:</b> Die JSON-Schnittstelle ist mit WLED kompatibel, enthält aber keinen WLED-Code. Apple, Apple Home, Matter, ASUS Aura, SignalRGB und OpenRGB sind Marken ihrer jeweiligen Inhaber. Dieses Projekt ist mit keinem dieser Unternehmen verbunden.</p>
       <p><b>Haftung:</b> Bereitgestellt ohne Gewähr. Nachbau und Betrieb auf eigene Verantwortung, besonders bei Netzteil und Verkabelung.</p>
      </div>
     </details>
    </section>
    <p class="foot" id="aboutFoot"></p>
   </div>
  </div>
 </div>
</main>

<nav class="tabbar glass" role="tablist" aria-label="Bereiche">
 <button id="t-licht" role="tab" type="button" aria-controls="v-licht" data-v="licht"><svg viewBox="0 0 24 24"><path d="M12 3l1.9 4.6L18.5 9l-4.6 1.9L12 15.5l-1.9-4.6L5.5 9l4.6-1.4z"/><path d="M18.5 15l.8 2 2 .8-2 .8-.8 2-.8-2-2-.8 2-.8z"/><path d="M5 16.5l.6 1.4 1.4.6-1.4.6L5 20.5l-.6-1.4-1.4-.6 1.4-.6z"/></svg><span>Licht</span></button>
 <button id="t-farben" role="tab" type="button" aria-controls="v-farben" data-v="farben"><svg viewBox="0 0 24 24"><path d="M12 3a9 9 0 1 0 0 18c1.4 0 2-1 2-2 0-1.3-1.2-1.6-1.2-2.8 0-1 .8-1.7 1.8-1.7H17a4 4 0 0 0 4-4C21 6.4 17 3 12 3z"/><circle cx="7.5" cy="11" r="1.3"/><circle cx="10" cy="7" r="1.3"/><circle cx="15" cy="7.3" r="1.3"/></svg><span>Farben</span></button>
 <button id="t-einst" role="tab" type="button" aria-controls="v-einst" data-v="einst"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.7 1.7 0 0 0 .3 1.8l.1.1a2 2 0 1 1-2.8 2.8l-.1-.1a1.7 1.7 0 0 0-1.8-.3 1.7 1.7 0 0 0-1 1.5V21a2 2 0 1 1-4 0v-.1a1.7 1.7 0 0 0-1.1-1.5 1.7 1.7 0 0 0-1.8.3l-.1.1a2 2 0 1 1-2.8-2.8l.1-.1a1.7 1.7 0 0 0 .3-1.8 1.7 1.7 0 0 0-1.5-1H3a2 2 0 1 1 0-4h.1a1.7 1.7 0 0 0 1.5-1.1 1.7 1.7 0 0 0-.3-1.8l-.1-.1a2 2 0 1 1 2.8-2.8l.1.1a1.7 1.7 0 0 0 1.8.3H9a1.7 1.7 0 0 0 1-1.5V3a2 2 0 1 1 4 0v.1a1.7 1.7 0 0 0 1 1.5 1.7 1.7 0 0 0 1.8-.3l.1-.1a2 2 0 1 1 2.8 2.8l-.1.1a1.7 1.7 0 0 0-.3 1.8V9a1.7 1.7 0 0 0 1.5 1H21a2 2 0 1 1 0 4h-.1a1.7 1.7 0 0 0-1.5 1z"/></svg><span>Einstellungen</span></button>
 <button id="t-info" role="tab" type="button" aria-controls="v-info" data-v="info"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M12 11v6"/><circle cx="12" cy="7.6" r=".6" fill="currentColor"/></svg><span>Info</span></button>
</nav>
<div class="sheet" id="login" hidden role="dialog" aria-modal="true" aria-labelledby="loginH">
 <form class="glass pad" id="loginF">
  <h3 id="loginH">Gerätepasswort</h3>
  <p class="foot" style="margin:0">Zum Bedienen braucht der Ständer sein Passwort. Es steht am Display: Zahnrad oben rechts → Einrichten (altes 1,3-Zoll-Board: Startanzeige).</p>
  <input id="pwIn" type="password" autocomplete="current-password" autocapitalize="characters" spellcheck="false" aria-label="Gerätepasswort" required>
  <p class="foot" id="loginMsg" style="margin:0;color:var(--red)" aria-live="polite"></p>
  <button class="btnP" type="submit">Anmelden</button>
  <button class="li btn tint" type="button" id="loginLater" style="text-align:center">Nur ansehen</button>
 </form>
</div>
<script>
"use strict";
// Auf dem Geraet spricht die Seite mit /api/...; nur die Online-Vorschau setzt window.LED_DEMO.
const DEMO = !!window.LED_DEMO;
// Gerätepasswort: geht bei jeder Anfrage im Kopf „X-Key“ mit; der Browser merkt es sich.
let KEY=''; try{ KEY=localStorage.getItem('ledKey')||''; }catch(e){}
const _fetch=window.fetch.bind(window);
window.fetch=(u,o={})=>{ o.headers=Object.assign({},o.headers,KEY?{'X-Key':KEY}:{}); return _fetch(u,o).then(r=>{ if(r.status===401) needLogin(); return r; }); };
function needLogin(msg){ if(DEMO) return; const l=$('login'); $('loginMsg').textContent=msg||''; if(l.hidden){ l.hidden=false; $('pwIn').value=''; setTimeout(()=>$('pwIn').focus(),50); } }
const $ = id => document.getElementById(id);
const esc = v => String(v).replace(/[&<>"']/g, c => '&#'+c.charCodeAt(0)+';');  // Text aus dem Netz (WLAN-Name usw.) sicher einsetzen
const reduce = matchMedia('(prefers-reduced-motion: reduce)').matches;

// ---------- Farben ----------
const hex2rgb = h => [1,3,5].map(i => parseInt(h.slice(i,i+2),16));
const rgb2hex = c => '#' + c.map(v => Math.round(Math.max(0,Math.min(255,v))).toString(16).padStart(2,'0')).join('');
function hsv(h,s,v){h=((h%1)+1)%1*6;const i=Math.floor(h),f=h-i,p=v*(1-s),q=v*(1-s*f),t=v*(1-s*(1-f));
 return [[v,t,p],[q,v,p],[p,v,t],[p,q,v],[t,p,v],[v,p,q]][i%6].map(x=>x*255);}
const mix = (a,b,t) => a.map((x,i)=>x+(b[i]-x)*t);
const PAL = [
 null, // Regenbogen: berechnet
 ['#5500ab','#b5004b','#e81700','#ab7700','#abab00','#dd2200','#8f0071','#2f00d0','#0007f9'],
 ['#000080','#003080','#0070a0','#00a0c0','#40d0e0','#0060a0','#000060'],
 ['#000000','#600000','#c00000','#ff3000','#ff9000','#ffd060','#ff3000','#600000'],
 ['#003300','#006600','#228b22','#6b8e23','#9acd32','#2e8b57','#004000'],
 ['#0000ff','#00008b','#87ceeb','#ffffff','#add8e6','#4169e1'],
 ['#000000','#800000','#ff0000','#ff8000','#ffff00','#ffffff'],
 null  // Eigene Farben: c1 -> c2
];
function palAt(p, x, s){
 x = ((x%1)+1)%1;
 if (p===0) return hsv(x,1,1);
 if (p===7) return mix(hex2rgb(s.c1), hex2rgb(s.c2), x<.5 ? x*2 : 2-x*2);
 const L = PAL[p], f = x*L.length, i = Math.floor(f);
 return mix(hex2rgb(L[i%L.length]), hex2rgb(L[(i+1)%L.length]), f-i);
}
function palCss(p, s){
 const stops = []; for (let k=0;k<=8;k++) stops.push(rgb2hex(palAt(p,k/8.001,s)));
 return 'linear-gradient(90deg,'+stops.join(',')+')';
}

// ---------- Effekte (Vorschau im Browser, angelehnt an die Firmware) ----------
const FX_INT = ['','Anzahl Regenbögen','Wiederholungen','Dichte','','','Abstand','Schweiflänge','Schweiflänge',
 'Häufigkeit','Menge','Flammenhöhe','Anzahl Punkte','Wellengröße','Frequenz','',
 'Kontrast','Feinheit','Anzahl Meteore','Häufigkeit','Ausbreitung','Flackern','Dichte','Schaum','Empfindlichkeit'];
const AURORA=[[0,[0,0,0]],[70,[0,40,10]],[130,[0,200,60]],[180,[0,160,140]],[220,[70,0,160]],[255,[140,40,200]]];
const OCEAN=[[0,[0,4,24]],[90,[0,30,90]],[170,[0,110,150]],[220,[40,170,200]],[255,[200,240,255]]];
function grad(G,x){ x=Math.max(0,Math.min(255,x)); for(let k=1;k<G.length;k++) if(x<=G[k][0]){ const [a,ca]=G[k-1],[b,cb]=G[k]; return mix(ca,cb,(x-a)/(b-a)); } return G[G.length-1][1].slice(); }
function noise(x){ const i=Math.floor(x), f=x-i, u=f*f*(3-2*f); return hash(i)*(1-u)+hash(i+1)*u; }
function noise2(x,y){ const j=Math.floor(y), f=y-j, u=f*f*(3-2*f); return noise(x+j*57.3)*(1-u)+noise(x+(j+1)*57.3)*u; }
const hash = n => { n = Math.sin(n*127.1)*43758.5453; return n-Math.floor(n); };
function makeSim(n){
 const m = {buf: Array.from({length:n},()=>[0,0,0]), heat: new Float32Array(n), ph: 0, met: [], drops: []};
 return function frame(fx, s, dt){
  m.ph += dt * s.spd/128;
  const ph = m.ph, it = s.int/255, c1 = hex2rgb(s.c1), c2 = hex2rgb(s.c2), out = m.buf;
  const fade = k => { for (const c of out) for (let j=0;j<3;j++) c[j]*=k; };
  const put = (i,c) => { out[i] = c.slice(); };
  switch (fx){
   case 0: for (let i=0;i<n;i++) put(i,c1); break;
   case 1: for (let i=0;i<n;i++) put(i,hsv(i/n*(1+it*4)-ph*.25,1,1)); break;
   case 2: { const r=1+Math.round(it*4); for (let i=0;i<n;i++){const x=((i/n*r-ph*.2)%1+1)%1; put(i,mix(c1,c2,x<.5?x*2:2-x*2));} } break;
   case 3: for (let i=0;i<n;i++) put(i,palAt(s.pal,i/n*(.5+it*3)-ph*.2,s)); break;
   case 4: { const b=.12+.88*(Math.sin(ph*2.2)+1)/2; for (let i=0;i<n;i++) put(i,c1.map(v=>v*b)); } break;
   case 5: { const p=(ph*.45)%2, a=p<1?c1:c2, b=p<1?c2:c1; for (let i=0;i<n;i++) put(i, i/n < p%1 ? a : b); } break;
   case 6: { const k=2+Math.round(it*5), o=Math.floor(ph*6); for (let i=0;i<n;i++) put(i,(i+o)%k===0?palAt(s.pal,i/n-ph*.05,s):[0,0,0]); } break;
   case 7: { fade(.72+it*.25); const h=Math.floor((ph*.5%1)*n); put(h,c1); } break;
   case 8: { fade(.7+it*.27); const x=(Math.sin(ph*1.6)+1)/2; for (const c of out){} const h=Math.round(x*(n-1));
             for (let i=0;i<n;i++) if (out[i][0]+out[i][1]+out[i][2]<8) put(i,c2.map(v=>v*.08)); put(h,c1); } break;
   case 9: for (let i=0;i<n;i++){ const sl=Math.floor(ph*3+hash(i)*7), on=hash(i*7.3+sl)<.15+it*.6; const f=(ph*3+hash(i)*7)%1;
             put(i, on ? palAt(s.pal,hash(i+sl),s).map(v=>v*Math.sin(f*Math.PI)) : [0,0,0]); } break;
   case 10: fade(.9); if (Math.random()<.25+it) { const i=Math.floor(Math.random()*n); put(i,palAt(s.pal,Math.random(),s)); } break;
   case 11: { const H=m.heat; for (let i=0;i<n;i++) H[i]=Math.max(0,H[i]-Math.random()*(.08+(1-it)*.12));
              for (let i=n-1;i>=2;i--) H[i]=(H[i-1]+H[i-2]*2)/3; if (Math.random()<.6) H[Math.floor(Math.random()*4)]=Math.min(1,H[0]+.6+Math.random()*.4);
              for (let i=0;i<n;i++){const t=H[i]; put(i,[Math.min(255,t*3*255),Math.max(0,Math.min(255,(t*3-1)*255)),Math.max(0,(t*3-2)*255)]);} } break;
   case 12: { fade(.82); const k=2+Math.round(it*6); for (let j=0;j<k;j++){ const x=(Math.sin(ph*(1+j*.37)+j)+1)/2; put(Math.round(x*(n-1)),palAt(s.pal,j/k,s)); } } break;
   case 13: for (let i=0;i<n;i++){ const w=(Math.sin(i/n*Math.PI*2*(1+it*4)-ph*2)+1)/2; put(i,palAt(s.pal,i/n*.6+ph*.05,s).map(v=>v*(.08+.92*w))); } break;
   case 14: for (let i=0;i<n;i++) put(i,mix(c1,c2,(Math.sin(i/n*Math.PI*2*(1+it*6)+ph*2)+1)/2)); break;
   case 15: { const c=palAt(s.pal,ph*.08,s); for (let i=0;i<n;i++) put(i,c); } break;
   case 16: for (let i=0;i<n;i++){ const h=noise2(i/n*6,ph*.25)*255, l=Math.max(0,noise2(i/n*3+40,ph*.12+20)-it*.45)/(1-it*.45);
             put(i,grad(AURORA,h).map(v=>v*l)); } break;
   case 17: for (let i=0;i<n;i++){ const f=1+it*5, x=i/n*Math.PI*2; const v=(Math.sin(x*3*f/3+ph)/2+Math.sin(x*2*f/3-ph*2+1.2)/3+Math.cos(x*f/3+ph/3)/6+1)/2;
             put(i,palAt(s.pal,v+ph*.03,s)); } break;
   case 18: { for (const c of out) if (Math.random()<.35) for(let j=0;j<3;j++) c[j]*=.84;
              const mx=1+Math.round(it*4); if (m.met.length<mx && Math.random()<.04) m.met.push({p:n-1,v:.5+Math.random()*.8,c:Math.random()});
              m.met.forEach(o=>{ o.p-=o.v*dt*30*s.spd/128; for(let j=0;j<3;j++){const q=Math.round(o.p)+j; if(q>=0&&q<n) put(q,palAt(s.pal,o.c,s).map(v=>v*(1-j*.28)));} });
              m.met=m.met.filter(o=>o.p>-4); } break;
   case 19: { fade(.82); if (m.drops.length<5 && Math.random()<.03+it*.15) m.drops.push({c:Math.floor(Math.random()*n),a:0,k:Math.random()});
              m.drops.forEach(d=>{ d.a+=dt*20*s.spd/128; const l=Math.max(0,1-d.a/22), r=Math.round(d.a/2), col=palAt(s.pal,d.k,s).map(v=>v*l);
                for (const q of [d.c-r,d.c+r]) if(q>=0&&q<n) put(q,col); }); m.drops=m.drops.filter(d=>d.a<22); } break;
   case 20: { const beat=(ph*4)%4.1, mid=n/2, spread=.25+it*2; for (let i=0;i<n;i++){ const t=beat-Math.abs(i-mid)/n/spread*1.2;
              let l=0; if(t>=0&&t<.62) l=Math.sin(t/.62*Math.PI); else if(t>=.86&&t<1.33) l=.67*Math.sin((t-.86)/.47*Math.PI);
              put(i,c1.map(v=>v*(.1+.9*l))); } } break;
   case 21: for (let i=0;i<n;i++){ const nz=noise2(Math.floor(i/6)*1.7,ph*2.5), dip=(1-nz)*(.16+it*.5); put(i,[c1[0]*(1-dip),c1[1]*(1-dip)*(1-dip/3),c1[2]*(1-dip)]); } break;
   case 22: { const sc=(2+it*10)/n*4, mid=n/2; for (let i=0;i<n;i++) put(i,palAt(s.pal,Math.abs(i-mid)*sc/4-ph*.2,s)); } break;
   case 23: { const foam=1-it/3; for (let i=0;i<n;i++){ const x=i/n*Math.PI*2; const v=(Math.sin(x*4*1.6+ph)+Math.sin(x*7*1.6-ph*2+.9)+Math.sin(x*2*1.6+ph/2+2.6)+3)/6;
              let c=grad(OCEAN,v*235); if(v>foam){const f=(v-foam)*3*255; c=c.map(q=>Math.min(255,q+f));} put(i,c);} } break;
   case 24: { const mid=Math.floor(n/2), lv=Math.min(1,(.35+.35*Math.abs(Math.sin(ph*5))+.3*noise(ph*9))*(.4+it)), len=Math.floor(lv*mid); fade(.6);
              for (let i=0;i<len;i++){ const c=palAt(s.pal,i/mid*.8+ph*.05,s); put(mid+i,c); put(mid-1-i,c); } } break;
  }
  return out;
 };
}
function drawStrip(cv, cols, bri){
 const ctx=cv.getContext('2d'), dpr=devicePixelRatio||1, W=cv.clientWidth, H=cv.clientHeight;
 if (cv.width!==Math.round(W*dpr)) { cv.width=Math.round(W*dpr); cv.height=Math.round(H*dpr); }
 ctx.setTransform(dpr,0,0,dpr,0,0); ctx.clearRect(0,0,W,H);
 const n=cols.length, pad=18, w=(W-pad*2)/n, k=bri/255, y=H*.42, h=12;
 // Streifenkoerper
 ctx.fillStyle='#16171b'; ctx.beginPath(); ctx.roundRect(pad-6,y-h/2-5,W-pad*2+12,h+10,7); ctx.fill();
 const col=i=>{const c=cols[i].map(v=>v*(.2+.8*k)); return `rgb(${c[0]|0},${c[1]|0},${c[2]|0})`;};
 // Lichtschein auf dem Untergrund
 ctx.globalCompositeOperation='lighter';
 for (let i=0;i<n;i+=3){ const g=ctx.createRadialGradient(pad+i*w,y,0,pad+i*w,y,40); g.addColorStop(0,col(i).replace('rgb','rgba').replace(')',`,${.22*k})`)); g.addColorStop(1,'rgba(0,0,0,0)'); ctx.fillStyle=g; ctx.fillRect(pad+i*w-40,y-40,80,80); }
 ctx.globalCompositeOperation='source-over';
 for (let i=0;i<n;i++){ ctx.fillStyle=col(i); ctx.shadowColor=col(i); ctx.shadowBlur=reduce?0:10*k;
  ctx.beginPath(); ctx.roundRect(pad+i*w+w*.18,y-h/2+2,Math.max(1,w*.64),h-4,1.5); ctx.fill(); }
 ctx.shadowBlur=0;
 // Spiegelung
 ctx.save(); ctx.globalAlpha=.22; ctx.translate(0,y*2+h+6); ctx.scale(1,-1);
 for (let i=0;i<n;i++){ ctx.fillStyle=col(i); ctx.fillRect(pad+i*w+w*.18,y-h/2+2,Math.max(1,w*.64),h-4); }
 ctx.restore();
 const fadeG=ctx.createLinearGradient(0,y+h/2+4,0,H); fadeG.addColorStop(0,'rgba(5,5,7,0)'); fadeG.addColorStop(.6,'rgba(5,5,7,1)');
 ctx.fillStyle=fadeG; ctx.fillRect(0,y+h/2+4,W,H);
}
function drawLeds(cv, cols, bri, glow){
 const ctx=cv.getContext('2d'), dpr=devicePixelRatio||1, W=cv.clientWidth, H=cv.clientHeight;
 if (cv.width!==Math.round(W*dpr)) { cv.width=Math.round(W*dpr); cv.height=Math.round(H*dpr); }
 ctx.setTransform(dpr,0,0,dpr,0,0); ctx.clearRect(0,0,W,H);
 const n=cols.length, w=W/n, k=bri/255;
 for (let i=0;i<n;i++){
  const c=cols[i].map(v=>v*(.25+.75*k)), css=`rgb(${c[0]|0},${c[1]|0},${c[2]|0})`;
  ctx.fillStyle=css;
  if (glow && !reduce){ ctx.shadowColor=css; ctx.shadowBlur=8; }
  const gw=Math.max(1,w*.62), gh=H*.32;
  ctx.beginPath(); ctx.roundRect(i*w+(w-gw)/2,(H-gh)/2,gw,gh,Math.min(2,gw/2)); ctx.fill();
 }
 ctx.shadowBlur=0;
}

// ---------- Lizenz (eine Stelle zum Ändern) ----------
const LICENSE = {
 name: 'CC BY-NC-SA 4.0',
 text: 'Firmware, Weboberfläche, Gehäuse und Platine stehen unter Creative Commons Namensnennung – Nicht kommerziell – Weitergabe unter gleichen Bedingungen 4.0 (CC BY-NC-SA 4.0). Nachbauen, Ändern und Weitergeben für nicht kommerzielle Zwecke ist erlaubt, wenn „Matthias Steis“, der Link zum Projekt und die Lizenz genannt, Änderungen kenntlich gemacht und unter derselben Lizenz weitergegeben werden. Kommerzielle Nutzung, etwa der Verkauf, nur mit Erlaubnis.'
};

// ---------- Schnittstelle ----------
const demoState = {fxm:33554431,on:true,wled:false,night:true,nFrom:1320,nTo:420,nBri:13,nActive:false,hpAvail:true,hp:true,hpBri:26,hpOn:true,hpMv:1830,hpZero:0,micOk:true,clim:true,climOff:-15,temp:21.4,hum:46,time:'21:47',bri:200,fx:17,pal:0,spd:120,int:110,c1:'#ff7800',c2:'#0050ff',ma:2400,sync:true,argb:true,rot:1,matterAvail:true,matter:true,matterPaired:false,matterCode:'34970112332',argbBlocked:false,live:false,liveSrc:''};
const demoInfo = {effects:['Einfarbig','Regenbogen','Farbverlauf','Palette','Atmen','Farbwischer','Theater-Jagd','Komet','Scanner','Funkeln','Konfetti','Feuer','Jonglieren','Wellen','Sinus','Farbwechsel','Nordlicht','Plasma','Meteorregen','Regentropfen','Herzschlag','Kerze','Lichtwelle','Ozean','Musik'],
 palettes:['Regenbogen','Party','Ozean','Lava','Wald','Wolken','Hitze','Eigene Farben'],leds:100,fw:'Prototyp_001-3 (1a2b3c4)',board:'LCD19',sn:'KS-2026-0001',stLast:1,stTime:1794550000,fwMax:3932160,maMax:9000,host:'led-kopfhoerer',ssid:'MST',ip:'192.168.178.57',rssi:-58,reset:'Einschalten',drops:0,dropReason:''};
// Nach 4 s abbrechen, damit „Keine Verbindung“ schnell erscheint (z. B. während der Ständer neu startet)
const to = () => window.AbortSignal && AbortSignal.timeout ? AbortSignal.timeout(4000) : undefined;
const api = DEMO ? {
 info: async () => demoInfo,
 state: async () => ({...demoState}),
 set: async o => { if('climOff' in o) demoState.temp+=(o.climOff-demoState.climOff)/10; if('hpTare' in o){ demoState.hpZero=+o.hpTare?120:0; delete o.hpTare; } for (const k in o) demoState[k] = typeof demoState[k]==='number' ? +o[k] : typeof demoState[k]==='boolean' ? !!+o[k] : o[k]; return {...demoState}; },
 wifiReset: async () => 'In der Vorschau passiert hier nichts.',
 matterUnpair: async () => 'In der Vorschau passiert hier nichts.',
 presets: async () => null, savePresets: async () => {}, live: null,
 climate: async h => { const n=h===24?288:60, a=[...Array(n).keys()], off=(demoState.climOff+15)/10; return {step:h===24?300:60,max:n,age:20,
  t:a.map(i=>h===24&&i>90&&i<100?null:Math.round((21.4+off+(h===24?1.6:.5)*Math.sin((i-n)/n*6.28)+.08*Math.sin(i*2.1))*10)), h:a.map(i=>h===24&&i>90&&i<100?null:Math.round((46-(h===24?7:3)*Math.sin((i-n)/n*6.28)+.3*Math.sin(i*1.7))*10))}; },
 mic: async () => { const t=performance.now()/1000, beat=Math.max(0,1-(t%0.5)*3); return {ok:true,lvl:Math.round(120+beat*110),b:[0,1,2,3,4,5,6,7].map(i=>Math.round(Math.max(0,Math.min(255,(i<2?beat*230:0)+90+60*Math.sin(t*3+i)-i*12))))}; }
} : {
 info: () => fetch('/api/info',{signal:to()}).then(r=>r.json()),
 state: () => fetch('/api/state',{signal:to()}).then(r=>r.json()),
 set: o => fetch('/api/state',{method:'POST',body:new URLSearchParams(o),signal:to()}).then(r=>{ if(r.status===401) throw 'auth'; return r.json(); }),
 wifiReset: () => fetch('/api/wifi/reset',{method:'POST'}).then(r=>r.text()),
 matterUnpair: () => fetch('/api/matter/unpair',{method:'POST'}).then(r=>r.text()),
 presets: () => fetch('/api/presets').then(r=>r.text()).then(t=>t?JSON.parse(t):null),
 savePresets: list => fetch('/api/presets',{method:'POST',body:new URLSearchParams({data:JSON.stringify(list)})}),
 mic: () => fetch('/api/mic',{signal:to()}).then(r=>r.json()),
 climate: h => fetch('/api/climate?h='+h,{signal:to()}).then(r=>r.json()),
 live: () => fetch('/api/live').then(r=>r.text()).then(t=>{ const a=[]; for(let i=0;i+5<t.length;i+=6) a.push(hex2rgb('#'+t.substr(i,6))); return a; })
};

let st = {...demoState}, info = demoInfo, pending = {}, timer = null, editing = 1, online = true, ready = false;
function setOnline(v){ if(online!==v){ online=v; if(ready) render(); } }
function send(o){ if(!ready) return; Object.assign(st,o); Object.assign(pending,o); render(); clearTimeout(timer);
 timer = setTimeout(()=>{ const p=pending; pending={}; api.set(p).then(s=>{ setOnline(true); if(!Object.keys(pending).length){ st=s; render(); } }).catch(e=>{ if(e!=='auth') setOnline(false); }); },120); }

// ---------- Presets (in der Vorschau nur im Browser gespeichert) ----------
let presets = [
 {name:'Abend', s:{on:1,bri:90,fx:4,pal:3,spd:60,int:128,c1:'#ff6a1a',c2:'#5a1000'}},
 {name:'Gaming', s:{on:1,bri:220,fx:13,pal:1,spd:170,int:120,c1:'#ff0080',c2:'#00e0ff'}},
 {name:'Nordlicht', s:{on:1,bri:150,fx:16,pal:2,spd:60,int:90,c1:'#00c060',c2:'#7020c0'}},
 {name:'Kerze', s:{on:1,bri:110,fx:21,pal:3,spd:110,int:120,c1:'#ff8a20',c2:'#ff3000'}},
 {name:'Ozean', s:{on:1,bri:160,fx:23,pal:2,spd:70,int:120,c1:'#0070c0',c2:'#40d0ff'}},
 {name:'Feuer', s:{on:1,bri:200,fx:11,pal:6,spd:140,int:150,c1:'#ff3000',c2:'#ffd000'}}
];
function buildPresets(){
 const box=$('presets'); box.innerHTML='';
 presets.forEach(p=>{ const b=document.createElement('button'); b.type='button'; b.className='preset';
  const g = [0,.5,1].map(x=>rgb2hex(palAt(p.s.fx===2||p.s.fx===14||p.s.fx===4?7:p.s.pal,x*.5,p.s))); b.innerHTML=`<span class="orb" style="background:linear-gradient(145deg,${g[0]},${g[1]} 55%,${g[2]})"></span>${p.name}`;
  // Lange drücken (iPhone) oder Rechtsklick löscht. iOS Safari meldet kein contextmenu, daher eigener Timer.
  const del=()=>{ if(confirm(`Preset „${p.name}“ löschen?`)){ presets=presets.filter(x=>x!==p); buildPresets(); api.savePresets(presets); } };
  let lp=null, fired=false;
  b.onpointerdown=e=>{ fired=false; clearTimeout(lp); if(e.pointerType!=='mouse') lp=setTimeout(()=>{ fired=true; del(); },550); };
  b.onpointerup=b.onpointerleave=b.onpointercancel=()=>clearTimeout(lp);
  b.onclick=e=>{ const lp2=fired; fired=false; if(lp2 && e.detail) return; send({...p.s}); }; // Tastatur/VoiceOver: detail 0
  b.oncontextmenu=e=>{ e.preventDefault(); clearTimeout(lp); if(!fired) del(); }; // fired bleibt, damit der folgende Klick (Android) nicht lädt
  box.appendChild(b); });
 const a=document.createElement('button'); a.type='button'; a.className='preset add'; a.innerHTML='<span class="orb">+</span>Speichern'; a.setAttribute('aria-label','Aktuelle Einstellung als Preset speichern');
 a.onclick=()=>{ const n=prompt('Name für das Preset:'); if(n&&n.trim()){ presets.push({name:n.trim().slice(0,16),s:{on:1,bri:st.bri,fx:st.fx,pal:st.pal,spd:st.spd,int:st.int,c1:st.c1,c2:st.c2}}); if(presets.length>12) presets.shift(); buildPresets(); api.savePresets(presets); } };
 box.appendChild(a);
}

// ---------- Aufbau ----------
const tiles = [];
function build(){
 info.effects.forEach((name,i)=>{ const b=document.createElement('button'); b.type='button'; b.className='tile';
  b.innerHTML=`<canvas></canvas><span>${name}</span>`; b.onclick=()=>send({fx:i}); $('fx').appendChild(b);
  tiles.push({el:b, cv:b.querySelector('canvas'), sim:makeSim(30)});
  if (!reduce){ b.onpointermove=e=>{ if(e.pointerType!=='mouse')return; const r=b.getBoundingClientRect(), x=(e.clientX-r.left)/r.width-.5, y=(e.clientY-r.top)/r.height-.5;
    b.style.transform=`rotateX(${-y*14}deg) rotateY(${x*14}deg) translateZ(6px)`; };
   b.onpointerleave=()=>{ b.style.transform=''; }; } });
 info.palettes.forEach((name,i)=>{ const b=document.createElement('button'); b.type='button'; b.className='pal';
  b.innerHTML=`<i></i><span>${name}</span>`; b.onclick=()=>send({pal:i}); $('pals').appendChild(b); });
 ['0°','90°','180°','270°','Auto'].forEach((t,i)=>{ const b=document.createElement('button'); b.type='button'; b.textContent=t; b.onclick=()=>send({rot:i}); $('rot').appendChild(b); });
 const fxmBox=$('fxm');
 [['Alle einschalten',1],['Alle aus bis auf den aktuellen',0]].forEach(([t,all])=>{ const b=document.createElement('button'); b.type='button'; b.className='li btn'+(all?' tint':''); b.textContent=t;
  b.onclick=()=>send({fxm:all?(2**info.effects.length-1):(2**st.fx)}); fxmBox.appendChild(b); });
 info.effects.forEach((name,i)=>{ const r=document.createElement('div'); r.className='li'; r.innerHTML=`<span>${name}</span><button class="switch" type="button" role="switch" aria-checked="true" aria-label="${name} beim Wischen"></button>`;
  r.querySelector('button').onclick=()=>{ const all=2**info.effects.length-1, cur=st.fxm??all, nxt=cur^(2**i); if(nxt&all) send({fxm:nxt}); }; fxmBox.appendChild(r); });
 [['Aus',0],['5 %',13],['15 %',38],['30 %',77]].forEach(([t,v])=>{ const b=document.createElement('button'); b.type='button'; b.textContent=t; b.onclick=()=>send({nBri:v}); $('nBri').appendChild(b); });
 [['Aus',0],['10 %',26],['30 %',77],['50 %',128]].forEach(([t,v])=>{ const b=document.createElement('button'); b.type='button'; b.textContent=t; b.onclick=()=>send({hpBri:v}); $('hpBri').appendChild(b); });
 $('ma').max=info.maMax;
 $('sub').textContent=`${info.host}.local · ${info.leds} LEDs`;
 $('fwCur').textContent=info.fw||'–';
 renderMeta();
 buildPresets();

 $('licName').textContent=LICENSE.name;
 $('licText').textContent=LICENSE.text;
 $('aboutFoot').textContent='© 2026 Matthias Steis · '+LICENSE.name;
 if(!fwBusy) fwMsg('');
}
function setRange(id,v){ const el=$(id); if(document.activeElement!==el) el.value=v; el.style.setProperty('--p',(el.value-el.min)/(el.max-el.min)*100+'%'); }
const deg = t => (Math.round(t*10)/10||0).toFixed(1).replace('.',',').replace('-','−')+' °C';
function render(){
 const c1=hex2rgb(st.c1), lum=(c1[0]*.3+c1[1]*.59+c1[2]*.11);
 const acc = lum<60 ? '#8fa3ff' : lum>235 ? '#ffcc00' : st.c1; // sehr dunkle/helle LED-Farbe wäre auf dem Hintergrund unsichtbar
 document.documentElement.style.setProperty('--acc',acc);
 document.documentElement.style.setProperty('--on-acc', (lum<60?140:lum)>140 ? '#14100a' : '#ffffff');
 $('power').setAttribute('aria-pressed',st.on);
 setRange('bri',st.bri); $('briO').textContent=Math.round(st.bri/2.55)+' %';
 setRange('spd',st.spd); $('spdO').textContent=st.spd;
 setRange('int',st.int); $('intO').textContent=FX_INT[st.fx]?st.int:'–';
 $('int').disabled=!FX_INT[st.fx]; $('intL').textContent=FX_INT[st.fx]||'Intensität';
 tiles.forEach((t,i)=>t.el.setAttribute('aria-pressed',i===st.fx));
 [...$('pals').children].forEach((b,i)=>{ b.setAttribute('aria-pressed',i===st.pal); b.firstChild.style.background=palCss(i,st); });
 [...$('rot').children].forEach((b,i)=>b.setAttribute('aria-pressed',i===st.rot));
 { const all=2**info.effects.length-1, cur=st.fxm??all; [...$('fxm').querySelectorAll('.switch')].forEach((b,i)=>{ const on=!!(Math.floor(cur/2**i)%2); b.setAttribute('aria-checked',on); b.setAttribute('aria-disabled',on&&cur===2**i); }); }
 $('night').setAttribute('aria-checked',!!st.night);
 [...$('nBri').children].forEach((b,i)=>b.setAttribute('aria-pressed',[0,13,38,77][i]===st.nBri));
 const hm=m=>String(Math.floor(m/60)).padStart(2,'0')+':'+String(m%60).padStart(2,'0');
 if(document.activeElement!==$('nFrom')) $('nFrom').value=hm(st.nFrom??1320);
 if(document.activeElement!==$('nTo')) $('nTo').value=hm(st.nTo??420);
 $('micGroup').hidden=!(st.hpAvail && info.effects[st.fx]==='Musik');
 $('hpGroup').hidden=!st.hpAvail; $('hp').setAttribute('aria-checked',!!st.hp);
 [...$('hpBri').children].forEach((b,i)=>b.setAttribute('aria-pressed',[0,26,77,128][i]===st.hpBri));
 $('hpZeroV').textContent=(st.hpZero??0)+' mV'; $('hpTareDel').hidden=!st.hpZero;
 $('hpHint').textContent=(st.hp?(st.hpOn?'Kopfhörer liegt auf':'abgenommen'):'aus')+` · Sensor ${st.hpMv??0} mV`;
 $('climGroup').hidden=!st.clim;
 if(st.clim){ const off=st.climOff??0; $('climT').textContent=deg(st.temp); $('climH').textContent=Math.round(st.hum)+' %';
  $('climO').textContent=off ? (off>0?'+':'−')+deg(Math.abs(off)/10)+' zum Messwert' : 'aus'; $('climDn').disabled=off<=-100; $('climUp').disabled=off>=100; }
 $('nightHint').textContent=!st.night?'aus':!st.time?'wartet auf die Uhrzeit':st.nActive?`jetzt aktiv · ${st.time} Uhr`:`Uhrzeit am Ständer: ${st.time}`;
 $('b1').value=st.c1; $('b2').value=st.c2; $('h1').textContent='Farbe 1 · '+st.c1.toUpperCase(); $('h2').textContent='Farbe 2 · '+st.c2.toUpperCase();
 placeKnob(editing===1?st.c1:st.c2);
 document.documentElement.style.setProperty('--g1',st.c1); document.documentElement.style.setProperty('--g2',st.c2);
 document.body.classList.toggle('off',!st.on);
 $('sw1').setAttribute('aria-pressed',editing===1); $('sw2').setAttribute('aria-pressed',editing===2);
 $('argb').setAttribute('aria-checked',st.argb); $('sync').setAttribute('aria-checked',st.sync); $('wled').setAttribute('aria-checked',!!st.wled);
 if(document.activeElement!==$('ma')) $('ma').value=st.ma;
 const full=info.leds*60, pct=Math.min(100,Math.round(st.ma/full*100));
 $('maHint').textContent=`Etwa 85 % des Netzteilstroms, z. B. 2400 mA bei 5 V / 3 A. Vollweiß auf ${info.leds} LEDs schafft damit etwa ${pct} % Helligkeit, farbige Effekte meist die volle.`;
 $('mGroup').hidden=!st.matterAvail;
 const m=!!st.matter, mp=!!st.matterPaired, code=st.matterCode||'';
 $('matter').setAttribute('aria-checked',m);
 $('matterHint').textContent = !m ? 'Für Apple Home, Google Home und Alexa' : mp ? 'Gekoppelt' : 'Bereit zum Koppeln';
 $('mCodeRow').hidden = !(m && !mp && code); $('mCode').textContent = code.length===11 ? code.slice(0,4)+'-'+code.slice(4,7)+'-'+code.slice(7) : code;
 $('mUnpair').hidden = !(m && mp);
 $('mFoot').textContent = !m ? 'Beim Einschalten startet der Ständer neu.' : mp ? 'Ein/Aus, Helligkeit und Farbe lassen sich in der Home-App steuern. Eine Farbe aus der Home-App schaltet auf den Effekt Einfarbig.' : 'Home-App: Gerät hinzufügen, dann den QR-Code am Display scannen oder unter „Weitere Optionen“ den Code eingeben. Prototyp mit Test-Zugangsdaten: die Home-App meldet ein nicht zertifiziertes Gerät, das Koppeln funktioniert trotzdem.';
 $('argbHint').textContent = st.argbBlocked ? 'Nach einem Absturz bis zum nächsten Neustart aus' : 'Ohne Signal nach 2 s eigene Effekte';
 const chips=[];
 if (!online) chips.push('<span class="chip err"><i></i>Keine Verbindung zum Ständer</span>');
 if (!st.on) chips.push('<span class="chip"><i></i>Aus</span>');
 else if (st.live) chips.push(`<span class="chip live"><i></i>${st.liveSrc} steuert die LEDs</span>`);
 else chips.push(`<span class="chip"><i style="background:var(--acc)"></i>${info.effects[st.fx]}</span>`);
 chips.push(`<span class="chip"><i style="background:var(--green)"></i>WLAN ${info.ssid}</span>`);
 if (st.clim) chips.push(`<span class="chip">${deg(st.temp)} · ${Math.round(st.hum)} %</span>`);
 if (st.argb && !st.live) chips.push('<span class="chip"><i></i>Aura bereit</span>');
 if (st.argbBlocked) chips.push('<span class="chip warn"><i></i>ARGB-Eingang gesperrt</span>');
 $('status').innerHTML=chips.join('');
}

// ---------- Farbrad ----------
function drawWheel(){
 const cv=$('wheel'), ctx=cv.getContext('2d'), R=cv.width/2, img=ctx.createImageData(cv.width,cv.height);
 for (let y=0;y<cv.height;y++) for (let x=0;x<cv.width;x++){
  const dx=x-R, dy=y-R, d=Math.hypot(dx,dy)/R, o=(y*cv.width+x)*4;
  if (d>1) continue; const c=hsv(Math.atan2(dy,dx)/(2*Math.PI),Math.min(1,d),1);
  img.data[o]=c[0]; img.data[o+1]=c[1]; img.data[o+2]=c[2]; img.data[o+3]=d>.985?255*(1-d)/.015:255;
 }
 ctx.putImageData(img,0,0);
}
function placeKnob(hex){
 const [r,g,b]=hex2rgb(hex).map(v=>v/255), mx=Math.max(r,g,b), mn=Math.min(r,g,b), d=mx-mn;
 let h=0; if(d){ h = mx===r ? ((g-b)/d)%6 : mx===g ? (b-r)/d+2 : (r-g)/d+4; h/=6; }
 const sat = mx ? d/mx : 0, a=h*2*Math.PI, k=$('knob');
 k.style.left=(50+Math.cos(a)*sat*50)+'%'; k.style.top=(50+Math.sin(a)*sat*50)+'%'; k.style.background=hex;
}
function wheelPick(e){
 const r=$('wheel').getBoundingClientRect(), x=(e.clientX-r.left)/r.width*2-1, y=(e.clientY-r.top)/r.height*2-1;
 const c=rgb2hex(hsv(Math.atan2(y,x)/(2*Math.PI),Math.min(1,Math.hypot(x,y)),1));
 send(editing===1?{c1:c}:{c2:c});
}

// ---------- Bedienung ----------
$('power').onclick=()=>send({on:st.on?0:1});
for (const k of ['bri','spd','int']) $(k).oninput=e=>send({[k]:+e.target.value});
$('sw1').onclick=()=>{editing=1;render();}; $('sw2').onclick=()=>{editing=2;render();};
$('b1').oninput=e=>{editing=1; send({c1:e.target.value});}; $('b2').oninput=e=>{editing=2; send({c2:e.target.value});};
$('wheel').onpointerdown=e=>{ $('wheel').setPointerCapture(e.pointerId); wheelPick(e); };
$('wheel').onpointermove=e=>{ if(e.buttons) wheelPick(e); };
$('argb').onclick=()=>send({argb:st.argb?0:1}); $('sync').onclick=()=>send({sync:st.sync?0:1}); $('wled').onclick=()=>send({wled:st.wled?0:1});
$('matter').onclick=()=>{ if(DEMO || confirm(st.matter?'Matter ausschalten? Der Ständer startet dafür neu.':'Matter einschalten? Der Ständer startet dafür neu.')) send({matter:st.matter?0:1}); };
$('mUnpair').onclick=()=>{ if(confirm('Kopplung mit Apple Home & Co. löschen? Der Ständer startet neu und kann dann wieder gekoppelt werden.')) api.matterUnpair().then(t=>alert(t)); };
$('ma').onchange=e=>send({ma:+e.target.value});
$('night').onclick=()=>send({night:st.night?0:1});
$('hp').onclick=()=>send({hp:st.hp?0:1});
$('climDn').onclick=()=>send({climOff:Math.max(-100,(st.climOff??0)-5)}); $('climUp').onclick=()=>send({climOff:Math.min(100,(st.climOff??0)+5)});
$('hpTare').onclick=()=>{ if(DEMO || confirm('Kopfhörer abgenommen? Der jetzige Messwert wird zum Nullpunkt.')) send({hpTare:1}); };
$('hpTareDel').onclick=()=>send({hpTare:0});
const toMin=v=>{ const [h,m]=v.split(':').map(Number); return h*60+m; };
$('nFrom').onchange=e=>{ if(e.target.value) send({nFrom:toMin(e.target.value)}); };
$('nTo').onchange=e=>{ if(e.target.value) send({nTo:toMin(e.target.value)}); };
// ---------- Firmware-Update: .bin aus VS Code (Ordner update) hochladen ----------
let fwFile=null, fwBusy=false;
const fwTag=()=>'_'+((info&&info.board)||'LCD19')+'_';
function fwMsg(t,err){ const f=$('fwFoot'); f.textContent=t||`Die Datei erzeugt VS Code für getaggte Stände mit der Aufgabe „Update-Datei erzeugen“ im Ordner „update“; ihr Name enthält ${fwTag()}. Vor dem Hochladen fragt der Ständer am Display nach. Während des Updates den Strom nicht trennen.`; f.style.color=err?'var(--red)':''; }
function fwProg(p){ $('fwBar').style.width=p+'%'; $('fwBarW').setAttribute('aria-valuenow',p); $('fwPct').textContent=p<100?`Übertrage … ${p} %`:'Prüfe und schreibe …'; }
function fwDone(ok,msg){
 const restart=ok||msg.includes('startet neu');
 if(DEMO || !restart) fwBusy=false;
 if(DEMO && ok) setTimeout(()=>{ $('fwProg').hidden=true; $('fwStart').disabled=!fwFile; $('fwPick').disabled=false; },2500);
 if(restart && !ok){ $('fwPct').textContent='Neustart …'; fwMsg(msg,true); const poll=()=>api.info().then(()=>location.reload(),()=>setTimeout(poll,2000)); return setTimeout(poll,6000); }
 if(!ok){ $('fwProg').hidden=true; $('fwStart').disabled=!fwFile; $('fwPick').disabled=false; return fwMsg(msg,true); }
 $('fwPct').textContent='Neustart … die Seite lädt gleich neu.'; fwMsg(msg);
 if(DEMO) return;
 const poll=()=>api.info().then(()=>location.reload(),()=>setTimeout(poll,2000));
 setTimeout(poll,6000);  // erst warten, bis der Ständer wirklich neu startet
}
$('fwPick').onclick=()=>{ if(!fwBusy) $('fwFile').click(); };
$('fwFile').onchange=e=>{ fwFile=e.target.files[0]||null; $('fwName').textContent=fwFile?fwFile.name:'keine'; $('fwStart').disabled=!fwFile; fwMsg(''); };
$('fwStart').onclick=()=>{
 if(!fwFile||fwBusy) return;
 if(!fwFile.name.includes(fwTag())) return fwMsg(`Diese Datei passt nicht zu diesem Board: Ihr Name muss ${fwTag()} enthalten.`,true);
 const kb=n=>n.toLocaleString('de-DE')+' KB';  // Datei aufgerundet, Platz abgerundet, wie der Ständer
 if(info&&info.fwMax&&fwFile.size>info.fwMax) return fwMsg(`Die Datei ist zu groß: ${kb(Math.ceil(fwFile.size/1024))}, Platz ist nur für ${kb(Math.floor(info.fwMax/1024))}.`,true);
 if(!confirm(`Firmware „${fwFile.name}“ installieren? Der Ständer startet danach neu.`)) return;
 fwBusy=true; $('fwStart').disabled=$('fwPick').disabled=true; $('fwProg').hidden=false; $('fwBar').style.width='0'; fwMsg('');
 $('fwPct').textContent='Bitte am Display „Erlauben“ tippen (altes Board: BOOT-Taste) …';
 if(DEMO){ return setTimeout(()=>{ let p=0; const t=setInterval(()=>{ p=Math.min(100,p+5); fwProg(p); if(p===100){ clearInterval(t); setTimeout(()=>fwDone(true,'Vorschau: Update nur simuliert.'),600); } },120); },1500); }
 // Erst am Ständer bestätigen lassen (Schutz vor fremden Updates im WLAN), dann hochladen
 const t0=Date.now(); let tok=0;
 const ask=()=>fetch('/api/update/answer?t='+tok,{signal:to()}).then(r=>r.json()).then(a=>{
  if(a.answer===1) return fwUpload(tok);
  if(a.answer===-1) return fwDone(false,'Am Display abgelehnt oder nicht rechtzeitig bestätigt.');
  if(Date.now()-t0>70000) return fwDone(false,'Keine Antwort vom Display.');
  setTimeout(ask,1000); }).catch(()=>Date.now()-t0>70000 ? fwDone(false,'Ständer nicht erreichbar.') : setTimeout(ask,1500));
 fetch('/api/update/ask?size='+fwFile.size,{method:'POST',signal:to()})
  .then(r=>r.ok ? r.json().then(j=>{ tok=j.token; setTimeout(ask,1000); }) : r.text().then(t=>fwDone(false,t)))
  .catch(()=>fwDone(false,'Ständer nicht erreichbar.'));
};
function fwUpload(tok){
 fwProg(0);
 const fd=new FormData(); fd.append('firmware',fwFile,fwFile.name);
 const x=new XMLHttpRequest(); x.open('POST','/api/update?t='+tok+'&size='+fwFile.size); if(KEY) x.setRequestHeader('X-Key',KEY);
 x.upload.onprogress=e=>{ if(e.lengthComputable) fwProg(Math.round(e.loaded*100/e.total)); };
 x.onload=()=>fwDone(x.status===200,x.responseText||'Keine Antwort vom Ständer.');
 x.onerror=()=>fwDone(false,'Verbindung unterbrochen. Bitte erneut versuchen.');
 x.send(fd);
}
$('wifiReset').onclick=()=>{ if(confirm('Gespeicherte WLAN-Daten löschen und Einrichtungs-WLAN starten?')) api.wifiReset().then(t=>alert(t)); };
function renderMeta(){
 $('meta').innerHTML=[['Firmware',info.fw||'–'],['Seriennummer',info.sn||'keine'],['Letzter Selbsttest',stLast(info)],['Adresse',info.host+'.local'],['IP-Adresse',info.ip],['WLAN',info.ssid+' · '+info.rssi+' dBm'],['LEDs',info.leds],['Letzter Start',info.reset],['WLAN-Abbrüche',info.drops+(info.drops?' ('+info.dropReason+')':'')]]
  .map(([k,v])=>`<div class="li"><span>${k}</span><span class="val">${esc(v)}</span></div>`).join('');
}
// ---------- Selbsttest (Fertigung) ----------
function stLast(i){ if(!(i.stLast>=0)) return 'noch keiner';
 return (i.stLast?'bestanden':'nicht bestanden')+(i.stTime?' · '+new Date(i.stTime*1000).toLocaleDateString('de-DE'):''); }
const ST_STEP={leds:'LEDs ansehen …',touch:'Bitte Display antippen …',button:'Bitte BOOT-Taste drücken …',hpmic:'Drucksensor drücken und sprechen oder klatschen (10 s) …',sensor:'Lagesensor …'};
const ST_WORD={ok:'OK',fehlt:'keine Reaktion',fehler:'Fehler','-':'–'};
function stShow(r){
 $('stRow').hidden=false;
 if(r.running&&r.step!=='result'){ $('stRes').textContent=ST_STEP[r.step]||'läuft …'; return; }
 const parts=[['Touch',r.touch],['Taste',r.button],['Druck',r.hp],['Mikro',r.mic],['Lage',r.sensor]].filter(p=>p[1]!=='-').map(([k,v])=>k+' '+(ST_WORD[v]||v));
 $('stRes').textContent=(r.passed?'Bestanden':'Nicht bestanden')+' · '+parts.join(' · ');
 $('stRes').style.color=r.passed?'var(--green)':'var(--red)';
}
function stPoll(){ fetch('/api/selftest').then(r=>r.json()).then(r=>{ stShow(r); if(r.running&&r.step!=='result') setTimeout(stPoll,1000); else { $('stStart').disabled=false; api.info().then(i=>{ info=i; renderMeta(); }).catch(()=>{}); } },()=>setTimeout(stPoll,2000)); }
$('stStart').onclick=()=>{ if(DEMO) return stShow({running:false,passed:true,touch:'ok',button:'ok',hp:'ok',mic:'ok',sensor:'ok'});
 $('stStart').disabled=true; $('stRes').style.color=''; $('stRow').hidden=false; $('stRes').textContent='startet …';
 fetch('/api/selftest',{method:'POST'}).then(r=>{ if(r.ok||r.status===409) stPoll(); else $('stStart').disabled=false; },()=>{ $('stStart').disabled=false; }); };
// ---------- Zugang: Anmelden, Passwort ändern, Abmelden, Werkseinstellungen ----------
function saveKey(k){ KEY=k; try{ k?localStorage.setItem('ledKey',k):localStorage.removeItem('ledKey'); }catch(e){} }
$('loginF').onsubmit=e=>{ e.preventDefault(); const k=$('pwIn').value.trim(); if(!k) return;
 _fetch('/api/login',{method:'POST',headers:{'X-Key':k}}).then(r=>r.ok ? (saveKey(k), $('login').hidden=true) : r.text().then(t=>{ $('loginMsg').textContent=t; }))
  .catch(()=>{ $('loginMsg').textContent='Ständer nicht erreichbar.'; }); };
$('pwChange').onclick=()=>{ if(DEMO) return alert('In der Vorschau passiert hier nichts.');
 const n=prompt('Neues Gerätepasswort (8 bis 32 Zeichen, ohne Leerzeichen und Umlaute):'); if(n===null) return;
 if(n.length<8||n.length>32||/[^\x21-\x7e]/.test(n)) return alert('Das Passwort braucht 8 bis 32 Zeichen ohne Leerzeichen und Umlaute.');
 if(prompt('Zur Sicherheit noch einmal eingeben:')!==n) return alert('Die beiden Eingaben stimmen nicht überein.');
 fetch('/api/password',{method:'POST',body:new URLSearchParams({new:n})}).then(r=>r.text().then(t=>{ if(r.ok) saveKey(n); if(r.status!==401) alert(t); })); };
$('loginLater').onclick=()=>{ $('login').hidden=true; };
$('logout').onclick=()=>{ saveKey(''); needLogin(); };
$('factory').onclick=()=>{ if(DEMO) return alert('In der Vorschau passiert hier nichts.');
 if(!confirm('Alles löschen (WLAN, Einstellungen, Presets, Passwort, Matter-Kopplung) und neu starten? Danach den Ständer über das Einrichtungs-WLAN neu einrichten.')) return;
 fetch('/api/factory-reset',{method:'POST'}).then(r=>r.text().then(t=>{ if(r.ok){ saveKey(''); alert(t); } })); };

// ---------- Animation ----------
let mainSim, last=performance.now(), acc=0, liveCols=null, liveAt=0;
// Spektrum nur abfragen, wenn es zu sehen ist (Seite Licht, Effekt Musik)
function pollMic(){ const vis=ready && view==='licht' && !$('micGroup').hidden && !document.hidden;
 if(!vis) return setTimeout(pollMic,500);
 api.mic().then(m=>{ [...$('spec').children].forEach((el,i)=>el.style.height=Math.max(3,(m.b[i]||0)/2.55)+'%');
  $('micHint').textContent=m.ok?`Pegel ${Math.round((m.lvl||0)/2.55)} %`:(st.on?'Mikrofon liefert keine Daten':'LEDs sind aus, Mikrofon ruht'); })
 .catch(()=>{}).finally(()=>setTimeout(pollMic,120)); }
for(let i=0;i<8;i++) $('spec').appendChild(document.createElement('i'));
// ---------- Verlauf Raumklima ----------
let climH=1, climData=null, climAt=0, climSel=null, climBusy=0;
// Liefert die geladenen Daten (mit Bereich und Ladezeit) oder null; gezeichnet wird nur der noch gewählte Bereich
function climLoad(){ const range=climH; climAt=Date.now(); climBusy++; return api.climate(range).then(r=>{ const d={...r,range,now:Date.now()}; if(range===climH){ climData=d; climDraw(); } return d; }).catch(()=>null).finally(()=>climBusy--); }
function climDraw(){ const d=climData; if(!d) return;
 document.querySelectorAll('.cv').forEach(f=>f.classList.toggle('old',d.range!==climH));
 const span=d.max*d.step*1000, hm=t=>new Date(t).toLocaleTimeString('de-DE',{hour:'2-digit',minute:'2-digit'});
 // Zeitpunkt = Mitte des Abschnitts; ganz rechts der aktuelle Messwert
 const row=(a,live)=>a.map((v,i)=>({t:d.now-(d.age+(a.length-1-i+.5)*d.step)*1000, v:v===null?null:v/10})).concat({t:d.now,v:live}).filter(p=>p.t>=d.now-span);
 [['climCT',row(d.t,st.temp),2,'var(--temp)',deg,'Temperatur'],['climCH',row(d.h,st.hum),10,'var(--tint)',v=>Math.round(v)+' %','Luftfeuchte']].forEach(([id,pts,minSpan,color,fmt,name])=>{
  const svg=$(id), W=svg.clientWidth; if(!W) return;
  const H=112, L=2, R=W-52, T=8, B=H-20, vs=pts.filter(p=>p.v!==null).map(p=>p.v), min=Math.min(...vs), max=Math.max(...vs);
  let lo=min, hi=max; if(hi-lo<minSpan){ const m=(lo+hi)/2; lo=m-minSpan/2; hi=m+minSpan/2; }
  const X=t=>L+(t-(d.now-span))/span*(R-L), Y=v=>B-(v-lo)/(hi-lo)*(B-T);
  let path='', pen=false; pts.forEach(p=>{ if(p.v===null){ pen=false; return; } path+=(pen?'L':'M')+X(p.t).toFixed(1)+' '+Y(p.v).toFixed(1); pen=true; });
  svg.setAttribute('viewBox',`0 0 ${W} ${H}`);
  svg.innerHTML=[lo,(lo+hi)/2,hi].map(v=>`<line class="g" x1="${L}" x2="${R}" y1="${Y(v)}" y2="${Y(v)}"/><text x="${W}" y="${Y(v)+4}" text-anchor="end">${fmt(v)}</text>`).join('')
   +`<text x="${L}" y="${H-4}">${hm(d.now-span)}</text><text x="${(L+R)/2}" y="${H-4}" text-anchor="middle">${hm(d.now-span/2)}</text><text x="${R}" y="${H-4}" text-anchor="end">jetzt</text>`
   +`<path d="${path}" style="stroke:${color}"/><line class="x" y1="${T}" y2="${B}"/><circle r="5" style="fill:${color}"/>`;
  const note=svg.parentNode.querySelector('figcaption span+span'), range=`${fmt(min)} bis ${fmt(max)}`;
  svg.setAttribute('aria-label',`${name}, letzte ${d.range===24?'24 Stunden':'Stunde'}: ${range}, jetzt ${fmt(pts[pts.length-1].v)}. Pfeiltasten zeigen einzelne Werte.`);
  svg._show=t=>{ const ln=svg.querySelector('.x'), c=svg.querySelector('circle'); let p=null;
   if(t!==null) p=pts.reduce((a,b)=>Math.abs(b.t-t)<Math.abs(a.t-t)?b:a);
   ln.style.visibility=p?'visible':''; c.style.visibility=p&&p.v!==null?'visible':'';
   if(p){ ln.setAttribute('x1',X(p.t)); ln.setAttribute('x2',X(p.t)); if(p.v!==null){ c.setAttribute('cx',X(p.t)); c.setAttribute('cy',Y(p.v)); } }
   note.textContent=p?`${hm(p.t)} Uhr · ${p.v===null?'kein Wert':fmt(p.v)}`:range; };
  svg.onpointermove=svg.onpointerdown=e=>climShow(d.now-span+(e.clientX-svg.getBoundingClientRect().left-L)/(R-L)*span);
  svg.onpointerleave=e=>{ if(e.pointerType==='mouse') climShow(null); }; // am Handy bleibt der Wert nach dem Loslassen stehen
  svg.onblur=()=>climShow(null);
  svg.onkeydown=e=>{ const k={ArrowLeft:-1,ArrowRight:1}[e.key]; if(!k) return; e.preventDefault(); climShow((climSel??d.now)+k*d.step*1000); };
 }); climShow(climSel); }
// Beide Kurven zeigen denselben Zeitpunkt
function climShow(t){ const d=climData; climSel=t===null?null:Math.min(d.now,Math.max(d.now-d.max*d.step*1000,t)); ['climCT','climCH'].forEach(id=>$(id)._show?.(climSel)); }
function climRange(h){ climH=h; climSel=null; [...$('climR').children].forEach((b,i)=>b.setAttribute('aria-pressed',[1,24][i]===h)); climDraw(); climLoad(); }
addEventListener('pointerdown',e=>{ if(climSel!==null && !e.target.closest?.('.cv')) climShow(null); });
['1 h','24 h'].forEach((t,i)=>{ const b=document.createElement('button'); b.type='button'; b.textContent=t; b.setAttribute('aria-pressed',!i); b.onclick=()=>climRange([1,24][i]); $('climR').appendChild(b); });
addEventListener('resize',climDraw);
// CSV für deutsches Excel: Semikolon, Dezimalkomma, UTF-8 mit BOM. Uhrzeit = Mitte des Abschnitts nach der Uhr dieses Geräts.
$('climCsv').onclick=()=>climLoad().then(d=>{ if(!d) return alert('Der Ständer antwortet nicht. Bitte noch einmal versuchen.'); if(!d.t.length) return alert('Noch keine Werte gespeichert. Der erste kommt nach '+d.step/60+(d.step>60?' Minuten.':' Minute.'));
 const z=n=>String(n).padStart(2,'0'), num=v=>v===null?'':(v/10).toFixed(1).replace('.',',');
 const rows=d.t.map((t,i)=>{ const x=new Date(d.now-(d.age+(d.t.length-1-i+.5)*d.step)*1000); return `${z(x.getDate())}.${z(x.getMonth()+1)}.${x.getFullYear()} ${z(x.getHours())}:${z(x.getMinutes())};${num(t)};${num(d.h[i])}`; });
 const n=new Date(d.now), a=document.createElement('a'); a.href=URL.createObjectURL(new Blob(['\ufeffZeit;Temperatur (°C);Luftfeuchte (%)\r\n'+rows.join('\r\n')+'\r\n'],{type:'text/csv;charset=utf-8'}));
 a.download=`klima_${n.getFullYear()}-${z(n.getMonth()+1)}-${z(n.getDate())}_${d.range}h.csv`; a.click(); setTimeout(()=>URL.revokeObjectURL(a.href),10000); });
let climOffOld=null;
setInterval(()=>{ if(!ready || !st.clim || view!=='einst' || document.hidden || fwBusy || Object.keys(pending).length) return;
 if(climOffOld!==null && climOffOld!==st.climOff) climAt=Date.now()-29000; // Abgleich geändert: nach 1 s neu laden
 climOffOld=st.climOff;
 if(climData && !$('climCT').firstChild) climDraw();
 if(!climBusy && Date.now()-climAt>(climData?.range===climH?30000:5000)) climLoad(); },500);

let liveKey='', liveWait=180;  // ruhiges Licht: seltener abfragen (bis 0,6 s), das entlastet das WLAN am Ständer
function pollLive(){ if(!api.live || document.hidden || fwBusy) return setTimeout(pollLive,1000);
 let wait=180; api.live().then(c=>{ if(c.length){ const k=c.join('|'); if(k===liveKey) wait=Math.min(600,liveWait+200); liveKey=k; liveCols=c; liveAt=performance.now(); } }).catch(()=>{}).finally(()=>{ liveWait=wait; setTimeout(pollLive,wait); }); }
function loop(now){
 const dt=Math.min(.1,(now-last)/1000); last=now; acc+=dt;
 const step = reduce ? .5 : 1/30;
 if (acc>=step){
  const cols = !st.on ? Array.from({length:info.leds},()=>[0,0,0]) : (liveCols && performance.now()-liveAt<1500) ? liveCols : mainSim(st.fx, st, acc);
  drawStrip($('strip'), cols, st.on?st.bri:0);
  if (view==='licht') tiles.forEach((t,i)=>drawLeds(t.cv, t.sim(i, {...st, spd:Math.max(st.spd,60)}, acc), 235, true));
  acc=0;
 }
 requestAnimationFrame(loop);
}
// ---------- Bereiche ----------
const VIEWS=['licht','farben','einst','info'];
let view='licht';
function show(v, anim){
 if(!VIEWS.includes(v)) v='licht';
 view=v;
 for(const k of VIEWS){ const on=k===v, el=$('v-'+k), t=$('t-'+k);
  el.hidden=!on; t.setAttribute('aria-selected',on); t.tabIndex=on?0:-1;
  if(on && anim && !reduce){ el.classList.remove('in'); void el.offsetWidth; el.classList.add('in'); } }
 try{ localStorage.setItem('ledView',v); }catch(e){}
}
document.querySelectorAll('.tabbar button').forEach((b,i,all)=>{
 b.onclick=()=>{ if(b.dataset.v===view) return scrollTo({top:0,behavior:reduce?'auto':'smooth'});
  history.replaceState(null,'','#'+b.dataset.v); show(b.dataset.v,true); scrollTo(0,0); };
 b.onkeydown=e=>{ const d=e.key==='ArrowRight'?1:e.key==='ArrowLeft'?-1:0; if(!d) return;
  const n=all[(i+d+all.length)%all.length]; n.focus(); n.click(); };
});
addEventListener('hashchange',()=>show(location.hash.slice(1),true));
{ let v=location.hash.slice(1); if(!VIEWS.includes(v)){ try{ v=localStorage.getItem('ledView')||''; }catch(e){ v=''; } } show(v,false); }
$('demo').hidden=!DEMO;
// Start: ohne Antwort vom Ständer nicht ewig „verbinde …“ zeigen, sondern melden und neu versuchen
function start(){
 Promise.all([api.info(),api.state(),api.presets().catch(()=>null)]).then(([i,s,p])=>{ info=i; st=s; if(Array.isArray(p)&&p.length) presets=p; mainSim=makeSim(info.leds); build(); drawWheel(); ready=true; render(); requestAnimationFrame(loop); if(api.live) pollLive(); pollMic(); },
  ()=>{ $('sub').textContent='Keine Verbindung · neuer Versuch …'; setTimeout(start,3000); });
}
start();
// Gleich beim Öffnen prüfen, ob das gemerkte Passwort passt (sonst Anmelde-Blatt)
if(!DEMO){ if(!KEY) needLogin(); else fetch('/api/login',{method:'POST'}).catch(()=>{}); }
let polling=false;
if (!DEMO) setInterval(()=>{ if(!ready || polling || fwBusy || Object.keys(pending).length) return; polling=true;
 api.state().then(s=>{ setOnline(true); st=s; render(); }).catch(()=>setOnline(false)).finally(()=>polling=false); },3000);
</script></body></html>
)HTML";
