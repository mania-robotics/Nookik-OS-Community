// SPDX-License-Identifier: MPL-2.0
function controls54(t,root,request){
 const add=(p,tag,text='')=>{const e=document.createElement(tag);e.textContent=text;p.append(e);return e}
 add(root,'small',t('Smart Assistant · Bei aktiver Eigeninitiative kann Nookik bis zu 15 Minuten vorher an Mein Tag erinnern. Jede Vorschau zählt als Impuls.','Smart Assistant · With initiative enabled, My day reminders may appear up to 15 minutes early. Each preview counts as a prompt.'))
 const checks=t(['Aktivieren','Tagesbegrüßung','Rückblicke aus dem Tagebuch','Spielvorschläge','Gruß mit Stimme','Kurze Gespräche','Lernaufgabe anbieten'],['Enable','Daily greeting','Diary memories','Game suggestions','Voice greeting','Quick conversations','Suggest daily lesson']).map(name=>{
  const l=add(root,'label',name);l.style.display='flex';l.style.justifyContent='space-between'
  const c=add(l,'input');c.type='checkbox';c.style.width='auto';return c
 })
 add(root,'small',t('Nookik berücksichtigt Stimmung, Vertrautheit und Rituale. Später verlängert die Pause vor dem nächsten Vorschlag.','Nookik considers mood, familiarity and rituals. Later increases the interval before the next suggestion.'))
 const pace=add(add(root,'label',t('Aktivität ','Activity ')),'select')
 t(['Zurückhaltend','Ausgeglichen','Aktiv'],['Reserved','Balanced','Active']).forEach((s,i)=>add(pace,'option',s).value=i+1)
 function field(name,type,min,max){
  const n=add(add(root,'label',name),'input');n.type=type;n.required=true
  if(type==='number'){n.min=min;n.max=max}
  return n
 }
 const cap=field(t('Impulse pro Tag','Prompts per day'),'number',1,8)
 const vol=field(t('Grußlautstärke (% der Gerätelautstärke)','Greeting volume (% of device volume)'),'number',0,100)
 const from=field(t('Zusätzliche Ruhe ab','Extra quiet from'),'time'),to=field(t('Bis','Until'),'time')
 add(root,'small',t('Gleiche Zeiten deaktivieren die zusätzliche Ruhe. Schlaf und Ruhemodus haben Vorrang.','Equal times disable extra quiet hours. Sleep and quiet mode take priority.'))
 const btn=add(root,'button',t('Speichern','Save'));btn.type='button';btn.disabled=true
 const status=add(root,'p');status.setAttribute('role','status')
 const format=n=>String(Math.floor(n/60)).padStart(2,'0')+':'+String(n%60).padStart(2,'0')
 const minute=n=>Number(n.value.slice(0,2))*60+Number(n.value.slice(3))
 async function sync(save=false){
  if(save&&![cap,vol,from,to].every(n=>n.reportValidity()))return
  btn.disabled=true
  try{
   const data=save?[checks.reduce((a,c,i)=>a+(c.checked?1<<i:0),0),+pace.value,+cap.value,+vol.value,minute(from),minute(to)]:null
   const [flags,p,l,v,a,b]=await request(data)
   checks.forEach((c,i)=>c.checked=!!(flags&(1<<i)))
   pace.value=p;cap.value=l;vol.value=v;from.value=format(a);to.value=format(b)
   status.textContent=save?t('Gespeichert','Saved'):''
   btn.disabled=false
  }catch{status.textContent=t('Einstellungen nicht verfügbar. Menü schließen und erneut öffnen.','Settings unavailable. Close the menu and retry.');btn.disabled=!save}
 }
 btn.onclick=()=>sync(true)
 return sync
}
