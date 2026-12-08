/* SPDX-License-Identifier: GPL-3.0-only */
import {pack7,crc32,uploadSample} from '../samples/codec.js';
export const IDS=[1,2,3,4,5,6,7,32,33,34], FIRMWARE='FELUCCA DRIFT 1.1.1';
const supported=s=>s==='FELUCCA DRIFT 0.9.6'||s==='FELUCCA DRIFT 0.9.7'||s==='FELUCCA DRIFT 1.0.0'||s==='FELUCCA DRIFT 1.0.1'||s==='FELUCCA DRIFT 1.1.0'||s===FIRMWARE;
const fail=s=>{throw new Error(s);};
export const u32=n=>Array.from({length:5},(_,i)=>(n>>>i*7)&127);
export function r32(a,o=0){if(a.length<o+5||a[o+4]>15)fail('Invalid number in device response.');return (a[o]|a[o+1]<<7|a[o+2]<<14|a[o+3]<<21|a[o+4]<<28)>>>0;}
export function unpack(a,n){const b=[];for(let i=0;i<a.length;){const mask=a[i++],len=Math.min(7,a.length-i);if(!len||mask>>len)fail('Invalid packed data.');for(let k=0;k<len;k++)b.push(a[i++]|((mask>>k&1)<<7));}if(b.length!==n)fail('Incomplete device data.');return Uint8Array.from(b);}
const b64=b=>{let s='';for(const v of b)s+=String.fromCharCode(v);return btoa(s);};
function decode(s){if(typeof s!=='string'||s.length>110000||s.length%4||!/^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/]{2}==|[A-Za-z0-9+/]{3}=)?$/.test(s))fail('Invalid backup encoding.');return Uint8Array.from(atob(s),x=>x.charCodeAt(0));}
export async function identity(request){const a=await request(1,[]),end=a.indexOf(0);if(end<0||String.fromCharCode(...a.slice(0,end))!==FIRMWARE)fail('This tool requires DRIFT 1.1.1. No data has been written.');return String.fromCharCode(...a.slice(0,end));}
export async function list(request){const a=await request(65,[]);if(a.length<3||a[0]!==1)fail('Invalid backup catalogue response ('+a.slice(0,12).join(',')+').');if(a[1]===2)fail('Firmware could not capture its legacy live project (catalogue status 2). DRIFT 0.9.6 exceeds the legacy project layout, including its parameter count and CHAOS range. Install DRIFT 1.1.1 to fix backup catalogue capture.');if(a[1]===3)fail('Device is busy (catalogue status 3). Stop playback, release keys and stop external MIDI transport, then retry.');if(a[1])fail('Backup catalogue failed (device status '+a[1]+').');if(a.length!==3+11*a[2])fail('Incomplete backup catalogue: received '+a.length+' bytes, expected '+(3+11*a[2])+'.');const rows=[];for(let o=3;o<a.length;o+=11){const row={id:a[o],size:r32(a,o+1),crc:r32(a,o+6)};if(rows.some(x=>x.id===row.id))fail('Duplicate device object.');rows.push(row);}return IDS.map(id=>rows.find(x=>x.id===id)||fail('Missing device backup object.'));}
export function validate(file){
 if(!file||file.format!=='DRIFT-BACKUP'||![1,2].includes(file.version)||!supported(file.firmware)||!Array.isArray(file.objects)||file.objects.length!==(file.version===1?6:IDS.length))fail('Not a compatible DRIFT backup.');
 const result=IDS.map(id=>{if(file.version===1&&id>=2&&id<=5)return {id,size:0,crc:crc32(new Uint8Array()),bytes:new Uint8Array(),data:''};const found=file.objects.filter(x=>x&&x.id===id);if(found.length!==1)fail('Missing or duplicate backup object.');const o=found[0],bytes=decode(o.data);if(o.size!==bytes.length||!Number.isInteger(o.crc)||o.crc<0||o.crc>0xffffffff||crc32(bytes)!==o.crc)fail('Backup checksum failed.');
  if(bytes.length>(id>=32?81920:32768))fail('Backup object too large.');
  const v=new DataView(bytes.buffer);
  if(id===1&&(bytes.length<4||v.getUint32(0,true)!==0x50455234))fail('Invalid settings.');
  if((id===6||id===7)&&bytes.length&&(bytes.length!==3080||v.getUint32(0,true)!==0x31425055||v.getUint16(4,true)!==192||v.getUint16(6,true)!==16))fail('Invalid patch bank.');
  if(id>=2&&id<=5&&bytes.length){
   if(bytes.length!==3140||v.getUint32(0,true)!==0x31425344)fail('Invalid pattern bank.');
   for(let j=0;j<8;j++){const off=4+j*392,magic=v.getUint32(off,true),count=bytes[off+4];if(magic===0)continue;if(magic!==0x31505344||count>64)fail('Invalid pattern.');for(let k=0;k<count;k++){const a=off+8+k*6,len=v.getUint16(a+2,true);if(v.getUint16(a,true)>=1024||!len||len>1024||bytes[a+4]>127||!bytes[a+5]||bytes[a+5]>127)fail('Invalid note.');}}
  }
  if(id>=32&&bytes.length){if(bytes.length<513||v.getUint32(0,true)!==0x33504d44||v.getUint16(4,true)!==1||bytes[6]!==1||v.getUint32(16,true)!==bytes.length-512||crc32(bytes.slice(512))!==v.getUint32(20,true))fail('Invalid sample slot.');
   const n=v.getUint32(36,true);if(v.getUint32(32,true)!==0||n<2||Math.ceil(n/2)>bytes.length-512||v.getUint32(40,true)>=n||v.getUint32(44,true)>=n)fail('Invalid sample bounds.');
  }
  return {...o,bytes};
 });return result;
}
export async function capture(request,progress=()=>{}){
 const firmware=await identity(request);const rows=await list(request),objects=[];let done=0,total=rows.reduce((s,x)=>s+x.size,0);
 for(const row of rows){if(row.size>(row.id>=32?81920:32768))fail('Unexpected device size.');const bytes=new Uint8Array(row.size);for(let off=0;off<row.size;off+=256){const n=Math.min(256,row.size-off),a=await request(66,[row.id,...u32(off),n&127,n>>7]);if(a.length<9||a[0]!==row.id||a[1]||r32(a,2)!==off||(a[7]|a[8]<<7)!==n)fail('Backup read failed. No backup file was created.');bytes.set(unpack(a.slice(9),n),off);done+=n;progress(done/Math.max(1,total));}if(crc32(bytes)!==row.crc)fail('Device data changed or was corrupted. Please retry.');objects.push({...row,data:b64(bytes)});}
 const f={format:'DRIFT-BACKUP',version:2,firmware,created:new Date().toISOString(),objects};validate(f);return f;
}
function ack(a,id,op){if(a.length!==3||a[0]!==op||a[1]!==id||a[2])fail('Restore failed for object '+id+' (device status '+a.at(-1)+').');}
export async function restore(request,file,progress=()=>{}){
 const objects=validate(file);await identity(request);const current=await list(request);
 const settings=objects.find(x=>x.id===1);if(settings.size!==current.find(x=>x.id===1).size)fail('Incompatible settings layout. Nothing was written.');
 // Samples first, then patches, then preferences/favourites. Empty slots are restored too.
 const order=[32,33,34,2,3,4,5,6,7,1];let completed=0;
 for(const id of order){const o=objects.find(x=>x.id===id);
  if(id>=32){const k=id-32;if(!o.size){const a=await request(14,[k]);if(a.length!==2||a[0]!==k||a[1])fail('Could not clear sample slot.');}else{const name=String.fromCharCode(...o.bytes.slice(8,16)).split('\0')[0];await uploadSample(request,k,{header:o.bytes.slice(0,480),data:o.bytes.slice(512),name},v=>progress((completed+v)/order.length));}}
  else{ack(await request(67,[0,id,...u32(o.size),...u32(o.crc)]),id,0);for(let off=0;off<o.size;off+=256){ack(await request(67,[1,id,...u32(off),...pack7(o.bytes.slice(off,off+256))]),id,1);progress((completed+Math.min(1,(off+256)/o.size))/order.length);}ack(await request(67,[2,id]),id,2);}
  completed++;progress(completed/order.length);
 }
 // Verify actual returned content. Sample padding bytes are not part of the uploaded sample.
 const after=validate(await capture(request));for(const o of objects){const got=after.find(x=>x.id===o.id).bytes;if(got.length!==o.bytes.length)fail('Restore verification failed.');for(let i=0;i<got.length;i++)if(!(o.id>=32&&i>=480&&i<512)&&got[i]!==o.bytes[i])fail('Restore verification failed for object '+o.id+'.');}
 return true;
}
