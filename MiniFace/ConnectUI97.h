// SPDX-License-Identifier: MPL-2.0
namespace Connect97 {
CC97::Store store;
bool loaded=false;
bool load(){
 if(!storageOK)return false;
 if(!loaded){
  if(prefs.isKey("cc97")&&(prefs.getBytesLength("cc97")!=sizeof(store)||prefs.getBytes("cc97",&store,sizeof(store))!=sizeof(store)||store.mask<0||store.mask>15))return false;
  loaded=true;
 }
 return true;
}
uint32_t start(time_t now){
 tm t{};if(!localtime_r(&now,&t))return UINT32_MAX;
 t.tm_hour=t.tm_min=t.tm_sec=0;t.tm_isdst=-1;return uint32_t(mktime(&t));
}
bool active(int i){
 time_t now=time(nullptr);
 return load()&&now>=1704067200&&store.fresh(i,now,start(now));
}
int request(const char *cmd,char *out){
 if(!storageOK||Net::ota)return 409;
 time_t now=time(nullptr);
 if(!strcmp(cmd,"erase")){
  if(prefs.isKey("cc97")&&!prefs.remove("cc97"))return 409;
  store=CC97::Store{};loaded=true;
 }
 if(!load())return 409;
 auto next=store;
 if(strcmp(cmd,"read")&&strcmp(cmd,"erase")){
  int a=0,v=0,src=0,n=0;unsigned long long stamp=0;
  if(sscanf(cmd,"cfg,%2d%n",&a,&n)==1&&n&&!cmd[n]){
   if(!next.allow(a))return 400;
  }else if(sscanf(cmd,"put,%1d,%7d,%10llu,%1d%n",&a,&v,&stamp,&src,&n)==4&&n&&!cmd[n]){
   if(now<1704067200||stamp>UINT32_MAX||!next.put(a,v,stamp,src,now,start(now)))return 409;
  }else return 400;
  if(prefs.putBytes("cc97",&next,sizeof(next))!=sizeof(next))return 409;
  store=next;
 }
 int k=snprintf(out,400,"{\"cc\":[%d",store.mask);
 for(int i=0;i<4;i++){
  auto &x=store.data[i];
  k+=snprintf(out+k,400-k,",[%d,%u,%d,%d]",x.value,unsigned(x.at),x.source,int(active(i)));
 }
 snprintf(out+k,400-k,"]}");repaint=true;return 200;
}
void draw(){
 const char *de[]={"Schritte","Schlaf","Raum","Feuchte"};
 const char *en[]={"Steps","Sleep","Room","Humidity"};
 for(int i=0;i<4;i++){
  String val="-";
  if(active(i)){
   int v=store.data[i].value;
   if(i==2)val=String(v/10.0,1)+" C";
   else val=String(v)+(i==1?" min":i==3?" %":"");
  }
  label(String(englishVoice?en[i]:de[i])+"  "+val,233,135+53*i,22,white);
 }
 label("Care Connect",233,337,20,mint);
}
}
