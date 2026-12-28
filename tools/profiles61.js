// SPDX-License-Identifier: MPL-2.0
function defaults61(id){
 return [[0,0,0,2,2,0,0],[0,1,0,2,2,1,1],[0,0,0,2,2,0,0],[1,1,1,1,1,2,0]][id].slice()
}
function choose61(state,id,reset=false){
 const v=defaults61(id)
 let mask=reset?0:state[1]
 // On first use retain accessibility settings and explicitly reduced activity.
 if(!reset&&!state[0])defaults61(0).forEach((x,i)=>{if(x!==state[i+2])mask|=1<<i})
 v.forEach((_,i)=>{if(mask&(1<<i))v[i]=state[i+2]})
 if(id===1){v[6]=1;if(v[0]===2){v[0]=0;mask&=~1}}
 if(v[6]&&v[0]===2)v[0]=0
 return [id,mask,...v]
}
function profiles61(root,t,exchange){
 const add=(parent,tag,text='')=>{const el=document.createElement(tag);el.textContent=text;parent.append(el);return el}
 const panel=add(root,'div'),msg=add(root,'p')
 msg.setAttribute('role','status')
 const names=t(['Individuell','Kids','Teens & Adults','Seniors'],['Custom','Kids','Teens & Adults','Seniors'])
 const hints=t(['','Spielen · große Schrift · Quiz zum Einstieg','Allgemeinwissen · lebendige Gesten','Mein Tag · sanfte Gesten · hoher Kontrast'],['','Play · large text · starter quiz','General knowledge · lively gestures','My day · gentle gestures · high contrast'])
 const ideas=t(['','Zum Start eine Runde „Dein Zug“. Unter Mein Tag kannst du eine Spielpause einplanen.','Wie wäre es mit fünf Quizfragen oder einer Pause?','Deine Termine und Trinkpausen findest du unter Mein Tag.'],['','Try Your Turn or schedule a break in My day.','Try five quiz questions or take a break.','Find your appointments and drink breaks in My day.'])
 const labels=t(['Schnellzugriff','Große Schrift','Hoher Kontrast','Eigenbewegung','Impulse','Quiz','Social-Verbindung pausieren'],['Shortcut','Large text','High contrast','Motion','Prompts','Quiz','Pause Social connection'])
 const options=t([['Spielen','Mein Tag','Kontakt'],['Nein','Ja'],['Nein','Ja'],['Klassisch','Sanft','Lebendig'],['Aus','Selten','Normal'],['Allgemeinwissen','Einstieg','Kultur & Geschichte'],['Nein','Ja']],[['Play','My day','Contact'],['No','Yes'],['No','Yes'],['Classic','Gentle','Lively'],['Off','Fewer','Normal'],['General knowledge','Starter','Culture & history'],['No','Yes']])
 let saved,draft,busy=false
 function button(host,text,fn){
  const b=add(host,'button',text);b.type='button';b.onclick=fn
  b.style.cssText='display:block;width:100%;margin:7px 0;white-space:normal;height:auto;min-height:46px;padding:12px;text-align:left'
  return b
 }
 function draw(){
  panel.replaceChildren()
  add(panel,'p',t('Aktiv · ','Active · ')+names[saved[0]])
  for(let id=1;id<=3;id++){
   const selected=draft[0]===id
   const b=button(panel,(selected?'✓ ':'')+names[id]+' · '+hints[id],()=>{
    draft=choose61(saved,id);msg.textContent='';draw()
   })
   b.setAttribute('aria-pressed',String(selected))
   if(selected)b.style.border='2px solid #42d9c5'
  }
  if(!draft[0])return
  add(panel,'p',ideas[draft[0]])
  const child=draft[0]===1
  const details=add(panel,'details')
  add(details,'summary',child?t('Elternbereich · Einstellungen','Parent settings'):t('Individuell anpassen','Customise'))
  details.open=child
  for(let i=0;i<7;i++){
   const label=add(details,'label',labels[i])
   label.style.cssText='display:block;margin:10px 0'
   const input=add(label,'select')
   input.style.cssText='width:100%;font:inherit;padding:8px;display:block'
   options[i].forEach((s,j)=>{if(!(child&&i===0&&j===2))add(input,'option',s).value=j})
   input.value=draft[i+2];input.disabled=child&&i===6
   input.onchange=()=>{draft[i+2]=Number(input.value);draft[1]|=1<<i}
  }
  button(details,t('Profilvorgaben übernehmen','Restore profile defaults'),()=>{draft=choose61(saved,draft[0],true);draw()})
  add(panel,'small',t('Eigene Anpassungen bleiben beim Wechsel erhalten. Keine Änderung an Erinnerungen oder Beziehungen.','Custom settings survive a switch. Memories and bonds are preserved.'))
  const guard=child||saved[0]===1
  let consent
  if(guard){
   add(panel,'p',t('Kids pausiert die Social-Anbindung hier. Kein gesperrtes Kinderkonto. Bitte gemeinsam einrichten.','Kids pauses Social here. This is not a locked child account. Set it up together.'))
   const label=add(panel,'label',t('Als Elternteil bestätigen ','Confirm as parent '))
   consent=add(label,'input');consent.type='checkbox'
  }
  button(panel,t('Profil speichern','Save profile'),()=>{
   if(guard&&!consent.checked){msg.textContent=t('Bitte als Elternteil bestätigen.','Parent confirmation required.');return}
   if(draft[8]&&draft[2]===2){msg.textContent=t('Wähle Spielen oder Mein Tag, solange Social pausiert.','Choose Play or My day while Social is paused.');return}
   sync(draft.slice())
  })
 }
 async function sync(data){
  if(busy)return
  busy=true;panel.inert=true
  try{
   const result=await exchange(data)
   if(!Array.isArray(result)||result.length!==9)throw Error()
   saved=result;draft=result.slice();draw()
   msg.textContent=data?t('Gespeichert','Saved'):''
  }catch{
   msg.textContent=t('Nicht übernommen. Menü am Mini schließen und erneut versuchen.','Not saved. Close the Mini menu and retry.')
   if(!saved){panel.replaceChildren();button(panel,t('Neu laden','Reload'),()=>sync())}
  }finally{busy=false;panel.inert=false}
 }
 return ()=>sync()
}

function shortcuts61(root,t,id,go){
 root.replaceChildren();root.hidden=!id
 if(!id)return
 const header=document.createElement('h2')
 header.textContent=t(['','Was spielen wir heute?','Worauf hast du Lust?','Was steht heute an?'],['','What shall we play?','What are you up for?','What’s on today?'])[id]
 root.append(header)
 const names=t(['Quiz starten','Zu zweit spielen','Mein Tag','Gefühle','Tagebuch'],['Start quiz','Play together','My day','Feelings','Diary'])
 for(const k of [[],[1,0,3],[0,2,4],[2,4,1]][id]){
  const b=document.createElement('button');b.type='button';b.textContent=names[k]
  b.style.cssText='display:block;width:100%;margin:7px 0;min-height:48px;font-size:18px'
  b.onclick=()=>go(k);root.append(b)
 }
}
