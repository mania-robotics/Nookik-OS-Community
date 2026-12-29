// SPDX-License-Identifier: MPL-2.0
// Portable settings only. No account data, URLs, credentials or executable fields.
const NCP62=(()=>{
 const fields=['profile','night','activities','volume','language','touch','invites','drink','break','quiz','call','appointment','traits','persona74']
 const eq=(a,b)=>JSON.stringify(a)===JSON.stringify(b)
 const num=(v,n)=>Number.isInteger(v)&&v>=0&&v<=n
 const tuple=(v,max)=>Array.isArray(v)&&v.length===max.length&&max.every((n,i)=>num(v[i],n))
 function check(p){
  if(!p||p.ncp!=='1.0'||Object.keys(p).length<2)throw Error('NCP 1.0')
  for(const [k,v] of Object.entries(p)){
   if(k==='ncp')continue
   const i=fields.indexOf(k)
   if(i===13){
    if(Object.keys(p).length!==2||!Array.isArray(v)||v.length<8||v.length>56||(v.length-8)%6||!v.slice(0,8).every(x=>num(x,100)))throw Error('persona')
    for(let j=8;j<v.length;j+=6)if(!tuple(v.slice(j,j+6),[11,5,100,5,40,10])||[0,8,9].includes(v[j]))throw Error('rule')
    continue
   }
   if(i<0||!(i===0?tuple(v,[3,127,2,1,1,2,2,2,1])&&v[0]>0&&(v[0]!==1||v[8]===1)&&!(v[8]&&v[2]===2):
     i===1?tuple(v,[1439,1439,1])&&v[0]!==v[1]:
     i===2?tuple(v,[1,15])&&v[1]>0:
     i===3?num(v,100):i<7?num(v,1):i===12?tuple(v,Array(8).fill(100)):num(v,4319)))throw Error('NCP 1.0')
  }
  return p
 }
 function labels(t){
  return t(['Nutzerprofil','Nachtzeiten','Eigenleben','Lautstärke','Sprache','Berührung stumm','Spieleinladungen','Trinken','Pause','Quiz','Anrufen','Termin','Persönlichkeit'],['User profile','Night hours','Hobbies','Volume','Language','Mute touch','Game invitations','Drink','Break','Quiz','Call','Appointment','Personality'])
 }
 const clock=m=>[Math.floor(m%1440/60),m%60].map(n=>String(n).padStart(2,'0')).join(':')
 const traitNames=t=>t(['Verspieltheit','Neugier','Gesprächigkeit','Eigeninitiative','Humor','Fürsorglichkeit','Bewegungsfreude','Aufmerksamkeitsbedürfnis'],['Playfulness','Curiosity','Talkativeness','Initiative','Humour','Caring','Movement','Need for attention'])
 function describe(k,v,t){
  if(k==='traits')return traitNames(t).map((name,i)=>name+' '+v[i]+' %').join(' · ')
  const on=x=>x?t('an','on'):t('aus','off')
  if(k==='profile')return ['–','Kids','Teens & Adults','Seniors'][v[0]]+' · '+[
   t(['Spielen','Mein Tag','Kontakt'],['Play','My day','Contact'])[v[2]],
   t('Groß ','Large ')+on(v[3]),t('Kontrast ','Contrast ')+on(v[4]),
   t(['Klassisch','Sanft','Lebendig'],['Classic','Gentle','Lively'])[v[5]],
   t('Impulse ','Prompts ')+t(['aus','selten','normal'],['off','fewer','normal'])[v[6]],
   t(['Allgemeinwissen','Einstieg','Kultur'],['General','Starter','Culture'])[v[7]],
   t('Social-Pause ','Pause Social ')+on(v[8])].join(' · ')
  if(k==='night')return v[2]?clock(v[0])+' – '+clock(v[1]):on(0)
  if(k==='activities')return on(v[0])+' · '+t(['Garten','Ball','Zeichnen','Sterne'],['Garden','Ball','Drawing','Stars']).filter((_,i)=>v[1]&(1<<i)).join(', ')
  if(k==='volume')return v+' %'
  if(k==='language')return ['Deutsch','English',t('Sprachpaket','Language pack')][v]
  if(k==='touch'||k==='invites')return on(v)
  return v<0?t('Offen','Pending'):v<1440?on(0):clock(v)+(v>=2880?t(' täglich',' daily'):t(' einmal',' once'))
 }
 function summary(root,p,t){
  for(const [i,k] of fields.entries())if(k in p){
   if(k==='persona74'){
    const note=document.createElement('p')
    note.textContent=describe('traits',p[k].slice(0,8),t)+t(' · Neue Regeln: ',' · New rules: ')+(p[k].length-8)/6
    root.append(note);continue
   }
   const line=document.createElement('p'),strong=document.createElement('strong')
   strong.textContent=labels(t)[i]+' · ';line.append(strong,describe(k,p[k],t));root.append(line)
  }
 }
 async function write(p,io,progress){
  check(p)
  const keys=fields.filter(k=>k in p)
  const before=await io.read(keys)
  if(keys.some(k=>before[k]==null||before[k]===-1))throw Error('pending')
  if(p.profile&&before.profile?.[0]===1&&p.profile[0]!==1&&!io.parent)throw Error('parent')
  for(const [i,k] of keys.entries()){
   if(!eq(p[k],before[k]))await io.put(k,p[k])
   progress(i+1,keys.length)
  }
  const after=await io.read(keys)
  if(keys.some(k=>!eq(p[k],after[k])))throw Error('verify')
  return true
 }
 function receiver(root,t,io,open){
  const add=(tag,text='')=>{const el=document.createElement(tag);el.textContent=text;root.append(el);return el}
  add('h2',t('Profil übernehmen','Import profile'))
  add('p',t('Aus Social oder per NCP-Datei. Nur die angezeigten Einstellungen werden ersetzt.','From Social or an NCP file. Only listed settings will be replaced.'))
  const file=add('input');file.type='file';file.accept='.json';file.setAttribute('aria-label','NCP 1.0')
  const view=add('div'),guard=add('label'),parent=document.createElement('input')
  parent.type='checkbox';guard.append(parent,t(' Als Elternteil bestätigen (Kids)',' Parent confirmation (Kids)'))
  const apply=add('button',t('Prüfen und übernehmen','Review and apply'));apply.type='button'
  const note=add('p');note.setAttribute('role','status')
  let pending=null,busy=false,peer=null
  function reply(status){if(peer)peer.source.postMessage({type:'ncp62',status},peer.origin)}
  function show(p,event){
   if(busy)return
   peer=event;pending=null;view.replaceChildren();apply.hidden=guard.hidden=true;parent.checked=false
   note.textContent=''
   try{
    if(!p)return
    pending=check(p);summary(view,p,t)
    guard.hidden=!p.profile;apply.hidden=false
    reply('review')
   }catch{note.textContent=t('Ungültiges Profil. Bitte NCP 1.0 wählen.','Invalid profile. Select NCP 1.0.');reply('error')}
  }
  show(null)
  file.onchange=async()=>{
   try{const f=file.files[0];if(!f||f.size>4096)throw Error();show(JSON.parse(await f.text()))}
   catch{show({})}
   file.value=''
  }
  apply.onclick=async()=>{
   if(!pending||busy)return
   if(pending.profile?.[0]===1&&!parent.checked){note.textContent=t('Bitte als Elternteil bestätigen.','Parent confirmation required.');return}
   if(!confirm(t('Diese Werte am Ziel ersetzen? Nicht aufgeführte Einstellungen bleiben erhalten.','Replace these settings? Other settings will stay unchanged.')))return
   busy=true;apply.disabled=file.disabled=true;io.parent=parent.checked
   try{
    await write(pending,io,(i,n)=>note.textContent=i+' / '+n)
    apply.hidden=guard.hidden=true;pending=null
    note.textContent=t('Gespeichert und geprüft.','Saved and verified.');reply('verified')
    io.finish?.()
   }catch(e){
    note.textContent=e.message==='parent'?t('Kids ist aktiv. Bitte als Elternteil bestätigen.','Kids is active. Parent confirmation required.'):t('Nicht vollständig bestätigt. Menü schließen, offene Erinnerungen prüfen und erneut versuchen. Einzelne Werte können bereits gespeichert sein.','Not fully verified. Close menus, check reminders and retry. Some values may already be saved.')
    reply('error')
   }finally{busy=false;apply.disabled=file.disabled=false}
  }
  const origins=['https://nookik.com','https://www.nookik.com']
  if(location.pathname.startsWith('/virtual/')&&location.protocol==='https:')origins.push(location.origin)
  if(window.opener&&location.hash==='#ncp62'){
   const opener=window.opener
   window.addEventListener('message',e=>{
    if(e.source!==opener||!origins.includes(e.origin)||e.data?.type!=='ncp62-transfer'||pending||busy)return
    open();show(e.data.profile,e);root.scrollIntoView({block:'center'})
   })
   for(const origin of new Set(origins))opener.postMessage({type:'ncp62',status:'ready'},origin)
  }
 }
 return {check,summary,write,receiver,traitNames,fields,clock,labels}
})()

