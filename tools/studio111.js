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
