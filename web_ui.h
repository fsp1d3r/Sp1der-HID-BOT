#ifndef WEB_UI_H
#define WEB_UI_H

// Self-contained offline control page — HID attacks + OLED animations only.
// Black / phosphor-green CRT terminal look, no CDN, no external assets.

const char WEB_UI[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>fsp1d3r HID — control · fsp1d3r</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
:root{
 --bg:#000400;--p0:#001a08;--p1:#021108;--p2:#041a0c;
 --line:#124d27;--line2:#0b3119;
 --green:#39ff14;--dim:#4fbf6b;--txt:#a8ffbd;--mut:#4d8a5e;
 --amber:#ffc43d;--red:#ff3b5c;--cyan:#22ffd5;
}
html,body{height:100%}
body{
 background:var(--bg);color:var(--txt);
 font-family:"SFMono-Regular",Consolas,"Liberation Mono",Menlo,monospace;
 font-size:12px;line-height:1.55;overflow-x:hidden;
 text-shadow:0 0 6px rgba(57,255,20,.18);
}
#matrix{position:fixed;inset:0;z-index:0;opacity:.13;pointer-events:none}
.scan{position:fixed;inset:0;z-index:90;pointer-events:none;opacity:.45;
 background:repeating-linear-gradient(to bottom,rgba(0,0,0,0) 0,rgba(0,0,0,0) 2px,rgba(0,0,0,.30) 3px,rgba(0,0,0,.30) 4px)}
.vig{position:fixed;inset:0;z-index:89;pointer-events:none;
 background:radial-gradient(ellipse at center,transparent 45%,rgba(0,0,0,.75) 100%)}
@keyframes flick{0%,97%{opacity:1}98%{opacity:.82}99%{opacity:1}100%{opacity:.93}}
.app{position:relative;z-index:2;min-height:100vh;animation:flick 9s infinite}

/* ---- sidebar ------------------------------------------------------------ */
.side{position:fixed;inset:0 auto 0 0;width:236px;z-index:40;display:flex;flex-direction:column;
 background:linear-gradient(180deg,#011006,#000300 70%);border-right:1px solid var(--line);
 box-shadow:8px 0 30px rgba(0,255,80,.04);overflow-y:auto}
.logo{padding:16px 14px 12px;border-bottom:1px solid var(--line2)}
.logo pre{font-size:9px;line-height:1.15;color:var(--green);text-shadow:0 0 10px rgba(57,255,20,.55);white-space:pre}
.logo b{display:block;margin-top:8px;font-size:11px;letter-spacing:3px;color:var(--green);
 animation:glitch 4s infinite}
@keyframes glitch{0%,92%,100%{text-shadow:0 0 8px rgba(57,255,20,.6)}
 93%{text-shadow:-2px 0 var(--red),2px 0 var(--cyan)}
 95%{text-shadow:2px 0 var(--red),-2px 0 var(--cyan)}}
.boot{font-size:9px;color:var(--mut);padding:9px 15px;border-bottom:1px solid var(--line2);letter-spacing:.5px}
.boot span{color:var(--green)}
.nav{flex:1;padding:10px 8px}
.ng{font-size:9px;letter-spacing:2px;color:#2f6e43;margin:14px 8px 5px;text-transform:uppercase}
.ni{width:100%;display:flex;align-items:center;gap:8px;text-align:left;background:transparent;
 border:1px solid transparent;border-radius:3px;color:var(--dim);font:inherit;font-size:11px;
 padding:8px 9px;cursor:pointer;letter-spacing:.6px;transition:.15s}
.ni:before{content:">";color:#2f6e43;font-weight:bold}
.ni:hover{background:#04180b;color:var(--txt);border-color:var(--line2)}
.ni.active{background:linear-gradient(90deg,rgba(57,255,20,.14),rgba(57,255,20,.02));
 border-color:var(--line);color:var(--green);text-shadow:0 0 8px rgba(57,255,20,.5)}
.ni.active:before{color:var(--green)}
.sfoot{padding:12px 14px;border-top:1px solid var(--line2);font-size:9px;color:#31633f;line-height:1.7}
.sfoot b{color:var(--amber)}
.wm{position:fixed;right:16px;bottom:172px;z-index:88;pointer-events:none;
 font-size:30px;font-weight:bold;letter-spacing:8px;color:rgba(57,255,20,.075);
 text-transform:lowercase;user-select:none}
.ig{position:fixed;right:18px;bottom:150px;z-index:89;font-size:9px;letter-spacing:1px;
 color:#4fbf6b;text-decoration:none;border-bottom:1px dotted #1d7a38;padding-bottom:1px}
.ig:hover{color:var(--green);border-color:var(--green)}
.sfoot a{color:var(--dim);text-decoration:none;border-bottom:1px dotted #1d7a38}
.sfoot a:hover{color:var(--green)}
.bar{height:8px;background:#010b04;border:1px solid var(--line2);border-radius:3px;
 overflow:hidden;margin-top:8px}
.bar i{display:block;height:100%;width:0;background:linear-gradient(90deg,#0d7a35,var(--green));
 box-shadow:0 0 12px rgba(57,255,20,.5);transition:width .25s}

/* ---- main --------------------------------------------------------------- */
.main{margin-left:236px;min-height:100vh;padding-bottom:210px}
.top{position:sticky;top:0;z-index:30;display:flex;align-items:center;gap:10px;padding:11px 18px;
 background:rgba(0,7,2,.92);border-bottom:1px solid var(--line);backdrop-filter:blur(6px)}
.mbtn{display:none;background:#041a0b;border:1px solid var(--line);color:var(--green);
 border-radius:3px;padding:6px 10px;font:inherit;cursor:pointer}
.crumb{font-size:10px;color:var(--mut);letter-spacing:1px}
.crumb b{color:var(--green)}
.crumb .cur:after{content:"_";animation:blink 1s steps(1) infinite}
@keyframes blink{50%{opacity:0}}
.tr{margin-left:auto;display:flex;align-items:center;gap:8px}
.chip{display:flex;align-items:center;gap:6px;border:1px solid var(--line2);border-radius:3px;
 padding:5px 9px;font-size:9px;color:var(--mut);letter-spacing:.6px;white-space:nowrap}
.chip b{color:var(--dim)}
.dot{width:7px;height:7px;border-radius:50%;background:var(--red);box-shadow:0 0 8px var(--red)}
.dot.on{background:var(--green);box-shadow:0 0 10px var(--green)}
.stop{background:#1a0308;border:1px solid #8d1b31;color:#ff5c78;border-radius:3px;
 padding:6px 12px;font:inherit;font-size:10px;font-weight:bold;letter-spacing:1.5px;cursor:pointer}
.stop:hover{background:#3a0612;box-shadow:0 0 14px rgba(255,59,92,.3)}
.content{max-width:1180px;margin:0 auto;padding:20px}
.view{display:none;animation:enter .18s ease}
.view.active{display:block}
@keyframes enter{from{opacity:0;transform:translateY(5px)}to{opacity:1;transform:none}}
.ph{margin-bottom:16px}
.ph .tag{font-size:9px;letter-spacing:2.5px;color:var(--green);border:1px solid var(--line);
 padding:2px 8px;border-radius:2px;background:#04180b}
.ph h2{font-size:18px;letter-spacing:1px;color:#d6ffdf;margin:8px 0 3px;text-transform:uppercase}
.ph p{color:var(--mut);font-size:10px}

/* ---- panels ------------------------------------------------------------- */
.panel{background:linear-gradient(160deg,rgba(3,20,9,.92),rgba(0,7,2,.94));
 border:1px solid var(--line);border-radius:3px;margin-bottom:14px;overflow:hidden;
 box-shadow:0 10px 35px rgba(0,0,0,.5),inset 0 0 30px rgba(0,255,80,.015)}
.panel h3{font-size:10px;letter-spacing:2px;text-transform:uppercase;color:var(--green);
 background:#04180b;border-bottom:1px solid var(--line2);padding:9px 13px;
 display:flex;align-items:center;gap:8px}
.panel h3:before{content:"#";color:#2f8a49}
.panel h3:after{content:"";margin-left:auto;width:7px;height:7px;background:var(--green);
 opacity:.6;animation:blink 1.6s steps(1) infinite}
.pb{padding:14px}
.g4{display:grid;grid-template-columns:repeat(4,1fr);gap:10px}
.g3{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}
.g2{display:grid;grid-template-columns:repeat(2,1fr);gap:12px}
.stat{background:#010b04;border:1px solid var(--line2);border-radius:3px;padding:11px 12px}
.stat .k{font-size:9px;letter-spacing:1.4px;color:var(--mut);text-transform:uppercase}
.stat .v{font-size:19px;font-weight:bold;color:var(--green);margin-top:5px;word-break:break-all;
 text-shadow:0 0 10px rgba(57,255,20,.35)}
.stat .v.sm{font-size:13px}
.stat .v.amber{color:var(--amber)}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-top:11px}
.btn{background:#04180b;border:1px solid #1d7a38;color:#9dffb5;border-radius:3px;
 padding:9px 14px;font:inherit;font-size:10px;font-weight:bold;letter-spacing:1.2px;
 cursor:pointer;transition:.15s;text-transform:uppercase}
.btn:hover{background:#0a3417;color:#d9ffe3;box-shadow:0 0 16px rgba(57,255,20,.18)}
.btn:active{transform:translateY(1px)}
.btn.run{border-color:var(--green);background:#062a10;color:var(--green)}
.btn.run:hover{box-shadow:0 0 20px rgba(57,255,20,.35)}
.btn.warn{border-color:#8d6a13;color:var(--amber);background:#1a1302}
.btn.warn:hover{background:#2b2004;box-shadow:0 0 16px rgba(255,196,61,.2)}
.btn.danger{border-color:#8d1b31;color:#ff718b;background:#1a0308}
.btn.danger:hover{background:#360814;box-shadow:0 0 16px rgba(255,59,92,.25)}
.btn.vio{border-color:#17a68c;color:var(--cyan);background:#021b18}
.btn.on{background:#0d3a1c;border-color:var(--green);color:var(--green)}
textarea,input,select{width:100%;background:#000600;border:1px solid var(--line2);border-radius:3px;
 color:var(--txt);font:inherit;font-size:12px;padding:10px;outline:none;caret-color:var(--green)}
textarea:focus,input:focus,select:focus{border-color:var(--green);box-shadow:0 0 0 2px rgba(57,255,20,.1)}
textarea{min-height:240px;resize:vertical;color:#7dff9a;line-height:1.6}
select{cursor:pointer}
.hint{font-size:10px;color:var(--mut);line-height:1.7;margin-top:10px}
.hint b,.hint .w{color:var(--amber)}
.code{font-size:10px;color:#64c97d;background:#000600;border:1px solid var(--line2);
 border-radius:3px;padding:12px;white-space:pre-wrap;line-height:1.8;margin-top:10px}
.kv{display:flex;justify-content:space-between;border-bottom:1px dotted var(--line2);
 padding:5px 0;font-size:10px}
.kv b{color:var(--green)}

/* ---- live keyboard ------------------------------------------------------ */
.livebar{display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin-bottom:11px}
.live{display:flex;align-items:center;gap:7px;border:1px solid var(--line);border-radius:3px;
 padding:7px 11px;font:inherit;font-size:9px;font-weight:bold;letter-spacing:1.4px;
 cursor:pointer;background:#04180b;color:var(--mut)}
.live.on{border-color:var(--green);color:var(--green);box-shadow:0 0 14px rgba(57,255,20,.2)}
.keysent{font-size:9px;color:var(--mut);margin-left:auto;letter-spacing:.6px}
.vkbd{background:#010a04;border:1px solid var(--line2);border-radius:3px;padding:10px;overflow-x:auto}
.vkrow{display:flex;gap:5px;justify-content:center;margin-bottom:5px;min-width:max-content}
.vk{min-width:38px;height:38px;padding:0 8px;background:#06190c;border:1px solid #1d6634;
 border-radius:3px;color:#9dffb5;font:inherit;font-size:11px;font-weight:bold;cursor:pointer;
 transition:.1s;user-select:none}
.vk:hover{background:#0d3d1c;border-color:var(--green);box-shadow:0 0 12px rgba(57,255,20,.2)}
.vk:active{transform:scale(.93);background:var(--green);color:#000}
.vk.wide{min-width:64px}
.vk.space{min-width:220px}
.vk.mod{min-width:56px;background:#0a2412}
.vk.mod.on{background:var(--green);color:#000;border-color:var(--green)}

/* ---- launch / combos / anim --------------------------------------------- */
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(185px,1fr));gap:9px}
.card{text-align:left;background:#010c05;border:1px solid var(--line2);border-radius:3px;
 padding:12px;cursor:pointer;color:var(--txt);font:inherit;transition:.15s}
.card:hover{border-color:var(--green);background:#062313;box-shadow:0 0 18px rgba(57,255,20,.1)}
.card b{display:block;color:var(--green);font-size:11px;margin-bottom:3px;letter-spacing:.7px}
.card span{font-size:9px;color:var(--mut)}
.keysgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(100px,1fr));gap:7px}
.keysgrid .btn{padding:10px 4px;font-size:9px}
.pad{display:grid;grid-template-columns:repeat(3,58px);gap:7px;justify-content:center}
.pad .btn{padding:13px 0;background:#06190c}
.plats{display:flex;gap:7px;flex-wrap:wrap}
.animgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(130px,1fr));gap:7px}
.anim{background:#010c05;border:1px solid var(--line2);border-radius:3px;color:var(--dim);
 padding:9px;font:inherit;font-size:10px;cursor:pointer;letter-spacing:.5px;text-align:left}
.anim:hover{border-color:var(--green);color:var(--txt)}
.anim.on{background:#0a3116;border-color:var(--green);color:var(--green)}
.anim:before{content:"[";color:#2f8a49}.anim:after{content:"]";color:#2f8a49}
/* ---- pixel draw ---------------------------------------------------------- */
.drawpad{display:inline-block;background:#010a04;border:1px solid var(--line2);
 border-radius:3px;padding:8px;line-height:0;max-width:100%}
.drawpad canvas{display:block;width:512px;max-width:100%;height:auto;
 image-rendering:pixelated;touch-action:none;cursor:crosshair;background:#000;
 border:1px solid var(--line);box-shadow:0 0 22px rgba(57,255,20,.12)}

/* ---- console ------------------------------------------------------------ */
.dock{position:fixed;right:18px;bottom:14px;width:min(760px,calc(100% - 272px));z-index:45;
 background:rgba(0,10,3,.96);border:1px solid var(--line);border-radius:3px;overflow:hidden;
 box-shadow:0 16px 45px rgba(0,0,0,.7)}
.dock h4{font-size:9px;letter-spacing:2px;text-transform:uppercase;color:var(--mut);
 padding:9px 13px;cursor:pointer;user-select:none;background:#04180b;border-bottom:1px solid var(--line2)}
.dock h4 span{float:right;color:var(--green);letter-spacing:0}
.dock.collapsed .log{display:none}
.dock.collapsed h4{border-bottom:none}
.log{height:144px;overflow-y:auto;padding:8px 13px;font-size:10px;line-height:1.7;color:#5fae72}
.log .t{color:#2f8a49}.log .ok{color:var(--green)}.log .er{color:var(--red)}
.log .w{color:var(--amber)}
@media(max-width:900px){
 .side{transform:translateX(-100%);transition:.2s}
 .side.open{transform:none;box-shadow:20px 0 60px #000}
 .main{margin-left:0}.mbtn{display:block}
 .dock{width:calc(100% - 24px);right:12px}
 .g4,.g3{grid-template-columns:repeat(2,1fr)}
}
@media(max-width:520px){
 .g4,.g3,.g2{grid-template-columns:1fr}
 .chip.hide{display:none}
}
</style>
</head>
<body>
<canvas id="matrix"></canvas>
<div class="vig"></div><div class="scan"></div>
<div class="wm">fsp1d3r</div>
<a class="ig" href="https://www.instagram.com/fsp1d3r/" target="_blank" rel="noopener">instagram.com/fsp1d3r</a>

<div class="app">
<aside class="side" id="side">
  <div class="logo">
<pre>+--------------------------------+
|  F S P 1 D 3 R   H I D         |
+--------------------------------+</pre>
    <b>fsp1d3r HID</b>
  </div>
  <div class="boot">&gt; sys.init <span>[OK]</span> &gt; hid.attach <span>[OK]</span></div>
  <nav class="nav">
    <div class="ng">System</div>
    <button class="ni active" data-view="dash" onclick="nav('dash')">dashboard</button>

    <div class="ng">HID attack vectors</div>
    <button class="ni" data-view="payload" onclick="nav('payload')">payload_engine</button>
    <button class="ni" data-view="quick" onclick="nav('quick')">live_keyboard</button>
    <button class="ni" data-view="unicode" onclick="nav('unicode')">unicode_emoji</button>
    <button class="ni" data-view="keys" onclick="nav('keys')">key_combos</button>
    <button class="ni" data-view="mouse" onclick="nav('mouse')">mouse_control</button>

    <div class="ng">Display</div>
    <button class="ni" data-view="anim" onclick="nav('anim')">oled_animations</button>
    <button class="ni" data-view="msg" onclick="nav('msg')">oled_message</button>
    <button class="ni" data-view="draw" onclick="nav('draw')">oled_draw</button>
  </nav>
  <div class="sfoot"><b>// AUTHORIZED USE ONLY</b><br>own hardware or written permission.<br>offline AP · no external libs<br><b>fsp1d3r</b> watermark build<br><a href="https://www.instagram.com/fsp1d3r/" target="_blank" rel="noopener">ig: fsp1d3r</a></div>
</aside>

<main class="main">
  <header class="top">
    <button class="mbtn" onclick="toggleSide()">&#9776;</button>
    <div class="crumb" id="crumb">&gt; SYSTEM / <b class="cur">DASHBOARD</b></div>
    <div class="tr">
      <a class="chip hide" href="https://www.instagram.com/fsp1d3r/" target="_blank" rel="noopener">IG <b>fsp1d3r</b></a>
      <span class="chip hide">fsp1d3r</span>
      <span class="chip hide">IP <b id="ipTop">--</b></span>
      <span class="chip"><i class="dot" id="dot"></i><span id="ct">link...</span></span>
      <button class="chip" onclick="toggleFX()" id="fxBtn">FX:ON</button>
      <button class="stop" onclick="stop()">STOP</button>
    </div>
  </header>

  <div class="content">

  <!-- ================= DASHBOARD ================= -->
  <section class="view active" id="view-dash">
    <div class="ph"><span class="tag">root@dashboard</span><h2>System Status</h2>
      <p>live telemetry / hid engine / oled</p></div>
    <div class="g4">
      <div class="stat"><div class="k">AP SSID</div><div class="v sm" id="ssid">--</div></div>
      <div class="stat"><div class="k">AP IP</div><div class="v sm" id="ip">--</div></div>
      <div class="stat"><div class="k">Clients</div><div class="v" id="cl">0</div></div>
      <div class="stat"><div class="k">Uptime</div><div class="v sm" id="up">00:00:00</div></div>
    </div>
    <div class="g4" style="margin-top:10px">
      <div class="stat"><div class="k">Queue</div><div class="v" id="q">0</div></div>
      <div class="stat"><div class="k">Payloads</div><div class="v" id="pl">0</div></div>
      <div class="stat"><div class="k">Keys / Chars</div><div class="v sm" id="kc">0 / 0</div></div>
      <div class="stat"><div class="k">Unicode Skipped</div><div class="v sm" id="us">0</div></div>
    </div>
    <div class="panel" style="margin-top:14px">
      <h3>engine_state</h3>
      <div class="pb">
        <div class="kv"><span>payload engine</span><b id="runState">IDLE</b></div>
        <div class="kv"><span>oled mode</span><b id="mode">anim</b></div>
        <div class="kv"><span>current animation</span><b id="animName">--</b></div>
         <div class="kv"><span>free heap</span><b id="heap">--</b></div>
         <div class="kv"><span>current line</span><b id="curLine">--</b></div>
         <div class="kv"><span>queue progress</span><b id="progress">0 / 0</b></div>
         <div class="bar"><i id="progBar"></i></div>
        <div class="hint">STOP from anywhere clears the queue, releases held keys and leaves the OLED animating. Watermark: <b>fsp1d3r</b>.</div>
      </div>
    </div>
    <div class="panel"><h3>quick_launch</h3><div class="pb"><div class="grid">
      <button class="card" onclick="nav('payload')"><b>&gt; payload_engine</b><span>DuckyScript editor + runner</span></button>
      <button class="card" onclick="nav('quick')"><b>&gt; live_keyboard</b><span>Type straight into the target</span></button>
      <button class="card" onclick="nav('unicode')"><b>&gt; unicode_emoji</b><span>Clipboard fallback glyphs</span></button>
      <button class="card" onclick="nav('keys')"><b>&gt; key_combos</b><span>Modifiers + function keys</span></button>
      <button class="card" onclick="nav('mouse')"><b>&gt; mouse_control</b><span>Move / click / scroll</span></button>
       <button class="card" onclick="nav('anim')"><b>&gt; oled_animations</b><span>10 frame sets</span></button>
       <button class="card" onclick="nav('msg')"><b>&gt; oled_message</b><span>Send a custom message to the OLED</span></button>
       <button class="card" onclick="nav('draw')"><b>&gt; oled_draw</b><span>Pixel-by-pixel 128x64 canvas</span></button>
    </div></div></div>
    <div class="panel"><h3>sys_ops</h3><div class="pb">
      <div class="g2">
        <div><div class="hint" style="margin:0 0 5px">char delay · 0-1000 ms</div>
          <input type="number" id="sdelay" min="0" max="1000" value="8"></div>
        <div><div class="hint" style="margin:0 0 5px">line delay · 0-10000 ms</div>
          <input type="number" id="ldelay" min="0" max="10000" value="0"></div>
      </div>
      <div class="row"><button class="btn" onclick="saveCfg()">SAVE TIMING</button>
        <button class="btn danger" onclick="reboot()">REBOOT BOARD</button></div>
    </div></div>
  </section>

  <!-- ================= PAYLOAD ================= -->
  <section class="view" id="view-payload">
    <div class="ph"><span class="tag">hid/01</span><h2>Payload Engine</h2>
      <p>write / load / execute DuckyScript on the USB host</p></div>
    <div class="panel"><h3>script_editor</h3><div class="pb">
      <textarea id="pay" spellcheck="false">DELAY 1500
GUI SPACE
DELAY 100
STRING Terminal
DELAY 1500
ENTER
STRINGLN hello_from_hid_only</textarea>
      <div class="row">
        <button class="btn run" onclick="run()">&#9654; EXECUTE</button>
        <button class="btn danger" onclick="stop()">&#9632; ABORT</button>
        <button class="btn" onclick="$('pay').value=''">CLEAR</button>
      </div>
      <div class="row"><select id="preset" onchange="loadPreset()">
        <option value="">-- select stored payload --</option>
        <option value="p_notepad">notepad_win</option>
        <option value="p_run">run_dialog_win</option>
        <option value="p_cmd">cmd_win</option>
         <option value="p_demo">demo_line</option>
         <option value="p_mouse">mouse_square</option>
         <option value="p_hello">hello_fsp1d3r</option>
         <option value="p_repeat">inline_repeat</option>
         <option value="p_hold">hold_release_demo</option>
        <option value="p_mac">mac_terminal_firefox [PERMANENT]</option>
      </select></div>
      <div class="hint">Non-ASCII bytes are skipped per UTF-8 code point so an emoji cannot break the
        rest of the script. Use <b>UNICODE &lt;text&gt;</b> to actually emit them.</div>
    </div></div>
    <div class="panel"><h3>command_reference</h3><div class="pb"><div class="code">REM comment       // comment
DELAY 500         DEFAULTDELAY 100     DEFAULTSTRINGDELAY 8
STRING text       STRINGLN text        REPEAT 3
REPEAT 3 STRINGLN inline_repeat        HOLD GUI / RELEASE
UNICODE text      UNICODE WIN|MAC|LINUX text
MOUSE 40 -20 0    CLICK left|right|middle
ENTER ESC TAB SPACE BACKSPACE DELETE INSERT HOME END
UP DOWN LEFT RIGHT PAGEUP PAGEDOWN CAPSLOCK
F1..F12 PRINTSCREEN SCROLLLOCK PAUSE NUMLOCK
GUI r   CTRL ALT DELETE   ALT F4   CTRL SHIFT ESC</div></div></div>
  </section>

  <!-- ================= QUICK TYPE / LIVE KEYBOARD ================= -->
  <section class="view" id="view-quick">
    <div class="ph"><span class="tag">hid/02</span><h2>Live Keyboard</h2>
      <p>keystrokes go straight to the connected PC — no buffering</p></div>
    <div class="panel"><h3>type_buffer</h3><div class="pb">
      <input type="text" id="txt" placeholder="text to type..." oninput="txtWarn()">
      <div class="row"><button class="btn run" onclick="typeText(false)">TYPE</button>
        <button class="btn run" onclick="typeText(true)">TYPE + ENTER</button></div>
      <div class="hint" id="tw" style="display:none;color:var(--amber)">Non-ASCII chars are skipped by USB HID. Use unicode_emoji view.</div>
    </div></div>
    <div class="panel"><h3>live_keyboard</h3><div class="pb">
      <div class="livebar">
        <button class="live on" id="liveBtn" onclick="toggleLive()">&#9679; LIVE: ON</button>
        <button class="btn" id="oledBtn" onclick="toggleOLED()">OLED: ON</button>
        <button class="btn" onclick="vkClearMods()">CLEAR MODS</button>
        <span class="keysent" id="vkStatus">awaiting input...</span>
      </div>
      <input type="text" id="liveIn" placeholder="type here — every key is sent instantly"
        onkeydown="vkLive(event)" autocomplete="off" autocapitalize="off" spellcheck="false">
      <div class="vkbd" id="vkbd"></div>
      <div class="hint">Type in the field above or tap the grid. CTRL / ALT / GUI / SHIFT are sticky —
        tap CTRL then C for Ctrl+C; they clear after the next key. <b>LIVE</b> pauses forwarding,
        <b>OLED</b> blanks the panel while you work.</div>
    </div></div>
    <div class="panel"><h3>stored_payload</h3><div class="pb">
      <div class="hint" style="margin-top:0">Spotlight &rarr; Terminal &rarr; 20 &times; <b>ls -R</b> &rarr; Firefox &rarr; YouTube link.</div>
      <div class="row"><button class="btn vio" onclick="runMac()">&#9654; RUN MAC SCRIPT</button>
        <button class="btn" onclick="loadMac()">LOAD INTO EDITOR</button></div>
    </div></div>
  </section>

  <!-- ================= UNICODE ================= -->
  <section class="view" id="view-unicode">
    <div class="ph"><span class="tag">hid/03</span><h2>Unicode / Emoji</h2>
      <p>clipboard fallback for glyphs a keyboard cannot emit</p></div>
    <div class="panel"><h3>unicode_sender</h3><div class="pb">
      <div class="row"><select id="uos">
        <option value="win">windows</option><option value="mac">macos</option>
        <option value="linux">linux</option></select></div>
      <div class="row"><input type="text" id="utxt" placeholder="emoji / Unicode text..."></div>
      <div class="row"><button class="btn vio" onclick="uniType()">SEND AS UNICODE</button></div>
      <div class="hint">Firmware base64-encodes the text, opens a terminal on the target, puts it on
        the clipboard (Set-Clipboard / pbcopy / xclip) and pastes. Desktop targets only.</div>
    </div></div>
    <div class="panel"><h3>script_form</h3><div class="pb"><div class="code">UNICODE Hello &#128512;
UNICODE MAC Hello &#128512;
UNICODE LINUX caf&#233; &#26085;&#26412;&#35486;</div></div></div>
  </section>

  <!-- ================= KEYS ================= -->
  <section class="view" id="view-keys">
    <div class="ph"><span class="tag">hid/04</span><h2>Key Combos</h2>
      <p>HID reports with modifiers held together</p></div>
    <div class="panel"><h3>custom_combo</h3><div class="pb">
      <input type="text" id="kbox" placeholder="e.g. CTRL ALT DELETE">
      <div class="row"><button class="btn run" onclick="key2($('kbox').value)">SEND COMBO</button></div>
    </div></div>
    <div class="panel"><h3>preset_combos</h3><div class="pb"><div class="keysgrid">
      <button class="btn" onclick="key2('GUI','r')">WIN + R</button>
      <button class="btn" onclick="key2('GUI','e')">WIN + E</button>
      <button class="btn" onclick="key2('GUI','x')">WIN + X</button>
      <button class="btn" onclick="key2('GUI','l')">WIN + L</button>
      <button class="btn" onclick="key2('GUI','SPACE')">CMD + SPACE</button>
      <button class="btn" onclick="key1('ENTER')">ENTER</button>
      <button class="btn" onclick="key1('ESC')">ESC</button>
      <button class="btn" onclick="key1('TAB')">TAB</button>
      <button class="btn" onclick="key1('SPACE')">SPACE</button>
      <button class="btn" onclick="key1('BACKSPACE')">BACKSPACE</button>
      <button class="btn" onclick="key2('ALT','F4')">ALT + F4</button>
      <button class="btn" onclick="key2('CTRL','c')">CTRL + C</button>
      <button class="btn" onclick="key2('CTRL','v')">CTRL + V</button>
      <button class="btn" onclick="key2('CTRL','ALT','DELETE')">CTRL+ALT+DEL</button>
      <button class="btn" onclick="key2('CTRL','SHIFT','ESC')">TASK MGR</button>
      <button class="btn" onclick="key1('F11')">F11</button>
    </div></div></div>
  </section>

  <!-- ================= MOUSE ================= -->
  <section class="view" id="view-mouse">
    <div class="ph"><span class="tag">hid/05</span><h2>Mouse Control</h2>
      <p>relative motion / buttons / wheel over USB HID</p></div>
    <div class="panel"><h3>pointer_pad</h3><div class="pb">
      <div class="pad">
        <button class="btn" onclick="mouse(0,-40,0)">&#8593;</button>
        <button class="btn" onclick="mouse(0,40,0)">&#8595;</button>
        <button class="btn" onclick="mouse(0,0,1)">W+</button>
        <button class="btn" onclick="mouse(-40,0,0)">&#8592;</button>
        <button class="btn" onclick="mouse(0,0,0,'left')">L</button>
        <button class="btn" onclick="mouse(40,0,0)">&#8594;</button>
        <button class="btn" onclick="mouse(0,0,0,'middle')">M</button>
        <button class="btn" onclick="mouse(0,0,0,'right')">R</button>
        <button class="btn" onclick="mouse(0,0,-1)">W-</button>
      </div>
      <div class="hint">Large deltas are split into safe HID steps. Scripts use
        <b>MOUSE dx dy [scroll]</b> and <b>CLICK left|right|middle</b>.</div>
    </div></div>
  </section>

  <!-- ================= ANIMATIONS ================= -->
  <section class="view" id="view-anim">
    <div class="ph"><span class="tag">oled/01</span><h2>OLED Animations</h2>
      <p>10 frame sets · SH1106 128x64 · I2C GPIO8/9</p></div>
    <div class="panel"><h3>animation_console</h3><div class="pb">
      <div class="g3">
        <div class="stat"><div class="k">now playing</div><div class="v sm" id="curAnim">--</div></div>
        <div class="stat"><div class="k">index</div><div class="v" id="curIdx">0</div></div>
        <div class="stat"><div class="k">total sets</div><div class="v" id="totAnim">10</div></div>
      </div>
      <div class="row"><button class="btn" onclick="animStep(-1)">&#9664; PREV</button>
        <button class="btn run" onclick="animStep(1)">NEXT &#9654;</button>
        <button class="btn warn" onclick="dm('off')">BLANK SCREEN</button></div>
    </div></div>
    <div class="panel"><h3>frame_sets</h3><div class="pb">
      <div class="animgrid" id="animGrid"></div>
    </div></div>
  </section>

  <!-- ================= OLED MESSAGE ================= -->
  <section class="view" id="view-msg">
    <div class="ph"><span class="tag">oled/02</span><h2>OLED Message</h2>
      <p>draw custom text on the SH1106 from the web UI</p></div>
    <div class="panel"><h3>message_composer</h3><div class="pb">
      <div class="hint" style="margin:0 0 6px">ASCII text · auto-wrapped · max 160 chars · non-ASCII becomes ? · layout depends on style</div>
      <textarea id="omsg" spellcheck="false" maxlength="160" rows="5" style="min-height:110px" placeholder="MADE BY SPIDER&#10;fsp1d3r HID" oninput="msgCount()"></textarea>
      <div class="g2" style="margin-top:8px">
        <div><div class="hint" style="margin:0 0 5px">display style</div>
          <select id="ostyle" onchange="msgPreview()">
            <option value="card" selected>card · framed header</option>
            <option value="terminal">terminal · prompt + caret</option>
            <option value="big">big · large 3-line text</option>
            <option value="banner">banner · inverted blocks</option>
          </select></div>
        <div><div class="hint" style="margin:0 0 5px">display time</div>
          <select id="odur">
            <option value="5000">5 seconds</option>
            <option value="10000" selected>10 seconds</option>
            <option value="30000">30 seconds</option>
            <option value="0">until cleared</option>
          </select></div>
      </div>
      <div class="row" style="margin-top:10px">
        <button class="btn run" onclick="oledMsgSend()">SEND TO OLED</button>
        <button class="btn warn" onclick="oledMsgClear()">CLEAR</button></div>
      <div class="hint" style="margin-top:8px"><span id="msgCount">0</span> / 160 chars · last send: <b id="msgLast">--</b></div>
      <div class="code" id="msgPreview" style="margin-top:10px"></div>
    </div></div>
    <div class="panel"><h3>notes</h3><div class="pb">
      <div class="hint">The message takes over the OLED while it is shown, then the board returns
        to the 10 animation sets automatically. A single touch skips it and shows the next
        animation. The one-time boot splash is unaffected.</div>
    </div></div>
  </section>

  <!-- ================= PIXEL DRAW ================= -->
  <section class="view" id="view-draw">
    <div class="ph"><span class="tag">oled/03</span><h2>OLED Pixel Draw</h2>
      <p>128 x 64 monochrome canvas · drag to draw · send to SH1106</p></div>
    <div class="panel"><h3>pixel_canvas</h3><div class="pb">
      <div class="livebar">
        <button class="btn on" id="toolPen" onclick="drawTool('pen')">&#9998; PEN</button>
        <button class="btn" id="toolErase" onclick="drawTool('erase')">ERASER</button>
        <button class="btn" onclick="drawClear()">CLEAR CANVAS</button>
        <button class="btn" onclick="drawInvert()">INVERT</button>
        <span class="keysent" id="pxCount">0 / 8192 px</span>
      </div>
      <div class="drawpad"><canvas id="drawCanvas" width="128" height="64"></canvas></div>
      <div class="row">
        <button class="btn run" onclick="drawSend()">&#9654; SEND TO OLED</button>
        <button class="btn warn" onclick="drawReset()">RESUME ANIMATIONS</button>
      </div>
      <div class="hint" style="margin-top:8px">Drag (or swipe) on the grid to toggle pixels in the
        selected tool. <b>SEND TO OLED</b> shows the drawing until you clear it, press
        <b>RESUME ANIMATIONS</b>, or give the board a single touch.</div>
      <div class="hint" style="margin-top:6px">last send: <b id="drawLast">--</b></div>
    </div></div>
    <div class="panel"><h3>notes</h3><div class="pb">
      <div class="hint">The bitmap is sent as 1024 bytes (16 bytes per row, most-significant bit =
      leftmost pixel) and drawn directly at 0,0 on the 128x64 panel. The one-time
      <b>MADE BY SPIDER</b> boot splash and the 10 animation sets are unaffected.</div>
    </div></div>
  </section>

  </div>
</main>

<div class="dock" id="dock">
  <h4 onclick="toggleDock()">&gt; event_console <span>click to collapse / expand</span></h4>
  <div class="log" id="log"></div>
</div>
</div>

<script>
var $=function(i){return document.getElementById(i)};
function esc(s){return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;')}
function nonAscii(s){return /[^\x00-\x7F]/.test(s)}
function lg(m,c){var e=$('log'),d=new Date().toLocaleTimeString();
 e.innerHTML+='<span class="t">['+d+']</span> <span class="'+(c||'')+'">'+esc(m)+'</span><br>';
 e.scrollTop=e.scrollHeight;
 while(e.children.length>200)e.removeChild(e.firstChild)}
function post(u,b){return fetch(u,{method:'POST',headers:{'Content-Type':'text/plain'},body:b||''})
 .then(function(r){return r.json()}).catch(function(){return null})}
function get(u){return fetch(u,{cache:'no-store'}).then(function(r){return r.json()}).catch(function(){return null})}
function fail(w,r){lg(w+(r&&r.error?' - '+r.error:''),'er')}

// ---- menu -----------------------------------------------------------------
var VIEWS={
 dash:['SYSTEM','DASHBOARD'],
 payload:['HID ATTACK','PAYLOAD ENGINE'],
 quick:['HID ATTACK','LIVE KEYBOARD'],
 unicode:['HID ATTACK','UNICODE / EMOJI'],
 keys:['HID ATTACK','KEY COMBOS'],
 mouse:['HID ATTACK','MOUSE CONTROL'],
 anim:['DISPLAY','OLED ANIMATIONS'],
 msg:['DISPLAY','OLED MESSAGE'],
 draw:['DISPLAY','OLED DRAW']
};
function nav(v){
 if(!VIEWS[v])v='dash';
 var vs=document.querySelectorAll('.view');
 for(var i=0;i<vs.length;i++)vs[i].className='view'+(vs[i].id==='view-'+v?' active':'');
 var ns=document.querySelectorAll('.ni');
 for(var j=0;j<ns.length;j++)ns[j].className='ni'+(ns[j].getAttribute('data-view')===v?' active':'');
 $('crumb').innerHTML='&gt; '+VIEWS[v][0]+' / <b class="cur">'+VIEWS[v][1]+'</b>';
 $('side').classList.remove('open');window.scrollTo(0,0);
 try{localStorage.setItem('hidview',v)}catch(e){}
}
function toggleSide(){$('side').classList.toggle('open')}
function toggleDock(){$('dock').classList.toggle('collapsed')}

// ---- HID attacks ----------------------------------------------------------
function run(){var t=$('pay').value;if(!t.trim())return;
 if(nonAscii(t))lg('payload has non-ASCII — emoji will be skipped','w');
 post('/api/run',t).then(function(r){
  if(r&&r.ok){lg('queued '+r.queued+' line(s)','ok');if(r.dropped>0)lg(r.dropped+' dropped: queue full','er')}
  else fail('run failed',r)})}
function stop(){post('/api/stop').then(function(){lg('queue cleared / keys released / OLED animating','er')})}
function txtWarn(){$('tw').style.display=nonAscii($('txt').value)?'block':'none'}
function typeText(en){var t=$('txt').value;if(!t)return;
 if(nonAscii(t))lg('non-ASCII skipped by USB HID','w');
 post('/api/type?enter='+(en?1:0),t).then(function(r){if(r&&r.ok){lg('typed: '+t,'ok');$('txt').value='';txtWarn()}else fail('type failed',r)})}
function uniType(){var t=$('utxt').value;if(!t)return;
 post('/api/unicode?os='+$('uos').value,t).then(function(r){
  if(r&&r.ok){lg('unicode queued ('+$('uos').value+')','ok');$('utxt').value=''}
  else fail('unicode failed',r)})}
function key2(){var a=Array.prototype.slice.call(arguments).join(' ');if(!a.trim())return;
 post('/api/key?k='+encodeURIComponent(a)).then(function(r){if(r&&r.ok)lg('key: '+a,'ok');else fail('key failed',r)})}
function key1(k){key2(k)}
function mouse(dx,dy,sc,click){var q='/api/mouse?dx='+dx+'&dy='+dy+'&scroll='+(sc||0);
 if(click)q+='&click='+click;
 get(q).then(function(r){if(r&&r.ok)lg('mouse '+(click||(dx+','+dy)),'ok');else fail('mouse failed',r)})}
function saveCfg(){var s=parseInt($('sdelay').value,10),l=parseInt($('ldelay').value,10);
 if(isNaN(s)||isNaN(l)){lg('numeric delays only','er');return}
 get('/api/config?stringDelay='+s+'&lineDelay='+l).then(function(r){
  if(r&&r.ok){lg('timing: '+r.stringDelay+' / '+r.lineDelay+' ms','ok');loadCfg()}else fail('config failed',r)})}
function loadCfg(){get('/api/config').then(function(r){if(!r)return;
 $('sdelay').value=r.stringDelay;$('ldelay').value=r.lineDelay})}
function reboot(){if(!window.confirm('Reboot the board?'))return;
 post('/api/reboot').then(function(r){if(r&&r.ok)lg('rebooting...','er');else fail('reboot failed',r)})}

// ---- live keyboard --------------------------------------------------------
var liveMode=true,vkMods={CTRL:false,ALT:false,GUI:false,SHIFT:false};
var VK_ROWS=[
 ['1','2','3','4','5','6','7','8','9','0','BACKSPACE'],
 ['Q','W','E','R','T','Y','U','I','O','P'],
 ['A','S','D','F','G','H','J','K','L','ENTER'],
 ['Z','X','C','V','B','N','M','SPACE'],
 ['CTRL','ALT','GUI','SHIFT','ESC','TAB','UP','DOWN','LEFT','RIGHT']
];
var VK_LABEL={BACKSPACE:'&#9003;',ENTER:'ENTER',SPACE:'SPACE',UP:'&#8593;',DOWN:'&#8595;',LEFT:'&#8592;',RIGHT:'&#8594;'};
function buildVK(){var k=$('vkbd');if(k.children.length)return;
 for(var r=0;r<VK_ROWS.length;r++){
  var row=document.createElement('div');row.className='vkrow';
  for(var c=0;c<VK_ROWS[r].length;c++){
   var t=VK_ROWS[r][c],b=document.createElement('button');
   var isMod=(t==='CTRL'||t==='ALT'||t==='GUI'||t==='SHIFT');
   b.className='vk'+(t==='SPACE'?' space':(t==='BACKSPACE'||t==='ENTER'||t==='ESC'||t==='TAB'||isMod?' wide':''))+(isMod?' mod':'');
   b.innerHTML=VK_LABEL[t]||t;b.setAttribute('data-k',t);
   b.onclick=function(){vkPress(this.getAttribute('data-k'))};
   row.appendChild(b)}
  k.appendChild(row)}}
function activeMods(){var a=[];for(var m in vkMods)if(vkMods[m])a.push(m);return a}
function clearMods(){for(var m in vkMods)vkMods[m]=false;
 var bs=$('vkbd').querySelectorAll('.vk.mod');
 for(var i=0;i<bs.length;i++)bs[i].className='vk mod';
 $('vkStatus').textContent='mods cleared'}
function vkClearMods(){clearMods()}
function vkSendKey(k){post('/api/key?k='+encodeURIComponent(k)).then(function(r){
 if(r&&r.ok)$('vkStatus').textContent='sent: '+k;else fail('key failed',r)})}
function vkSendChar(c){post('/api/type',c).then(function(r){
 if(r&&r.ok)$('vkStatus').textContent='typed: '+c;else fail('type failed',r)})}
function vkPress(t){
 if(t in vkMods){vkMods[t]=!vkMods[t];
  var b=$('vkbd').querySelector('[data-k="'+t+'"]');
  if(b)b.className='vk mod'+(vkMods[t]?' on':'');
  $('vkStatus').textContent='mods: '+(activeMods().join('+')||'none');return}
 var mods=activeMods();
 if(mods.length){vkSendKey(mods.join(' ')+' '+t);clearMods()}
 else if(t.length===1)vkSendChar(t);
 else vkSendKey(t)}
var LIVE_KEYS={' ':'SPACE','Enter':'ENTER','Escape':'ESC','Tab':'TAB','Backspace':'BACKSPACE',
 'Delete':'DELETE','ArrowUp':'UP','ArrowDown':'DOWN','ArrowLeft':'LEFT','ArrowRight':'RIGHT','CapsLock':'CAPSLOCK'};
function vkLive(e){
 if(!liveMode)return;
 var k=e.key;if(!k||k==='Shift'||k==='Control'||k==='Alt'||k==='Meta')return;
 var mods=[];if(e.ctrlKey)mods.push('CTRL');if(e.altKey)mods.push('ALT');
 if(e.metaKey)mods.push('GUI');if(e.shiftKey&&k.length!==1)mods.push('SHIFT');
 var tok=LIVE_KEYS[k]||(/^F([1-9]|1[0-2])$/.test(k)?k:(k.length===1?k.toUpperCase():null));
 if(!tok)return;e.preventDefault();
 if(mods.length)vkSendKey(mods.join(' ')+' '+tok);
 else if(k.length===1)vkSendChar(k);
 else vkSendKey(tok)}
function toggleLive(){liveMode=!liveMode;
 $('liveBtn').className='live'+(liveMode?' on':'');
 $('liveBtn').innerHTML=liveMode?'&#9679; LIVE: ON':'&#9675; LIVE: OFF';
 $('vkStatus').textContent=liveMode?'live typing enabled':'live typing paused'}
var oledOn=true;
function toggleOLED(){oledOn=!oledOn;
 $('oledBtn').textContent='OLED: '+(oledOn?'ON':'OFF');dm(oledOn?'anim':'off')}

// ---- animations -----------------------------------------------------------
var ANIMS=["Shock","Smirking","Snow","Wink","Piano","Sad","Cyber Scan","Sleep 2","Weight Lift","Zoom"];
var curIdx=0;
function buildAnims(){var g=$('animGrid');if(g.children.length)return;
 for(var i=0;i<ANIMS.length;i++){
  var b=document.createElement('button');b.className='anim';b.textContent=('0'+i).slice(-2)+' '+ANIMS[i];
  b.setAttribute('data-i',i);b.onclick=function(){anim(parseInt(this.getAttribute('data-i'),10))};
  g.appendChild(b)}}
function anim(i){get('/api/display?mode=anim&i='+i).then(function(r){
 if(r&&r.ok){lg('oled: '+ANIMS[r.anim]||r.mode,'ok');setAnim(r.anim)}else fail('oled failed',r)})}
function animStep(d){var n=ANIMS.length;anim(((curIdx+d)%n+n)%n)}
function setAnim(i){curIdx=i;
 $('curIdx').textContent=i;
 $('curAnim').textContent=ANIMS[i]||('--');
 var bs=$('animGrid').children;
 for(var j=0;j<bs.length;j++)bs[j].className='anim'+(j===i?' on':'')}
function dm(m){get('/api/display?mode='+m).then(function(r){
 if(r&&r.ok){lg('oled: '+r.mode,'ok');
  if(r.mode==='off')$('curAnim').textContent='[ BLANK ]';
  else if(typeof r.anim==='number')setAnim(r.anim)}else fail('oled failed',r)})}

// ---- OLED message ---------------------------------------------------------
function msgCount(){$('msgCount').textContent=$('omsg').value.length}
var MSG_PREVIEW={
 card:'+--------------------------------+\n| fsp1d3r MSG                    |\n+--------------------------------+\n|  your message here             |\n|  wraps inside the frame        |\n+--------------------------------+\n| MSG             ig/fsp1d3r     |\n+================================+',
 terminal:'> fsp1d3r@hid\n- - - - - - - - - - - - - - - - -\nyour message here_\nnext line_\n\n> msg            ig/fsp1d3r\n================================',
 big:'        fsp1d3r\n\n   YOUR MESSAGE\n\n\n\n================================',
 banner:'  +--------------------------+\n  |   your message here      |\n  +--------------------------+\n      MADE BY SPIDER\n\n fsp1d3r          ig/fsp1d3r\n================================'
};
function msgPreview(){$('msgPreview').textContent=MSG_PREVIEW[$('ostyle').value]||MSG_PREVIEW.card}
function oledMsgSend(){var t=$('omsg').value;
  if(!t.trim()){lg('oled message is empty','w');return}
  var u='/api/message?ms='+encodeURIComponent($('odur').value)+
        '&style='+encodeURIComponent($('ostyle').value);
  post(u,t).then(function(r){
    if(r&&r.ok){$('msgLast').textContent=r.chars+' chars';
      lg('oled message sent: '+r.chars+' chars / style '+r.style+
         ' / '+(r.ms?r.ms+' ms':'persistent'),'ok')}
    else fail('oled message failed',r)})}
function oledMsgClear(){post('/api/message?mode=clear').then(function(r){
  if(r&&r.ok){$('msgLast').textContent='cleared';lg('oled message cleared - animations resumed','ok')}
  else fail('oled message clear failed',r)})}

// ---- OLED pixel draw ------------------------------------------------------
var dCv=null,dCtx=null,dTool='pen',dDown=false,dLast=null;
function drawInit(){
 dCv=$('drawCanvas');if(!dCv||!dCv.getContext)return;
 dCtx=dCv.getContext('2d',{willReadFrequently:true});
 dCtx.fillStyle='#000';dCtx.fillRect(0,0,128,64);
 function pos(e){var r=dCv.getBoundingClientRect(),t=e.touches?e.touches[0]:e;
  return {x:Math.max(0,Math.min(127,Math.floor((t.clientX-r.left)*128/r.width))),
          y:Math.max(0,Math.min(63,Math.floor((t.clientY-r.top)*64/r.height)))}}
 function paint(e){if(!dDown||!dCtx)return;
  if(e.cancelable)e.preventDefault();
  var p=pos(e);dCtx.fillStyle=(dTool==='pen')?'#39ff14':'#000';
  var steps=dLast?Math.max(Math.abs(p.x-dLast.x),Math.abs(p.y-dLast.y)):0;
  if(!steps)dCtx.fillRect(p.x,p.y,1,1);
  else for(var s=0;s<=steps;s++)
   dCtx.fillRect(Math.round(dLast.x+(p.x-dLast.x)*s/steps),
                 Math.round(dLast.y+(p.y-dLast.y)*s/steps),1,1);
  dLast=p;drawCount()}
 function up(){dDown=false;dLast=null}
 dCv.addEventListener('mousedown',function(e){dDown=true;dLast=null;paint(e)});
 dCv.addEventListener('mousemove',paint);window.addEventListener('mouseup',up);
 dCv.addEventListener('touchstart',function(e){dDown=true;dLast=null;paint(e)},{passive:false});
 dCv.addEventListener('touchmove',paint,{passive:false});dCv.addEventListener('touchend',up);
 drawCount()}
function drawCount(){if(!dCtx)return;
 var d=dCtx.getImageData(0,0,128,64).data,n=0;
 for(var i=0;i<d.length;i+=4)if(d[i+1]>128)n++;
 $('pxCount').textContent=n+' / 8192 px'}
function drawTool(t){dTool=t;
 $('toolPen').className='btn'+(t==='pen'?' on':'');
 $('toolErase').className='btn'+(t==='erase'?' on':'')}
function drawClear(){if(!dCtx)return;
 dCtx.fillStyle='#000';dCtx.fillRect(0,0,128,64);drawCount();lg('canvas cleared')}
function drawInvert(){if(!dCtx)return;
 var im=dCtx.getImageData(0,0,128,64),d=im.data;
 for(var i=0;i<d.length;i+=4){var on=d[i+1]>128;
  d[i]=on?0:57;d[i+1]=on?0:255;d[i+2]=on?0:20;d[i+3]=255}
 dCtx.putImageData(im,0,0);drawCount()}
function drawEncode(){
 var d=dCtx.getImageData(0,0,128,64).data,b=new Uint8Array(1024);
 for(var y=0;y<64;y++)for(var bx=0;bx<16;bx++){
  var v=0;
  for(var bit=0;bit<8;bit++)
   if(d[(y*128+bx*8+bit)*4+1]>128)v|=(1<<(7-bit));
  b[y*16+bx]=v}
 var s='',c='ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/';
 for(var i=0;i<1024;i+=3){
  var n=(b[i]<<16)|((i+1<1024?b[i+1]:0)<<8)|(i+2<1024?b[i+2]:0);
  s+=c.charAt((n>>18)&63)+c.charAt((n>>12)&63);
  s+=(i+1<1024)?c.charAt((n>>6)&63):'=';
  s+=(i+2<1024)?c.charAt(n&63):'='}
 return s}
function drawSend(){if(!dCtx)return;
 var b64=drawEncode();
 post('/api/draw',b64).then(function(r){
  if(r&&r.ok){$('drawLast').textContent=new Date().toLocaleTimeString();
   lg('bitmap sent: 1024 bytes / '+b64.length+' b64 chars','ok')}
  else fail('bitmap send failed',r)})}
function drawReset(){post('/api/draw?mode=clear').then(function(r){
 if(r&&r.ok){lg('bitmap cleared - animations resumed','ok')}
 else fail('bitmap clear failed',r)})}

// ---- permanent payloads ---------------------------------------------------
var MAC_BLOCK='';
for(var macI=0;macI<19;macI++)MAC_BLOCK+='GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n';
var PRESETS={
 p_notepad:'DELAY 800\nGUI r\nDELAY 500\nSTRING notepad\nENTER\nDELAY 1000\nSTRINGLN Hello from fsp1d3r',
 p_run:'DELAY 500\nGUI r\nDELAY 500',
 p_cmd:'DELAY 500\nGUI r\nDELAY 500\nSTRING cmd\nENTER\nDELAY 1000',
 p_demo:'DELAY 300\nSTRING fsp1d3r / fsp1d3r HID online\nENTER',
 p_mouse:'DELAY 300\nMOUSE 40 0\nMOUSE 40 0\nMOUSE 0 40\nMOUSE 0 40\nMOUSE -40 0\nMOUSE -40 0\nMOUSE 0 -40\nMOUSE 0 -40\nCLICK left',
 p_hello:'DELAY 200\nSTRING fsp1d3r / fsp1d3r HID\nENTER',
 p_repeat:'DELAY 200\nREPEAT 3 STRINGLN fsp1d3r line\nDELAY 100',
 p_hold:'DELAY 300\nHOLD GUI\nDELAY 100\nSTRING r\nDELAY 300\nRELEASE\nDELAY 300\nSTRING cmd\nENTER',
 p_mac:'DELAY 1500\n\nGUI SPACE\nDELAY 100\nSTRING Terminal\nDELAY 2000\nENTER\nDELAY 2000\n\n'+
       'STRING ls -R\nENTER\nDELAY 100\n\n'+MAC_BLOCK+'\n'+
       'GUI SPACE\nDELAY 1000\nSTRING firefox\nDELAY 2000\nENTER\nDELAY 2000\nCTRL L\n'+
       'STRING https://www.youtube.com/watch?v=oQinYOUfDMI&list=RDoQinYOUfDMI&start_radio=1\n'+
       'ENTER\nDELAY 3000\nGUI SPACE\n'
};
function loadPreset(){var v=$('preset').value;if(!v)return;
 $('pay').value=PRESETS[v]||'';$('preset').value='';lg('loaded '+v,'ok')}
function loadMac(){$('pay').value=PRESETS.p_mac;nav('payload');lg('mac payload loaded','ok')}
function runMac(){$('pay').value=PRESETS.p_mac;run();lg('mac payload queued','ok')}

// ---- matrix rain ----------------------------------------------------------
var mxOn=true,mxCv,mxCtx,mxCols,mxDrops=[],mxLast=0;
function mxResize(){mxCv.width=window.innerWidth;mxCv.height=window.innerHeight;
 mxCols=Math.floor(mxCv.width/16);mxDrops=[];
 for(var i=0;i<mxCols;i++)mxDrops[i]=Math.random()*-80}
function mxLoop(t){requestAnimationFrame(mxLoop);
 if(!mxOn||t-mxLast<55)return;mxLast=t;
 var c=mxCtx;c.fillStyle='rgba(0,4,0,.09)';c.fillRect(0,0,mxCv.width,mxCv.height);
 c.fillStyle='#39ff14';c.font='14px monospace';
 var chars='アイウエオカキクケコサシスセソタチツテト01<>/\\{}[]$#@';
 for(var i=0;i<mxCols;i++){
  c.fillText(chars[Math.floor(Math.random()*chars.length)],i*16,mxDrops[i]*16);
  if(mxDrops[i]*16>mxCv.height&&Math.random()>.975)mxDrops[i]=0;
  mxDrops[i]++}}
function toggleFX(){mxOn=!mxOn;$('fxBtn').textContent=mxOn?'FX:ON':'FX:OFF';
 $('matrix').style.display=mxOn?'block':'none'}

// ---- polling --------------------------------------------------------------
var pollBusy=false;
async function poll(){
 if(pollBusy)return;pollBusy=true;
 try{
  var d=await get('/api/status');
  if(!d){$('dot').className='dot';$('ct').textContent='offline';return}
  $('dot').className='dot on';$('ct').textContent='online';
  $('ssid').textContent=d.ssid;$('ip').textContent=d.ip;$('ipTop').textContent=d.ip;
  $('cl').textContent=d.clients;$('q').textContent=d.queue;$('up').textContent=d.uptime;
  $('pl').textContent=d.payloads;$('kc').textContent=d.keys+' / '+d.chars;
  $('us').textContent=typeof d.uniSkip==='number'?d.uniSkip:0;
  $('heap').textContent=(d.heap/1024).toFixed(0)+' KB';
  $('runState').textContent=d.running?'RUNNING':'IDLE';
  $('runState').style.color=d.running?'var(--green)':'var(--amber)';
  $('mode').textContent=d.mode;
  if(d.animName)$('animName').textContent=d.animName;
   if(typeof d.anim==='number')setAnim(d.anim);
  $('curLine').textContent=d.current||'--';
  $('progress').textContent=(d.done||0)+' / '+(d.total||0);
  $('progBar').style.width=(d.total>0?Math.round(100*(d.done||0)/d.total):0)+'%'
 }finally{pollBusy=false}}

// ---- boot -----------------------------------------------------------------
mxCv=$('matrix');mxCtx=mxCv.getContext('2d');mxResize();window.onresize=mxResize;
requestAnimationFrame(mxLoop);
buildVK();buildAnims();loadCfg();msgCount();msgPreview();drawInit();
$('totAnim').textContent=ANIMS.length;
if(window.innerWidth<=700)$('dock').classList.add('collapsed');
try{var saved=localStorage.getItem('hidview');if(saved&&VIEWS[saved])nav(saved)}catch(e){}
lg('fsp1d3r · fsp1d3r HID online — '+ANIMS.length+' oled sets · instagram.com/fsp1d3r','ok');
poll();setInterval(poll,1000);
</script>
</body>
</html>
)=====";

#endif
