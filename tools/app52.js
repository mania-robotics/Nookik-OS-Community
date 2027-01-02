// SPDX-License-Identifier: MPL-2.0
globalThis.brain120=function(root,t,context){
 const base='http://127.0.0.1:18920',local=location.origin===base
 const box=document.createElement('details');root.append(box)
 box.style.cssText='padding:16px;border:1px solid #43858b;border-radius:20px;margin:12px 0;background:#112437;color:#e3fcff;text-align:left'
 function add(tag,text,parent=box){
  const n=document.createElement(tag);parent.append(n);n.textContent=text||''
  n.style.cssText='display:block;width:100%;margin:9px 0;white-space:pre-wrap;overflow-wrap:anywhere;box-sizing:border-box;font:inherit;line-height:1.45'
  if(/^(button|textarea|input|select)$/.test(tag))n.style.cssText+=';padding:11px;border:1px solid #4d838e;border-radius:12px;background:#193b50;color:white'
  return n
 }
 add('summary',t('KI · Mit Nookik sprechen (Text)','AI · Chat with Nookik'))
 add('p',t('Textdialog auf dem Mac mit Home Brain. Keine Sprachaufnahme. Antworten können falsch sein.','Text chat on the Mac running Home Brain. No recording. Answers can be wrong.'))
 const mode=add('select');mode.setAttribute('aria-label',t('Betriebsart','Mode'))
 for(const [k,v] of [['off','Offline'],['local','Mac · Qwen3 4B'],['cloud','Cloud · OpenAI']]){let o=new Option(v,k);mode.add(o)}
 const code=add('input');code.type='password';code.autocomplete='off';code.placeholder=t('Code vom Mac · 127.0.0.1:18920','Mac code · 127.0.0.1:18920')
 if(local)code.remove()
 function choice(label){
  const row=add('label'),n=add('input','',row);n.type='checkbox';n.style.cssText='width:auto;margin-right:8px';row.append(label);return n
 }
 const share=choice(t('Stimmung und Persönlichkeit einbeziehen','Include mood and personality'))
 const consent=choice(t('Diese Nachricht und Sitzungsverlauf an OpenAI senden','Send this message and session history to OpenAI'))
 const status=add('p');status.setAttribute('role','status')
 const log=add('div');log.setAttribute('role','log');log.style.maxHeight='290px';log.style.overflowY='auto'
 const input=add('textarea');input.maxLength=700;input.placeholder=t('Was möchtest du wissen?','Ask me something')
 const send=add('button',t('Senden','Send'));send.style.background='#006765'
 const clear=add('button',t('Gespräch löschen','Clear conversation'))
 let session=crypto.randomUUID(),controller
 function reset(){
  if(controller)controller.abort()
  const old=session;session=crypto.randomUUID()
  if(local||code.value)request('clear',{session:old}).catch(()=>{})
  consent.parentNode.style.display=mode.value==='cloud'?'block':'none'
  consent.checked=false;log.replaceChildren();input.value=''
  status.textContent=mode.value==='off'?t('Offline · Uhrzeit und Hilfe','Offline · time and help'):t('Bereit · Verlauf maximal 15 Minuten im Arbeitsspeicher','Ready · 15 minutes of session memory')
 }
 async function request(op,data,signal){
  const r=await fetch(base+'/'+op,{method:'POST',headers:{'Content-Type':'application/json','X-Brain':local?'local':code.value.trim()},body:JSON.stringify(data),signal,credentials:'omit',redirect:'error'})
  if(!r.ok)throw Error(String(r.status))
  return r.json()
 }
 function line(s){add('p',s,log);log.scrollTop=log.scrollHeight}
 send.onclick=async()=>{
  const text=input.value.trim(),id=session,provider=mode.value
  if(!text||send.disabled)return
  if(provider==='cloud'&&!consent.checked){status.textContent=t('Cloud bitte einzeln bestätigen.','Confirm this cloud request.');return}
  if(provider!=='off'&&!local&&!code.value.trim()){status.textContent=t('Bitte zuerst den Mac-Code eingeben.','Enter the Mac code first.');return}
  const allowed=consent.checked;consent.checked=false
  controller=new AbortController();const signal=controller.signal
  const timer=setTimeout(()=>controller.abort(),65000)
  send.disabled=true;status.textContent=t('Nookik denkt nach …','Thinking …')
  try{
   let answer,info='Offline'
   if(provider==='off')answer=/zeit|spät|time/i.test(text)?new Date().toLocaleTimeString():t('Offline. Frag nach der Uhrzeit oder verwende die lokalen Skills.','Offline. Ask the time or use local skills.')
   else{
    const state=await context()
    if(id!==session)return
    const r=await request('chat',{text,session:id,provider,consent:allowed,lang:t('de','en'),context:share.checked?state:null},signal)
    answer=r.answer;info=r.model+' · '+r.ms+' ms · '+r.tokens+' Tokens · '+r.used+' / '+r.limit+' USD'
   }
   if(id!==session)return
   line(t('Du · ','You · ')+text);line('Nookik · '+answer);status.textContent=info;input.value=''
  }catch(e){
   if(id!==session)return
   mode.value='off';reset()
   status.textContent=t('Offline · ','Offline · ')+({'401':'Mac-Code','403':t('Freigabe fehlt','Permission required'),'429':t('Limit erreicht','Limit reached'),'503':t('Modell oder API fehlt','Model or API unavailable')}[e.message]||t('Verbindung und Profil prüfen','Check connection and profile'))
   input.value=text
  }finally{clearTimeout(timer);controller=null;send.disabled=false}
 }
 mode.onchange=share.onchange=clear.onclick=reset
 consent.parentNode.style.display='none'
 status.textContent=t('Offline · Uhrzeit und Hilfe','Offline · time and help')
}
// SPDX-License-Identifier: MPL-2.0
globalThis.Studio111 = function(root,t,install){
 function add(parent,tag,text){
  const n=document.createElement(tag);parent.append(n);n.textContent=text||'';return n
 }
 const box=add(root,'details');add(box,'summary',t('Eigenen Skill erstellen','Create skill'))
 box.style.cssText='padding:14px;border:1px solid #47858a;border-radius:16px;margin:12px 0'
 const fields={}
 function field(key,label,value,options){
  const row=add(box,'label',label+' ');row.style.cssText='display:block;margin:10px 0'
  const f=fields[key]=add(row,options?'select':'input')
  if(options)for(const [v,s] of options)add(f,'option',s).value=v
  f.value=value;f.style.cssText='display:block;width:100%;box-sizing:border-box;padding:10px;border-radius:10px;color:#efffff;background:#142b40;border:1px solid #527888'
  return row
 }
 field('type',t('Vorlage','Template'),'timer',[['timer','Timer'],['social-quiz','Quiz'],['wheel',t('Glücksrad','Wheel')]])
 field('name',t('Titel','Title'),'Studio')
 field('id','ID','org.example.studio')
 field('author',t('Autor','Author'),'')
 field('license',t('Lizenz','License'),'MPL-2.0')
 field('version','Version','1.0.0')
 const rows=[field('minutes',t('Minuten','Minutes'),'5'),field('q',t('Frage','Question'),''),...['A','B','C'].map(x=>field(x,x,'')),field('correct',t('Richtig','Correct'),'1',[['1','A'],['2','B'],['3','C']]),field('wheel',t('Sechs Felder, mit Komma trennen','Six comma-separated values'),'1,2,3,4,5,6')]
 add(box,'strong',t('Benötigte Fähigkeiten','Required capabilities'))
 const caps=['display','touch','arm_motion','microphone'].map(x=>{
  const l=add(box,'label');l.style.cssText='display:inline-flex;padding:8px;gap:6px'
  const c=add(l,'input');c.type='checkbox';c.value=x;l.append(x);return c
 })
 const status=add(box,'p'),msg=add(box,'p');msg.setAttribute('role','status')
 const save=add(box,'button',t('Manifest laden','Download manifest')),run=add(box,'button',t('Lokal installieren','Install locally'))
 save.type=run.type='button'
 let last='',draft,busy=false
 function check(){
  const v=Object.fromEntries(Object.entries(fields).map(([k,f])=>[k,f.value.trim()]))
  const quiz=v.type==='social-quiz',timer=v.type==='timer',bit=quiz?4:timer?8:256
  rows.forEach((r,i)=>r.style.display=(i===0?timer:i===5?bit===256:quiz)?'block':'none')
  if(last!==v.type){last=v.type;caps[0].checked=true;caps[1].checked=quiz}
  const requires=caps.filter(c=>c.checked).map(c=>c.value)
  const valid=caps[0].checked&&caps[1].checked===quiz&&!caps[2].checked&&!caps[3].checked
  const profiles={'Mini':['display','touch','microphone'],'Dot*':['display','touch'],'Virtual':['display','touch','arm_motion']}
  status.textContent=Object.entries(profiles).map(([name,supported])=>{
   const missing=requires.filter(x=>!supported.includes(x))
   return name+(missing.length?' × '+missing.join(', '):valid?' ✓':t(' · Vorlage gesperrt',' · template blocked'))
  }).join('   ·   ')+t('   * Modellprofil · Virtual simuliert Arme','   * Model profile · simulated arms in Virtual')
  const good=(s,n)=>/^[\x20-\x7e\xa1-\xff]+$/.test(s)&&!/[|\xad]/.test(s)&&new TextEncoder().encode(s).length<=n
  const wheel=v.wheel.split(',').map(s=>s.trim()),answers=[v.A,v.B,v.C]
  const err=!valid?t('Nur Display, beim Quiz zusätzlich Touch wählen.','Select display only, plus touch for quiz.'):
   !good(v.author,60)||!good(v.name,17)||!/^([a-z][a-z0-9-]*\.){2,}[a-z][a-z0-9-]*$/.test(v.id)||v.id.startsWith('org.nookik.')||v.id.length>64||!/^\d{1,3}\.\d{1,3}\.\d{1,3}$/.test(v.version)||!/^[-A-Za-z0-9.]{1,32}$/.test(v.license)?t('Autor, ID, Version, Lizenz und Titel prüfen (Titel max. 17 Bytes).','Check author, ID, version, license and title (17 bytes).'):
   (timer?!/^([1-9]|[1-9]\d|1[01]\d|120)$/.test(v.minutes):quiz?!good(v.q,27)||!answers.every(x=>good(x,17))||new Set(answers).size!==3:wheel.length!==6||!wheel.every(x=>good(x,12)))?t('1–120 Minuten, Frage bis 27, Antworten bis 17, Felder bis 12 Bytes.','1–120 minutes, question 27, answers 17, wheel fields 12 bytes max.'):''
  msg.textContent=err||t('Nur Anzeige und Bedienung. Kein Zugriff auf Mikrofon oder private Daten.','Display and controls only. No microphone or private data.')
  save.disabled=run.disabled=busy||!!err
  draft=err?null:{manifest:{specVersion:'1.0',id:v.id,version:v.version,name:v.name,author:v.author,license:v.license,category:timer?'utility':'game',languages:['de','en'],requires,optional:[],permissions:[],triggers:['touch','voice','random'],template:v.type,interfaces:[],safety:'display-only',legacyBit:bit},body:bit+':'+(timer?v.minutes:0)+':'+(quiz?v.correct:0)+':'+(bit===256?wheel.join('|')+'|':'')+(timer?v.name:'-')+'|'+(quiz?[v.q,...answers].join('|'):'-|-|-|-')+'|'}
 }
 box.oninput=check;check()
 save.onclick=()=>{if(!draft)return;const a=document.createElement('a');a.download='skill.json';a.href=URL.createObjectURL(new Blob([JSON.stringify(draft.manifest,null,2)]));a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000)}
 run.onclick=async()=>{
  if(!draft||busy||!confirm(draft.manifest.name+' · '+msg.textContent+t(' Lokalen Studio-Platz ersetzen?',' Replace local Studio slot?')))return
  busy=true;run.disabled=true
  try{await install(draft);msg.textContent=t('Lokal installiert','Installed locally')}
  catch(e){msg.textContent=t('Installation fehlgeschlagen. Kopplung, Social-Verbindung, Version und laufendes Spiel prüfen.','Install failed. Check pairing, Social connection, version and active game.')}
  finally{busy=false;run.disabled=!draft}
 }
}
;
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
 $('#caption').textContent='Companion Intelligence · 12.1.0'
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
function careForm91(root,t,exchange){
 const names=t(['Trinken','Medikamente','Bewegung','Mahlzeit'],['Water','Medication','Movement','Meal'])
 const events=t(['Fällig','Bestätigt','Verschoben','Übersprungen','Ohne Antwort'],['Due','Confirmed','Snoozed','Skipped','No response'])
 function add(tag,p,text=''){const e=document.createElement(tag);e.textContent=text;p.append(e);return e}
 add('p',root,t('Täglich · leere Zeiten bleiben aus. Nachtzeiten gelten. Bereits geplante Erinnerungen in Mein Tag separat prüfen. Keine Einnahmekontrolle oder Notfallfunktion.','Daily · blank times are off. Night hours apply. Check existing My Day reminders separately. No intake monitoring or emergency service.'))
 const fields=add('fieldset',root)
 function field(label,type){
  const line=add('label',fields,label+' ');line.style.cssText='display:flex;align-items:center;justify-content:space-between;gap:8px;min-height:54px'
  const e=add('input',line);e.type=type;e.style.width=type==='time'?'8em':'24px';return e
 }
 const on=field(t('Care aktiv','Enable Care'),'checkbox'),voice=field(t('Sprachhinweis','Voice cue'),'checkbox')
 const times=names.map(n=>field(n,'time'))
 add('h3',fields,t('Weitere Trinkzeiten','More water reminders'))
 const extra=Array.from({length:5},(_,i)=>field(names[0]+' '+(i+2),'time'))
 const goal=field(t('Tagesziel in ml · 0 = aus','Goal in ml · 0 = off'),'number')
 const glass=field(t('Glas in ml','Glass in ml'),'number')
 const interval=field(t('Bewegung alle … Min.','Move every … min'),'number')
 for(const e of [goal,glass,interval])e.style.width='6em'
 add('small',fields,t('Ab der Bewegungszeit bis Tagesende. 0 = einmal, sonst ab 30 Minuten.','From the movement time until midnight. 0 = once, otherwise at least 30 minutes.'))
 const hands=field(t('Trinken per Stimme bestätigen','Voice confirmation for water'),'checkbox')
 add('p',fields,t('Nur im Dauerbetrieb bei sichtbarer Trink-Erinnerung das Aktivierungswort zweimal in 6 Sekunden sagen. Ein Glas pro Bestätigung.','With always listening, say the wake phrase twice in 6 seconds during a water prompt. One glass per confirmation.'))
 const style=add('select',add('label',fields,t('Ansprache ','Tone ')))
 t(['Ruhig','Freundlich','Motivierend'],['Calm','Friendly','Upbeat']).forEach((v,i)=>add('option',style,v).value=i)
 const today=add('h3',root),bar=add('div',root),fill=add('div',bar)
 bar.style.cssText='height:12px;background:#8194aa44;overflow:hidden;border-radius:12px'
 fill.style.cssText='height:100%;width:0;background:#14afa8;transition:width .6s'
 const week=add('details',root);add('summary',week,t('7 Tage · Wasser und Bewegung','7 days · water and movement'))
 const rows=add('div',week)
 function showHealth(h){
  extra.forEach((e,i)=>e.value=fmt(h[i]))
  goal.value=h[5];glass.value=h[6];interval.value=h[7];hands.checked=!!h[8];style.value=h[9]
  today.textContent=t('Heute · ','Today · ')+h[10]+(h[5]?' / '+h[5]:'')+' ml'
  bar.hidden=!h[5];fill.style.width=Math.min(100,h[10]*100/(h[5]||1))+'%'
  rows.replaceChildren()
  for(let i=0;i<7;i++){
   const d=new Date();d.setDate(d.getDate()-i)
   add('p',rows,d.toLocaleDateString()+' · '+h[10+i*2]+' ml · '+names[2]+' × '+h[11+i*2])
  }
 }
 function fmt(m){return m<0?'':[Math.floor(m/60),m%60].map(v=>String(v).padStart(2,'0')).join(':')}
 function save92(){
  const all=[...times,...extra].map(e=>e.value?Number(e.value.slice(0,2))*60+Number(e.value.slice(3,5)):-1)
  let prev=all[0]
  for(const at of all.slice(4))if(at!==-1){
   if(prev<0||at<=prev){note.textContent=t('Trinkzeiten ab der ersten Zeit aufsteigend eintragen.','Enter water times in increasing order starting with the first.');return}
   prev=at
  }
  const numbers=[+goal.value,+glass.value,+interval.value]
  if(!numbers.every(Number.isInteger)||numbers[0]<0||numbers[0]>10000||numbers[1]<1||numbers[1]>2000||numbers[2]>1440||(numbers[2]&&numbers[2]<30)){
   note.textContent=t('Ziel 0–10000 ml, Glas 1–2000 ml, Intervall 0 oder 30–1440 Minuten.','Goal 0–10000 ml, glass 1–2000 ml, interval 0 or 30–1440 minutes.');return
  }
  return run([+on.checked,+voice.checked,...all,...numbers,+hands.checked,+style.value].join(','))
 }
 function button(text,cb,p=root){const b=add('button',p,text);b.type='button';b.onclick=cb;return b}
 button(t('Speichern','Save'),save92,fields)
 const note=add('p',root);note.setAttribute('role','status')
 const log=add('details',root);add('summary',log,t('Lokales Protokoll · letzte 10 Ereignisse','Local log · last 10 events'))
 const list=add('ol',log)
 button(t('Aktualisieren','Refresh'),()=>run('read'))
 const download=button(t('Privat exportieren','Export privately'),()=>{
  if(!data)return
  const link=document.createElement('a');link.download='Care.json'
  link.href=URL.createObjectURL(new Blob([JSON.stringify({exported:new Date(),health,names,events,enabled:data[0],voice:data[1],minutes:data.slice(2,6),history:data.slice(6)},null,2)],{type:'application/json'}))
  link.click();setTimeout(()=>URL.revokeObjectURL(link.href),3000)
 })
 button(t('Care löschen','Delete Care'),()=>{if(confirm(t('Alle Care-Zeiten und das lokale Protokoll löschen?','Delete all Care times and local history?')))run('erase')})
 let data,health,busy=false
 fields.disabled=download.disabled=true
 async function run(op){
  if(busy)return
  busy=true;fields.disabled=download.disabled=true;note.textContent='…'
  try{
   const result=await exchange(op);data=result.care;health=result.health;showHealth(health)
   on.checked=!!data[0];voice.checked=!!data[1]
   times.forEach((e,i)=>{const m=data[i+2];e.value=m<0?'':[Math.floor(m/60),m%60].map(v=>String(v).padStart(2,'0')).join(':')})
   list.replaceChildren()
   for(const [stamp,i,a] of data.slice(6))add('li',list,new Date(stamp*1000).toLocaleString()+' · '+names[i]+' · '+events[a])
   note.textContent=(op==='read'?'':op==='erase'?t('Gelöscht. ','Deleted. '):t('Gespeichert. ','Saved. '))+(on.checked?t('Aktiv','Enabled'):t('Aus','Off'))
   fields.disabled=download.disabled=false
  }catch{note.textContent=t('Keine Bestätigung. Kopplung, Uhrzeit und Speicher prüfen.','Not confirmed. Check pairing, clock and storage.')}
  finally{busy=false}
 }
 return ()=>run('read')
}
function medicationForm93(root,t,exchange){
 const make=(tag,parent,text='')=>{const e=document.createElement(tag);e.textContent=text;parent.append(e);return e}
 const fmt=m=>m<0?'':[Math.floor(m/60),m%60].map(v=>String(v).padStart(2,'0')).join(':')
 const date=d=>d?String(d).replace(/(....)(..)(..)/,'$1-$2-$3'):''
 const decode=x=>new TextDecoder().decode(Uint8Array.from(x.match(/../g)||[],v=>parseInt(v,16)))
 const encode=x=>Array.from(new TextEncoder().encode(x.trim()),v=>v.toString(16).padStart(2,'0')).join('')
 const button=(p,label,fn)=>{const e=make('button',p,label);e.type='button';e.onclick=fn;return e}
 make('p',root,t('Lokale Erinnerungen, unabhängig vom Care-Schalter. Nur den eigenen Plan übertragen. Keine Dosierungsempfehlung oder Einnahmekontrolle. Angaben sind am Display sichtbar.','Local reminders independent of the Care switch. Copy your own plan. No dosing advice or intake verification. Details are visible on screen.'))
 const select=make('select',make('label',root,t('Plan ','Plan ')))
 for(let j=0;j<4;j++)make('option',select,'#'+(j+1)).value=j
 const form=make('fieldset',root)
 function field(label,type='text'){
  const l=make('label',form,label+' ')
  l.style.cssText='display:flex;flex-wrap:wrap;justify-content:space-between;align-items:center;gap:6px;padding:6px 0'
  const e=make('input',l);e.type=type;e.autocomplete='off';e.style.width=type==='checkbox'?'24px':'10em';return e
 }
 const enabled=field(t('Plan aktiv','Enable plan'),'checkbox')
 const names=[field(t('Name · 16','Name · 16')),field(t('Dosis laut Plan · 14','Dose as prescribed · 14')),field(t('Hinweis · 22','Note · 22'))]
 const start=field(t('Von','From'),'date'),end=field(t('Bis','Until'),'date')
 const week=make('div',form);week.style.cssText='display:flex;gap:8px;flex-wrap:wrap'
 const days=t(['Mo','Di','Mi','Do','Fr','Sa','So'],['Mo','Tu','We','Th','Fr','Sa','Su']).map(d=>{
  const e=make('input',make('label',week,d));e.type='checkbox';e.style.width='22px';return e})
 const times=[1,2,3].map(i=>field(t('Uhrzeit ','Time ')+i,'time'))
 make('small',form,t('Aufsteigend, mindestens 30 Minuten Abstand für getrennte Erinnerungsfenster. Leere Felder bleiben aus. Folgehinweis nach 10 Minuten, Ende nach 30 Minuten oder um Mitternacht.','Increasing times, separate reminder windows at least 30 minutes apart. Blanks are off. Follow-up after 10 minutes, ends after 30 minutes or at midnight.'))
 const stock=field(t('Bestand · leer = aus','Stock · blank = off'),'number'),low=field(t('Warnschwelle','Low stock at'),'number'),units=field(t('Abzug pro Bestätigung','Subtract per confirmation'),'number')
 make('small',form,t('Ganze Bestandseinheiten. 0 = manuell. Kein Abgleich mit der Dosis.','Whole inventory units. 0 = manual. Independent of dose.'))
 const status=make('p',root);status.setAttribute('role','status')
 const history=make('ol',root)
 let rev=0,busy=false
 form.disabled=true
 async function task(fn){
  if(busy)return
  busy=true;select.disabled=form.disabled=true;status.textContent='…'
  try{await fn();form.disabled=false}
  catch(e){status.textContent=t('Nicht bestätigt. Neu laden und offene Erinnerung, Care-Zeit, Uhr und Verbindung prüfen.','Not confirmed. Reload and check pending reminder, Care time, clock and connection.')}
  finally{busy=false;select.disabled=false}
 }
 function show(r,prefix=''){
  rev=r.rev
  const p=r.p
  enabled.checked=!!p[0];start.value=date(p[1]);end.value=date(p[2])
  days.forEach((e,i)=>e.checked=!!(p[3]&(1<<i)))
  times.forEach((e,i)=>e.value=fmt(p[4+i]))
  stock.value=p[7]<0?'':p[7];low.value=p[8];units.value=p[9]
  names.forEach((e,i)=>e.value=decode(p[10+i]))
  status.textContent=prefix+(p[0]?t('Aktiv','Active'):t('Aus','Off'))+(r.legacy?t(' · Erst die allgemeine Medikamentenzeit in Care entfernen.',' · Clear the general Care medication time first.'):'')+(p[7]>=0&&p[7]<=p[8]?t(' · Vorrat prüfen',' · Check stock'):'')
 }
 const read=()=>task(async()=>show(await exchange(select.value)))
 select.onchange=read
 button(form,t('Plan speichern','Save plan'),()=>{
  const text=names.map(e=>encode(e.value))
  const mask=days.reduce((a,e,i)=>a+(e.checked?1<<i:0),0)
  const mins=times.map(e=>e.value?+e.value.slice(0,2)*60+Number(e.value.slice(3,5)):-1)
  const nums=[stock.value===''?-1:+stock.value,+low.value,+units.value]
  if(text.some((x,i)=>x.length>[32,28,44][i])){status.textContent=t('Text zu lang. Umlaute zählen doppelt.','Text too long. Accents use extra bytes.');return}
  if((enabled.checked&&(!text[0]||mins[0]<0))||!mask||(start.value&&end.value&&start.value>end.value)||mins.some((m,i)=>i&&m>=0&&(mins[i-1]<0||m-mins[i-1]<30))){status.textContent=t('Name, Tage, Zeitraum und Uhrzeiten prüfen.','Check name, weekdays, dates and times.');return}
  if(nums.some((x,i)=>!Number.isInteger(x)||x<(i===0?-1:0)||x>(i===2?99:9999))||(nums[0]<0&&nums[2])){status.textContent=t('Bestand und Abzug prüfen.','Check inventory and subtraction.');return}
  const cmd=[select.value,rev,+enabled.checked,...[start,end].map(e=>Number(e.value.replaceAll('-',''))),mask,...mins,...nums,...text].join(',')
  return task(async()=>show(await exchange(cmd),t('Gespeichert · ','Saved · ')))
 })
 button(root,t('Neu laden','Reload'),read)
 button(root,t('Tagebuch anzeigen','View diary'),()=>task(async()=>{
  history.replaceChildren()
  const labels=t(['','Eingenommen','Verschoben','Übersprungen','Ohne Antwort'],['','Taken','Snoozed','Skipped','No response'])
  for(let i=0;i<16;i+=2){
   const result=await exchange('log'+i)
   if(result.rev!==rev)throw Error('reload')
   for(const [stamp,day,m,a,id,name,dose] of result.log)make('li',history,date(day)+' '+fmt(m)+' · #'+(id+1)+' '+decode(name)+' '+decode(dose)+' · '+labels[a]+' · '+new Date(stamp*1000).toLocaleString())
   if(result.log.length<2)break
  }
  status.textContent=t('Letzte 16 Einträge','Last 16 entries')
 }))
 button(root,t('Alle Medikamentendaten löschen','Delete all medication data'),()=>{
  if(confirm(t('Alle vier Pläne, Bestände und das Tagebuch löschen?','Erase all four plans, stock and diary?')))return task(async()=>{
   await exchange('erase');history.replaceChildren();show(await exchange(select.value),t('Gelöscht · ','Deleted · '))
  })
 })
 return read
}
 const fc94=card(2,'Family Care',t('In Nookik Social → Family Care einen Geräteschlüssel erstellen. Verbinden erlaubt den Abruf freigegebener Erinnerungen von nookik.com. Keine Übertragung von Care-Plänen.','Create a device key in Social → Family Care. Connecting enables approved reminders from nookik.com. No Care plan upload.'))
 const key94=el('input',fc94);key94.type='password';key94.autocomplete='off';key94.maxLength=32;key94.placeholder=t('Geräteschlüssel','Device key')
 const note94=el('p',fc94);note94.setAttribute('role','status')
 async function link94(op){
  if(op==='set'){
   op=key94.value.trim().toLowerCase()
   if(!/^[a-f0-9]{32}$/.test(op)){note94.textContent=t('32 Zeichen erforderlich','32 characters required');return}
   key94.value=''
  }
  try{
   const [enabled,state]=(await exchange62('fc94:'+op)).fc94
   note94.textContent=enabled?t(['Gespeichert · Status prüfen','Verbinde …','Verbunden','Verbindung prüfen','Schlüssel widerrufen'],['Saved · check status','Connecting …','Connected','Check connection','Key revoked'])[state]:t('Getrennt','Disconnected')
  }catch{note94.textContent=t('Keine Bestätigung vom Mini','Mini did not confirm')}
 }
 for(const [op,label] of [['set',t('Verbinden','Connect')],['read','Status'],['off',t('Lokal trennen','Disconnect locally')]]){
  const button=el('button',fc94,label);button.type='button';button.onclick=()=>link94(op)
 }
{
 const card98=card(2,'Everyday Safety',t('Alltagshilfe über Social. Kein Notruf. Ohne Verbindung ist der Versand ungewiss.','Social support. No emergency service. Delivery uncertain offline.'))
 const hint=el('p',card98,'')
 const at=el('input',card98,'');at.type='time'
 const text=el('label',card98,t('Hilferuf aktivieren. In Voice „Ich brauche Hilfe“ auf Platz 18 trainieren. Alte Belegung von Platz 4 prüfen.','Enable help. Train “I need help” in slot 18. Check the old recording in slot 4.'))
 const voice=el('input',text,'');voice.type='checkbox'
 async function safety(cmd){
  try{
   const {safe:a}=await exchange62('sf98:'+cmd)
   voice.checked=!!a[1];at.value=a[0]<0?'':[Math.floor(a[0]/60),a[0]%60].map(n=>String(n).padStart(2,'0')).join(':')
   const state=t({a:'Person hat bestätigt',p:'In Social, noch offen',r:'Kette eingerichtet',w:'Verbinde – erneut laden',n:'Kein Kontakt',x:'Beendet','0':'Keine Anfrage'},{a:'Person replied',p:'In Social, pending',r:'Route configured',w:'Connecting – refresh',n:'No contact',x:'Ended','0':'No request'})
   hint.textContent=(a[5]?'TEST · ':'')+(a[2]?state[a[3]]||t('Status unbekannt','Unknown'):t('Family Care koppeln','Link Family Care'))+(a[4]?t(' · Letztes OK ',' · Last OK ')+new Date((a[4]-719469)*86400000).toISOString().slice(0,10):'')
  }catch{hint.textContent=t('Mini nicht bereit. Kopplung und Menü prüfen.','Mini unavailable. Check pairing and menu.')}
 }
 el('p',card98,t('Tagesfrage · leer für aus. Rückmeldung bleibt lokal. Nach sieben Tagen optionaler Test.','Daily check-in · blank for off. Replies stay local. Optional weekly test.'))
 for(const [name,fn] of [[t('Laden','Load'),()=>safety('read')],[t('Speichern','Save'),()=>safety('cfg,'+(at.value?Number(at.value.slice(0,2))*60+Number(at.value.slice(3,5)):-1)+','+Number(voice.checked))],[t('Hilfe am Mini öffnen','Open help on Mini'),()=>safety('open')],[t('Verbindung prüfen','Check connection'),()=>safety('status')]]){
  const b=el('button',card98,name);b.type='button';b.onclick=fn
 }
}

