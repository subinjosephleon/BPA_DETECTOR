const fs=require('fs'),read=f=>fs.readFileSync(f,'utf8'),src=read('bench.template')
fs.writeFileSync('BPA-3D.html',src.replace('LICENSE',()=>read('THREE-LICENSE.txt')).replace('LIBRARY',()=>read('three.min.js')))
const code=src.split('</script><script>')[1].split('</script>')[0]
new Function(code)
global.THREE=require('./three.min.js')
eval(code.split('// VIEWER')[0]+';exportObj(scene)')
function exportObj(scene){
let obj='mtllib BPA.mtl\n',mtl='',index=1;scene.updateMatrixWorld()
scene.traverse(m=>{if(!m.isMesh||m.parent.name==='Lid'||m===undefined)return
let g=m.geometry.index?m.geometry.toNonIndexed():m.geometry,p=g.attributes.position,col=m.material.color.clone().convertLinearToSRGB()
obj+='o '+m.parent.name+'_'+m.id+'\nusemtl m'+m.id+'\n'
mtl+='newmtl m'+m.id+'\nKd '+col.toArray().join(' ')+'\nd '+m.material.opacity+'\n'
for(let i=0;i<p.count;i++){let v=new THREE.Vector3().fromBufferAttribute(p,i).applyMatrix4(m.matrixWorld);obj+='v '+v.toArray().map(x=>x.toFixed(5)).join(' ')+'\n'}
for(let i=0;i<p.count;i+=3){obj+='f '+index+' '+(index+1)+' '+(index+2)+'\n';index+=3}
})
console.log(index);fs.writeFileSync('BPA.obj',obj);fs.writeFileSync('BPA.mtl',mtl)}
