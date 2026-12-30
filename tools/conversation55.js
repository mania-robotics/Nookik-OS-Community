// SPDX-License-Identifier: MPL-2.0
// Normalized only in this tab. The Mini receives topic and context numbers.
function conversation55(){
 let previous=31,ideas=0
 const rules=[
 [40,'was spuerst du|was nimmst du wahr|bewegst du dich|bist du geneigt|deine umgebung|what do you sense|are you moving|are you tilted|your surroundings'],
 [25,'hoer bitte auf|bitte aufhoeren|ich will nicht mehr|stopp|stop|schluss|hoer auf|lass mich in ruhe|nicht mehr reden|leave me alone|end chat'],
 [10,'tschuess|gute nacht|bis bald|bye|good night|goodbye'],
 [23,'weisst du noch|erinnerst du|erinnerung|tagebuch|was haben wir|remember|diary|what did we do'],
 [9,'lieber nicht|nicht jetzt|nein|no thanks|no thank you|not now|no'],
 [17,'nur zuhoeren|hoer mir zu|zuhoeren|just listen|listen|keine tipps'],
 [18,'pause|durchatmen|ruhe|break|breathe|quiet moment'],
 [22,'andere idee|noch eine|was anderes|etwas anderes|nochmal|noch mal|alternative|another|something else|again'],
 [30,'einsam|allein|vermisse|lonely|miss someone|alone'],
 [15,'stress[a-z]*|ueberfordert|zu viel|anstrengend[a-z]*|overwhelmed|too much|exhausting'],
 [19,'nicht schlecht|not bad'],
 [20,'mies[a-z]*|furchtbar|not so good|not feeling well|nicht gut|nicht so gut|nicht gluecklich|nicht froh|not happy|not good|not great|bad day|schlecht[a-z]*|schwierig[a-z]*|hart[a-z]*|hard|difficult|tough'],
 [28,'nicht traurig|not sad|not bad|nicht muede|not tired'],
 [16,'muede|erschoepft|kaputt|tired|sleepy|exhausted'],
 [5,'traurig|bedrueckt|sad|upset|unhappy'],
 [11,'wie spaet|uhr|uhrzeit|what time|the time|time'],
 [3,'mein name|wie heisse ich|wer bin ich|my name|who am i'],
 [4,'hobby|hobbys|hobbies'],
 [2,'wie geht es dir|wie geht s dir|wie fuehlst|wie gehts dir|wie gehts|wie geht|und dir|how are you|how do you feel|and you'],
 [24,'spielen|spiel|quiz|play|game|ritual|rituale|rituals'],
 [7,'idee|vorschlag|idea|bored|langweilig|ablenkung|distract me'],
 [19,'gut|prima|schoen[a-z]*|super|toll[a-z]*|freue mich|gluecklich|happy|great|good|wonderful|excited|well'],
 [28,'ganz normal|so lala|normal|okayish|comme ci comme ca|so so|average|fine'],
 [26,'job|arbeit|buero|schule|kollegen|work|office|school'],
 [27,'familie|enkel[a-z]*|kinder|freund[a-z]*|family|children|friends|grandchildren'],
 [14,'ich moechte reden|ich will reden|zum reden|i need to talk|mein tag|meinem tag|meinen tag|ueber den tag|my day|talk about today|lass uns reden|can we talk'],
 [12,'danke|thanks|thank you'],[13,'hilfe|help|was kannst du|what can you do'],
 [1,'hallo|hi|hey|guten morgen|hello|good morning'],
 [8,'ja|gerne|gern|klar|yes|sure|okay|ok'],[29,'weiter|erzaehl mehr|more|go on']
 ].map(([id,s])=>[id,new RegExp('(?:^| )(?:'+s+')(?: |$)')])
 const parse=(input,context)=>{
  const n=input.toLowerCase().replaceAll('ß','ss').replaceAll('ü','ue').replaceAll('ä','ae').replaceAll('ö','oe').replace(/[^a-z0-9]+/g,' ').trim()
  if(/^(worueber (haben wir gesprochen|reden wir|sprachen wir)|was habe ich (dir )?(gesagt|erzaehlt)|was war unser thema|what (were we talking about|did i (tell you|say)|was our topic))$/.test(n))return previous
  if(/^(noch eine idee|another idea|noch eine|was anderes|etwas anderes|something else|again|nochmal|noch mal|alternative)$/.test(n)&&context===7)return ideas>=2?39:ideas===1?38:22
  if(/^(good morning|good evening|good night)$/.test(n))return n==='good night'?10:1
  if(/^(nicht schlecht|gar nicht schlecht)$/.test(n))return 19
  if(/^(ja|yes|klar|okay|ok|gerne|gern)( bitte| please)?$/.test(n))return 8
  const match=rules.find(([,re])=>re.test(n))
  if(match)return match[0]
  return [3,4,5,8,9].includes(context)&&n.includes(' ')&&!input.includes('?')?21:0
 }
 parse.commit=(topic,next)=>{
  if([9,10,25].includes(topic)){parse.clear();return}
  if([5,15,20,30].includes(topic))previous=32
  if([6,19].includes(topic))previous=33
  if(topic===16)previous=34
  if(topic===26)previous=35
  if(topic===27)previous=36
  if([14,28].includes(topic))previous=37
  ideas=next===7?(topic===22||topic===38?ideas+1:0):0
 }
 parse.clear=()=>{previous=31;ideas=0}
 return parse
}
function choices55(box,context,en,ask){
 const options=[
 ['Mein Tag','Was spürst du?','Wie geht es dir?','Weißt du noch?','Eine Idee?','Hilfe'],
 ['Ja','Lieber nicht'],['Ja','Nein'],['Gut','Anstrengend','So lala'],
 ['Nur zuhören','Durchatmen','Ablenkung','Lieber nicht'],
 ['Ja','Etwas anderes','Nein'],['Ja','Nur zuhören','Nein'],
 ['Noch eine Idee','Mein Tag','Stopp'],['Ja','Mein Tag','Stopp'],
 ['Weiter','Pause','Stopp']]
 const english=[
 ['My day','What do you sense?','How are you?','Remember?','Any idea?','Help'],
 ['Yes','Not now'],['Yes','No'],['Great','Tough','So so'],
 ['Just listen','Breathe','Distract me','Not now'],
 ['Yes','Something else','No'],['Yes','Just listen','No'],
 ['Another idea','My day','Stop'],['Yes','My day','Stop'],['More','Break','Stop']]
 box.replaceChildren()
 for(const s of (en?english:options)[context]){
  const b=document.createElement('button');b.type='button';b.textContent=s;b.onclick=()=>ask(s);box.append(b)
 }
}