function form97(root,t,exchange){
 const names=t(['Schritte heute','Schlaf (min)','Raum (°C)','Luftfeuchte (%)'],['Steps today','Sleep (min)','Room (°C)','Humidity (%)'])
 const keys=['steps','sleep_min','temp_c','humidity']
 const sources=['wearable','pedometer','sensor','manual']
 const labels=t(['Wearable','Schrittzähler','Sensor','Manuell'],['Wearable','Pedometer','Sensor','Manual'])
 function el(tag,parent,text=''){const x=document.createElement(tag);x.textContent=text;parent.append(x);return x}
 function btn(p,name,fn){const x=el('button',p,name);x.type='button';x.onclick=fn;return x}
 el('p',root,t('Pro Bereich bleibt der letzte Wert lokal gespeichert. Abwählen und speichern löscht ihn. Keine automatische Weitergabe.','Latest value per category stored locally. Uncheck and save to delete. No automatic sharing.'))
 const msg=el('p',root);msg.setAttribute('role','status')
 const body=el('div',root);body.hidden=true
 const rows=names.map(name=>{
  const l=el('label',body);l.style.display='block'
  const c=el('input',l);c.type='checkbox';el('span',l,' '+name)
  return [c,el('p',body)]
 })
 const mask=()=>rows.reduce((v,[x],i)=>v+(x.checked?1<<i:0),0)
 btn(body,t('Freigaben speichern','Save permissions'),()=>run('cfg,'+mask()))
 const details=el('details',body);el('summary',details,t('Messwert hinzufügen','Add reading'))
 function select(options){const x=el('select',details);options.forEach((v,i)=>el('option',x,v).value=i);return x}
 const kind=select(names),value=el('input',details);value.type='number';value.step='any';value.placeholder=t('Messwert','Reading')
 const source=select(labels);source.value='3'
 const stamp=el('input',details);stamp.type='datetime-local';stamp.step='1'
 el('p',details,t('Uhrzeit leer lassen für jetzt. Alternativ eine CSV-Datei mit einer Messung auswählen.','Leave time blank for now. Or select a single-reading CSV.'))
 const file=el('input',details);file.type='file';file.accept='.csv,text/csv'
 el('pre',details,'metric,value,timestamp,source').style.whiteSpace='pre-wrap'
 const preview=el('p',details)
 let pending=null,busy=false
 function reset(){pending=null;preview.textContent='';save.disabled=true}
 function stage(i,v,at,s){
  reset()
  const n=Number(v)*(i===2?10:1)
  if(i<0||i>3||s<0||s>3||!/^[-]?\d+(\.\d+)?$/.test(v)||!Number.isInteger(n)||n<(i===2?-500:0)||n>[200000,1440,800,100][i]||!Number.isInteger(at)||at<1704067200||at>4294967295)throw Error()
  pending=['put',i,n,at,s+1].join(',')
  preview.textContent=[names[i],v,new Date(at*1000).toLocaleString(),labels[s]].join(' · ')
  save.disabled=false
 }
 btn(details,t('Vorschau','Preview'),async()=>{
  try{
   const f=file.files?.[0]
   if(f){
    if(f.size>1024)throw Error()
    const lines=(await f.text()).trim().split(/\r?\n/)
    if(lines.length!==2||lines[0]!=='metric,value,timestamp,source')throw Error()
    const row=lines[1].split(',')
    if(row.length!==4||!/^\d{10}$/.test(row[2]))throw Error()
    stage(keys.indexOf(row[0]),row[1],+row[2],sources.indexOf(row[3]))
   }else stage(+kind.value,value.value,Math.floor((stamp.value?Date.parse(stamp.value):Date.now())/1000),+source.value)
  }catch{reset();preview.textContent=t('Format oder Wert prüfen.','Check format or reading.')}
 })
 const save=btn(details,t('Messwert übernehmen','Import reading'),()=>pending&&run(pending));save.disabled=true
 for(const x of [kind,value,source,stamp,file])x.onchange=reset
 btn(body,t('Care Connect löschen','Erase Care Connect'),()=>confirm(t('Alle Messwerte und Freigaben löschen?','Erase readings and permissions?'))&&run('erase'))
 const open=btn(root,t('Care Connect öffnen','Open Care Connect'),()=>run('read'))
 async function run(cmd){
  if(busy)return
  busy=true
  try{
   const {cc}=await exchange(cmd)
   body.hidden=false;open.textContent=t('Aktualisieren','Refresh')
   rows.forEach(([c,p],i)=>{
    c.checked=!!(cc[0]&(1<<i))
    const [v,at,s,ok]=cc[i+1]
    p.textContent=!at?'–':(ok?String(i===2?v/10:v):t('Nicht aktuell','Out of date'))+' · '+labels[s-1]+' · '+new Date(at*1000).toLocaleString()
   })
   msg.textContent=cmd==='read'?'':t('Gespeichert','Saved')
   if(cmd!=='read'){reset();file.value=value.value=stamp.value=''}
   return cc
  }catch{msg.textContent=t('Freigabe, Verbindung und Zeit prüfen. Nur neuere, aktuelle Werte sind zulässig.','Check permissions, connection and time. Only fresh, newer readings are accepted.')}
  finally{busy=false}
 }
 return run
}
 form97(card(2,'Care Connect',''),t,op=>exchange62('cc97:'+op))
