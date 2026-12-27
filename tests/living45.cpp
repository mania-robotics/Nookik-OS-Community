// SPDX-License-Identifier: MPL-2.0
#include "MiniFace/SkillStore.h"
#include <cassert>
#include <map>
#include <string>
struct DB{
 std::map<std::string,std::string> d;
 int limit=10000;
 size_t getBytesLength(const char*k){return d[k].size();}
 size_t getBytes(const char*k,void*p,size_t n){memcpy(p,d[k].data(),n);return n;}
 size_t putBytes(const char*k,void*p,size_t n){if(n>limit)n=limit;d[k].assign((char*)p,n);return n;}
 bool remove(const char*k){return d.erase(k);}
};
int main(){
 using namespace SkillStore;
 SkillPack p;
 const char*a="S3:1:1:0:0:Gruss|Q|A|B|C|";
 const char*b="S4:2:1:0:0:Gruß|été|café|B|C|";
 assert(p.parse(a)&&p.parse(b)&&!strcmp(p.text[1],"été"));
 for(auto bad:{"S3:2:1:0:0:Gruß|Q|A|B|C|","S4:2:1:0:0:\xc3|Q|A|B|C|","S4:2:1:0:0:🚀|Q|A|B|C|","S4:2:1:0:0:1234567890123456é|Q|A|B|C|"})assert(!p.parse(bad));
 DB db;Record r{};
 assert(save(db,a));
 for(int i=0;i<sizeof r;i++){
  DB t=db;t.limit=i;
  assert(!save(t,b)&&latest(t,r)==0&&!strcmp(r.data,a));
 }
 assert(save(db,b)&&latest(db,r)==1&&!strcmp(r.data,b));
 db.d[key(1)][8]^=1;
 assert(latest(db,r)==0);
 assert(save(db,"S2:3:0:0:0:-|-|-|-|-|")&&latest(db,r)==1);
 db.d[key(1)][8]^=1;
 assert(latest(db,r)<0);
}
