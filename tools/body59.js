// SPDX-License-Identifier: MPL-2.0
function gestures59(root,t,play){
 const info=document.createElement('p')
 info.setAttribute('role','status')
 const buttons=[]
 t(['Nicken','Anschmiegen','Lachen','Winken','Zuhören','Strecken','Willkommen · 7,2 s','Mitlachen · 7,2 s','Aufwachen · 7,2 s'],['Nod','Lean in','Laugh','Wave','Listen','Stretch','Welcome · 7.2 s','Laugh together · 7.2 s','Wake up · 7.2 s']).forEach((label,i)=>{
  const b=document.createElement('button')
  b.type='button';b.textContent=label;buttons.push(b);root.append(b)
  b.onclick=async()=>{
   buttons.forEach(x=>x.disabled=true)
   b.after(info)
   info.textContent=t('Wird angefragt …','Requesting …')
   try{
    const result=await play(i+1)
    if(typeof result==='string'){info.textContent=result;return}
    if(!result)throw Error()
    info.textContent=label
    await new Promise(resolve=>setTimeout(resolve,i>=6?7200:2400))
    info.textContent=''
   }catch{info.textContent=t('Gesicht öffnen und Bewegung aktivieren. Ruhezeiten bleiben geschützt.','Open the face and enable motion. Quiet hours are respected.')}
   finally{buttons.forEach(x=>x.disabled=false)}
  }
 })
 root.append(info)
}
