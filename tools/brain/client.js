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
 add('summary',t('KI · Mit Nookik sprechen','AI · Chat with Nookik'))
 add('p',t('Texteingabe oder lokale Sprachaufnahme nach Aktivierung. Antworten können falsch sein.','Text or local voice after activation. Answers can be wrong.'))
 const mode=add('select');mode.setAttribute('aria-label',t('Betriebsart','Mode'))
 for(const [k,v] of [['off','Offline'],['local','Mac · Qwen3 4B'],['cloud','Cloud · OpenAI']]){let o=new Option(v,k);mode.add(o)}
 const code=add('input');code.type='password';code.autocomplete='off';code.placeholder=t('Code vom Mac · 127.0.0.1:18920','Mac code · 127.0.0.1:18920')
 if(local){code.remove();mode.value='local'}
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
 let close121
 function reset(){
  close121?.()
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
 close121=globalThis.voice121?.({add,box,choice,t,request,local,code,mode,share,context,line,session:()=>session,send})
 mode.onchange=share.onchange=clear.onclick=reset
 consent.parentNode.style.display='none'
 status.textContent=t('Offline · Uhrzeit und Hilfe','Offline · time and help')
}
