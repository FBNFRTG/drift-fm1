/* SPDX-License-Identifier: GPL-3.0-only */
import {spawn} from 'node:child_process';
import {createInterface} from 'node:readline';
import assert from 'node:assert/strict';
import {capture,restore,validate} from '../web/backup/backup.js';
import {buildSample,uploadSample} from '../web/samples/codec.js';
const child=spawn('build/drift-backup-firmware-test',['serve'],{stdio:['pipe','pipe','inherit']});let pending;
createInterface({input:child.stdout}).on('line',line=>{if(pending){const p=pending;pending=null;p.resolve(JSON.parse(line));}});
child.on('exit',code=>{if(pending){pending.reject(Error('Native device exited '+code));pending=null;}});
const request=(cmd,a)=>new Promise((resolve,reject)=>{assert(!pending);const timer=setTimeout(()=>{child.kill();reject(Error('Native device timeout for command '+cmd));},4000);pending={resolve:x=>{clearTimeout(timer);resolve(x);},reject:x=>{clearTimeout(timer);reject(x);}};child.stdin.write([cmd,...a].join(',')+'\n');});
try{
 const sample=buildSample(Int16Array.from({length:4001},(_,i)=>Math.sin(i/9)*14000),'NATIVE',60,true);
 await uploadSample(request,0,sample);const saved=await capture(request);validate(saved);
 assert.equal(saved.objects.find(x=>x.id===6).size,3080);assert.equal(saved.objects.find(x=>x.id===2).size,3140);
 await request(14,[0]);await request(21,[0]);
 await restore(request,saved);
 const again=await capture(request);assert.deepEqual(again.objects,saved.objects);
 console.log('PASS actual C editor + JS backup tool: CHAOS 999 saved patch, sample upload, catalogue/read, erase, full restore and exact read-back including settings/favourites and empty slots.');
}finally{child.stdin.end();}
