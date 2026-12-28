// SPDX-License-Identifier: MPL-2.0
function diary53(t,box,request){
 let busy=false
 function line(tag,text){
  const n=document.createElement(tag);n.textContent=text;box.append(n);return n
 }
 function action(label,cmd,question){
  const b=line('button',label);b.type='button'
  b.onclick=()=>{if(!question||confirm(question))refresh(cmd)}
 }
 async function refresh(cmd='r0'){
  if(busy)return
  busy=true
  try{
   const [enabled,total,index,stars,date,mask,level,pin]=await request(cmd)
   box.replaceChildren()
   line('h3',t('Mein Tagebuch','My diary'))
   line('small',t('Nur lokal · 60 aktive Tage · bis zu 8 Favoriten. Der älteste freie Tag wird ersetzt.','Local only · 60 active days · up to 8 favourites. Oldest unpinned day expires.'))
   if(!enabled){
    line('p',t('Spiele, Gesten und neue Beziehungsstufen ab jetzt festhalten?','Remember games, gestures and new bond levels from now on?'))
    action(t('Tagebuch einschalten','Enable diary'),'a')
    return
   }
   if(enabled===2)line('p',t('Speicherfehler','Storage error'))
   else if(!total)line('p',t('Unser nächster gemeinsamer Moment kommt hierhin.','Our next shared moment goes here.'))
   else{
    const stamp=String(date)
    line('h4',(pin?'★ ':'')+t(stamp.slice(6)+'.'+stamp.slice(4,6)+'.'+stamp.slice(0,4),stamp.slice(0,4)+'-'+stamp.slice(4,6)+'-'+stamp.slice(6))+' · '+(index+1)+' / '+total)
    const memories=t(['Wir haben „Dein Zug“ gespielt.','Wir haben zusammen gequizzt.','Wir haben eine Grußkarte gestaltet.','Du hast mich gestreichelt.','Du hast mich gekitzelt.','Du hast mich gefüttert.'],['We played Your Turn.','We took a quiz together.','We made a greeting card.','You stroked me.','You tickled me.','You fed me.'])
    line('p',memories.filter((_,k)=>mask&(1<<k)).join(' '))
    if(level)line('strong',t('Neue Stufe · ','New level · ')+t(['','Vertraut','Freund','Enger Freund','Weggefährte'],['','Familiar','Friend','Close friend','Companion'])[level])
    line('div','')
    if(!index&&total>1)action(t('Weißt du noch?','Remember when?'),'m')
    if(index)action(t('‹ Neuer','‹ Newer'),'r'+(index-1))
    if(index+1<total)action(t('Älter ›','Older ›'),'r'+(index+1))
    if(pin||stars<8)action(pin?t('★ Lösen','★ Unpin'):t('☆ Merken','☆ Pin'),'s'+date)
    else line('small',t('8 Favoriten belegt','8 favourites used'))
    action(t('Tag löschen','Delete day'),'d'+date,t('Diesen Tag löschen?','Delete this day?'))
   }
   line('div','')
   action(t('Alles löschen und ausschalten','Erase all and stop'),'x',t('Alle Tage einschließlich Favoriten löschen?','Erase all days including favourites?'))
  }catch{
   box.replaceChildren();line('p',t('Tagebuch nicht erreichbar.','Diary unavailable.'));action(t('Erneut versuchen','Retry'),'r0')
  }finally{busy=false}
 }
 return refresh
}
