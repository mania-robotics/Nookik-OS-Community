// SPDX-License-Identifier: MPL-2.0
function controls58(root,t,request){
 const names=t(['Gärtnern','Ballspiel','Zeichnen','Sternenschau'],['Gardening','Ball play','Sketching','Stargazing'])
 const add=(parent,tag,text='')=>{const el=document.createElement(tag);el.textContent=text;parent.append(el);return el}
 add(root,'small',t('Nach 90 Sekunden Ruhe kann ich mich pro Zeitfenster einmal für 12 Sekunden selbst beschäftigen. Schlaf und direkte Bedienung gehen vor.','After 90 idle seconds I can spend 12 seconds on a hobby once per time slot. Sleep and interaction come first.'))
 const checks=[t('Eigenleben aktivieren','Enable autonomous life'),...names].map(label=>{
  const row=add(root,'label');row.style.cssText='display:flex;align-items:center;gap:10px;padding:7px 0'
  const box=add(row,'input');box.type='checkbox';box.style.width='auto'
  add(row,'span',label);return box
 })
 const status=add(root,'p');status.setAttribute('role','status')
 const save=add(root,'button',t('Speichern','Save')),refresh=add(root,'button',t('Tagesplan laden','Load day plan'))
 const plan=add(root,'div'),erase=add(root,'button',t('Eigenleben zurücksetzen','Reset autonomous life'))
 let pending=false
 async function sync(arg=''){
  if(pending)return
  pending=true
  for(const node of [...checks,save,refresh,erase])node.disabled=true
  let ok=false
  try{
   const [enabled,mask,scores,done,active,...rest]=await request(arg)
   if(rest[5])throw Error()
   checks[0].checked=!!enabled
   for(let i=0;i<4;i++)checks[i+1].checked=!!(mask&(1<<i))
   plan.replaceChildren()
   status.textContent=enabled?(active>=0?t('Gerade: ','Now: ')+names[active]:t('Eigenleben aktiv','Autonomous life enabled')):t('Eigenleben aus','Autonomous life off')
   if(enabled){
    add(plan,'strong',t('Tagesplan · mögliche Hobbys','Day plan · possible hobbies'))
    for(let i=0;i<4;i++){
     const row=add(plan,'p',(i===rest[4]?'› ':'')+['06–10','10–14','14–18','18–22'][i]+' · '+(done&(1<<i)?t('Erledigt','Done'):names[rest[i]]||t('Uhr stellen','Set clock')))
     row.style.margin='6px 0'
    }
   }
   add(plan,'strong',t('Interessen','Interests'))
   for(let i=0;i<4;i++){
    const row=add(plan,'div',names[i]);row.style.cssText='display:flex;justify-content:space-between;align-items:center;margin:8px 0'
    const bar=add(row,'progress');bar.style.width='43%';bar.max=15;bar.value=(scores>>(i*4))&15;bar.setAttribute('aria-label',names[i])
   }
   ok=true
  }catch{status.textContent=t('Daten nicht verfügbar. Erneut laden.','Unavailable. Reload to retry.')}
  finally{pending=false;refresh.disabled=erase.disabled=false;for(const node of [...checks,save])node.disabled=!ok}
 }
 for(const b of [save,refresh,erase])b.type='button'
 save.onclick=()=>{
  const mask=checks.slice(1).reduce((a,c,i)=>a|(c.checked?1<<i:0),0)
  if(!mask){status.textContent=t('Wähle mindestens ein Hobby.','Choose at least one hobby.');return}
  sync(Number(checks[0].checked)+'/'+mask)
 }
 refresh.onclick=()=>sync()
 erase.onclick=()=>{if(confirm(t('Nur Hobbys, Interessen und Tagesfortschritt löschen?','Clear hobbies, interests and daily progress only?')))sync('x')}
 return sync
}
