// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "SkillPack.h"
namespace SkillStore {
struct Record {
 uint32_t generation, checksum;
 char data[721];
 uint32_t hash() const {
  uint32_t h=2166136261u ^ generation;
  for(unsigned char c:data)h=(h^c)*16777619u;
  return h;
 }
 bool valid()const{
  SkillPack test;
  return generation && !data[720] && checksum==hash() && (!data[0]||test.parse(data));
 }
};
inline const char* key(unsigned i){return i?"skillB45":"skillA45";}
template<class DB> bool read(DB& db,unsigned i,Record& r){
 return db.getBytesLength(key(i))==sizeof r&&db.getBytes(key(i),&r,sizeof r)==sizeof r&&r.valid();
}
template<class DB> int latest(DB& db,Record& r){
 Record b{};
 bool a=read(db,0,r);
 if(read(db,1,b)&&(!a||b.generation>r.generation)){r=b;return 1;}
 return a?0:-1;
}
template<class DB> bool save(DB& db,const char* data){
 Record prev{},next{};
 int slot=latest(db,prev);
 if(strlen(data)>720)return false;
 next.generation=slot<0?1:prev.generation+1;
 strcpy(next.data,data);next.checksum=next.hash();
 if(!next.valid())return false;
 int target=slot==0?1:0;
 if(db.putBytes(key(target),&next,sizeof next)!=sizeof next||
    !read(db,target,prev)||memcmp(&prev,&next,sizeof next))return false;
 // A tombstone or a removed skill must never fall back to the deleted payload.
 SkillPack oldPack,newPack;
 if(slot>=0&&read(db,slot,prev)&&oldPack.parse(prev.data)&&
    (!*data||(newPack.parse(data)&&(oldPack.mask&~newPack.mask)))){
   if(!db.remove(key(slot)))return false;
 }
 return true;
}
}