function form96(root,t,exchange,family=''){
 const el=(p,k,v='')=>{const a=document.createElement(k);a.textContent=v;p.append(a);return a}
 const btn=(p,label,fn)=>{const a=el(p,'button',label);a.type='button';a.onclick=fn;return a}
 const hm=m=>m<0?'':[Math.floor(m/60),m%60].map(x=>String(x).padStart(2,'0')).join(':')
 const minutes=x=>x.value?Number(x.value.slice(0,2))*60+Number(x.value.slice(3,5)):-1
 el(root,'p',t('Nur lokal. Vorschläge betreffen deine Pausen. Medikamentenzeiten bleiben unverändert.','Local only. Suggestions apply to your breaks. Medication times stay unchanged.'))
 const msg=el(root,'p');msg.setAttribute('role','status')
 const body=el(root,'div');body.hidden=true
 const morning=el(body,'h3'),overview=el(body,'p')
 const actions=el(body,'div')
 t(['Schlecht geschlafen','Schlaf okay','Gut geschlafen','Pause gemacht'],['Slept poorly','Sleep okay','Slept well','Took a break']).forEach((v,i)=>btn(actions,v,()=>run(String(i+1))))
 const idea=btn(body,'',()=>run('5'))
 const hint=el(body,'p')
 btn(body,t('Heute keine Impulse','Pause prompts today'),()=>run('7'))
 const social=el(body,'details')
 el(social,'summary',t('Zeit für einen Gruß?','Time for a greeting?'))
 el(social,'p',t('Wähle in Social eine vertraute Person und bestätige den Versand dort.','Pick a trusted person in Social and confirm sending there.'))
 if(family){const a=el(social,'a',t('Familie · Foto, Album und Sprache','Family · Photos, album and voice'));a.href=family}
 btn(social,t('Kontakt erfolgt','Contact made'),()=>run('6'))
 const week=el(body,'details');el(week,'summary',t('Mein Wochenrückblick','My week'))
 const list=el(week,'ul')
 const opts=el(body,'details');el(opts,'summary',t('Care-Persönlichkeit','Care personality'))
 function input(label,type){
  const l=el(opts,'label',label+' ');l.style.display='block';const a=el(l,'input');a.type=type;return a
 }
 const profile=input(t('Begleitung','Support'),'range');profile.min=0;profile.max=3;profile.step=1
 const explain=el(opts,'p')
 profile.oninput=()=>explain.textContent=t(['Zurückhaltend · nur auf Anfrage','Freundschaftlich · Morgenfrage','Aufmerksam · zusätzlich vereinbarte Pause','Fürsorglich · zusätzlich optionale Kontaktidee'],['Reserved · on demand','Friendly · morning','Attentive · adds agreed break','Caring · adds optional contact suggestion'])[profile.value]
 const at=input(t('Morgenfrage','Morning'),'time');at.max='11:59'
 const pause=input(t('Pause · leer für aus','Break · blank for off'),'time')
 const contact=input(t('Kontaktideen erlauben','Allow social prompts'),'checkbox')
 const sound=input(t('Morgengruß sprechen','Speak morning greeting'),'checkbox')
 btn(opts,t('Speichern','Save'),()=>run(['cfg',profile.value,minutes(at),minutes(pause),+contact.checked,+sound.checked].join(',')))
 btn(opts,t('Proactive Care löschen','Erase Proactive Care'),()=>confirm(t('Nur Proactive Care zurücksetzen?','Reset only Proactive Care?'))&&run('erase'))
 const open=btn(root,t('Begleitung öffnen','Open support'),()=>run('read'))
 let pending=false
 async function run(cmd){
  if(pending)return
  pending=true
  try{
   const {pc:a}=await exchange(cmd)
   body.hidden=false;open.textContent=t('Aktualisieren','Refresh')
   profile.value=a[0];profile.oninput();at.value=hm(a[1]);pause.value=hm(a[2]);contact.checked=!!a[3];sound.checked=!!a[4]
   morning.textContent=t('Wie war dein Schlaf?','How did you sleep?')+' '+t(['','Schlecht','Okay','Gut'],['','Poor','Okay','Good'])[a[6]]
   overview.textContent=t('Heute · Pause ','Today · break ')+(a[7]>=0?hm(a[7])+' ✓':a[0]>=2&&a[2]>=0?hm(a[2]):'–')
   idea.hidden=a[5]<0;idea.textContent=t('Nach drei Pausen übernehmen · ','Use time from three breaks · ')+hm(a[5])
   hint.textContent=a[15]>=2?t('Du hast dich zweimal weniger gut gefühlt. Möchtest du darüber sprechen?','Two lower ratings. Would you like to talk?'):a[16]>=2?t('Zwei unruhige Nächte. Heute lieber mehr Ruhe?','Two poor nights. Want some quiet today?'):a[17]>=2?t('Pausen blieben offen. Passt eine andere Uhrzeit?','Breaks went unanswered. Would another time suit you?'):''
   list.replaceChildren()
   t(['Trinken (ml)','Bewegungspausen','Merkspiele','Kontakttage','Pausentage','Tagesnotizen','Tage mit Befinden'],['Drinks (ml)','Movement breaks','Memory games','Contact days','Break days','Diary entries','Check-in days']).forEach((v,i)=>el(list,'li',v+' · '+(a[i+8]??'–')))
   msg.textContent=cmd==='read'?'':t('Gespeichert','Saved')
   return a
  }catch{msg.textContent=t('Nicht gespeichert. Eingaben, Uhrzeit und Verbindung prüfen.','Not saved. Check input, clock and connection.')}
  finally{pending=false}
 }
 return run
}
 form96(card(2,'Proactive Care',''),t,op=>exchange62('pc96:'+op))
