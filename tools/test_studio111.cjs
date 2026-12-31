// SPDX-License-Identifier: MPL-2.0
const assert=require('node:assert/strict')
const fs=require('node:fs')
const code=fs.readFileSync(__dirname+'/studio111.js','utf8')
assert(fs.readFileSync(__dirname+'/app52.js','utf8').startsWith(code))
require('./studio111.js')
const all=[]
global.document={createElement(tag){const n={tag,style:{},append(){},setAttribute(){}};all.push(n);return n}}
let ok=false,result
global.confirm=()=>ok
Studio111(document.createElement('main'),x=>x,d=>{result=d})
const f=all.filter(n=>['input','select'].includes(n.tag)),run=all.at(-1),check=all[1].oninput
;(async()=>{
 assert(run.disabled)
 f[3].value='Test';check();assert(!run.disabled)
 await run.onclick();assert(!result);ok=true;await run.onclick();assert.equal(result.body,'8:5:0:Studio|-|-|-|-|')
 f[0].value='social-quiz';check();assert(run.disabled)
 ;['Test?','A','B','C'].forEach((v,i)=>f[7+i].value=v);check();await run.onclick()
 assert.equal(result.body,'4:0:1:-|Test?|A|B|C|')
 f[0].value='wheel';check();await run.onclick();assert.equal(result.body,'256:0:0:1|2|3|4|5|6|-|-|-|-|-|')
 f.at(-1).checked=true;check();assert(run.disabled)
 console.log('Studio 2.0: consent, template encoding and capability rejection OK')
})()
