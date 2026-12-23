#pragma once
// Generato da web/index.html con tools/make_page.py - non modificare a mano
const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="it">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Metronomo - Brani e playlist</title>
<style>
:root{--bg:#0c0e14;--p:#1e2230;--p2:#303648;--t:#ececf2;--m:#8c92a2;--a:#ff961e;--g:#28aa5a;--r:#d23c3c;--b:#3c82e6}
*{box-sizing:border-box}
body{margin:0;font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",system-ui,sans-serif;background:var(--bg);color:var(--t)}
header{position:sticky;top:0;z-index:5;background:var(--p);padding:10px 16px;display:flex;gap:10px;align-items:center;flex-wrap:wrap;border-bottom:1px solid var(--p2)}
header h1{font-size:19px;margin:0;color:var(--a);flex:1;letter-spacing:.5px}
main{max-width:920px;margin:auto;padding:12px;display:grid;gap:12px}
section{background:var(--p);border-radius:14px;padding:14px}
h2{font-size:16px;margin:0 0 12px}
button{background:var(--p2);color:var(--t);border:0;border-radius:9px;padding:9px 13px;font-size:15px;cursor:pointer}
button:active{transform:scale(.97)}
button.pri{background:var(--a);color:#111;font-weight:600}
button.go{background:var(--g)}
.sw{display:flex;align-items:center;justify-content:space-between;gap:12px;background:var(--p2);border-radius:10px;padding:10px 14px;min-width:260px;flex:1;cursor:pointer;user-select:none}
.sw .lab{font-weight:600}.sw .sub{font-size:13px;opacity:.7}
.sw .k{position:relative;width:58px;height:30px;border-radius:15px;background:#555;flex:none;transition:background .15s}
.sw .k:after{content:"";position:absolute;top:3px;left:3px;width:24px;height:24px;border-radius:50%;background:#eee;transition:left .15s}
.sw.on .k{background:var(--g)}.sw.on .k:after{left:31px}.sw.dis{opacity:.45;cursor:default}button.del{background:var(--r)}button.sm{padding:6px 9px;font-size:14px}
input,select,textarea{background:var(--bg);color:var(--t);border:1px solid var(--p2);border-radius:9px;padding:9px;font-size:15px;font-family:inherit}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
.mut{color:var(--m);font-size:13px}
.dot{width:10px;height:10px;border-radius:50%;background:var(--r);display:inline-block}
.dot.on{background:var(--g)}
.bpm{font-size:44px;font-weight:700;min-width:100px;text-align:center;font-variant-numeric:tabular-nums}
table{width:100%;border-collapse:collapse;margin-top:10px}
td{padding:7px 4px;border-bottom:1px solid var(--p2);vertical-align:middle}
td.n{font-weight:600}td.r{text-align:right;white-space:nowrap}
ol{margin:10px 0 0;padding-left:26px}
ol li{padding:6px 0;border-bottom:1px solid var(--p2)}
ol li .row{justify-content:space-between}
.cur{color:var(--a)}
details{margin-top:12px}summary{cursor:pointer}
#remote{position:fixed;inset:0;z-index:20;background:#05060a;display:none;flex-direction:column;align-items:center;padding:8px;gap:8px}
#remote .bar{width:100%;max-width:1100px;display:flex;align-items:center;gap:10px}
#remote .bar b{flex:1;color:var(--a);letter-spacing:.5px}
#remCv{width:100%;max-width:1100px;aspect-ratio:800/480;background:#000;border-radius:10px;touch-action:manipulation;cursor:pointer;image-rendering:auto;max-height:calc(100vh - 70px);object-fit:contain}
#toast{position:fixed;bottom:18px;left:50%;transform:translateX(-50%);background:var(--a);color:#111;padding:9px 16px;border-radius:9px;font-weight:600;display:none;z-index:9}
</style>
</head>
<body>
<header>
  <h1>METRONOMO</h1>
  <span class="dot" id="dot"></span>
  <input id="base" style="width:210px" placeholder="http://metronomo.local">
  <button class="sm" onclick="connect()">Collega</button>
  <button class="sm pri" id="btnRemote" onclick="remoteOpen()">REMOTE CONTROL</button>
</header>

<main>
<section id="secPlay">
  <h2>In riproduzione</h2>
  <div class="row">
    <button onclick="cmd('prev')">&#9664;</button>
    <div style="flex:1;min-width:150px">
      <div id="nowSong" style="font-weight:600;font-size:17px">-</div>
      <div id="nowPl" class="mut"></div>
    </div>
    <button onclick="cmd('next')">&#9654;</button>
  </div>
  <div class="row" style="margin-top:12px;justify-content:center">
    <button onclick="cmd('bpm',st.bpm-5)">-5</button>
    <button onclick="cmd('bpm',st.bpm-1)">-1</button>
    <div class="bpm" id="bpm">--</div>
    <button onclick="cmd('bpm',st.bpm+1)">+1</button>
    <button onclick="cmd('bpm',st.bpm+5)">+5</button>
    <button id="run" class="go" style="min-width:90px" onclick="cmd('toggle')">Start</button>
  </div>
  <div class="row" style="margin-top:12px;justify-content:center">
    <button class="pri" onclick="cmd('live',1)">Modalita' LIVE sulla MAIN UNIT</button>
    <button onclick="cmd('live',0)">Torna alla schermata normale</button>
  </div>
</section>

<section>
  <h2>Uscite e accessori</h2>
  <div class="row">
    <div class="sw" id="swSpk" onclick="swClick('spk')"><div><div class="lab">Altoparlante esterno</div><div class="sub">connettore SPK</div></div><div class="k"></div></div>
    <div class="sw" id="swDac" onclick="swClick('dac')"><div><div class="lab">Uscita DAC (mixer)</div><div class="sub" id="swDacSub">PCM5102 - jack</div></div><div class="k"></div></div>
    <div class="sw" id="swMtx" onclick="swClick('mtx')"><div><div class="lab">External Unit Bluetooth</div><div class="sub" id="swMtxSub">-</div></div><div class="k"></div></div>
    <div class="sw" id="swMsub" onclick="swClick('msub')"><div><div class="lab">Puntino suddivisioni</div><div class="sub">sulla External Unit</div></div><div class="k"></div></div>
  </div>
</section>

<section>
  <h2>Brani</h2>
  <div class="row">
    <input id="sName" placeholder="Titolo del brano" style="flex:2;min-width:160px" maxlength="48">
    <input id="sBpm" type="number" min="30" max="250" value="100" style="width:80px" title="BPM">
    <select id="sSig" title="Misura"></select>
    <select id="sSub" title="Suddivisione"></select>
    <button class="pri" id="sBtn" onclick="saveSong()">Aggiungi</button>
    <button id="sCancel" onclick="resetForm()" style="display:none">Annulla</button>
  </div>
  <div class="row" style="margin-top:10px">
    <input id="filter" placeholder="Cerca..." oninput="renderSongs()" style="flex:1">
  </div>
  <table id="songs"></table>
  <details>
    <summary class="mut">Inserimento veloce di piu' brani</summary>
    <p class="mut">Una riga per brano: <b>Titolo;BPM;Misura;Suddivisione</b> (misura e suddivisione facoltative).<br>Esempio: <code>Amazing Grace;72;3/4</code></p>
    <textarea id="bulk" rows="6" style="width:100%"></textarea>
    <div class="row" style="margin-top:8px">
      <label class="mut"><input type="checkbox" id="bulkPl"> crea anche una playlist con questi brani</label>
      <button onclick="bulkImport($('bulk').value,'Nuova playlist')">Importa righe</button>
    </div>
  </details>
</section>

<section>
  <h2>Playlist</h2>
  <div class="row">
    <select id="plSel" onchange="plIdx=+this.value;renderPl()" style="flex:1;min-width:160px"></select>
    <button onclick="newPl()">Nuova</button>
    <button onclick="renPl()">Rinomina</button>
    <button onclick="dupPl()">Duplica</button>
    <button class="del" onclick="delPl()">Elimina</button>
  </div>
  <ol id="plList"></ol>
  <div class="row" style="margin-top:12px">
    <select id="addSel" style="flex:1;min-width:160px"></select>
    <button onclick="addToPl()">Aggiungi alla playlist</button>
    <button class="go" onclick="playPl(0)">Suona dall'inizio</button>
  </div>
</section>

<section>
  <h2>File</h2>
  <div class="row">
    <button onclick="exportJson()">Esporta libreria (.json)</button>
    <button onclick="exportTxt()">Esporta playlist (.txt)</button>
    <button onclick="$('file').click()">Importa da file</button>
    <button class="pri" id="btnPush" onclick="pushLib()">Invia alla MAIN UNIT</button>
    <input type="file" id="file" accept=".json,.txt,.csv" style="display:none" onchange="importFile(this)">
  </div>
  <p class="mut">Importa un <b>.json</b> esportato da qui (sostituisce tutta la libreria) oppure un <b>.txt/.csv</b> con righe Titolo;BPM;Misura (aggiunge i brani e crea una playlist col nome del file).<br>
  <span id="pushNote">Le modifiche vanno subito alla MAIN UNIT. Se non e' raggiungibile restano salvate in questa pagina: premi "Invia alla MAIN UNIT" quando torna collegato.</span></p>
</section>

<section>
  <h2>Foglio Google</h2>
  <p class="mut">Brani, BPM e playlist stanno nel foglio Google. <b>DOWNLOAD CLOUD</b> li scarica sulla MAIN UNIT, <b>UPLOAD CLOUD</b> li carica sul foglio (stessi pulsanti nella Libreria della MAIN UNIT).</p>
  <div class="row">
    <button id="btnSync" class="go" onclick="sheetSync()">DOWNLOAD CLOUD</button>
    <button id="btnUp" class="pri" onclick="sheetUp()">UPLOAD CLOUD</button>
  </div>
  <details style="margin-top:10px"><summary class="mut">Indirizzo Apps Script per l'upload <span id="shState"></span></summary>
    <p class="mut">Serve una sola volta: installa lo script <code>tools/apps_script_upload.gs</code> come App web (accesso "Chiunque") e incolla qui l'indirizzo che finisce con <code>/exec</code>.</p>
    <div class="row"><input id="shUrl" placeholder="https://script.google.com/macros/s/.../exec" style="flex:1;min-width:220px"><button onclick="saveShUrl()">Salva</button></div>
  </details>
</section>
</main>
<div id="remote">
  <div class="bar"><b>REMOTE CONTROL - MAIN UNIT</b><span class="mut" id="remStat">...</span><button class="del" onclick="remoteClose()">Chiudi</button></div>
  <canvas id="remCv" width="800" height="480"></canvas>
</div>
<div id="toast"></div>

<script>
const SIGS=["2/4","3/4","4/4","5/4","6/8","7/8","9/8","12/8"];
const SUBS=["","Semplice","Crome","Terzine","Semicrome"];
let lib={songs:[],playlists:[]},st={},editId=0,plIdx=0,online=false,dirty=false;
const PREP=location.protocol==='https:';   // aperta da https: niente MAIN UNIT diretta
const $=id=>document.getElementById(id);
const esc=s=>String(s).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
const byId=id=>lib.songs.find(s=>s.id===id);
const newId=()=>lib.songs.reduce((m,s)=>Math.max(m,s.id||0),0)+1;

function base(){return $('base').value.replace(/\/+$/,'');}
function toast(m){const t=$('toast');t.textContent=m;t.style.display='block';clearTimeout(t._h);t._h=setTimeout(()=>t.style.display='none',2200);}
async function api(path,opt){
  const r=await fetch(base()+path,opt);
  if(!r.ok)throw new Error(await r.text());
  return r.json();
}
function setOnline(v){online=v;$('dot').className='dot'+(v?' on':'');}
function backup(){try{localStorage.setItem('metro_lib',JSON.stringify(lib));localStorage.setItem('metro_dirty',dirty?'1':'');}catch(e){}}

async function connect(){
  try{localStorage.setItem('metro_base',base());}catch(e){}
  try{
    const remote=await api('/api/library');
    setOnline(true);
    if(dirty&&confirm('Hai modifiche non ancora inviate alla MAIN UNIT. Inviarle adesso?\n(Annulla = usa la libreria della MAIN UNIT)')){await pushLib();}
    else{lib=remote;dirty=false;backup();render();}
    poll();shCheck();
  }catch(e){setOnline(false);toast('MAIN UNIT non raggiungibile: lavori offline');}
}

async function pushLib(){
  try{
    lib=await api('/api/library',{method:'POST',headers:{'Content-Type':'text/plain'},body:JSON.stringify(lib)});
    dirty=false;setOnline(true);backup();render();toast('Inviato alla MAIN UNIT');
  }catch(e){setOnline(false);dirty=true;backup();toast('Salvato solo qui, non inviato');}
}
function changed(){dirty=true;backup();render();if(!PREP)pushLib();}

async function sheetSync(){
  if(!online){toast('MAIN UNIT non collegata');return;}
  try{const r=await api('/api/cmd?c=sync',{method:'POST'});toast(r.msg||'Fatto');st=r;renderState();loadLibFromPanel();}catch(e){toast('Errore');}
}
async function sheetUp(){
  if(!online){toast('MAIN UNIT non collegata');return;}
  if(dirty){toast('Prima invia le modifiche alla MAIN UNIT');return;}
  toast('Carico sul foglio...');
  try{const r=await api('/api/cmd?c=sheetup',{method:'POST'});toast(r.msg||'Fatto');st=r;renderState();}catch(e){toast('Errore');}
}
async function saveShUrl(){
  if(!online){toast('MAIN UNIT non collegata');return;}
  try{await api('/api/cmd?c=shurl&u='+encodeURIComponent($('shUrl').value.trim()),{method:'POST'});toast('Indirizzo salvato');$('shUrl').value='';shCheck();}catch(e){toast('Errore');}
}
async function shCheck(){try{const r=await api('/api/sheeturl');$('shState').textContent=r.set?'(configurato)':'(non impostato)';}catch(e){}}
async function loadLibFromPanel(){try{lib=await api('/api/library');dirty=false;backup();render();}catch(e){}}

// interruttori ON/OFF: uno per ogni componente
function swClick(k){const e=$({spk:'swSpk',dac:'swDac',mtx:'swMtx',msub:'swMsub'}[k]);if(!e||e.classList.contains('dis'))return;cmd(k,e.classList.contains('on')?0:1);}
async function cmd(c,v,extra){
  if(!online){toast('MAIN UNIT non collegata');return;}
  let q='c='+c+(v!==undefined?'&v='+v:'')+(extra||'');
  try{st=await api('/api/cmd?'+q,{method:'POST'});renderState();}catch(e){setOnline(false);}
}
async function poll(){
  if(!online)return;
  try{st=await api('/api/state');renderState();}catch(e){setOnline(false);}
}
setInterval(poll,2000);

function renderState(){
  $('bpm').textContent=st.bpm??'--';
  $('nowSong').textContent=st.song||'(nessun brano)';
  $('nowPl').textContent=(st.playlist!==undefined?st.playlist+'  '+(st.pos+1)+'/'+st.count+'  -  ':'')+(st.sig||'')+'  '+(SUBS[st.sub]||'');
  const b=$('run');b.textContent=st.running?'Stop':'Start';b.className=st.running?'del':'go';
  const sw=(id,on,dis)=>{const e=$(id);if(!e||on===undefined)return;e.classList.toggle('on',!!on&&!dis);e.classList.toggle('dis',!!dis);};
  sw('swSpk',st.spk,false);sw('swDac',st.dac,st.lineOut===false);sw('swMtx',st.mtx,false);sw('swMsub',st.msub,!st.mtx);
  if(st.lineOut===false)$('swDacSub').textContent='non attiva nel firmware';
  if(st.mtxState!==undefined)$('swMtxSub').textContent=st.mtx?st.mtxState:'spenta';
  renderPl();
}

function render(){
  if(plIdx>=lib.playlists.length)plIdx=Math.max(0,lib.playlists.length-1);
  renderSongs();
  const sorted=[...lib.songs].sort((a,b)=>a.name.localeCompare(b.name));
  $('addSel').innerHTML=sorted.map(s=>`<option value="${s.id}">${esc(s.name)} (${s.bpm})</option>`).join('');
  $('plSel').innerHTML=lib.playlists.length?lib.playlists.map((p,i)=>`<option value="${i}" ${i===plIdx?'selected':''}>${esc(p.name)} (${p.songs.length})</option>`).join(''):'<option>(nessuna playlist)</option>';
  renderPl();
}

function renderSongs(){
  const f=$('filter').value.toLowerCase();
  const list=[...lib.songs].sort((a,b)=>a.name.localeCompare(b.name)).filter(s=>s.name.toLowerCase().includes(f));
  $('songs').innerHTML=list.map(s=>`<tr>
    <td class="n">${esc(s.name)}</td>
    <td class="r mut">${s.bpm} bpm &middot; ${s.sig} &middot; ${SUBS[s.sub]}</td>
    <td class="r">
      <button class="sm go" title="Carica sulla MAIN UNIT" onclick="cmd('song',${s.id})">&#9654;</button>
      <button class="sm" title="Modifica" onclick="editSong(${s.id})">&#9998;</button>
      <button class="sm del" title="Elimina" onclick="delSong(${s.id})">&#10005;</button>
    </td></tr>`).join('')||'<tr><td class="mut">Nessun brano</td></tr>';
}

function renderPl(){
  const p=lib.playlists[plIdx];
  if(!p){$('plList').innerHTML='<li class="mut">Crea una playlist con "Nuova"</li>';return;}
  const playing=st.playlistId===plIdx;
  $('plList').innerHTML=p.songs.map((id,i)=>{const s=byId(id);if(!s)return'';
    const cur=playing&&st.pos===i;
    return `<li><div class="row"><span class="${cur?'cur':''}">${cur?'&#9654; ':''}<b>${esc(s.name)}</b> <span class="mut">${s.bpm} &middot; ${s.sig}</span></span>
    <span><button class="sm go" onclick="playPl(${i})">&#9654;</button>
    <button class="sm" onclick="movePl(${i},-1)">&#9650;</button>
    <button class="sm" onclick="movePl(${i},1)">&#9660;</button>
    <button class="sm del" onclick="remPl(${i})">&#10005;</button></span></div></li>`}).join('')||'<li class="mut">Playlist vuota</li>';
}

function resetForm(){editId=0;$('sName').value='';$('sBpm').value=100;$('sSig').value='4/4';$('sSub').value=1;$('sBtn').textContent='Aggiungi';$('sCancel').style.display='none';}
function editSong(id){const s=byId(id);editId=id;$('sName').value=s.name;$('sBpm').value=s.bpm;$('sSig').value=s.sig;$('sSub').value=s.sub;$('sBtn').textContent='Salva modifiche';$('sCancel').style.display='';$('sName').focus();window.scrollTo({top:$('sName').offsetTop-90,behavior:'smooth'});}
function saveSong(){
  const name=$('sName').value.trim(),bpm=+$('sBpm').value;
  if(!name){toast('Scrivi il titolo');$('sName').focus();return;}
  if(!(bpm>=30&&bpm<=250)){toast('BPM tra 30 e 250');return;}
  const sig=$('sSig').value,sub=+$('sSub').value;
  if(editId){const s=byId(editId);if(s.sig!==sig)delete s.acc;Object.assign(s,{name,bpm,sig,sub});toast('Brano aggiornato');}
  else{lib.songs.push({id:newId(),name,bpm,sig,sub});toast('Brano aggiunto');}
  resetForm();changed();
}
function delSong(id){
  const s=byId(id);if(!confirm('Eliminare "'+s.name+'"? Verra\' tolto anche dalle playlist.'))return;
  lib.songs=lib.songs.filter(x=>x.id!==id);lib.playlists.forEach(p=>p.songs=p.songs.filter(x=>x!==id));changed();
}

function newPl(){const n=prompt('Nome della nuova playlist');if(!n)return;lib.playlists.push({name:n.trim().slice(0,48),songs:[]});plIdx=lib.playlists.length-1;changed();}
function renPl(){const p=lib.playlists[plIdx];if(!p)return;const n=prompt('Nuovo nome',p.name);if(!n)return;p.name=n.trim().slice(0,48);changed();}
function dupPl(){const p=lib.playlists[plIdx];if(!p)return;lib.playlists.push({name:p.name+' (copia)',songs:[...p.songs]});plIdx=lib.playlists.length-1;changed();}
function delPl(){const p=lib.playlists[plIdx];if(!p||!confirm('Eliminare la playlist "'+p.name+'"? I brani restano in libreria.'))return;lib.playlists.splice(plIdx,1);plIdx=0;changed();}
function addToPl(){const p=lib.playlists[plIdx];if(!p){toast('Prima crea una playlist');return;}const id=+$('addSel').value;if(!id)return;p.songs.push(id);changed();}
function movePl(i,d){const a=lib.playlists[plIdx].songs,j=i+d;if(j<0||j>=a.length)return;[a[i],a[j]]=[a[j],a[i]];changed();}
function remPl(i){lib.playlists[plIdx].songs.splice(i,1);changed();}
function playPl(i){if(dirty){toast('Prima invia le modifiche alla MAIN UNIT');return;}cmd('play',undefined,'&pl='+plIdx+'&pos='+i);}

function parseSub(v){if(!v)return 1;const n=parseInt(v);if(n>=1&&n<=4)return n;const k=SUBS.findIndex(x=>x&&x.toLowerCase()===v.toLowerCase());return k>0?k:1;}
function bulkImport(txt,plName){
  const lines=txt.split(/\r?\n/).map(l=>l.trim()).filter(l=>l&&!l.startsWith('#'));
  const ids=[];let n=0;
  for(const l of lines){
    const f=l.split(/[;\t]|,(?=\s*\d)/).map(x=>x.trim());
    const name=f[0],bpm=parseInt(f[1]);
    if(!name||!(bpm>=30&&bpm<=250))continue;
    let s=lib.songs.find(x=>x.name.toLowerCase()===name.toLowerCase());
    if(!s){s={id:newId(),name:name.slice(0,48),bpm,sig:SIGS.includes(f[2])?f[2]:'4/4',sub:parseSub(f[3])};lib.songs.push(s);n++;}
    ids.push(s.id);
  }
  if(!ids.length){toast('Nessuna riga valida');return;}
  if(plName&&(plName!=='Nuova playlist'||$('bulkPl').checked)){
    const name=plName==='Nuova playlist'?(prompt('Nome della playlist','Nuova playlist')||'Nuova playlist'):plName;
    lib.playlists.push({name,songs:ids});plIdx=lib.playlists.length-1;
  }
  $('bulk').value='';toast(n+' brani nuovi importati');changed();
}

function download(name,data,type){const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([data],{type}));a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000);}
function exportJson(){download('metronomo-libreria.json',JSON.stringify(lib,null,2),'application/json');}
function exportTxt(){const p=lib.playlists[plIdx];if(!p)return;download(p.name+'.txt','# '+p.name+'\n'+p.songs.map(id=>{const s=byId(id);return s?`${s.name};${s.bpm};${s.sig};${s.sub}`:''}).filter(Boolean).join('\n'),'text/plain');}
function importFile(inp){
  const f=inp.files[0];if(!f)return;const rd=new FileReader();
  rd.onload=()=>{
    const txt=rd.result;
    if(f.name.toLowerCase().endsWith('.json')){
      try{const d=JSON.parse(txt);if(!Array.isArray(d.songs))throw 0;
        if(!confirm('Sostituire tutta la libreria con il contenuto di '+f.name+'?'))return;
        lib={songs:d.songs,playlists:d.playlists||[]};plIdx=0;changed();
      }catch(e){toast('File JSON non valido');}
    }else bulkImport(txt,f.name.replace(/\.[^.]+$/,''));
    inp.value='';
  };
  rd.readAsText(f);
}

$('sSig').innerHTML=SIGS.map(s=>`<option ${s==='4/4'?'selected':''}>${s}</option>`).join('');
$('sSub').innerHTML=SUBS.slice(1).map((s,i)=>`<option value="${i+1}">${s}</option>`).join('');
$('sName').addEventListener('keydown',e=>{if(e.key==='Enter')saveSong();});
try{const l=localStorage.getItem('metro_lib');if(l){lib=JSON.parse(l);dirty=!!localStorage.getItem('metro_dirty');}}catch(e){}

// ---- REMOTE CONTROL: copia in tempo reale dello schermo della MAIN UNIT + tocco a distanza ----
const rem={on:false,full:true,timer:0,tile:null};
function remoteOpen(){
  if(!online){toast('MAIN UNIT non collegata');return;}
  $('remote').style.display='flex';rem.on=true;rem.full=true;remLoop();
}
function remoteClose(){rem.on=false;clearTimeout(rem.timer);$('remote').style.display='none';}
function remDecode(b){
  const x=$('remCv').getContext('2d');
  if(!rem.tile)rem.tile=x.createImageData(40,40);
  const d=rem.tile.data;let p=0;
  while(p+4<=b.length){
    const idx=b[p],mode=b[p+1],len=b[p+2]|(b[p+3]<<8);p+=4;let o=0;
    const put=v=>{v=((v&255)<<8)|(v>>8);const r=(v>>11)&31,g=(v>>5)&63,bl=v&31;d[o++]=r<<3|r>>2;d[o++]=g<<2|g>>4;d[o++]=bl<<3|bl>>2;d[o++]=255;};
    if(mode===0){for(let i=0;i<len;i+=2)put(b[p+i]|(b[p+i+1]<<8));}
    else{for(let i=0;i<len;i+=3){const n=b[p+i],v=b[p+i+1]|(b[p+i+2]<<8);for(let k=0;k<n;k++)put(v);}}
    p+=len;
    x.putImageData(rem.tile,(idx%20)*40,Math.floor(idx/20)*40);
  }
}
let remIdle=0;
async function remLoop(){
  if(!rem.on)return;
  if(document.hidden){clearTimeout(rem.timer);rem.timer=setTimeout(remLoop,500);return;}   // scheda nascosta: la MAIN UNIT non viene interrogata
  let wait=0;
  try{
    const r=await fetch(base()+'/api/screen?full='+(rem.full?1:0),{cache:'no-store'});
    if(!r.ok)throw new Error(r.status);
    const b=new Uint8Array(await r.arrayBuffer());
    remDecode(b);
    rem.full=false;$('remStat').textContent='LIVE';
    remIdle=b.length?0:remIdle+1;
    wait=b.length?0:Math.min(40+remIdle*20,200);   // schermo fermo: interroga meno spesso
  }catch(e){rem.full=true;wait=700;$('remStat').textContent='non raggiungibile...';}
  clearTimeout(rem.timer);rem.timer=setTimeout(remLoop,wait);
}
// tocco breve = tap; tenuto premuto 1 secondo = pressione lunga (es. MISURA -> modalita' avanzata)
let remDown=null;
function remPos(e){const r=$('remCv').getBoundingClientRect();return[Math.round((e.clientX-r.left)*800/r.width),Math.round((e.clientY-r.top)*480/r.height)];}
async function remSend(x,y,long){
  try{await fetch(base()+'/api/touch?x='+x+'&y='+y+(long?'&long=1':''),{method:'POST'});}catch(err){}
  remIdle=0;clearTimeout(rem.timer);rem.timer=setTimeout(remLoop,60);   // subito dopo il tocco ricarica lo schermo
}
$('remCv').addEventListener('pointerdown',e=>{
  e.preventDefault();const [x,y]=remPos(e);if(x<0||y<0||x>799||y>479)return;
  try{$('remCv').setPointerCapture(e.pointerId);}catch(err){}
  remDown={x,y,long:false,t:setTimeout(()=>{if(remDown){remDown.long=true;remSend(x,y,true);}},1000)};
});
$('remCv').addEventListener('pointerup',e=>{
  if(!remDown)return;clearTimeout(remDown.t);const d=remDown;remDown=null;
  if(!d.long)remSend(d.x,d.y,false);
});
$('remCv').addEventListener('pointercancel',()=>{if(remDown){clearTimeout(remDown.t);remDown=null;}});
document.addEventListener('keydown',e=>{if(e.key==='Escape'&&rem.on)remoteClose();});
render();
if(PREP){
  $('btnRemote').style.display='none';
  $('secPlay').style.display='none';$('btnPush').style.display='none';$('btnSync').style.display='none';$('btnUp').style.display='none';$('pushNote').style.display='none';
  $('dot').style.display='none';
  // Da una pagina https il browser blocca le chiamate alla MAIN UNIT (http):
  // qui si prepara la libreria e la si esporta, poi la si importa dalla pagina della MAIN UNIT.
  $('base').style.display='none';$('base').nextElementSibling.style.display='none';
  const n=document.createElement('section');
  n.innerHTML='<h2>Modalita\' preparazione</h2><p class="mut">Questa e\' la versione senza collegamento alla MAIN UNIT: crea brani e playlist, poi esporta il .json e importalo dalla pagina della MAIN UNIT. Il modo piu\' semplice resta compilare il foglio Google.</p>';
  document.querySelector('main').prepend(n);
}else{
  $('base').value=location.protocol.startsWith('http')?location.origin:(localStorage.getItem('metro_base')||'http://metronomo.local');
  connect();
}
</script>
</body>
</html>
)rawliteral";