function emotionalForm95(root,t,exchange,react=()=>{}){
 const el=(p,tag,text='')=>{const x=document.createElement(tag);x.textContent=text;p.append(x);return x}
 const button=(p,label,fn)=>{const x=el(p,'button',label);x.type='button';x.onclick=fn;return x}
 const enc=v=>Array.from(new TextEncoder().encode(v),x=>x.toString(16).padStart(2,'0')).join('')
 const dec=x=>new TextDecoder().decode(Uint8Array.from(x.match(/../g)||[],s=>parseInt(s,16)))
 const labels=t(['Sehr schlecht','Schlecht','Okay','Gut','Sehr gut'],['Very bad','Bad','Okay','Good','Very good'])
 const prompts=t(['Was würde dir gerade guttun?','Möchtest du einen ruhigen Moment oder jemandem erzählen, wie es dir geht?','Was ist dir heute aufgefallen?','Welchen Augenblick möchtest du behalten?','Mit wem würdest du deine Freude gern teilen?'],['What would feel helpful right now?','Would you like a quiet moment or to talk to someone?','What did you notice today?','Which moment would you like to keep?','Who might enjoy hearing your good news?'])
 const memory=t(['Ein Ort, an den du gern zurückdenkst','Ein Mensch, der dich geprägt hat','Ein schöner gemeinsamer Moment'],['A place you remember fondly','Someone who shaped your life','A happy moment together'])
 el(root,'p',t('Freiwillig und lokal. Ein Eintrag pro Tag, 14 Tage im Überblick. Keine automatische Weitergabe.','Optional and local. One entry per day for 14 days. No automatic sharing.'))
 const status=el(root,'p');status.setAttribute('role','status')
 let current=null,busy=false,entry=0,loaded=-1,loadedDay=0,seq='',timer=0
 const box=el(root,'fieldset');box.disabled=true;box.style.cssText='min-width:0;margin:0;padding:0;border:0'
 const today=el(box,'h3')
 const choices=el(box,'div');choices.style.cssText='display:flex;flex-wrap:wrap;gap:6px'
 labels.forEach((v,i)=>button(choices,(i+1)+' · '+v,()=>rate(i+1)))
 button(choices,t('Heute auslassen','Skip today'),()=>rate(0))
 const question=el(box,'p')
 const graph=el(box,'div');graph.style.cssText='display:grid;grid-template-columns:repeat(7,1fr);gap:3px;margin:12px 0;text-align:center'
 graph.setAttribute('aria-label',t('Letzte sieben Tage','Last seven days'))
 const diary=el(box,'details');el(diary,'summary',t('Tagebuch und Erinnerungen','Diary and memories'))
 const selector=el(diary,'select');selector.style.maxWidth='100%'
 const caption=el(diary,'p'),text=el(diary,'textarea');text.rows=3;text.maxLength=60;text.style.width='100%'
 text.placeholder=t('Bis 60 UTF-8-Bytes','Up to 60 UTF-8 bytes')
 const save=button(diary,t('Eintrag speichern','Save entry'),async()=>{
  const x=enc(text.value.trim().replace(/[\x00-\x1f\x7f]+/g,' '))
  if(x.length>120){status.textContent=t('Bitte kürzen. Umlaute zählen doppelt.','Please shorten. Accents use extra bytes.');return}
  if(loaded!==entry||loadedDay!==current[3])return
  const r=await run('entry,'+entry+','+loadedDay+','+x)
  if(r)status.textContent=t('Lokal gespeichert','Saved locally')
 })
 save.disabled=text.disabled=true
 async function readEntry(){
  entry=Number(selector.value);loaded=-1;text.value='';save.disabled=text.disabled=true
  const i=entry,r=await run('entry,'+i)
  if(!r||i!==entry)return
  loaded=i;loadedDay=r.ec[3];text.value=dec(r.text);save.disabled=text.disabled=false
  caption.textContent=i>=14?memory[i-14]:prompts[r.ec[5+i]-1]||t('Was möchtest du festhalten?','What would you like to remember?')
 }
 selector.onchange=readEntry
 button(diary,t('Eintrag öffnen','Open entry'),readEntry)
 const training=el(box,'details');el(training,'summary',t('Mein Merkspiel','Memory practice'))
 const challenge=el(training,'p'),answer=el(training,'input');answer.inputMode='numeric';answer.autocomplete='off';answer.disabled=true
 const check=button(training,t('Prüfen','Check'),async()=>{
  if(!seq||answer.disabled||!/^[1-3]+$/.test(answer.value))return
  const ok=seq===answer.value;seq='';answer.disabled=check.disabled=true
  if(await run('train,'+Number(ok)))challenge.textContent=ok?t('Gut gemerkt!','Well remembered!'):t('Noch eine Runde in Ruhe?','Try another round at your pace?')
 })
 check.disabled=true
 button(training,t('Neue Runde','New round'),()=>{
  clearTimeout(timer);answer.disabled=check.disabled=true;answer.value=''
  seq=Array.from({length:current[2]},()=>1+Math.floor(Math.random()*3)).join('')
  challenge.textContent=seq.split('').join('  ·  ')
  timer=setTimeout(()=>{challenge.textContent=t('Welche Reihenfolge?','Which order?');answer.disabled=check.disabled=false;answer.focus()},1200+650*seq.length)
 })
 const opts=el(box,'details');el(opts,'summary',t('Tägliche Frage und Stimme','Daily check-in and voice'))
 const at=el(el(opts,'label',t('Uhrzeit · leer = aus ','Time · blank = off ')),'input');at.type='time'
 const sound=el(el(opts,'label',t('Stimme ','Voice ')),'input');sound.type='checkbox'
 button(opts,t('Einstellungen speichern','Save settings'),async()=>{
  const m=at.value?Number(at.value.slice(0,2))*60+Number(at.value.slice(3,5)):-1
  if(await run('config,'+m+','+Number(sound.checked)))status.textContent=t('Gespeichert','Saved')
 })
 const op=button(root,t('Befinden öffnen','Open check-in'),()=>run('read'))
 button(root,t('Emotional Care löschen','Erase Emotional Care'),async()=>{
  if(!confirm(t('Befinden, Notizen, Erinnerungen und Einstellungen hier löschen?','Erase local ratings, entries, memories and settings?')))return
  if(await run('erase')){
   clearTimeout(timer);seq='';answer.value=text.value=caption.textContent=question.textContent=challenge.textContent='';loaded=-1
   check.disabled=answer.disabled=text.disabled=save.disabled=true
   status.textContent=t('Gelöscht','Deleted')
  }
 })
 function display(x){
  const first=!current||current[3]!==x[3];current=x
  box.disabled=false;op.textContent=t('Aktualisieren','Refresh')
  today.textContent=t('Heute · ','Today · ')+(labels[x[5]-1]||t('Wie geht es dir?','How are you?'))
  const date=i=>new Date((x[3]-719468-i)*86400000).toLocaleDateString(t('de-DE','en-GB'),{day:'2-digit',month:'2-digit',timeZone:'UTC'})
  graph.replaceChildren();selector.replaceChildren()
  for(let i=6;i>=0;i--){
   const c=el(graph,'div'),n=x[i+5]
   const b=el(c,'div');b.style.cssText='height:62px;display:flex;align-items:end;justify-content:center'
   const bar=el(b,'div');bar.style.cssText='background:#179b97;border-radius:4px;width:55%;height:'+n*12+'px'
   el(c,'small',date(i));el(c,'div',n?String(n):'–')
  }
  for(let i=0;i<17;i++)el(selector,'option',i<14?date(i)+' · '+(labels[x[i+5]-1]||'–'):memory[i-14]).value=i
  selector.value=String(entry)
  if(first){text.value=question.textContent=caption.textContent='';save.disabled=text.disabled=true;loaded=-1}
  at.value=x[0]<0?'':[Math.floor(x[0]/60),x[0]%60].map(v=>String(v).padStart(2,'0')).join(':')
  sound.checked=!!x[1]
 }
 async function run(cmd){
  if(busy)return
  busy=true;status.textContent='…'
  try{const r=await exchange(cmd);display(r.ec);status.textContent='';return r}
  catch{status.textContent=t('Nicht bestätigt. Uhrzeit, Verbindung und Speicher prüfen.','Not confirmed. Check time, connection and storage.')}
  finally{busy=false}
 }
 async function rate(n){
  const r=await run('rate,'+n)
  if(!r)return
  question.textContent=n?prompts[n-1]:t('Heute keine weitere Frage.','No further question today.')
  if(n)react(n,!!r.ec[1])
 }
 return {run,rate}
}
 emotionalForm95(card(2,t('Mein Befinden','My well-being'),''),t,op=>exchange62('ec95:'+op))
 const readMed93=medicationForm93(card(2,t('Medikamente','Medication'),''),t,op=>exchange62('med93:'+op))
 const readCare91=careForm91(card(2,'Care',''),t,op=>exchange62('care91:'+op))
 const box85=card(4,'Voice Wizard · 12.1.0',t('1 · Aktivierungswort wählen. 2 · Nach dem Countdown zum Mini sprechen und „Fertig & speichern“ antippen. 3 · Einen Befehl lernen und testen. Gespeichert werden nur Klangmuster.','1 · Choose a wake phrase. 2 · After the countdown speak to the Mini and tap Finish & save. 3 · Teach a command and test it. Only patterns are saved.'))
 const phrases85=[t('Hey Nookik · Aktivierungswort','Hey Nookik · Wake phrase'),'Wie spät ist es?','Starte das Quiz','Zeig mir die Nachrichten','Wie geht es dir?','Geh schlafen','Wach auf','Sei leiser','Sei lauter']
 const status85=el('p',box85,t('Mikrofon aus','Microphone off'));status85.setAttribute('role','status')
