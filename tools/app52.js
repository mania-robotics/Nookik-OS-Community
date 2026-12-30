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
 $('#caption').textContent='Companion Intelligence · 8.0'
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
 function show(i,read){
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
