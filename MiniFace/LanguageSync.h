// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <mbedtls/pk.h>
namespace LanguageSync {
constexpr char publicKey[]=R"KEY(-----BEGIN PUBLIC KEY-----
MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEYAtglE/bln2Cy6IZ8Ys8WPelEoQR
wi59seSaVsC9oKsSBxssKj8fbTol4wYDLA5WJB5tmBq/bUaCqzQPINm6Dg==
-----END PUBLIC KEY-----
)KEY";
static uint8_t* buf=nullptr;
static unsigned offset=0,revision=0;
static int result=0;
inline void reset(){
 free(buf);buf=nullptr;offset=revision=result=0;
}
inline bool verify(const uint8_t* payload,unsigned n,const uint8_t* sig,size_t len){
 uint8_t hash[32];mbedtls_pk_context ctx;mbedtls_pk_init(&ctx);
 bool ok=payload&&n<=Pack42::limit&&len<=80&&
  !mbedtls_sha256(payload,n,hash,0)&&
  !mbedtls_pk_parse_public_key(&ctx,(const unsigned char*)publicKey,sizeof publicKey)&&
  !mbedtls_pk_verify(&ctx,MBEDTLS_MD_SHA256,hash,32,sig,len);
 mbedtls_pk_free(&ctx);return ok;
}
inline bool decode(const char* hex,uint8_t* dst,unsigned n){
 for(unsigned i=0;i<n;++i){
  unsigned v;
  if(!isxdigit(hex[2*i])||!isxdigit(hex[2*i+1])||sscanf(hex+2*i,"%2x",&v)!=1)return false;
  dst[i]=v;
 }
 return true;
}
inline bool activate(Preferences& p,bool extra,bool en){
 if(extra&&!Pack42::live)return false;
 if(!p.putBool("voiceEN",en)||!p.putBool("use42",extra))return false;
 Pack42::select(extra);englishVoice=en;
 return true;
}
// An authenticated transport supplies a job ID, language, byte offset and hex chunk.
inline void receive(const String& wire,Preferences& p){
 if(wire=="idle"){reset();return;}
 unsigned rev,at;char code[3]={};int start=0;
 if(sscanf(wire.c_str(),"%u:%2[a-z]:%u:%n",&rev,code,&at,&start)!=3||!start||!rev)return;
 if(revision!=rev){reset();revision=rev;}
 if(result||at!=offset)return;
 if(!strcmp(code,"en")||!strcmp(code,"de")){
  result=activate(p,false,code[0]=='e')?1:-1;return;
 }
 const char *part=wire.c_str()+start,*end=strchr(part,':');
 if(!end||(end-part)%2||end==part)return;
 unsigned n=(end-part)/2;
 if(n>720||offset+n>Pack42::limit){result=-1;return;}
 if(!buf)buf=(uint8_t*)ps_malloc(Pack42::limit);
 if(!buf||!decode(part,buf+offset,n)){result=-1;return;}
 offset+=n;
 if(!end[1])return;
 uint8_t sig[80];size_t len=strlen(end+1);
 if(len>160||len%2||!decode(end+1,sig,len/2)||!verify(buf,offset,sig,len/2)||
    !Pack42::valid(buf,offset,false)||memcmp(buf+16,code,2)){result=-2;return;}
 if(p.putBytes("lang42",buf,offset)!=offset){result=-1;return;}
 free(Pack42::live);Pack42::live=buf;buf=nullptr;Pack42::bytes=offset;
 Pack42::valid(Pack42::live,offset,true);Pack42::select(Pack42::active);
 result=activate(p,true,true)?1:-1;
}
}
