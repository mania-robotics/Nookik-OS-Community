// SPDX-License-Identifier: MPL-2.0
function environment56(root,t,send){
 const add=(tag,text='')=>{const el=document.createElement(tag);el.textContent=text;root.append(el);return el}
 add('small',t('Mini · Beschleunigungssensor. Zum Einrichten kurz ruhig stehen lassen. Keine Aufzeichnung.','Mini · accelerometer. Keep still briefly to calibrate. No recording.'))
 const level=add('select');level.setAttribute('aria-label',t('Bewegungsempfindlichkeit','Motion sensitivity'))
 t(['Aus','Unempfindlich','Normal','Empfindlich'],['Off','Low sensitivity','Normal','High sensitivity']).forEach((s,i)=>{
  const o=document.createElement('option');o.value=i;o.textContent=s;level.append(o)
 })
 const status=add('p'),wx=add('small'),reset=add('button',t('Ruhelage neu bestimmen','Recalibrate'))
 status.setAttribute('role','status');reset.type='button'
 let pending=false
 async function sync(arg=''){
  if(pending)return
  pending=true;level.disabled=reset.disabled=true
  try{
   const [mode,id,temp]=(await send('rotation:env56'+arg)).env56
   level.value=mode
   status.textContent=t(['Aus','Sensor nicht verfügbar','Ruhelage wird bestimmt …','Ruhig','In Bewegung','Geneigt'],['Off','Sensor unavailable','Calibrating …','Still','Moving','Tilted'])[id]
   wx.textContent=temp===-9999?'':t('Außentemperatur aus Wetterdaten · ','Outdoor temperature from weather data · ')+(temp/10).toFixed(1)+' °C'
   reset.disabled=!mode
  }catch{status.textContent=t('Mini nicht erreichbar. Erneut öffnen.','Mini unavailable. Reopen this section.');wx.textContent=''}
  finally{pending=false;level.disabled=false}
 }
 level.onchange=reset.onclick=()=>sync(level.value)
 setInterval(()=>{if(!document.hidden&&root.getClientRects().length&&level.value!=='0'&&document.activeElement!==level)sync()},1500)
 return sync
}
