// Run the simulator's actual offline driver with its embedded WebAssembly.
const fs=require('node:fs'), path=require('node:path'), assert=require('node:assert/strict');
const file=name=>fs.readFileSync(path.resolve(__dirname,'..',name));
const html=file('index.html').toString();
assert.equal(html,file('PAD_Continuo_R36S.html').toString());
const script=html.split('<script>')[1].split('</script>')[0];
new Function(script);
const wasm=Buffer.from(script.match(/atob\('([^']+)'\)/)[1],'base64');
assert.deepEqual(wasm,file('web/synth.wasm'));
const make=new Function('return '+script.split('const engine=`')[1].split('`;')[0])();
const defaults=JSON.parse(script.match(/let p=(\[[^\]]+\])/)[1]);
assert.equal(defaults.length,44);
for (const rate of [44100,48000,96000]) {
 const synth=make(wasm,rate), params=defaults.slice(), l=new Float32Array(128),r=new Float32Array(128);
 function run(duration) {
  synth.update(params);
  for(let j=0;j<Math.ceil(rate*duration/l.length);j++) synth.run(l,r);
  const readings=synth.read();
  assert(readings.every(Number.isFinite));
  return readings;
 }
 assert.equal(run(.15)[0],-90);
 params[30]=1;
 assert.equal(run(.4)[5],1);
 assert.equal(run(.8)[5],2);
 const held=run(.9);
 assert.equal(held[5],3);
 assert(Math.abs(held[4]-.82)<.001);
 assert(held[2]>-55&&held[3]>-55);
 params[38]=0;
 const closed=run(3);
 assert(closed[0]<held[0]-6);
 params[42]=1;
 assert(run(2)[0]>closed[0]+6);
 params[41]=37;
 assert(Math.abs(run(.4)[4]-.37)<.001);
 params[30]=0;
 assert.equal(run(.2)[5],4);
 const tail=run(6);
 assert.equal(tail[5],0);
 assert(tail[0]<-65&&tail[1]<-65);
 console.log('Web '+rate+' Hz OK');
}