function wave100(parent,t){
 const box=document.createElement('div')
 box.setAttribute('style','display:flex;align-items:center;gap:3px;height:84px;background:#08263a;border-radius:14px;padding:5px 12px;margin:9px 0;overflow:hidden')
 box.setAttribute('role','meter');box.setAttribute('aria-label',t('Mikrofonpegel','Microphone level'));box.setAttribute('aria-valuemin','0');box.setAttribute('aria-valuemax','100')
 const bars=Array.from({length:28},()=>{const b=document.createElement('span');box.append(b);return b})
 const values=bars.map(()=>0)
 parent.append(box)
 function feed(level,threshold=400,clear=false){
  if(clear)values.fill(0)
  const n=Math.min(100,Math.round(100*Math.sqrt(Math.max(0,level)/Math.max(1200,threshold*4))))
  values.shift();values.push(n);box.setAttribute('aria-valuenow',String(n))
  bars.forEach((b,i)=>b.setAttribute('style','flex:1;min-width:1px;border-radius:5px;background:'+(values[i]>92?'#ffbf6a':values[i]>0?'#56e4d7':'#64869b')+';height:'+Math.max(3,values[i]*.74)+'px'))
 }
 feed(0)
 return {box,feed}
}

 let gen85=0,live85=false,training100=-1,signal100=false
 const dock100=el('div',box85),line100=el('p',dock100)
 dock100.hidden=true;line100.setAttribute('role','status')
 function wizard101(root,make,labels,choose,accept,discard,probe,offer){
  root.setAttribute('style','display:block;flex:1 0 100%;box-sizing:border-box;width:100%;padding:14px;border:1px solid #359792;border-radius:20px;background:#10273b;color:white;margin:10px 0')
  const grade=make('p',''),actions=make('div','')
  actions.setAttribute('style','display:flex;gap:8px;flex-wrap:wrap')
  function btn(de,en,fn){
   const b=document.createElement('button');actions.append(b);b.type='button';b.textContent=t(de,en);b.onclick=fn
   b.setAttribute('style','min-height:44px;white-space:normal;margin:0')
   return b
  }
  const ok=btn('Fertig & speichern','Finish & save',accept),no=btn('Verwerfen','Discard',discard)
  const next=btn('Weiter','Next',()=>choose(index)),test=btn('Erkennung testen','Test recognition',probe)
  const more=btn('Dauerbetrieb einrichten','Set up always listening',offer)
  let index=0
  function state(active,valid=false,quality=0,counts=[],last=-1,testing=false){
   ok.hidden=!active||testing;ok.disabled=!valid;
   ok.setAttribute('style','width:100%;min-height:52px;font-weight:700;border-radius:16px;background:'+(valid?'#63e4cd':'#506475')+';color:'+(valid?'#082638':'white'));no.hidden=!active
   no.textContent=testing?t('Test beenden','End test'):t('Verwerfen','Discard')
   const ready=!!counts[0]&&counts.slice(1).some(n=>n>0)
   test.hidden=more.hidden=active||!ready
   index=counts.findIndex((n,i)=>n===0&&i>last)
   if(index<0)index=counts.findIndex(n=>n===0)
   next.hidden=active||index<0
   if(!next.hidden)next.textContent=t('Weiter mit ','Next · ')+labels[index]
   grade.textContent=active?(testing?t('Nur Erkennung · keine Aktion','Recognition only · no action'):t('Sprich ganz normal. Auch bei einer Pause läuft die Aufnahme weiter. Innerhalb von 20 Sekunden speichern.','Speak naturally. Pauses are fine. Save within 20 seconds.')):quality===1?t('🟢 Gute Aufnahme','🟢 Good sample'):quality===2?t('🟡 Brauchbare Aufnahme','🟡 Usable sample'):quality>=3?t('🔴 Bitte wiederholen','🔴 Try again'):''
  }
  state(false)
  return state
 }
 let state101,counts101=[],testing101=false,base101=0
 function finish101(op){
  if(training100<0&&!testing101)return
  return send85(op,++gen85)
 }
 function probe101(){
  if(live85||always90)return
  testing101=true;training100=-1
  line100.textContent=t('Test startet …','Starting test …')
  state101(true,false,0,[],-1,true)
  return send85('probe',++gen85)
 }
 let waveUI100
 function message100(text){
  if(training100<0)return
  line100.textContent=phrases85[training100]+' · '+text
 }
 function train100(i,row){
  if((testing101||training100>=0)&&live85)return
  training100=i;signal100=false;row.append(dock100);dock100.hidden=false
  if(!waveUI100){
   waveUI100=wave100(dock100,t)
   state101=wizard101(dock100,(tag,v)=>el(tag,dock100,v),phrases85,i=>keys85[i].onclick(),()=>finish101('accept'),()=>finish101('stop'),probe101,()=>{begin90.scrollIntoView?.({block:'center'});begin90.focus?.()})
  }
  base101=counts101[i]||0;testing101=false;state101(true)
  waveUI100.feed(0,400,true)
  message100(t('Mini wird verbunden …','Connecting to Mini …'))
  dock100.scrollIntoView?.({block:'nearest'})
  return send85(String(i),++gen85)
 }
 function button85(label,op){const b=el('button',box85,label);b.type='button';b.onclick=()=>send85(op,++gen85);return b}
 phrases85.push('Pomodoro','Würfel','Social Quiz',t('Eigener Skill','Custom skill'),'Magic Ball','Münzwurf','Memory','Reaktion','Glücksrad',t('Ich brauche Hilfe','I need help'))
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
 const feedback901=[
  '',t('Bitte zuerst den laufenden Mikrofontest oder Lernvorgang stoppen.','Stop the current microphone test or training first.'),
  t('Touchscreen nicht bereit. Mini neu starten.','Touchscreen unavailable. Restart the Mini.'),
  t('Mikrofoneingang nicht verfügbar. Mini neu starten.','Microphone unavailable. Restart the Mini.'),
  t('Zuerst unten „Aktivierungswort“ antippen und z. B. „Hey Nuki“ einsprechen. Danach einen Befehl anlernen.','Tap Wake phrase below, record it, then train one command.'),
  t('Noch ein Befehl fehlt. Unten z. B. „Wie spät ist es?“ antippen und einsprechen.','Train one command below, e.g. the time.'),
  t('Speichern fehlgeschlagen. Gerätespeicher prüfen.','Could not save. Check device storage.'),
  t('Bitte die offene Eingabe, Meldung oder das Spiel direkt am Mini beenden. Dann hier erneut tippen.','Close menus on the Mini and retry.'),
  t('Zuerst Dauerbetrieb ausschalten.','Turn off always listening first.'),
  t('Ruhezeit aktiv. Später versuchen.','Quiet hours active. Try later.'),
  t('Audio belegt. Wiedergabe abwarten.','Audio busy. Wait for playback to finish.'),
  t('Drei Muster gespeichert. Vor neuer Aufnahme eines löschen.','Three samples saved. Clear the slot before training again.')]
 function minute901(input){
  const m=/^([01]\d|2[0-3]):([0-5]\d)(?::00)?$/.exec(input.value)
  return m?60*Number(m[1])+Number(m[2]):-1
 }
 begin90.onclick=()=>{
  const vals=quiet90.checked?[from90,to90].map(minute901):[1320,360]
  if(vals.includes(-1)||vals[0]===vals[1]){info90.textContent=t('Bitte zwei unterschiedliche Uhrzeiten wählen.','Choose two different times.');return}
  begin90.disabled=true
  info90.textContent=t('Dauerbetrieb wird aktiviert …','Enabling always listening …')
  return send85('auto90'+Number(quiet90.checked)+vals.map(v=>String(v).padStart(4,'0')).join(''),++gen85)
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
  b.onclick=()=>train100(i,row);row.append(b,del);row.hidden=i>=9;return b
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
  if(!/^\d+$/.test(op)&&!/^(yes|bad|fix|auto90)/.test(op)&&!op.startsWith("drop")&&!['accept','probe','stop','erase','read','off90'].includes(op)&&live85)return send85('read',g)
  live85=true
  try{
   const answer901=await exchange62('vc85:'+op)
   if(g!==gen85)return
   if(answer901.voiceError){
    live85=false;begin90.disabled=false
    info90.textContent=status85.textContent=feedback901[answer901.voiceError]||t('Gerät prüfen','Check device')
    if(testing101)line100.textContent=status85.textContent
    message100(status85.textContent);training100=-1;testing101=false;state101?.(false)
    return
   }
   const [mask,on,id,armed,ready,counts,sense,noise,threshold,quality,wakes,commands,rejected,expired,pending,nonce,installed,extra,query,spoken,enabled90,listening90,q90,a90,b90,quietNow90,clock901,page901,err901,level100,peak100,sample100,countdown101]=answer901.vc85
   if(g!==gen85)return
   live85=!!on;always90=!!enabled90
   if(!loaded90||enabled90){loaded90=true;from90.value=fmt90(a90);to90.value=fmt90(b90);quiet90.checked=!!q90}
   begin90.disabled=!!on||always90;from90.disabled=to90.disabled=quiet90.disabled=always90
   const missing901=!(mask&1)?4:!(mask&(510|(installed<<9)))?5:0
   info90.textContent=!always90?(on?feedback901[1]:missing901?feedback901[missing901]:t('Bereit. Dauerbetrieb aktivieren.','Ready to enable.')):
    listening90?t('✓ Dauerbetrieb aktiv · Mikrofon hört lokal zu','✓ Enabled · listening locally'):
    !clock901?t('Gespeichert · warte auf Uhrzeit. WLAN und Zeitsynchronisation prüfen.','Saved · waiting for time sync. Check Wi-Fi.'):
    quietNow90?t('Gespeichert · Pause während der Ruhezeit.','Saved · paused during quiet hours.'):
    page901?t('Gespeichert · am Mini zum Startbildschirm zurückkehren.','Saved · return to the Mini home screen.'):
    query?t('Gespeichert · bitte die Rückfrage beantworten.','Saved · answer the pending question.'):
    err901&&err901!==2?t('Gespeichert · Mikrofoneingang prüfen.','Saved · check microphone.'):
    t('Gespeichert · Mikrofon startet nach der Audioausgabe.','Saved · waiting for audio to finish.')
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
     phrases85.forEach((v,i)=>{if(i&&i!==18&&i!==pending&&(i<9||(installed&(1<<(i-9)))))el('option',fix89,v).value=i})
     token88=nonce;clearTimeout(hide88);note88.textContent=''
     hide88=setTimeout(()=>{feedback88.hidden=true},30000)
    }
   }
   if(/^(yes|bad|fix)/.test(op))note88.textContent=t('Danke, Rückmeldung gespeichert.','Thanks, feedback saved.')
   else if(op==='clear88')note88.textContent=t('Anpassungen zurückgesetzt.','Adaptations reset.')
   else if(op!=='read')note88.textContent=''
   const grades=t(['','Gut','Brauchbar','Zu wenig Signal · näher ans Mikrofon und erneut versuchen','Zu lang · kürzer sprechen','Übersteuert · Abstand erhöhen','Zu leise · näher sprechen'],['','Good','Usable','Not enough signal · move closer and retry','Too long · shorten','Clipping · move away','Too quiet · move closer'])
   quality87.textContent=(ready?t('Umgebungspegel ','Noise level ')+noise+t(' · Schwelle ',' · Threshold ')+threshold:'')+(quality?t(' · Aufnahme · ',' · Sample · ')+grades[quality]:'')
   summary87.textContent=t('Seit Neustart oder Reset · Aktivierungen ','Since boot or reset · Wakes ')+wakes+t(' · Befehle erkannt ',' · Commands recognized ')+commands+t(' · Verworfen ',' · Rejected ')+rejected+t(' · Zeitfenster abgelaufen ',' · Expired ')+expired
   sense86.value=String(sense);sense86.disabled=!!on
   counts101=[];let trained89=0,total89=0,examples89=0
   keys85.forEach((b,i)=>{
    const present=i<9||!!(installed&(1<<(i-9)))
    b.parentElement.hidden=!present
    const n=((i<9?counts:extra)>>(2*(i<9?i:i-9)))&3
    counts101[i]=present?n:-1;if(present){total89++;examples89+=n;if(n)trained89++}
    b.disabled=always90||!!on||n>=3;b.textContent=phrases85[i]+' · '+n+'/3'})
   progress89.textContent=trained89+' / '+total89+t(' angelernt · ',' trained · ')+examples89+t(' Beispiele',' samples')
   status85.textContent=on?(!ready?t('Kalibriere · kurz still bleiben…','Quiet please…'):armed?t('Befehl sagen','Say command'):t('Jetzt sprechen','Speak now')):id===-5?t('Nicht gespeichert · erneut versuchen','Not saved · retry'):id===-4?t('Speicher voll oder Schreibfehler','Storage full or write failed'):id===-2?t('Gelernt · Mikrofon aus','Learned · Mic off'):id>0?phrases85[id]+' ✓':t('Mikrofon aus','Mic off')
   if(always90&&!on)status85.textContent=t('Mikrofon pausiert','Microphone paused')
   if(testing101){
    if(on)waveUI100.feed(level100||0,threshold)
    line100.textContent=on?(!ready?t('Kurz still bleiben …','Quiet please …'):armed?t('✓ Jetzt Befehl sagen','✓ Say command now'):t('Aktivierungswort sagen','Say wake phrase')):id>0?'✓ '+phrases85[id]+t(' erkannt',' recognized'):op==='stop'?t('Test beendet','Test ended'):t('Nicht erkannt · Test wiederholen','Not recognized · retry')
    if(!on){testing101=false;state101(false,false,0,counts101)}
   }
   if(training100>=0){
    if(on&&typeof level100==='number')waveUI100.feed(level100,threshold)
    signal100=signal100||!!sample100
    const text=on?(countdown101?t("Ruhe · ","Quiet · ")+countdown101:ready&&sample100>=6?t('Signal erkannt · jetzt speichern','Signal detected · save now'):ready&&sample100?t('Ich höre dich · weiter sprechen','Listening · keep speaking'):status85.textContent):id===-8?t('Zeit abgelaufen · nicht gespeichert','Timed out · not saved'):op==='stop'&&counts101[training100]<=base101?t('Verworfen · kein neues Muster','Discarded · no new sample'):id===-2||counts101[training100]>base101?t('✓ Muster gespeichert','✓ Pattern saved'):id===-5?grades[quality]||status85.textContent:id===-4?status85.textContent:err901?t('Mikrofon unterbrochen. Mikrofontest starten.','Microphone interrupted. Run the microphone test.'):signal100?t('Nicht gespeichert. Bitte erneut versuchen.','Not saved. Please retry.'):t('Keine Sprache erkannt. Mikrofontest starten.','No speech detected. Run the microphone test.')
    message100(text)
    state101(!!on,!!ready,on||op==='stop'?0:quality,counts101,id===-2?training100:-1)
    if(!on)waveUI100.feed(0,400,true)
    if(!on)training100=-1
   }
   if((on||always90)&&!document.hidden)setTimeout(()=>send85('read',g),always90?1200:training100>=0||testing101?130:500)
  }catch(error){if(g===gen85){
   live85=false;begin90.disabled=false
   info90.textContent=status85.textContent=error.message==='pair'?t('Bitte den Mini zuerst koppeln.','Pair your Mini first.'):t('Keine Bestätigung. Kopplung, Verbindung und Startbildschirm am Mini prüfen.','No confirmation. Check pairing, connection and Mini home screen.')
   if(testing101)line100.textContent=status85.textContent
    message100(status85.textContent);training100=-1;testing101=false;state101?.(false)
   keys85.forEach(b=>b.disabled=false)
  }}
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
 globalThis.brain120(card(4,'Home Brain',t('KI-Einstellungen','AI settings')),t,async()=>{
  const r=await exchange62('brain120')
  if(!r.allowed)throw Error('403')
  return {traits:r.traits,feelings:r.feelings}
 })
 const nv121=card(4,'Natural Voice · 12.1.3',t('Am Mac den Code eingeben. Für „Hey Nookik“ das Aktivierungswort anlernen und den Dauerbetrieb einschalten. Alternativ direkt aufnehmen.','Enter code on Mac. Train the wake word and enable listening or start manually.'))
 const panel121=el('div',nv121)
 panel121.style.cssText='display:none;padding:14px;border:1px solid #488787;border-radius:16px;margin:12px 0'
 const label121=el('label',panel121,t('Sprachcode für den Mac','Voice code for Mac'))
 const link121=el('input',panel121)
 label121.htmlFor=link121.id='miniVoiceCode121'
 link121.readOnly=true;link121.autocomplete='off';link121.spellcheck=false
 link121.style.cssText='box-sizing:border-box;width:100%;font:16px monospace;user-select:text;-webkit-user-select:text;margin:10px 0'
 function select121(){link121.focus();link121.select();link121.setSelectionRange(0,link121.value.length)}
 link121.onclick=select121
 const copy121=el('button',panel121,t('Code kopieren','Copy code'))
 copy121.type='button';copy121.style.width='100%'
 const info121=el('p',panel121)
 info121.setAttribute('role','status')
 let expiry121
 function clear121(){clearTimeout(expiry121);link121.value='';panel121.style.display='none';info121.textContent=''}
 window.addEventListener('pagehide',clear121)
 copy121.onclick=async()=>{
  if(!link121.value)return
  let ok=false
  try{await navigator.clipboard.writeText(link121.value);ok=true}
  catch{select121();try{ok=document.execCommand('copy')}catch{}}
  info121.textContent=ok?t('Kopiert. Im Home Brain einfügen.','Copied. Paste into Home Brain.'):t('Code markiert. Zum Kopieren gedrückt halten.','Code selected. Press and hold to copy.')
 }
 const msg121=el('p',nv121),wave121=el('meter',nv121)
 wave121.max=4000
 let timer121
 async function voice121(op){
  try{
   const r=await exchange62('voice121:'+op)
   if(r.code){
    clear121();link121.value=r.code;panel121.style.display='block'
    info121.textContent=t('30 Minuten gültig. Nur im Home Brain eingeben.','Valid for 30 minutes. Use only in Home Brain.')
    expiry121=setTimeout(clear121,1800000);msg121.textContent='';return
   }
   if(op==='off'||r.online)clear121()
   wave121.value=r.level||0
   msg121.textContent=r.online?t(['Verbunden','Ich höre zu','Übertragen','Ich denke nach','Bereit','Ich spreche'],['Connected','Listening','Sending','Thinking','Ready','Speaking'])[r.stage]:t('Home Brain nicht verbunden','Home Brain disconnected')
   if(r.stage)timer121=setTimeout(()=>voice121('state'),450)
  }catch{msg121.textContent=t('Kopplung, Ruhezeit und Gesichtsanzeige prüfen','Check pairing, quiet hours and face mode')}
 }
 for(const [op,de,en] of [['link','Mac koppeln · 30 Minuten','Pair Mac · 30 min'],['state','Verbindung prüfen','Check connection'],['start','Jetzt sprechen','Speak now'],['finish','Fertig gesprochen','Done speaking'],['stop','Stopp','Stop'],['off','Trennen und Mikrofon aus','Disconnect and mute']]){
  el('button',nv121,t(de,en)).onclick=()=>{clearTimeout(timer121);voice121(op)}
 }
 const health1111=card(4,t('Touchdiagnose','Touch diagnostics'),t('Seit dem Start · Nach einer Geste erneut abrufen.','Since startup · Refresh after a gesture.'))
 const read1111=el('button',health1111,t('Touch prüfen','Check touch'))
 const result1111=el('p',health1111);result1111.setAttribute('role','status')
 read1111.onclick=async()=>{
  try{
   const r=await exchange62('touch1111')
   result1111.textContent=[r.ready?t('Sensor bereit','Sensor ready'):t('Sensor fehlt','Sensor missing'),r.wait?t('Display loslassen','Release display'):'',r.away?t('Abwesend','Away'):'',r.mail?t('Post vorhanden','Mail present'):'',r.blocked?t('Ton hängt','Audio stalled'):'',...t(['Kontakte','Streicheln','Kitzeln','Sensor-Neustarts','Busfehler in Folge','Audiostopps','Seite'],['Contacts','Strokes','Tickles','Panel resets','Consecutive errors','Audio stops','Page']).map((v,i)=>v+' '+r[['contacts','stroke','tickle','reset','faults','audio','page'][i]])].filter(Boolean).join(' · ')
  }catch{result1111.textContent=t('Verbindung und Kopplung prüfen','Check connection and pairing')}
 }
 const diag=card(4,t('Health Monitor · 12.1.0','Health Monitor · 12.1.0'),t('Lokale Messwerte seit dem Start. Die letzte Phase ist ein Hinweis auf den Zeitpunkt, keine Fehlerursache.','Local readings since startup. The last phase indicates timing only.'))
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
   snapshot82={version:'12.1.0',source:'M02',uptimeSeconds:a[0],freeBytes:a[6],minFreeBytes:a[7],largestBlock:a[8],psramFreeBytes:a[10],lowPS,windows,elapsedSeconds:elapsed,flags,verdict,faults:count,lastFault:{reason,stage,seconds},touchResets:a[15],wifiDrops:a[16],maxLoopMs:a[19]}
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
 Studio111(card(3,'Skill Studio 2.0',t('Für Geräte ohne Social-Verbindung','For devices without a Social connection')),t,async d=>{
  const s=await exchange62('studio:begin'),rev=s.version+1
  const data=new TextEncoder().encode('S4:'+rev+':'+d.body)
  const send=(i,b)=>exchange62('studio:'+s.nonce+':'+i+':'+b)
  for(let i=0;i<data.length;i+=60){
   const part=data.slice(i,i+60)
   if((await send(i,Array.from(part,x=>x.toString(16).padStart(2,'0')).join(''))).offset!==i+part.length)throw Error()
  }
  if((await send(data.length,'commit')).version!==rev)throw Error()
 })
 const catalog11=card(3,'Nookik Skill Standard · 1.0',t('Am Mini registrierte Module. Der Status zeigt den letzten Stand beim Abruf.','Registered Mini modules. Status is a snapshot.'))
 const load11=el('button',catalog11,t('Skill-Status abrufen','Read skill status'))
 load11.type='button'
 const result11=el('div',catalog11)
 load11.onclick=async()=>{
  if(load11.disabled)return
  load11.disabled=true;result11.replaceChildren()
  try{
   const s=await exchange62('nss:status')
   if(s.nss!=='1.0'||s.count!==19)throw Error()
   const states=t(['Installiert','Bereit','Gestartet','Aktiv','Pausiert','Beendet','Abgebrochen','Fehler'],['Installed','Ready','Started','Active','Paused','Ended','Cancelled','Failed'])
   for(let i=0;i<s.count;i++){
    const m=await exchange62('nss:'+i)
    const details=el('details',result11)
    const state=m.bit&&!(m.bit&s.installed)?t('Nicht installiert','Not installed'):i===s.index?states[s.state]:t('Registriert','Registered')
    el('summary',details,m.id.slice(11)+' · '+state)
    el('p',details,m.id)
    const names=['network.weather','network.news','location.postcode','audio.speak','audio.play','microphone.listen','emotions.read','emotions.write','motion.arm','motion.drive','memory.read','memory.write','social.send','care.read','personality.read','display.notify']
    el('small',details,t('Modulrechte · ','Module permissions · ')+(names.filter((v,k)=>m.permissions&(1<<k)).join(', ')||t('keine','none')))
   }
  }catch{result11.textContent=t('Kopplung, Verbindung und Firmware 11 prüfen.','Check pairing, connection and firmware 11.')}
  finally{load11.disabled=false}
 }
 async function exchange62(c){
  if(!key)throw Error('pair')
  const response=await fetch('/v1',{method:'POST',headers:{'X-Nookik':c,'X-Device-Key':key},signal:globalThis.AbortSignal?.timeout?.(15000)})
  if(!response.ok)throw Error(response.status===401?'pair':'device')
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
  if(read){if(i===4)reload61();window.scrollTo(0,0);if(i===2){nightSync(false);readCare91().finally(readMed93)}if(i===1||i===2)sync();if(i===1){evolution75.run();readBond();diary();initiative();environment();hobbies()}}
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