// 7.5 · shared local journal for Mini and Virtual
function evolutionPanel75(root,t,exchange){
 const names=NCP62.traitNames(t)
 const causes=t(['Dein Zug','Teamquiz','Grußkarte','Streicheln','Kitzeln','Füttern'],['Your turn','Team quiz','Shared card','Stroking','Tickling','Feeding'])
 const targets=[0,1,2,5,4,7]
 function add(p,k,v=''){const n=document.createElement(k);n.textContent=v;p.append(n);return n}
 add(root,'p',t('Jede der sechs gemeinsamen Aktivitäten erhöht einmal täglich einen Wert um bis zu zwei Punkte. Pausieren erhält das Gelernte. Ein neues Basisprofil startet neu.','Each shared activity can add up to two points to one trait once a day. Pausing keeps learning. A new base profile starts fresh.'))
 const note=add(root,'p');note.setAttribute('role','status')
 const controls=add(root,'div'),limit=add(controls,'select')
 limit.setAttribute('aria-label',t('Maximaler Zuwachs','Maximum gain'))
 for(const n of [5,10,20])add(limit,'option',t('Grenze +','Limit +')+n).value=n
 const toggle=add(controls,'button',t('Lernen','Learning')),refresh=add(controls,'button',t('Aktualisieren','Refresh')),clear=add(controls,'button',t('Zurücksetzen','Reset'))
 for(const n of [toggle,refresh,clear])n.type='button'
 const values=add(root,'div'),log=add(root,'ol')
 let enabled=false,busy=false
 function draw(d){
  if(!Array.isArray(d)||d.length<19||(d.length-19)%4)throw Error()
  enabled=!!d[0];limit.value=String(d[1])
  toggle.textContent=enabled?t('Pausieren','Pause'):t('Lernen aktivieren','Enable learning')
  note.textContent=d[2]?t('Speicher prüfen. Lernen angehalten.','Storage error. Learning stopped.'):enabled?t( 'Lernen aktiv · Frage „Weißt du noch?“ oder sprich über Spiele und Freude. Pause stoppt auch diese Rückblicke.','Learning on · Ask “Do you remember?” or talk about games and joy. Pausing stops these reflections too.' ):t('Lernen aus','Learning off')
  values.replaceChildren();log.replaceChildren()
  add(values,'h4',t('Basis → aktuell','Base → current'))
  names.forEach((name,i)=>{
   const a=d[3+2*i],b=d[4+2*i]
   add(values,'div',name+' · '+a+' → '+b+(b>a?' (+'+(b-a)+')':''))
  })
  add(values,'h4',t('Letzte acht Veränderungen','Last eight changes'))
  if(d.length===19)add(values,'p',t('Noch keine Veränderung.','No changes yet.'))
  for(let i=19;i<d.length;i+=4){
   const [day,k,a,b]=d.slice(i,i+4),s=String(day)
   const date=t(s.slice(6)+'.'+s.slice(4,6)+'.'+s.slice(0,4),s.slice(0,4)+'-'+s.slice(4,6)+'-'+s.slice(6))
   add(log,'li',date+' · '+causes[k]+' · '+names[targets[k]]+' '+a+' → '+b)
  }
 }
 async function run(action=''){
  if(busy)return
  busy=true;controls.inert=true
  try{draw(await exchange(action))}
  catch{note.textContent=t('Speicher oder Verbindung prüfen. Bitte aktualisieren.','Check storage or connection and refresh.')}
  finally{busy=false;controls.inert=false}
 }
 toggle.onclick=()=>run(enabled?'off':'on')
 refresh.onclick=()=>run()
 limit.onchange=()=>run(limit.value)
 clear.onclick=()=>{if(confirm(t('Gelernte Werte und Persönlichkeitstagebuch löschen? Das Basisprofil bleibt erhalten.','Erase learned values and personality history? The base profile stays.')))run('reset')}
 return {run,draw}
}
