// SPDX-License-Identifier: MPL-2.0
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <iostream>
#include <string>
using String=std::string;
bool englishVoice=false;
bool storageOK=true;
struct Storage {
 std::vector<unsigned char> data;
 bool isKey(const char*){return !data.empty();}
 size_t getBytesLength(const char*){return data.size();}
 size_t getBytes(const char*,void* p,size_t n){assert(n==data.size());memcpy(p,data.data(),n);return n;}
 size_t putBytes(const char*,const void* p,size_t n){data.resize(n);memcpy(data.data(),p,n);return n;}
 bool remove(const char*){data.clear();return true;}
} prefs;
#include "../MiniFace/EvolutionM02.h"
int main(){
 uint8_t base[]={50,50,50,50,99,50,50,50};
 Personality63::set(base);Evo75::boot();
 char out[400];std::string action;
 assert(Evo75::command("99",out)==400);
 while(std::cin>>action){
  if(action=="mark"){
   unsigned day;int k;std::cin>>day>>k;Evo75::mark(day,k);
  }else if(action=="boot"){Personality63::set(base);Evo75::boot();}
  else assert(Evo75::command(action.c_str(),out)==200);
  assert(Evo75::book.valid()&&Evo75::command("",out)==200);
  for(int i=0;i<8;i++)assert(Personality63::values()[i]==Evo75::book.value(i));
  std::cout<<out<<"\n";
 }
}
