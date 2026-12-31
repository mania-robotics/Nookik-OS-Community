// SPDX-License-Identifier: MPL-2.0
namespace Family94 {
char safeKind=0,safeState='?',nonce98[33]={};
uint32_t checked98=0;
bool safe98(char op){return op=='h'||op=='s'||op=='t';}
FC94::Prompt item;
char token[33]={},workKey[33]={},body[35]={},result[36]={};
bool loaded=false,working=false,discard=false;
std::atomic<bool> done{false},playing{false};
int16_t *pcm=nullptr;
int count=0,status=0;
uint32_t due=0,validUntil=0,guard=0;
void load(){
 if(!loaded&&storageOK){
  loaded=true;
  if(prefs.getBytesLength("fc94")==32&&prefs.getBytes("fc94",token,32)==32&&!FC94::key(token))token[0]=0;
 }
}
void close94(){
 if(playing)stopVoice=true;
 item={};if(page==94){page=0;repaint=true;screen.fillScreen(0);}
}
void worker(void*){
 esp_http_client_config_t cfg={};
 cfg.url="https://nookik.com/care94.php";
 cfg.method=HTTP_METHOD_POST;cfg.timeout_ms=7000;cfg.disable_auto_redirect=true;
 cfg.crt_bundle_attach=esp_crt_bundle_attach;
 auto h=esp_http_client_init(&cfg);
 count=-1;
 if(h){
  esp_http_client_set_header(h,"X-Family-Key",workKey);
  esp_http_client_set_header(h,"Content-Type","text/plain");
  int length=strlen(body);
  if(esp_http_client_open(h,length)==ESP_OK&&esp_http_client_write(h,body,length)==length){
   int64_t n=esp_http_client_fetch_headers(h);
   bool audio=body[0]=='v';
   if(esp_http_client_get_status_code(h)==200&&n>0&&n<=(audio?FC94::limit:34)&&(!audio||(n>=3200&&n%2==0))){
    char *dest=audio?reinterpret_cast<char*>(pcm):result;
    int got=esp_http_client_read_response(h,dest,int(n));
    if(got==n)count=got;
   }else if(esp_http_client_get_status_code(h)==401)count=-2;
  }
  esp_http_client_cleanup(h);
 }
 memset(workKey,0,sizeof workKey);done=true;vTaskDelete(nullptr);
}
bool start(char op){
 if(working||playing||!token[0]||!Net::online||Net::ota)return false;
 if(op=='v'&&!pcm){pcm=(int16_t*)ps_malloc(FC94::limit);if(!pcm)return false;}
 memcpy(workKey,token,33);body[0]=op;body[1]=0;
 if(safe98(op)){
  if(op!='s')snprintf(nonce98,33,"%08x%08x%08x%08x",unsigned(esp_random()),unsigned(esp_random()),unsigned(esp_random()),unsigned(esp_random()));
  strcpy(body+1,nonce98);safeState='w';checked98=millis();
 }else if(op!='p')memcpy(body+1,item.id,33);
 done=false;working=true;discard=false;status=1;
 if(xTaskCreate(worker,"family94",10240,nullptr,1,nullptr)!=pdPASS){
  working=false;status=3;if(safe98(op))safeState='?';memset(workKey,0,sizeof workKey);return false;
 }
 return true;
}
int request(const char *s,char *out){
 load();
 if(!storageOK||Net::ota)return 409;
 if(!strcmp(s,"off")||FC94::key(s)){
  if(s[0]=='o'){
   if(prefs.isKey("fc94")&&!prefs.remove("fc94"))return 409;
   memset(token,0,sizeof token);
  }else{
   if(prefs.putBytes("fc94",s,32)!=32)return 409;
   memcpy(token,s,33);
  }
  safeKind=0;nonce98[0]=0;safeState='?';discard=working;close94();status=0;due=0;
 }else if(strcmp(s,"read"))return 400;
 snprintf(out,80,"{\"fc94\":[%d,%d]}",int(token[0]!=0),status);return 200;
}
void draw(){
 panel.fillScreen(0);title("Family Care");
 const char *de[]={"Trinkpause","Bewegung","Mahlzeit","Kontakt"};
 const char *en[]={"Water break","Movement","Meal","Check-in"};
 label((englishVoice?en:de)[item.kind],233,124,28,mint);
 label(working?(englishVoice?"Connecting…":"Verbinde…"):status==3?(englishVoice?"Not confirmed":"Nicht bestätigt"):(englishVoice?"Voluntary reply":"Antwort freiwillig"),233,166,20,white);
 if(item.flags&1)button(2,englishVoice?"Play voice":"Stimme anhören",233,215,305,52);
 if(item.flags&2)button(3,englishVoice?"Send thanks":"Danke senden",233,279,290,54,true,24);
 button(4,englishVoice?"No reply":"Ohne Antwort",233,348,250,52);
}
void act(int id){
 if(working||playing||int32_t(millis()-guard)<0||int32_t(validUntil-millis())<=0)return;
 if(id==2&&(item.flags&1))start('v');
 if(id==3&&(item.flags&2))start('r');
 if(id==4)start('d');
 repaint=true;
}
}
