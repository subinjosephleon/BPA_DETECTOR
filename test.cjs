const fs = require('fs'), assert = require('node:assert/strict')
const html = fs.readFileSync('BPA-3D.html','utf8')
const src = html.slice(html.lastIndexOf('const presets='),html.lastIndexOf('let timer'))
const {simulate,presets} = Function(src+';return {simulate,presets}')()
const ino = fs.readFileSync('Arduino/BPA_Detector/BPA_Detector.ino','utf8')
// Exercise the simple arithmetic in the sketch classifier with the same inputs.
const body = ino.split('byte classify(float a, float b, float c) {')[1].split('}')[0]
const classify = Function('a','b','c','const GREEN=0,INCONCLUSIVE=1,RED=2,fabs=Math.abs;'+body.replaceAll('float ','let ').replace(/(\d)f/g,'$1'))
for (const mip of [false,true]) {
  const expected = mip ? [0,0,2,0,2,1,2] : [0,0,0,0,0,1,0]
  presets.forEach((args,i)=>{
    const {A,state}=simulate(...args,mip)
    assert.equal(state,expected[i])
    assert.equal(classify(...A),state)
  })
}
console.log('14 preset checks passed. Classifier arithmetic compared in JS, no hardware involved.')
