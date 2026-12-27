"use strict";
const el=id=>document.getElementById(id);
const token=location.hash.slice(1)||sessionStorage.session;
sessionStorage.session=token;
history.replaceState(null,"","/");
const labels={
 scan:[1,"Werkzeuge prüfen","Wir suchen nach passenden USB-Anschlüssen."],
 ready:[1,"Mini verbinden","Schließe nur deinen Mini per Datenkabel an. Bewahre das neue Sicherungspasswort getrennt auf."],
 probe:[1,"Gerät prüfen","Chip, Speicher und Gerätekennung werden geprüft."],
 compile:[2,"Firmware vorbereiten","Der Installer erstellt jetzt dein individuelles Gerätezertifikat. Lass das Fenster und die USB-Verbindung offen."],
 backup:[2,"Sicherung erstellen","Wir lesen den Flash aus und prüfen die Gerätekennung."],
 password:[2,"16 MB ausgelesen","Passwort zweimal eingeben. Die Daten bleiben maximal 20 Minuten im Arbeitsspeicher."],
 encrypt:[2,"Sicherung prüfen","Die Sicherung wird verschlüsselt, entschlüsselt und byteweise verglichen."],
 expired:[2,"Auslesen beendet","Keine Firmware geschrieben. Bitte erneut suchen."],
 prewrite:[3,"Gerät prüfen","USB-Verbindung bitte nicht trennen."],
 confirm:[3,"Sicherung geprüft","Jetzt wird die vorhandene Firmware ersetzt. Bestätige innerhalb von fünf Minuten. Danach bricht der Installer automatisch ab."],
 write:[3,"Firmware übertragen","USB-Kabel unbedingt angeschlossen lassen."],
 verify:[3,"Übertragung prüfen","Die geschriebenen Bereiche werden mit dem Build verglichen."],
 done:[3,"Installation geprüft","Prüfe Display und Touch. Kopple deinen Browser anschließend erneut mit dem Mini."],
 cancel:[2,"Abgebrochen","Die Firmware wurde nicht überschrieben. Deine Sicherung bleibt erhalten."],
 canceling:[2,"Abbruch läuft","Bitte kurz warten."],
 error:[1,"Installation angehalten",""],
 quit:[3,"Installer beendet","Du kannst den Tab jetzt schließen."]
};
let timer, previous;
function render(s){
 const k=s.stage;
 if(k==="backup")labels.backup[2]="Leseschritt "+(s.block||1)+" von 32 · USB-Kabel angeschlossen lassen.";
 if(k===previous && k!=="ready" && k!=="backup")return;
 if(k==="ready"&&previous==="ready"&&JSON.stringify(s.ports)===el("port").dataset.ports)return;
 el("port").dataset.ports=JSON.stringify(s.ports);
 previous=k;
 const [n,title,hint]=labels[k];
 const busy=["encrypt","prewrite","password","scan","probe","compile","backup","write","verify","canceling"].includes(k);
 el("edition").textContent=s.edition+"  /  4.4.0";
 el("count").textContent="SCHRITT 0"+n+" / 03";
 document.querySelectorAll("li").forEach((li,i)=>li.classList.toggle("active",i===n-1));
 el("title").textContent=title;
 el("hint").textContent=hint;
 el("file").textContent=s.backup?"Sicherung · "+s.backup:"";
 el("protect").hidden=k!=="password";el("setup").hidden=k!=="ready"||!s.ports.length;
 el("approval").hidden=k!=="confirm";
 el("exit").disabled=busy||k==="confirm"||k==="quit";
 el("scan").hidden=busy||k==="confirm"||k==="quit";
 document.querySelector("progress").hidden=!busy;
 if(k==="ready"){
  el("model").checked=false;
  el("warning").textContent="";
  el("port").replaceChildren(new Option("Anschluss auswählen",""),...s.ports.map(p=>new Option(p,p)));
  if(!s.ports.length)el("hint").textContent="Kein USB-Gerät gefunden. Prüfe das Datenkabel und klicke auf „Erneut suchen“.";
 }
 if(k==="confirm")el("hint").textContent=s.port+" · "+hint;
 if(k==="error")el("hint").textContent=s.error+" — "+(s.error.startsWith("scan")?"Das USB-Werkzeug fehlt oder wurde verändert. Entpacke das vollständige Originalpaket erneut.":"Prüfe die USB-Verbindung und schließe andere serielle Programme. Bei Schreib- oder Prüffehlern kann die Installation unvollständig sein.");
}
let pending=false;
async function api(action,data={}){
 if(pending)return;
 pending=true;
 clearTimeout(timer);
 try{
  const res=await fetch("/api",{method:"POST",headers:{"X-Session":token,"Content-Type":"application/json"},body:JSON.stringify({action,...data})});
  if(!res.ok)throw Error();
  const s=await res.json();
  if(s.stage==="idle"){timer=setTimeout(()=>api("scan"),50);return}
  render(s);
  if(s.stage!=="quit")timer=setTimeout(()=>api("status"),1200);
 }catch{
  el("title").textContent="Verbindung unterbrochen";
  el("hint").textContent="Seite neu laden. Bei laufender Übertragung den Mini angeschlossen lassen.";
  for(const id of ["setup","approval","scan"])el(id).hidden=true;
 }finally{pending=false}
}
for(const id of ["scan","yes","no","exit"])el(id).onclick=()=>api(id==="exit"?"quit":id);
el("prepare").onclick=()=>{
 const port=el("port").value,model=el("model").checked;
 if(port&&model)api("prepare",{model,port});else el("hint").textContent="Anschluss und Modell prüfen.";
};
el("discard").onclick=()=>api("discard");
el("save").onclick=()=>{
 const pw=el("pw").value;
 if([...pw].length<12||pw!==el("repeat").value){el("warning").textContent="Zweimal dasselbe Passwort mit mindestens 12 Zeichen eingeben.";return}
 if(pending)return;
 el("pw").value=el("repeat").value="";
 api("protect",{pw});
};
api("status");
