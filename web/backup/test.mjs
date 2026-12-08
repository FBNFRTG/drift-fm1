import assert from 'node:assert/strict';
import {IDS,FIRMWARE,u32,r32,unpack,list,capture,restore,validate} from './backup.js';
import {crc32,pack7,buildSample} from '../samples/codec.js';
const settings=new Uint8Array(600);new DataView(settings.buffer).setUint32(0,0x50455234,true);
const bank=new Uint8Array(3080),v=new DataView(bank.buffer);v.setUint32(0,0x31425055,true);v.setUint16(4,192,true);v.setUint16(6,16,true);
const sample=buildSample(Int16Array.from({length:4001},(_,i)=>Math.sin(i/8)*16000),'TEST',60,true);
let state=new Map([[1,settings],[6,bank],[7,new Uint8Array()],[32,sample.slot.slice(0,512+sample.data.length)],[33,new Uint8Array()],[34,sample.slot.slice(0,512+sample.data.length)]]),staging,reads=0,writes=0;
for(const id of [2,3,4,5])state.set(id,new Uint8Array());
async function request(cmd,a){if(cmd===1)return [...Buffer.from(FIRMWARE),0,1];if(cmd===65)return [1,0,IDS.length,...IDS.flatMap(id=>[id,...u32(state.get(id).length),...u32(crc32(state.get(id)))])];if(cmd===66){reads++;const id=a[0],off=r32(a,1),n=a[6]|a[7]<<7;return [id,0,...u32(off),n&127,n>>7,...pack7(state.get(id).slice(off,off+n))];}
 writes++;
 if(cmd===67){const [op,id]=a;if(op===0)staging={id,b:new Uint8Array(r32(a,2)),crc:r32(a,7)};if(op===1){const data=unpack(a.slice(7),a.length-7-Math.ceil((a.length-7)/8));staging.b.set(data,r32(a,2));}if(op===2){assert.equal(staging.id,id);assert.equal(crc32(staging.b),staging.crc);state.set(id,staging.b);}return [op,id,0];}
 if(cmd===14){state.set(32+a[0],new Uint8Array());return [a[0],0];}
 if(cmd===11){state.set(32+a[0],new Uint8Array(81920).fill(255));return [a[0],0];}
 if(cmd===12){const off=a[1]|a[2]<<7|a[3]<<14;state.get(a[0]+32).set(unpack(a.slice(4),a.length-4-Math.ceil((a.length-4)/8)),off);return [a[0],...a.slice(1,4),0];}
 if(cmd===13){const h=unpack(a.slice(1),480),len=new DataView(h.buffer).getUint32(16,true);const b=state.get(a[0]+32).slice(0,512+len);b.set(h);assert.equal(crc32(b.slice(512)),new DataView(h.buffer).getUint32(20,true));state.set(a[0]+32,b);return [a[0],0];}
 if(cmd===15)return [3,80,...[32,33,34].flatMap(id=>{const b=state.get(id);return b.length?[1,...b.slice(8,16).filter(x=>x),0,Math.ceil((b.length-512)/1024)]:[0,0,0];})];throw Error('Unexpected '+cmd);}
for(const n of [0,1,127,128,65535,0xffffffff])assert.equal(r32(u32(n)),n);
for(let n=1;n<=480;n++){const b=Uint8Array.from({length:n},(_,i)=>i*31);assert.deepEqual(unpack(pack7(b),n),b);}
const backup=await capture(request);assert.equal(writes,0);assert(reads>0);validate(backup);
const original=new Map([...state].map(([id,b])=>[id,b.slice()]));state.set(33,sample.slot.slice(0,512+sample.data.length));state.set(6,new Uint8Array());await restore(request,backup);for(const id of IDS)assert.deepEqual(state.get(id),original.get(id));
for(const mutate of [f=>f.firmware='FELUCCA',f=>f.objects.pop(),f=>f.objects[0].crc^=1,f=>f.objects[0].data='!!!!',f=>f.objects[1].id=1,f=>f.version=3]){const f=structuredClone(backup);mutate(f);const before=writes;await assert.rejects(restore(request,f));assert.equal(writes,before);}
const before=writes;await assert.rejects(restore(async(cmd,a)=>cmd===1?[...Buffer.from('FELUCCA DRIFT 0.9.5'),0]:request(cmd,a),backup));assert.equal(writes,before);
await assert.rejects(capture(async(cmd,a)=>{const r=await request(cmd,a);if(cmd===66)r[2]^=1;return r;}));
let stopped=0;await assert.rejects(restore(async(cmd,a)=>{if(cmd===12){stopped++;throw Error('Disconnected');}return request(cmd,a);},backup));assert.equal(stopped,1);
await restore(request,backup);
await assert.rejects(restore(async(cmd,a)=>cmd===67?[a[0],a[1],4]:request(cmd,a),backup));
console.log('PASS: capture read-only; exact restore of patches/settings/sample audio; empty slots; CRC, encoding, identity, duplicate/missing objects, offset and ACK errors; disconnect abort and retry.');

await assert.rejects(list(async()=>[1,2,0]),/Install DRIFT 1.1.1/);
await assert.rejects(list(async()=>[1,3,0]),/Device is busy/);
await assert.rejects(list(async()=>[1,1,0]),/device status 1/);
await assert.rejects(list(async()=>[1,0,13]),/Incomplete backup catalogue/);
const legacy=structuredClone(backup);legacy.firmware='FELUCCA DRIFT 0.9.6';legacy.version=1;legacy.objects=legacy.objects.filter(x=>![2,3,4,5].includes(x.id));validate(legacy);await restore(request,legacy);
console.log('PASS catalogue errors distinguished; compatible 0.9.6 archives accepted.');
