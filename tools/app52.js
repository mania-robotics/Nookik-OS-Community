// SPDX-License-Identifier: MPL-2.0
;(()=>{
 const en=document.documentElement.lang==='en',t=(de,eng)=>en?eng:de
 const host=$('#controls'),pages=[],tabs=[],cfg=[]
 function el(tag,parent,text,cls){
  const node=document.createElement(tag)
  if(text)node.textContent=text
  if(cls)node.className=cls
  if(parent)parent.append(node)
  return node
 }
 const nav=el('nav',host);nav.id='nav52';nav.ariaLabel=t('Bereiche','Sections')
 const title=el('h1'),status=el('div')
 status.setAttribute('role','status');status.id='status52'
 host.prepend(title,status)
 const names=t(['Start','Begleiter','Mein Tag','Skills','Gerät'],['Home','Companion','My day','Skills','Device'])
 const heads=t(['Mein Nookik','Mein Begleiter','Mein Tag','Skills & Random','Mein Gerät'],['My Nookik','My companion','My day','Skills & Random','My device'])
 const icons=['M3 10L12 3L21 10V21H15V14H9V21H3Z','M12 21C9 18 2 14 2 8A5 5 0 0 1 12 7A5 5 0 0 1 22 8C22 14 15 18 12 21Z','M3 6H21V21H3ZM7 3V8M17 3V8M3 11H21M9 16L11 18L15 14','M3 3H10V10H3ZM14 3H21V10H14ZM3 14H10V21H3ZM14 14H21V21H14Z','M6 2H18V22H6ZM11 18H13']
 const groups=[['#orbit','#caption','.modes','#poseRow','#feelings16','#say','#talk18'],['#lifePanel','#learn13','#journal14'],[],['#rotation38','#news37','nookik-quiz'],['#settings']]
 let current=0,pending52=false
 for(const [i,name] of names.entries()){
  const b=el('button',nav)
  const svg=document.createElementNS('http://www.w3.org/2000/svg','svg')
  svg.setAttribute('viewBox','0 0 24 24');svg.setAttribute('aria-hidden','true')
  const path=document.createElementNS(svg.namespaceURI,'path')
  path.setAttribute('d',icons[i]);svg.append(path);b.append(svg,name)
  b.onclick=()=>show(i,true);tabs.push(b)
  pages.push(groups[i].map(x=>$(x)).filter(Boolean))
 }
 host.insertBefore($('#lifePanel'),$('#learn13'))
 $('#caption').textContent='Companion Intelligence · 9.0.0'
 const play=el('button',$('#lifePanel'),t('Mimik ansehen · 14 s','Preview motion · 14 s'),'cta')
 const hint=el('p',$('#lifePanel'))
 hint.setAttribute('role','status')
 play.onclick=async()=>{
  play.disabled=true
  const result=await send('rotation:demo')
  if(result?.duration!==14250){
   hint.textContent=t('Warte, bis das Gesicht zu sehen ist und Nookik wach ist.','Wait until Nookik is awake and showing its face.')
   play.disabled=false;return
  }
  hint.textContent=t('Schau auf deinen Mini. Er blickt zur Seite, schläft ein und wacht auf.','Watch your Mini look around, fall asleep and wake up.')
  setTimeout(()=>{play.disabled=false;hint.textContent=''},result.duration)
 }
 function card(i,name,desc){
  const n=el('div',null,'','card52')
  if(i===1)host.insertBefore(n,$('#learn13'))
  else host.append(n)
  pages[i].push(n);el('h2',n,name)
  if(desc)el('small',n,desc)
  return n
 }
 function row(parent,label){
  const line=el('div',parent,'','line52');el('span',line,label);return line
 }
 const quick61=el('section')
 status.after(quick61);quick61.hidden=true;pages[0].push(quick61)
 async function launch61(k){
  if(k===2){show(2,true);return}
  if(k===4){show(1,true);diaryPanel61.scrollIntoView({block:'center'});return}
  const response=await send('rotation:launch61'+k)
  status.textContent=response?.opened?t('Weiter auf dem Mini','Continue on Mini'):t('Bitte Menü schließen und Schlafzeit prüfen.','Close the menu and check night hours.')
 }
 const box85=card(4,'Voice · 9.0',t('Am Mini auf dem Startbildschirm jede gewünschte Phrase einzeln anlernen. Erst nach „Jetzt sprechen“ reden. Pro Satz bis zu drei Aufnahmen. Das Gerät speichert Klangmuster dauerhaft bis zum Löschen, keine Tondateien. Danach Zuhören starten, Aktivierungswort sagen, kurz pausieren und innerhalb von 6 Sekunden einen Befehl sprechen.','Teach each German phrase on the Mini home screen after the prompt. Up to three samples per phrase. Patterns persist until erased. No audio files. Start listening, say your wake phrase, pause and speak within 6 seconds.'))
 const phrases85=[t('Aktivierungswort','Wake phrase'),'Wie spät ist es?','Starte das Quiz','Zeig mir die Nachrichten','Wie geht es dir?','Geh schlafen','Wach auf','Sei leiser','Sei lauter']
 const status85=el('p',box85,t('Mikrofon aus','Microphone off'));status85.setAttribute('role','status')
 let gen85=0,live85=false
 function button85(label,op){const b=el('button',box85,label);b.type='button';b.onclick=()=>send85(op,++gen85);return b}
 phrases85.push('Pomodoro','Würfel','Social Quiz',t('Eigener Skill','Custom skill'),'Magic Ball','Münzwurf','Memory','Reaktion','Glücksrad')
 let always90=false,loaded90=false
 const box90=el('div',box85)
 el('h3',box90,t('Dauerhaft zuhören','Always listening'))
 el('p',box90,t('Lokal auf dem Mini, auch nach Neustart und ohne offene App. Nur auf dem Startbildschirm. Zum Abschalten oben auf MIC oder Zzz tippen. Nachtzeiten gelten zusätzlich.','Local on the Mini, even after reboot and without the app. Home screen only. Tap MIC or Zzz to turn off. Night hours also apply.'))
 const quiet90=el('input',el('label',box90,t(' Zusätzliche Ruhezeit',' Extra quiet hours')));quiet90.type='checkbox'
 function hour90(label,value){
  const n=el('input',el('label',box90,label));n.type='time';n.value=value;return n
 }
 const from90=hour90(t('Von','From'),'22:00'),to90=hour90(t('Bis','To'),'06:00')
 const begin90=el('button',box90,t('Dauerbetrieb aktivieren','Enable always listening'))
 const end90=el('button',box90,t('Mikrofon ausschalten','Turn microphone off'))
 begin90.type=end90.type='button'
 const info90=el('p',box90);info90.setAttribute('role','status')
 const fmt90=m=>String(Math.floor(m/60)).padStart(2,'0')+':'+String(m%60).padStart(2,'0')
 begin90.onclick=()=>{
  const vals=[from90,to90].map(n=>n.valueAsNumber/60000)
  if(vals.some(v=>!Number.isInteger(v)||v<0||v>=1440)||vals[0]===vals[1]){info90.textContent=t('Zeiten prüfen','Check time range');return}
  send85('auto90'+Number(quiet90.checked)+vals.map(v=>String(v).padStart(4,'0')).join(''),++gen85)
 }
 end90.onclick=()=>send85('off90',++gen85)
 const progress89=el('p',box85)
 el('p',box85,t('Pro Aktion bis zu drei eigene Formulierungen einsprechen, z. B. „Uhrzeit“ und „Wie spät ist es?“. Für ein eigenes Aktivierungswort die erste Reihe löschen und z. B. „Hey Nuki“ neu einsprechen.','Teach up to three spoken alternatives per action. Clear the first row and train a custom wake phrase.'))
 const say89=el('input',box85);say89.type='checkbox'
 const sayLabel89=el('label',box85,t(' Gesprochenes Okay · außer beim Einschlafen',' Spoken OK · except when falling asleep'));sayLabel89.prepend(say89)
 say89.onchange=()=>send85(say89.checked?'say1':'say0',++gen85)
 const keys85=phrases85.map((v,i)=>{
  const row=el('div',box85),b=button85(v,String(i)),del=button85('×','drop'+i)
  del.setAttribute('aria-label',t('Löschen ','Delete ')+v)
  row.append(b,del);row.hidden=i>=9;return b
 })
 const label86=el('label',box85,t('Empfindlichkeit ','Sensitivity '))
 const sense86=el('select',label86)
 t(['Niedrig','Normal','Hoch'],['Low','Normal','High']).forEach((v,i)=>{el('option',sense86,v).value=i})
 sense86.value='1';sense86.onchange=()=>send85('sense'+sense86.value,++gen85)
 function refresh86(){if(!live85)send85('read',++gen85)}
 button85(t('Zuhören · max. 5 min','Listen · max 5 min'),'listen')
 button85(t('Stopp','Stop'),'stop')
 button85(t('Muster löschen','Erase patterns'),'erase')
 const feedback88=el('div',box85);feedback88.hidden=true
 const ask88=el('strong',feedback88),note88=el('p',box85)
 note88.setAttribute('role','status')
 let token88=0,hide88
 const yes88=button85(t('Richtig','Correct'),'yes'),no88=button85(t('Falsch','Incorrect'),'bad')
 feedback88.append(yes88,no88)
 const fix89=el('select',feedback88);fix89.setAttribute('aria-label',t('Gemeint war','I meant'))
 const fixButton89=el('button',feedback88,t('Korrigieren','Correct target'));fixButton89.type='button'
 fixButton89.onclick=()=>{if(fix89.value)send85('fix'+token88+':'+fix89.value,++gen85)}
 let query89=false
 function vote88(op){
  if(query89)op=op==='yes'?'go':'no'
  feedback88.hidden=true
  send85(op+token88,++gen85)
 }
 yes88.onclick=()=>vote88('yes');no88.onclick=()=>vote88('bad')
 const clear88=button85(t('Anpassungen zurücksetzen','Reset adaptations'),'clear88')
 el('p',box85,t('Richtig macht den Befehl etwas toleranter, Falsch macht ihn strenger. Deine Aufnahmen bleiben erhalten.','Correct slightly increases tolerance. Incorrect makes matching stricter. Samples are retained.'))
 const quality87=el('p',box85),summary87=el('p',box85)
 quality87.setAttribute('role','status')
 const reset87=button85(t('Statistik zurücksetzen','Reset statistics'),'reset87')
 function stop85(){if(always90){++gen85;live85=false;return}if(live85)send85('stop',++gen85)}
 async function send85(op,g){
  if(g!==gen85)return
  if(!/^(yes|bad|fix)/.test(op)&&!op.startsWith("drop")&&!['stop','erase','read','off90'].includes(op)&&live85)return send85('read',g)
  live85=true
  try{
   const [mask,on,id,armed,ready,counts,sense,noise,threshold,quality,wakes,commands,rejected,expired,pending,nonce,installed,extra,query,spoken,enabled90,listening90,q90,a90,b90,quietNow90]=(await exchange62('vc85:'+op)).vc85
   if(g!==gen85)return
   live85=!!on;always90=!!enabled90
   if(!loaded90||enabled90){loaded90=true;from90.value=fmt90(a90);to90.value=fmt90(b90);quiet90.checked=!!q90}
   begin90.disabled=!!on||always90;from90.disabled=to90.disabled=quiet90.disabled=always90
   info90.textContent=!always90?t('Dauerbetrieb aus','Always listening off'):listening90?t('Mikrofon aktiv · lokal','Microphone active · local'):quietNow90?t('Pause · Ruhezeit oder Uhrzeit fehlt','Paused · quiet hours or clock unavailable'):t('Pause · warte auf Startbildschirm oder Audioende','Paused · waiting for home screen or audio')
   toggle84.disabled=always90
   reset87.disabled=clear88.disabled=!!on
   query89=!!query
   say89.checked=!!spoken;say89.disabled=!!on
   yes88.textContent=query?t('Starten','Start'):t('Richtig','Correct')
   no88.textContent=query?t('Nein','No'):t('Falsch','Incorrect')
   fix89.hidden=fixButton89.hidden=!!query
   feedback88.hidden=!pending
   if(pending){
    ask88.textContent=(query?t('Meinst du ','Did you mean '):t('Richtig erkannt? ','Recognized correctly? '))+phrases85[pending]+' '
    if(nonce!==token88){
     fix89.replaceChildren();el('option',fix89,t('Gemeint war …','I meant …')).value=''
     phrases85.forEach((v,i)=>{if(i&&i!==pending&&(i<9||(installed&(1<<(i-9)))))el('option',fix89,v).value=i})
     token88=nonce;clearTimeout(hide88);note88.textContent=''
     hide88=setTimeout(()=>{feedback88.hidden=true},30000)
    }
   }
   if(/^(yes|bad|fix)/.test(op))note88.textContent=t('Danke, Rückmeldung gespeichert.','Thanks, feedback saved.')
   else if(op==='clear88')note88.textContent=t('Anpassungen zurückgesetzt.','Adaptations reset.')
   else if(op!=='read')note88.textContent=''
   const grades=t(['','Gut','Brauchbar','Zu kurz · länger sprechen','Zu lang · kürzer sprechen','Übersteuert · Abstand erhöhen','Zu leise · näher sprechen'],['','Good','Usable','Too short · speak longer','Too long · shorten','Clipping · move away','Too quiet · move closer'])
   quality87.textContent=(ready?t('Umgebungspegel ','Noise level ')+noise+t(' · Schwelle ',' · Threshold ')+threshold:'')+(quality?t(' · Aufnahme · ',' · Sample · ')+grades[quality]:'')
   summary87.textContent=t('Seit Neustart oder Reset · Aktivierungen ','Since boot or reset · Wakes ')+wakes+t(' · Befehle erkannt ',' · Commands recognized ')+commands+t(' · Verworfen ',' · Rejected ')+rejected+t(' · Zeitfenster abgelaufen ',' · Expired ')+expired
   sense86.value=String(sense);sense86.disabled=!!on
   let trained89=0,total89=0,examples89=0
   keys85.forEach((b,i)=>{
    const present=i<9||!!(installed&(1<<(i-9)))
    b.parentElement.hidden=!present
    const n=((i<9?counts:extra)>>(2*(i%9)))&3
    if(present){total89++;examples89+=n;if(n)trained89++}
    b.disabled=always90||!!on||n>=3;b.textContent=phrases85[i]+' · '+n+'/3'})
   progress89.textContent=trained89+' / '+total89+t(' angelernt · ',' trained · ')+examples89+t(' Beispiele',' samples')
   status85.textContent=on?(!ready?t('Kalibriere · kurz still bleiben…','Quiet please…'):armed?t('Befehl sagen','Say command'):t('Jetzt sprechen','Speak now')):id===-5?t('Nicht gespeichert · erneut versuchen','Not saved · retry'):id===-4?t('Speicher voll oder Schreibfehler','Storage full or write failed'):id===-2?t('Gelernt · Mikrofon aus','Learned · Mic off'):id>0?phrases85[id]+' ✓':t('Mikrofon aus','Mic off')
   if(always90&&!on)status85.textContent=t('Mikrofon pausiert','Microphone paused')
   if((on||always90)&&!document.hidden)setTimeout(()=>send85('read',g),always90?1200:500)
  }catch{if(g===gen85){live85=false;status85.textContent=t('Startbildschirm, Verbindung und Lernmuster prüfen.','Check home screen, connection and patterns.')}}
 }
 document.addEventListener('visibilitychange',()=>{if(document.hidden)stop85();else if(box90.getClientRects().length)refresh86()})
 window.addEventListener('pagehide',stop85)
 const voice84=card(4,t('Mikrofon testen','Microphone test'),t('20 Sekunden · Zuerst 2 Sekunden ruhig bleiben, dann sprechen. Keine Speicherung. Wiedergabe beendet den Test.','20 seconds · Stay quiet for two seconds, then speak. No storage. Playback ends the test.'))
 const meter84=el('progress',voice84);meter84.max=100;meter84.value=0;meter84.style.width='100%';meter84.setAttribute('aria-label',t('Pegel','Level'))
 const status84=el('p',voice84,t('Mikrofon aus','Microphone off'))
 const toggle84=el('button',voice84,t('Test starten','Start test'));toggle84.type='button'
 let session84=0,active84=false
 function close84(){
  if(!active84)return
  ++session84;active84=false;meter84.value=0
  toggle84.textContent=t('Test starten','Start test')
  const id=session84
  status84.textContent=t('Stoppe …','Stopping…')
  exchange62('mic84:stop').then(r=>{if(id===session84)status84.textContent=r.mic84?.[5]===0?t('Mikrofon aus','Microphone off'):t('Stopp prüfen','Check stop')}).catch(()=>{if(id===session84)status84.textContent=t('Keine Bestätigung. Zeitlimit 20 s.','No confirmation. 20 s limit.')})
 }
 async function poll84(cmd,id){
  try{
   const [on,level,floor,peak,voice,err,ready]=(await exchange62('mic84:'+cmd)).mic84
   if(session84!==id)return
   if(!on){
    active84=false;meter84.value=0;toggle84.textContent=t('Test starten','Start test')
    status84.textContent=t(['Mikrofon aus','Eingang nicht verfügbar','Audio belegt oder Ruhezeit','Kein Audiosignal','Abschaltung prüfen'],['Microphone off','Input unavailable','Audio busy or quiet time','No audio data','Check shutdown'])[err];return
   }
   meter84.value=Math.min(100,Math.sqrt(level/32768)*150)
   status84.textContent=(ready?(voice?t('Mögliche Sprache','Possible speech'):t('Umgebung','Background')):t('Kalibriere …','Calibrating…'))+' · '+level+' / '+floor+' · Peak '+peak
   setTimeout(()=>{if(session84===id)poll84('read',id)},500)
  }catch{if(session84===id)close84()}
 }
 toggle84.onclick=()=>{if(active84)return close84();active84=true;toggle84.textContent=t('Mikrofon stoppen','Stop microphone');poll84('start',++session84)}
 document.addEventListener('visibilitychange',()=>{if(document.hidden)close84()})
 window.addEventListener('pagehide',close84)
 const diag=card(4,t('Health Monitor · 9.0.0','Health Monitor · 9.0.0'),t('Lokale Messwerte seit dem Start. Die letzte Phase ist ein Hinweis auf den Zeitpunkt, keine Fehlerursache.','Local readings since startup. The last phase indicates timing only.'))
 const badge82=el('strong',diag,t('Noch keine Messung','Awaiting data'))
 badge82.style.cssText='display:block;margin:12px 0;font-size:18px'
 const progress82=el('progress',diag)
 progress82.max=259200;progress82.value=0;progress82.style.width='100%'
 progress82.setAttribute('aria-label',t('72-Stunden-Test','72-hour test'))
 const test82=el('p',diag)
 const live82=el('button',diag,t('Live starten','Start live'))
 const save82=el('button',diag,t('Bericht speichern','Save report'))
 live82.type=save82.type='button';save82.disabled=true
 let timer82=null,snapshot82=null
 function stop82(){
  clearInterval(timer82);timer82=null;live82.textContent=t('Live starten','Start live')
 }
 live82.onclick=()=>{
  if(timer82){stop82();return}
  live82.textContent=t('Live stoppen · 10 s','Stop live · 10 s')
  timer82=setInterval(()=>{if(!document.hidden&&!refresh.disabled)refresh.click()},10000)
  refresh.click()
 }
 save82.onclick=()=>{
  if(!snapshot82)return
  const link=document.createElement('a')
  link.download='Nookik-Health-8.2.json'
  link.href=URL.createObjectURL(new Blob([JSON.stringify(snapshot82,null,2)],{type:'application/json'}))
  link.click();setTimeout(()=>URL.revokeObjectURL(link.href),30000)
 }
 const refresh=el('button',diag,t('Messwerte abrufen','Read diagnostics'))
 refresh.type='button'
 const result=el('div',diag)
 result.setAttribute('role','status')
 refresh.onclick=async()=>{
  refresh.disabled=true
  try{
   const {diag802:a,health82:h}=await exchange62('rotation:diag802')
   if(!Array.isArray(h)||h.length!==9||!h.every(Number.isSafeInteger))throw Error()
   if(!Array.isArray(a)||a.length!==21||!a.every(Number.isSafeInteger))throw Error()
   result.replaceChildren()
   const metric=(name,value)=>el('p',result,name+' · '+value)
   const kb=n=>Math.floor(n/1024)+' KiB'
   const phases=t(['unbekannt','Start','Speicher','Touch und Audio','Netz und Uhr','Menü','Lokale App','Erweiterungen','Anzeige und Verhalten'],['unknown','Startup','Storage','Touch and audio','Network and clock','Menu','Local app','Extensions','Display and behavior'])
   metric(t('Laufzeit','Uptime'),Math.floor(a[0]/3600)+' h '+Math.floor(a[0]%3600/60)+' min '+a[0]%60+' s')
   metric(t('Startgrund / Starts seit RTC-Reset','Reset reason / boots since RTC reset'),a[1]+(a[1]===4?' (Panic)':'')+' / '+a[2])
   metric(t('Vorherige Phase','Previous phase'),phases[a[3]]+' · ≈ '+a[4]+' s')
   metric(t('RAM frei / Start / Minimum','RAM free / start / low'),[a[6],a[5],a[7]].map(kb).join(' / '))
   metric(t('Größter Block / Tiefstwert','Largest block / sampled low'),kb(a[8])+' / '+kb(a[9]))
   metric('PSRAM',kb(a[10]))
   metric(t('Touchfehler · Lesen / Kurzlesung / Quittung','Touch errors · read / short / ACK'),a.slice(11,14).join(' / '))
   metric(t('Fehler in Folge / Touch-Resets / Startwiederholungen','Streak / touch resets / boot retries'),[a[14],a[15],a[20]].join(' / '))
   metric(t('WLAN-Abbrüche','Wi-Fi drops'),a[16])
   metric('mDNS', (a[17]?t('angemeldet','registered'):t('inaktiv','inactive'))+' · '+a[18]+t(' Fehlversuche',' failures'))
   metric(t('Längste Schleifenpause','Longest loop interval'),a[19]+' ms')
   const [elapsed,flags,verdict,lowPS,windows,count,reason,stage,seconds]=h
   const critical=a[6]<24576||a[8]<8192||a[14]>=3
   const warning=flags||a[14]||[4,5,6,7,9].includes(a[1])
   badge82.textContent=critical?t('🔴 Eingriff nötig','🔴 Action needed'):warning?t('🟠 Auffällig','🟠 Review'):t('🟢 Stabil','🟢 Stable')
   progress82.value=elapsed
   test82.textContent='72 h · '+(verdict===1?t('ohne Auffälligkeit','no warnings'):verdict===2?t('mit Hinweisen','review warnings'):Math.floor(elapsed/3600)+' h '+Math.floor(elapsed%3600/60)+' min')+t(' seit Start',' since boot')
   metric(t('5-Minuten-Fenster','5-minute windows'),windows)
   metric(t('PSRAM Minimum','PSRAM low'),kb(lowPS))
   if(flags&1)metric('RAM',t('Reserve war knapp','Low reserve recorded'))
   if(flags&6)metric(flags&2?(flags&4?'RAM + PSRAM':'RAM'):'PSRAM',t('Freier Speicher sank mehrfach. Mögliches Leck prüfen.','Repeated decline. Check for possible leak.'))
   if(flags&16)metric(t('Messlücke','Sampling gap'),'> 60 s')
   if(critical)metric(t('Prüfen','Check'),a[14]>=3?'Touch':'RAM')
   const resetName=n=>n===4?t('Programmabsturz','Panic'):n===9?t('Spannungseinbruch','Brownout'):[5,6,7].includes(n)?t('Zeitüberschreitung','Watchdog'):String(n)
   metric(t('Fehlerstarts seit RTC-Reset','Fault boots since RTC reset'),count)
   if(count)metric(t('Letzter Fehler','Last fault'),resetName(reason)+' · '+phases[stage]+' · '+seconds+' s')
   snapshot82={version:'9.0.0',source:'M02',uptimeSeconds:a[0],freeBytes:a[6],minFreeBytes:a[7],largestBlock:a[8],psramFreeBytes:a[10],lowPS,windows,elapsedSeconds:elapsed,flags,verdict,faults:count,lastFault:{reason,stage,seconds},touchResets:a[15],wifiDrops:a[16],maxLoopMs:a[19]}
   save82.disabled=false
  }catch{stop82();save82.disabled=true;badge82.textContent=t('⚪ Keine aktuellen Daten','⚪ No current data');result.textContent=t('Abruf fehlgeschlagen. Verbindung und Kopplung prüfen.','Read failed. Check connection and pairing.')}
  finally{refresh.disabled=false}
 }
 const panel61=card(4,t('Nutzerprofil','User profile'))
 const reload61=profiles61(panel61,t,async data=>{
  const result=await send('rotation:profile61'+(data?data.join('/'):''))
  if(result?.profile61)shortcuts61(quick61,t,result.profile61[0],launch61)
  if(data&&result?.profile61){await sync();await motion51(false)}
  return result?.profile61
 })
 const ncpPanel=el('div',null,'','card52')
 host.insertBefore(ncpPanel,panel61);pages[4].push(ncpPanel)
 const robotics=el('div',null,'','card52')
 host.insertBefore(robotics,ncpPanel);pages[4].push(robotics)
 el('h2',robotics,'Open Robotics API · 1.0')
 el('p',robotics,t('15 Minuten im lokalen Netz. Status und Gerätefunktionen sind enthalten. Nur mit vertrauten Geräten teilen. Bei Kids oder pausiertem Social gesperrt.','15 minutes on the local network. Includes status and capabilities. Share only with trusted devices. Blocked for Kids or paused Social.'))
 const grant64=t(['Gefühle lesen','Persönlichkeit lesen','Ereignisse empfangen (nur im Gesicht)'],['Read emotions','Read personality','Receive events (face mode only)']).map(name=>{
  const label=el('label',robotics),box=el('input',label);box.type='checkbox';el('span',label,name);return box
 })
 const result64=el('p',robotics),secret64=el('input',robotics)
 secret64.readOnly=true;secret64.hidden=true;secret64.autocomplete='off';secret64.setAttribute('aria-label',t('Einmalig angezeigter Sitzungsschlüssel','Session key shown once'))
 let wipe64
 for(const [op,label] of [['open',t('Neu freigeben','New session')],['status','Status'],['stop',t('Widerrufen','Revoke')]]){
  const btn=el('button',robotics,label);btn.type='button'
  btn.onclick=async()=>{
   if(op==='open'&&!confirm(t('Neue Freigabe erstellen? Die bisherige endet.','Create access and replace any existing session?')))return
   secret64.hidden=true;secret64.value='';clearTimeout(wipe64)
   try{
    const mask=grant64.reduce((s,n,i)=>s+(n.checked?1<<i:0),0)
    const r=await exchange62('access64:'+op+(op==='open'?mask:''))
    if(!Number.isInteger(r.seconds))throw Error()
    if(r.session){
     secret64.value=r.session;secret64.hidden=false
     wipe64=setTimeout(()=>{secret64.hidden=true;secret64.value=''},60000)
    }
    if(r.grants!==undefined)grant64.forEach((n,i)=>n.checked=!!(r.grants&(1<<i)))
    result64.textContent=r.seconds?t('Restzeit bei Abfrage ','Remaining at query ')+r.seconds+' s':t('Deaktiviert','Disabled')
   }catch{result64.textContent=t('Nicht bestätigt. Kopplung und Profil prüfen.','Not confirmed. Check pairing and profile.')}
  }
 }
 const cfg62={touch:3,invites:5,drink:10,break:11,quiz:12,call:13,appointment:14}
 const path62={profile:'profile61',night:'night',activities:'hobby',traits:'traits63'}
 async function exchange62(c){
  if(!key)throw Error('pair')
  const response=await fetch('/v1',{method:'POST',headers:{'X-Nookik':c,'X-Device-Key':key},signal:AbortSignal.timeout(15000)})
  if(!response.ok)throw Error('device')
  return response.json()
 }
 NCP62.receiver(ncpPanel,t,{
  async read(keys){
   const data={},s=await exchange62('state')
   if(s.busy||s.talk)throw Error('busy')
   const cfg=keys.some(k=>k in cfg62)?(await exchange62('rotation:cfg')).cfg:[]
   for(const k of keys){
    if(k==='persona74')data[k]=(await exchange62('rotation:persona74')).persona74
    else if(k in cfg62)data[k]=cfg[cfg62[k]]
    else if(k in path62){
     const x=await exchange62('rotation:'+path62[k])
     data[k]=k==='activities'?x.life58.slice(0,2):k==='profile'?x.profile61:k==='traits'?x.traits63:x.night
    }else data[k]=k==='volume'?s.volume:s.voiceEN
   }
   return data
  },
  async put(k,v){
   if(k==='persona74')await exchange62('rotation:persona74'+v.map(x=>x.toString(16).padStart(2,'0')).join(''))
   else if(k in cfg62)await exchange62('rotation:cfg'+cfg62[k]+'/'+v)
   else if(k in path62)await exchange62('rotation:'+path62[k]+v.join('/'))
   else if(k==='volume')await exchange62('volume='+v)
   else if(k==='language')await exchange62('voice='+(v?'en':'de'))
  },
  finish(){reload61();send('state')}
 },()=>show(4,false))
 const care=card(1,t('Verhalten','Behaviour'))
 const evolution75=evolutionPanel75(card(1,t('Persönlichkeitstagebuch','Personality journal')),t,async action=>(await exchange62('rotation:evo75'+action)).evo75)
 const bond=card(1,t('Wir zwei','Our bond'),t('Jede gemeinsame Aktivität zählt einmal am Tag. Pausen kosten nichts.','Each activity counts once a day. Breaks never cost progress.'))
 const summary=el('p',bond),next=el('small',bond),actions=row(bond,'')
 const saveBond=el('button',actions,t('Speichern','Save')),eraseBond=el('button',actions,t('Vergessen','Forget'),'erase52')
 const refreshBond=el('button',actions,t('Aktualisieren','Refresh'))
 let readingBond=false
 async function readBond(action=''){
  if(readingBond||!key)return
  readingBond=true;actions.inert=true
  try{
   const result=await send('rotation:bond'+action)
   if(!result?.bond)throw Error()
   const [level,days,count,goal,total,keep,ritual,error]=result.bond
   const stage=t(['Neu','Vertraut','Freund','Enger Freund','Weggefährte'],['New','Familiar','Friend','Close friend','Companion'])[level]
   summary.textContent=stage+' · '+days+(days===1?t(' Tag · ',' day · '):t(' Tage · ',' days · '))+count+(count===1?t(' Moment',' moment'):t(' Momente',' moments'))
   next.textContent=(goal?t('Nächstes Ziel · ','Next goal · ')+goal+t(' Tage / ',' days / ')+total+t(' Momente',' moments'):t('Schön, dass es uns gibt!','Glad we’re a team!'))+
    (ritual>=0?t(' · Heute: ',' · Today: ')+t(['Dein Zug','Teamquiz','Grußkarte'],['Your turn','Team quiz','Shared card'])[ritual]:'')+
    (error?t(' · Speicherfehler',' · Storage error'):keep?t(' · Lokal gespeichert',' · Saved locally'):t(' · Bis zum Neustart',' · Until restart'))
   saveBond.hidden=!!keep
  }catch{summary.textContent=t('Bitte am Mini das Menü schließen und aktualisieren.','Close the menu on Mini and refresh.');next.textContent=''}
  finally{actions.inert=false;readingBond=false}
 }
 saveBond.onclick=()=>readBond('-save')
 eraseBond.onclick=()=>{if(confirm(t('Nur unsere Beziehung löschen?','Clear our bond only?')))readBond('-clear')}
 refreshBond.onclick=()=>readBond()
 const rhythm=card(1,t('Tagesrhythmus','Daily rhythm'))
 const memory=card(1,t('Lokales Gedächtnis','Local memory'),t('Ohne Speichern nur bis zum Neustart.','Unsaved learning lasts until restart.'))
 const night=card(2,t('Nachtzeiten','Night hours'),t('Berliner Zeit · Im Schlaf pausiert Random.','Berlin time · Random pauses during sleep.'))
 const nightInputs=t(['Schlafen ab','Aufstehen um','Aktiv'],['Bedtime','Wake time','Enabled']).map((name,i)=>{
  const e=el('input',row(night,name));e.type=i===2?'checkbox':'time';e.ariaLabel=name;return e
 })
 const saveNight=el('button',night,t('Nachtzeiten speichern','Save night hours'),'cta')
 const nightStatus=el('small',night)
 nightStatus.setAttribute('role','status')
 async function nightSync(write){
  if(night.inert)return
  const [a,b,on]=nightInputs
  const start=a.valueAsNumber/60000,end=b.valueAsNumber/60000
  if(write&&(!Number.isInteger(start)||!Number.isInteger(end)||start===end)){
   nightStatus.textContent=t('Bitte zwei verschiedene Zeiten wählen.','Choose two different times.');return
  }
  night.inert=true
  try{
   const data=await send('rotation:night'+(write?[start,end,+on.checked].join('/'):''))
   if(!data?.night)throw Error()
   a.valueAsNumber=60000*data.night[0];b.valueAsNumber=60000*data.night[1];on.checked=!!data.night[2]
   nightStatus.textContent=write?t('Gespeichert','Saved'):''
  }catch{nightStatus.textContent=t('Bitte Menü schließen und erneut versuchen.','Close the menu and retry.')}
  finally{night.inert=false}
 }
 saveNight.onclick=()=>nightSync(true)
 const day=card(2,t('Erinnerungen','Reminders'),t('Berliner Zeit · Änderungen werden direkt am Mini gespeichert.','Berlin time · Changes are saved directly on your Mini.'))
 const options=card(2,t('Ausgabe','Feedback'))
 const device=card(4,t('Am Mini öffnen','Open on Mini'),t('Den letzten Schritt bestätigst du auf dem Display.','Confirm the last step on the display.'))
 const tools=card(3,t('Auf dem Mini','On your Mini'))
 const period=el('p',rhythm)
 function field(parent,id,label,choices){
  const line=row(parent,label)
  const input=el(choices?'select':'input',line)
  if(choices)choices.forEach((s,i)=>input.add(new Option(s,i)))
  else input.type='checkbox'
  input.ariaLabel=label
  input.onchange=()=>sync(id,choices?+input.value:+input.checked)
  cfg[id]={input,line,draw:v=>{if(choices)input.value=v;else input.checked=!!v}}
 }
 field(care,0,t('Profil','Profile'),t(['Spielen','Mein Tag','Kontakt'],['Play','My day','Contact']))
 field(care,1,t('Ruhemodus','Quiet mode'))
 field(care,2,t('Große Schrift','Large text'))
 field(care,5,t('Spieleinladungen','Game invitations'))
 field(options,3,t('Sprache bei Berührung stumm','Mute touch speech'))
 field(options,4,t('Hoher Kontrast','High contrast'))
 field(rhythm,6,t('Impulse','Prompts'),t(['Aus','Selten','Normal'],['Off','Fewer','Normal']))
 field(rhythm,7,t('Jetzt Ruhe','Quiet now'))
 const periods=t(['Morgen','Mittag','Nachmittag','Abend'],['Morning','Midday','Afternoon','Evening'])
 t(['Trinken','Pause','Quiz','Anrufen','Termin'],['Drink','Break','Quiz','Call','Appointment']).forEach((label,i)=>{
  const line=row(day,label);line.classList.add('time52')
  const time=el('input',line);time.type='time';time.ariaLabel=label
  const mode=el('select',line);mode.ariaLabel=label+t(' Häufigkeit',' frequency')
  t(['Aus','Einmal','Täglich'],['Off','Once','Daily']).forEach((s,n)=>mode.add(new Option(s,n)))
  const info=el('small',line,t('Am Mini bestätigen','Confirm on Mini'))
  mode.onchange=time.onchange=()=>{
   if(!time.value||!time.validity.valid)return sync()
   const [h,m]=time.value.split(':').map(Number)
   sync(10+i,1440*Number(mode.value)+h*60+m)
  }
  cfg[10+i]={draw:v=>{
   info.hidden=v>=0;time.hidden=mode.hidden=v<0
   if(v<0)return
   mode.value=Math.floor(v/1440)
   time.value=[Math.floor(v%1440/60),v%60].map(n=>String(n).padStart(2,'0')).join(':')
  }}
 })
 t(['Rhythmus','Spielvorlieben','Lokale Teams'],['Rhythm','Game preferences','Local teams']).forEach((name,i)=>{
  const line=row(memory,name),save=el('button',line,t('Speichern','Save')),clear=el('button',line,t('Vergessen','Forget'),'erase52')
  save.onclick=()=>sync(15+i,1)
  clear.onclick=()=>{if(confirm(name+t(' auf diesem Mini löschen?',' · erase on this Mini?')))sync(15+i,0)}
  cfg[15+i]={draw:v=>{save.disabled=!!v;save.textContent=v?t('Gespeichert','Saved'):t('Speichern','Save')}}
 })
 for(const [id,label] of [[4,t('WLAN','Wi-Fi')],[7,t('Firmwareupdate','Firmware update')],[44,t('Datenschutz & Zurücksetzen','Privacy & reset')],[22,t('Installierte Skills','Installed skills')],[14,'Nookik Social']]){
  if(id===14&&$('#news37').hidden)continue
  const b=el('button',row(id===22?tools:device,label),t('Öffnen ›','Open ›'))
  b.ariaLabel=label;b.onclick=()=>sync(18,id)
 }
 let values
 function draw(a){
  values=a
  cfg.forEach((f,i)=>f.draw(a[i]))
  cfg[7].line.hidden=a[8]<0
  period.textContent=t('Lieblingszeit · ','Favourite time · ')+(periods[a[9]]||t('noch offen','still learning'))
 }
 async function sync(id,value){
  if(pending52||!key)return
  pending52=true
  if(id===7)value+=values[8]*2
  status.textContent=t('Abgleich mit Mini …','Syncing with Mini …')
  for(const n of host.querySelectorAll('.card52'))if(n!==night)n.inert=true
  try{
   const result=await send('rotation:cfg'+(id===undefined?'':id+'/'+value))
   if(!Array.isArray(result?.cfg)||result.cfg.length!==18)throw Error()
   draw(result.cfg)
   status.textContent=id===undefined?'':id===18?t('Weiter auf dem Mini','Continue on Mini'):t('Übernommen ✓','Applied ✓')
  }catch{
   if(values)draw(values)
   status.textContent=t('Bitte Menü am Mini schließen und erneut laden.','Close the menu on your Mini and retry.')
  }finally{
   pending52=false
   for(const n of host.querySelectorAll('.card52'))if(n!==night)n.inert=!values
  }
 }
 const body=card(1,t('Körpersprache','Body language'),t('Tippe auf eine Geste. Schau auf deinen Mini.','Choose a gesture and watch your Mini.'))
 const reasons60={
  night:t('Nachtzeit aktiv. Nach dem Aufwachen erneut versuchen.','Night hours active. Retry after waking.'),
  away:t('Unter Persönlichkeit „Ich bin da“ wählen.','Choose “I’m here” in Personality.'),
  quiet:t('Unter Verhalten den Ruhemodus ausschalten.','Turn off quiet mode in Behaviour.'),
  motion:t('Eigenbewegung auf Sanft oder Lebendig stellen.','Set idle motion to Gentle or Lively.'),
  energy:t('Zu wenig Energie. Lass Nookik ausruhen.','Low energy. Let Nookik rest.'),
  menu:t('Schließe das offene Menü oder Spiel am Mini.','Close the menu or game on the Mini.'),
  busy:t('Nookik ist beschäftigt. Warte kurz und versuche es erneut.','Nookik is busy. Wait and try again.')
 }
 gestures59(body,t,async k=>{
  const result=await send('rotation:body'+k)
  return result?.duration===(k>=7?7200:2400)?true:
   reasons60[result?.blocked]||t('Mini und WLAN prüfen. Erneut verbinden.','Check Mini and Wi-Fi. Reconnect.')
 })
 const hobbies=controls58(card(1,t('Eigenleben','Autonomous life')),t,async arg=>(await send('rotation:hobby'+arg))?.life58)
 const environment=environment56(card(1,t('Umgebung','Surroundings')),t,send)
 const initiative=controls54(t,card(1,t('Eigeninitiative','Initiative')),async data=>(await send('rotation:init54'+(data?data.join('/'):'')))?.init54)
 const diaryPanel61=card(1,t('Erinnerungen','Memories'))
 const diary=diary53(t,diaryPanel61,async cmd=>(await send('rotation:diary'+cmd))?.diary)
 const finder81=el('div',null,'','finder81')
 const query81=el('input',finder81)
 query81.type='search'
 query81.placeholder=t('Einstellung suchen','Find a setting')
 query81.setAttribute('aria-label',query81.placeholder)
 const matches81=el('div',finder81)
 matches81.setAttribute('aria-live','polite')
 title.after(finder81)
 const normalize81=s=>s.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'').trim()
 function clear81(){query81.value='';matches81.replaceChildren()}
 query81.onkeydown=e=>{
  if(e.key==='Escape')clear81()
  if(e.key==='Enter'){e.preventDefault();matches81.querySelector('button')?.click()}
 }
 query81.oninput=()=>{
  matches81.replaceChildren()
  const term=normalize81(query81.value)
  if(!term)return
  const hits=new Set()
  pages.forEach((nodes,i)=>nodes.forEach(n=>{
   if(n.hidden||hits.has(n)||hits.size>=8)return
   const labels=[...n.querySelectorAll('h2,h3,summary,label,legend,strong')].filter(x=>!x.closest('[hidden]'))
   const hit=labels.find(x=>normalize81(x.textContent).includes(term))
   if(!hit)return
   hits.add(n)
   const b=el('button',matches81,names[i]+' › '+hit.textContent.trim().slice(0,56))
   b.type='button'
   b.onclick=()=>{
    show(i,true)
    for(let p=hit;p&&p!==host;p=p.parentElement)if(p.tagName==='DETAILS')p.open=true
    hit.tabIndex=-1;hit.focus({preventScroll:true});hit.scrollIntoView({block:'center'})
    hit.classList.add('found81');setTimeout(()=>hit.classList.remove('found81'),2400)
   }
  }))
  if(!hits.size)el('p',matches81,t('Keine passende Einstellung.','No matching setting.'))
 }
 function show(i,read){
  clear81()
  if(i!==4){stop82();close84();stop85()}else refresh86()
  current=i;title.textContent=heads[i];status.textContent=''
  pages.forEach((nodes,n)=>{
   nodes.forEach(x=>x.classList.toggle('off52',n!==i))
   tabs[n].setAttribute('aria-current',n===i?'page':'false')
  })
  if(read){if(i===4)reload61();window.scrollTo(0,0);if(i===2)nightSync(false);if(i===1||i===2)sync();if(i===1){evolution75.run();readBond();diary();initiative();environment();hobbies()}}
 }
 let seen43=false
 const watch=new MutationObserver(()=>{
  if(host.hidden){values=null;quick61.hidden=true;delete quick61.dataset.loaded;show(0,false)}
  else if(!quick61.dataset.loaded&&key){quick61.dataset.loaded='1';reload61();if(location.hash==='#ncp62')show(4,false)}
  if(!host.hidden&&incoming43&&current===0&&!seen43){seen43=true;show(4,false)}
 })
 watch.observe(host,{attributes:true,attributeFilter:['hidden']})
 show(incoming43?4:0,false)
})()
