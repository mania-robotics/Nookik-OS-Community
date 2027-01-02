// SPDX-License-Identifier: MPL-2.0
globalThis.voice121=function({add,box,choice,t,request,local,code,mode,share,context,line,session,send}){
 const section=add('section')
 section.style.cssText+=';border-top:1px solid #47737c;padding-top:12px'
 add('strong','Natural Voice · 12.1.3',section)
 add('p',t('Nur lokal · Whisper auf dem Mac. Maximal 12 Sekunden pro Frage.','Local only · Whisper on Mac. Up to 12 seconds per question.'),section)
 const wake=choice(t('Nach angelerntem Aktivierungswort frei sprechen','Free chat after trained wake phrase'))
 if(local)wake.parentNode.remove()
 const b=(de,en)=>add('button',t(de,en),section)
 const state=add('p','',section);state.setAttribute('role','status')
 const waves=add('div','',section);waves.style.cssText='display:flex;align-items:center;gap:4px;height:60px'
 const bars=Array.from({length:28},()=>{const n=add('i','',waves);n.style.cssText='background:#52d9c8;flex:1;height:3px;border-radius:4px';return n})
 const start=b('Jetzt sprechen','Speak now'),end=b('Fertig gesprochen','Done speaking'),cancel=b('Stopp','Stop')
 start.style.background='#006765'
 end.disabled=cancel.disabled=true
 let active=null
 const call=(op,fields={})=>request('voice121',{op,...fields})
 function release(s){s.proc?.disconnect();s.media?.getTracks().forEach(x=>x.stop())}
 function close(msg=''){
  const s=active
  if(!s)return
  active=null;globalThis.busy121=false;globalThis.level121=0
  s.abort.abort();release(s);s.ac.close().catch(()=>{})
  if(s.synth)speechSynthesis.cancel()
  clearInterval(s.timer);clearTimeout(s.timeout)
  call('cancel',{session:s.sid}).catch(()=>{})
  start.disabled=send.disabled=false;end.disabled=cancel.disabled=true
  state.textContent=msg;bars.forEach(n=>n.style.height='3px')
 }
 function wave(v){
  for(let i=0;i<27;i++)bars[i].style.height=bars[i+1].style.height
  bars[27].style.height=Math.min(56,3+v*630)+'px'
 }
 function fail(s){if(active===s){wake.checked=false;close(t('Kein Dialog. Mikrofon, Sprache und Mac-Verbindung prüfen. Lokale Befehle bleiben verfügbar.','Check mic, speech and Mac connection. Local commands remain available.'))}}
 function push(s,a){
  if(!a.length)return
  const pcm=btoa(String.fromCharCode(...new Uint8Array(new Int16Array(a).buffer)))
  const data={session:s.sid,index:s.index++,pcm,op:'part'}
  s.chain=s.chain.then(()=>active===s&&request('voice121',data,s.abort.signal)).catch(()=>fail(s))
 }
 async function finish(s){
  if(s!==active||s.finished)return
  s.finished=true;release(s);end.disabled=true
  if(s.voiced<1280){close(t('Keine Sprache erkannt. Erneut versuchen.','No speech detected. Retry.'));return}
  push(s,s.pending)
  state.textContent=t('Nookik denkt nach …','Thinking …')
  s.timer=setInterval(()=>wave(.04+.035*Math.sin(performance.now()/175)),70)
  try{
   await s.chain;if(active!==s)return
   const r=await request('voice121',{op:'finish',session:s.sid,index:s.index,lang:t('de','en'),context:share.checked?await context():null},s.abort.signal)
   if(active!==s)return
   clearInterval(s.timer)
   line(t('Du · ','You · ')+r.heard);line('Nookik · '+r.answer)
   state.textContent=t('Nookik spricht …','Speaking …')
   const ended=()=>{if(s===active)close(t('Bereit','Ready'))}
   if(!r.audio){
    if(!globalThis.speechSynthesis)throw Error()
    const voice=speechSynthesis.getVoices().find(v=>v.localService&&v.lang.startsWith(t('de','en')))
    if(!voice){close(t('Antwort als Text · lokale Stimme fehlt','Text only · no local voice'));return}
    const u=new SpeechSynthesisUtterance(r.answer);u.voice=voice;u.lang=voice.lang;s.synth=u;u.onend=ended;u.onerror=()=>fail(s)
    u.onboundary=()=>{globalThis.level121=.4;setTimeout(()=>{if(active===s)globalThis.level121=0},140)}
    speechSynthesis.speak(u);return
   }
   const a=Int16Array.from(new Int16Array(Uint8Array.from(atob(r.audio),c=>c.charCodeAt(0)).buffer))
   const buffer=s.ac.createBuffer(1,a.length,16000)
   buffer.copyToChannel(Float32Array.from(a,x=>x/32768),0)
   const source=s.ac.createBufferSource(),meter=s.ac.createAnalyser()
   source.buffer=buffer;meter.fftSize=512;source.connect(meter);meter.connect(s.ac.destination)
   const frame=new Float32Array(512)
   s.timer=setInterval(()=>{meter.getFloatTimeDomainData(frame);globalThis.level121=Math.max(...frame.map(Math.abs));wave(globalThis.level121)},40)
   source.onended=ended;source.start()
  }catch{fail(s)}
 }
 function allowed(){return mode.value==='local'&&(local||code.value.trim())&&!active&&!send.disabled&&!document.hidden}
 async function speak(){
  if(!allowed()){state.textContent=t('Mac wählen und bei Bedarf koppeln.','Choose Mac and pair first.');return}
  if(!globalThis.AudioContext||!navigator.mediaDevices?.getUserMedia){state.textContent=t('Mikrofon nicht verfügbar','Microphone unavailable');return}
  const s=active={ac:new AudioContext(),sid:session(),pending:[],count:0,index:0,chain:Promise.resolve(),voiced:0,gap:0,abort:new AbortController()}
  globalThis.busy121=true;globalThis.stopLocal121?.();send.disabled=start.disabled=true;cancel.disabled=false
  state.textContent=t('Mikrofon wird geöffnet …','Opening microphone …')
  s.timeout=setTimeout(()=>fail(s),90000)
  try{
   await s.ac.resume()
   s.media=await navigator.mediaDevices.getUserMedia({audio:{echoCancellation:true,channelCount:1}})
   if(s!==active){release(s);return}
   const inNode=s.ac.createMediaStreamSource(s.media),proc=s.proc=s.ac.createScriptProcessor(2048,1,1)
   let pos=0
   proc.onaudioprocess=e=>{
    if(active!==s||s.finished)return
    const a=e.inputBuffer.getChannelData(0);let power=0,n=0
    for(;pos<a.length&&s.count<192000;pos+=s.ac.sampleRate/16000){
     const x=a[Math.floor(pos)];power+=x*x;n++;s.count++
     s.pending.push(Math.min(32767,Math.max(-32768,x*32767)))
     if(s.pending.length===2400){push(s,s.pending);s.pending=[]}
    }
    pos-=a.length
    const rms=Math.sqrt(power/Math.max(1,n));wave(rms)
    if(rms>.009){s.voiced+=n;s.gap=0}else s.gap+=n
    if(s.count>=192000||s.voiced>=1280&&s.gap>=13440||s.voiced===0&&s.count>=80000)finish(s)
   }
   inNode.connect(proc);proc.connect(s.ac.destination)
   end.disabled=false;state.textContent=t('Ich höre zu …','Listening …')
  }catch{fail(s)}
 }
 start.onclick=speak;end.onclick=()=>active&&finish(active);cancel.onclick=()=>close(t('Gestoppt','Stopped'))
 for(const n of [mode,share,code])n.addEventListener('change',()=>close())
 box.addEventListener('toggle',()=>{if(!box.open)close()})
 document.addEventListener('visibilitychange',()=>{if(document.hidden)close()})
 window.addEventListener('pagehide',()=>close())
 if(!local)globalThis.wake121=()=>{if(!wake.checked||!allowed())return false;speak();return true}
 if(local){
  const test=b('Stimme testen','Test voice')
  const result=add('p','',section)
  result.setAttribute('role','status')
  let probe
  function resetProbe(){
   if(!probe)return
   if(probe.u)speechSynthesis.cancel()
   probe.ac?.close().catch(()=>{})
   probe=null
   test.textContent=t('Stimme testen','Test voice')
   start.disabled=!!active
  }
  test.onclick=async()=>{
   if(probe){resetProbe();result.textContent=t('Test beendet','Test ended');return}
   if(active||send.disabled){result.textContent=t('Bitte zuerst den Dialog beenden.','Finish the conversation first.');return}
   const unit=probe={}
   start.disabled=true
   test.textContent=t('Test stoppen','Stop test')
   result.textContent=t('Mac-Stimme wird geprüft …','Checking Mac voice …')
   try{
    unit.ac=new AudioContext()
    await unit.ac.resume()
    if(probe!==unit)return
    const r=await call('probe',{lang:t('de','en')})
    if(probe!==unit)return
    const done=()=>{if(probe===unit)resetProbe()}
    if(!r.audio){
     result.textContent=t('Kein Ton für den Mini.','No audio for Mini.')
     const v=globalThis.speechSynthesis?.getVoices().find(v=>v.localService&&v.lang.startsWith(t('de','en')))
     if(!v){done();return}
     const u=unit.u=new SpeechSynthesisUtterance(r.phrase)
     u.voice=v;u.lang=v.lang
     u.onstart=()=>{if(probe===unit)result.textContent=t('Nur Browserstimme. Kein Ton für den Mini.','Browser voice only. No audio for Mini.')}
     u.onend=done;u.onerror=done;speechSynthesis.speak(u)
     return
    }
    const a=new Int16Array(Uint8Array.from(atob(r.audio),c=>c.charCodeAt(0)).buffer)
    const buffer=unit.ac.createBuffer(1,a.length,16000)
    buffer.copyToChannel(Float32Array.from(a,x=>x/32768),0)
    const source=unit.ac.createBufferSource()
    source.buffer=buffer;source.connect(unit.ac.destination);source.onended=done;source.start()
    result.textContent=t('Mac-Audio erzeugt · ','Mac audio generated · ')+r.ms+t(' ms. Hörst du den Testsatz?',' ms. Can you hear the test phrase?')
   }catch(error){
    if(probe===unit){
     result.textContent=error.message==='429'?t('Sprachdienst beschäftigt. Kurz warten und erneut testen.','Voice service busy. Retry shortly.'):t('Hörtest fehlgeschlagen. Home Brain und Safari-Audio prüfen.','Test failed. Check Home Brain and Safari audio.')
     resetProbe()
    }
   }
  }
  window.addEventListener('pagehide',resetProbe)
  document.addEventListener('visibilitychange',()=>{if(document.hidden)resetProbe()})
  box.addEventListener('toggle',()=>{if(!box.open)resetProbe()})
  const token=add('input','',section);token.type='password';token.autocomplete='off';token.placeholder=t('Sprachcode aus nookik.local','Voice code from nookik.local')
  const address=add('input','',section)
  address.placeholder=t('Optional · lokale IP des Mini','Optional · Mini LAN IP')
  address.setAttribute('aria-label',address.placeholder)
  address.autocomplete='off'
  token.setAttribute('aria-label',token.placeholder)
  token.autocapitalize='none';token.spellcheck=false
  const status=add('p','',section)
  status.setAttribute('role','status')
  const labels={
   connecting:['Verbindung wird aufgebaut …','Connecting …'],
   ready:['Verbunden · bereit','Connected · ready'],
   off:['Nicht verbunden','Disconnected'],
   listening:['Ich höre zu','Listening'],sending:['Übertrage Sprache','Sending speech'],
   thinking:['Ich denke nach','Thinking'],playing:['Ich spreche','Speaking'],
   pair:['Code ungültig oder abgelaufen. Neu koppeln.','Invalid or expired code. Pair again.'],
   expired:['30 Minuten vorbei. Neu koppeln.','Session expired. Pair again.'],
   certificate:['Gerätezertifikat passt nicht zum Build.','Certificate does not match the device build.'],
   dns:['nookik.local nicht gefunden. Lokale IP eintragen und erneut verbinden.','Name not found. Enter the local IP and reconnect.'],
   timeout:['Keine Antwort. WLAN prüfen oder lokale IP eintragen.','No reply. Check Wi-Fi or enter the local IP.'],
   protocol:['Sprachschnittstelle fehlt. Firmware prüfen.','Voice endpoint missing. Check firmware.'],
   tls:['Gesicherte Verbindung fehlgeschlagen.','Secure connection failed.'],
   unreachable:['Nicht erreichbar. WLAN und Geräteadresse prüfen.','Unreachable. Check Wi-Fi and device address.'],
   'voice-error':['Sprachdialog fehlgeschlagen. Mikrofon und Stimme prüfen.','Check microphone and voice.']
  }
  let refresh,serial=0
  async function poll(op){
   clearTimeout(refresh)
   const id=++serial
   const linking=op==='link'
   const value=token.value.trim().toLowerCase()
   if(linking&&!/^[a-f0-9]{32}$/.test(value)){
    status.textContent=t('Bitte den vollständigen 32-stelligen Sprachcode einfügen.','Paste the complete 32-character voice code.');return
   }
   if(linking)status.textContent=t(...labels.connecting)
   try{
    const r=await call(op,linking?{code:value,address:address.value.trim()}:{})
    if(id!==serial)return
    if(!r.pairing1213){
     status.textContent=t('Bitte Home Brain im Terminal mit Ctrl+C beenden und neu starten.','Stop Home Brain with Ctrl+C in Terminal and restart it.');return
    }
    if(linking)token.value=''
    status.textContent='Mini · '+t(...(labels[r.state]||labels.unreachable))
   }catch(e){
    if(id!==serial)return
    status.textContent=e.message==='422'?t('Nur eine lokale IPv4-Adresse ohne https:// eingeben.','Enter a private IPv4 address without https://.'):e.message==='429'?t('Home Brain beschäftigt …','Home Brain busy …'):e.message==='409'?t('Gerätezertifikat fehlt.','Missing device certificate.'):t('Home Brain nicht erreichbar.','Home Brain unavailable.')
    if(e.message!=='429')return
   }
   if(!document.hidden&&box.open)refresh=setTimeout(()=>poll('status'),1600)
  }
  b('Mini verbinden','Connect Mini').onclick=()=>poll('link')
  b('Mini trennen','Disconnect Mini').onclick=()=>poll('unlink')
  b('Verbindung prüfen','Check connection').onclick=()=>poll('status')
  const update=()=>{clearTimeout(refresh);if(box.open&&!document.hidden)poll('status')}
  box.addEventListener('toggle',update)
  document.addEventListener('visibilitychange',update)
  update()

 }
 return close
}
