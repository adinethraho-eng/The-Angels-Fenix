const $=s=>document.querySelector(s), el=$('#contenido');
let rol='', productos=[], carrito=[], vista='inicio';
const money=n=>'S/ '+Number(n).toFixed(2);
const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
// JavaScript actúa como interfaz; las operaciones del negocio se ejecutan en C++.
let motor, reciboURL;
const encoder=new TextEncoder(),decoder=new TextDecoder(),KEY='angels-fenix-wasm-v1';
function bytes(){return new Uint8Array(motor.memory.buffer);}
function escribir(...campos){let pos=motor.buffer();for(const c of campos){const a=encoder.encode(String(c));if(a.includes(0)||pos+a.length+1>motor.buffer()+512)throw Error('Texto demasiado largo o no válido.');bytes().set(a,pos);pos+=a.length;bytes()[pos++]=0;}}
function leer(ptr){let fin=ptr;while(bytes()[fin])fin++;return decoder.decode(bytes().subarray(ptr,fin));}
function guardar(){const a=bytes().subarray(motor.estado_ptr(),motor.estado_ptr()+motor.estado_size());localStorage.setItem(KEY,btoa(String.fromCharCode(...a)));}
const listo=(async()=>{const r=await fetch('motor.wasm');if(!r.ok)throw Error('No se pudo cargar el motor C++.');motor=(await WebAssembly.instantiate(await r.arrayBuffer(),{})).instance.exports;motor.iniciar();const saved=localStorage.getItem(KEY);if(saved){const a=Uint8Array.from(atob(saved),c=>c.charCodeAt(0));if(a.length===motor.estado_size())bytes().set(a,motor.estado_ptr());}})();
listo.catch(e=>{$('#loginError').textContent='No se pudo iniciar: '+e.message+' Abre la página desde GitHub Pages.';});
function entero(v){const n=Number(v);if(!Number.isInteger(n)||n<0||n>2147483647)throw Error('Cantidad no válida.');return n;}
function centavos(v){const n=Number(v),c=Math.round(n*100);if(!Number.isFinite(n)||n<0||c>2147483647||Math.abs(n*100-c)>0.00001)throw Error('Importe no válido.');return c;}
function buscar(c){escribir(String(c).trim());const i=motor.buscar();if(i<0)throw Error('Producto no encontrado.');return i;}
function producto(i){return {codigo:leer(motor.codigo(i)),nombre:leer(motor.nombre(i)),precioCompra:motor.compra(i)/100,precioVenta:motor.venta(i)/100,stock:motor.stock(i)};}
function boleta(numero,items,total,pago,cliente){
  const c=cliente||{};
  const f=new Date();
  const fecha=f.toLocaleDateString('en-GB');
  const hora=f.toLocaleTimeString('en-GB');
  const base=total/1.18, igv=total-base;
  const serie='B001-'+String(numero).padStart(8,'0');
  const raya='--------------------------------------';
  const filas=items.map(i=>`<tr><td>${esc(i.nombre)}</td><td align="center">${i.cantidad}</td><td align="right">${i.precioVenta.toFixed(2)}</td><td align="right">${(i.precioVenta*i.cantidad).toFixed(2)}</td></tr>`).join('');
  const html=`<!doctype html><html><head><meta charset="UTF-8"></head>
<body style="font-family:Courier New, monospace; font-size:11pt;">
<table align="center" width="420" border="1" cellpadding="10" cellspacing="0"><tr><td>
<p align="center" style="margin:0"><b style="font-size:16pt">THE ANGELS FENIX</b></p>
<p align="center" style="margin:0">RUC: 10449783919</p>
<p align="center" style="margin:0">Av. Juan Pablo Ⅱ 306, Bellavista 07011, Lima</p>
<p align="center" style="margin:0">Telf de contacto: +51 946 014 854</p>
<p align="center" style="margin:6px 0 0 0">${raya}</p>
<p align="center" style="margin:0"><b style="font-size:13pt">BOLETA DE VENTA</b></p>
<p align="center" style="margin:0"><b>${serie}</b></p>
<p align="center" style="margin:0 0 6px 0">${raya}</p>
<p style="margin:0">FECHA : ${fecha}</p>
<p style="margin:0">HORA  : ${hora}</p>
<p style="margin:0">CLIENTE: ${esc(c.nombre||'Publico en general')}</p>
<p style="margin:0">DNI    : ${esc(c.dni||'-')}</p>
<p style="margin:0">DIRECC.: ${esc(c.direccion||'-')}</p>
<p style="margin:0 0 6px 0">MONEDA: Soles (S/)</p>
<table width="100%" border="1" cellpadding="4" cellspacing="0">
<tr style="background:#D9D9D9"><th align="left">Descripcion</th><th>Cant.</th><th align="right">P.Unit</th><th align="right">Importe</th></tr>
${filas}
</table>
<table width="100%" border="0" cellpadding="2" cellspacing="0" style="margin-top:8px">
<tr><td align="right">OP. GRAVADA:</td><td align="right" width="100">S/ ${base.toFixed(2)}</td></tr>
<tr><td align="right">IGV (18%):</td><td align="right">S/ ${igv.toFixed(2)}</td></tr>
<tr><td align="right"><b style="font-size:13pt">TOTAL A PAGAR:</b></td><td align="right"><b style="font-size:13pt">S/ ${total.toFixed(2)}</b></td></tr>
<tr><td align="right">EFECTIVO:</td><td align="right">S/ ${pago.toFixed(2)}</td></tr>
<tr><td align="right">VUELTO:</td><td align="right">S/ ${(pago-total).toFixed(2)}</td></tr>
</table>
<p align="center" style="margin:10px 0 0 0">${raya}</p>
<p align="center" style="margin:0"><b>GRACIAS POR SU COMPRA</b></p>
<p align="center" style="margin:0">Conserve su boleta</p>
<p align="center" style="margin:0">Documento academico sin validez tributaria</p>
</td></tr></table></body></html>`;
  if(reciboURL)URL.revokeObjectURL(reciboURL);
  reciboURL=URL.createObjectURL(new Blob([html],{type:'application/msword'}));
  return reciboURL;
}
async function api(accion,d={}){await listo;switch(accion){case 'login':escribir(d.usuario,d.clave);{const r=motor.login();if(!r)throw Error('Usuario o contraseña incorrectos.');return {rol:r===1?'admin':'vendedor'};}case 'logout':motor.logout();return {};}
if(!motor.cantidad())throw Error('Inicia sesión para continuar.');switch(accion){case 'inventario':return {productos:Array.from({length:motor.cantidad()},(_,i)=>producto(i))};case 'reporte':return {numeroVentas:motor.ventas(),totalVendido:motor.vendido()/100,totalGanancia:motor.ganancia()/100};case 'buscar':return {producto:producto(buscar(d.codigo))};case 'agregar':{const c=String(d.codigo).trim(),n=String(d.nombre).trim();escribir(c,n);if(motor.agregar(centavos(d.precioCompra),centavos(d.precioVenta),entero(d.stock))!==1)throw Error('Producto no válido, código existente o inventario lleno.');guardar();return {};}case 'entrada':{const n=motor.registrarEntrada(buscar(d.codigo),entero(d.cantidad));if(n<0)throw Error('Cantidad no válida.');guardar();return {stock:n};}case 'venta':{motor.limpiarCarrito();const items=[];for(const it of d.items){const i=buscar(it.codigo),n=entero(it.cantidad);if(!motor.agregarItem(i,n))throw Error('Stock insuficiente o cantidad no válida.');items.push({...producto(i),cantidad:n});}const t=motor.total(),p=centavos(d.pago);const numero=motor.registrarVenta(p);if(numero<0)throw Error('Pago insuficiente o venta no válida.');guardar();return {numero,total:t/100,pago:p/100,vuelto:(p-t)/100,boleta:boleta(numero,items,t/100,p/100,d.cliente)};}default:throw Error('Operación no disponible.');}}
function msg(s='',error=false){const e=$('#mensaje');e.hidden=!s;e.textContent=s;e.className=error?'error-msg':'';}
async function cargar(){productos=(await api('inventario')).productos;}
function datos(form){return Object.fromEntries(new FormData(form));}
function tabla(ps){return `<div class="scroll"><table><thead><tr><th>Código</th><th>Producto</th>${rol==='admin'?'<th>Compra</th>':''}<th>Venta</th><th>Stock</th></tr></thead><tbody>${ps.map(p=>`<tr><td>${esc(p.codigo)}</td><td>${esc(p.nombre)}</td>${rol==='admin'?`<td>${money(p.precioCompra)}</td>`:''}<td>${money(p.precioVenta)}</td><td>${p.stock} ${p.stock<=5?'<span class="low">Bajo</span>':''}</td></tr>`).join('')||'<tr><td colspan="5">Sin resultados</td></tr>'}</tbody></table></div>`;}
function opciones(){return productos.map(p=>`<option value="${esc(p.codigo)}">${esc(p.codigo)} · ${esc(p.nombre)} (${p.stock})</option>`).join('');}
function card(t,v){return `<div class="card"><span>${t}</span><strong>${v}</strong></div>`;}
async function ir(v){vista=v;msg();document.querySelectorAll('nav button').forEach(b=>b.classList.toggle('active',b.dataset.view===v));$('#titulo').textContent=({inicio:'Resumen',venta:'Registrar venta',inventario:'Inventario',entrada:'Entrada de mercadería',agregar:'Agregar producto',reporte:'Reporte de ventas'})[v];try{await cargar();if(v==='inicio'||v==='reporte'){const r=await api('reporte');el.innerHTML=(v==='inicio'?'<div class="panel hero"><h2>Bienvenido a The Angels Fenix</h2><p>Gestiona tus velas, controla existencias y registra tus ventas desde un solo lugar.</p></div>':'')+`<div class="cards">${card('Productos registrados',productos.length)}${card('Ventas acumuladas',r.numeroVentas)}${card('Total vendido',money(r.totalVendido))}${rol==='admin'?card('Ganancia acumulada',money(r.totalGanancia)):''}</div><div class="panel"><h2>Stock bajo (5 unidades o menos)</h2>${tabla(productos.filter(p=>p.stock<=5))}</div>`;}
else if(v==='inventario'){el.innerHTML=`<div class="panel"><h2>Catálogo de velas</h2><form id="buscarForm" class="actions"><label>Código del producto<input name="codigo" placeholder="P001" required></label><button>Buscar</button><button type="button" class="secondary" id="todos">Ver todos</button></form><div id="tabla">${tabla(productos)}</div></div>`;$('#buscarForm').onsubmit=async e=>{e.preventDefault();try{const r=await api('buscar',datos(e.target));$('#tabla').innerHTML=tabla([r.producto]);msg();}catch(x){$('#tabla').innerHTML=tabla([]);msg(x.message,true);}};$('#todos').onclick=()=>{$('#tabla').innerHTML=tabla(productos);msg();};}
else if(v==='entrada'){el.innerHTML=`<form class="panel" id="entradaForm"><h2>Registrar ingreso de existencias</h2><label>Producto<select name="codigo">${opciones()}</select></label><label>Cantidad<input name="cantidad" type="number" min="1" step="1" required></label><button>Guardar entrada</button></form>`;$('#entradaForm').onsubmit=async e=>{e.preventDefault();try{const r=await api('entrada',datos(e.target));await ir('entrada');msg('Entrada registrada. Stock actual: '+r.stock);}catch(x){msg(x.message,true);}};}
else if(v==='agregar'){if(rol!=='admin')return ir('inicio');el.innerHTML=`<form class="panel" id="agregarForm"><h2>Nuevo producto</h2><div class="form-grid"><label>Código<input name="codigo" required maxlength="30"></label><label>Nombre<input name="nombre" required maxlength="120"></label><label>Precio de compra (S/)<input type="number" name="precioCompra" min="0" step="0.01" required></label><label>Precio de venta (S/)<input type="number" name="precioVenta" min="0.01" step="0.01" required></label><label>Stock inicial<input type="number" name="stock" min="0" step="1" required></label></div><button>Registrar producto</button></form>`;$('#agregarForm').onsubmit=async e=>{e.preventDefault();try{await api('agregar',datos(e.target));await ir('inventario');msg('Producto agregado y guardado.');}catch(x){msg(x.message,true);}};}
else if(v==='venta'){venta();}}catch(x){el.innerHTML='';msg(x.message,true);}}
function venta(){el.innerHTML=`<form class="panel" id="itemForm"><h2>Agregar a la boleta</h2><div class="form-grid"><label>Producto<select name="codigo">${opciones()}</select></label><label>Cantidad<input name="cantidad" type="number" min="1" step="1" value="1" required></label></div><button>Agregar al carrito</button></form><div class="panel"><h2>Detalle de venta</h2><div id="carrito"></div><form id="pagoForm"><label>Nombre del cliente<input name="nombre" required maxlength="60"></label><label>DNI<input name="dni" required inputmode="numeric" pattern="[0-9]{8}" maxlength="8" title="8 números"></label><label>Dirección (opcional)<input name="direccion" maxlength="80"></label><label>Monto recibido (S/)<input name="pago" type="number" min="0" step="0.01" required></label><button id="confirmar">Confirmar venta y generar boleta</button></form></div><div id="resultado"></div>`;renderCarrito();$('#itemForm').onsubmit=e=>{e.preventDefault();const d=datos(e.target),p=productos.find(p=>p.codigo===d.codigo),n=Number(d.cantidad),i=carrito.find(i=>i.codigo===d.codigo);if(!p||!Number.isInteger(n)||n<=0||n+(i?.cantidad||0)>p.stock){msg('Cantidad no válida o stock insuficiente.',true);return;}if(i)i.cantidad+=n;else carrito.push({codigo:p.codigo,nombre:p.nombre,cantidad:n,precio:p.precioVenta});msg();renderCarrito();};$('#pagoForm').onsubmit=async e=>{e.preventDefault();$('#confirmar').disabled=true;try{const f=datos(e.target);const r=await api('venta',{items:carrito.map(({codigo,cantidad})=>({codigo,cantidad})),pago:f.pago,cliente:{nombre:f.nombre,dni:f.dni,direccion:f.direccion}});carrito=[];await ir('venta');msg('Venta registrada y guardada.');$('#resultado').innerHTML=`<div class="panel"><h2>Boleta N.º ${r.numero}</h2><p>Total: <b>${money(r.total)}</b> · Pago: ${money(r.pago)} · Vuelto: <b>${money(r.vuelto)}</b></p>${r.boleta?`<a href="${r.boleta}" download="boleta${r.numero}.doc">Descargar boleta para Word ↓</a>`:'No se pudo crear la boleta. La venta sí fue guardada.'}</div>`;}catch(x){msg(x.message,true);$('#confirmar').disabled=false;}};}function renderCarrito(){const total=carrito.reduce((s,i)=>s+i.precio*i.cantidad,0);$('#carrito').innerHTML=`<div class="scroll"><table><thead><tr><th>Producto</th><th>Cant.</th><th>Precio</th><th>Subtotal</th><th></th></tr></thead><tbody>${carrito.map((i,n)=>`<tr><td>${esc(i.nombre)}</td><td>${i.cantidad}</td><td>${money(i.precio)}</td><td>${money(i.precio*i.cantidad)}</td><td><button class="remove" data-index="${n}">Quitar</button></td></tr>`).join('')||'<tr><td colspan="5">Carrito vacío</td></tr>'}</tbody></table></div><p class="total">Total: ${money(total)}</p>`;document.querySelectorAll('.remove').forEach(b=>b.onclick=()=>{carrito.splice(Number(b.dataset.index),1);renderCarrito();});$('#confirmar').disabled=!carrito.length;}
$('#loginForm').onsubmit=async e=>{e.preventDefault();try{const r=await api('login',datos(e.target));rol=r.rol;$('#login').hidden=true;$('#app').hidden=false;$('#role').textContent=rol==='admin'?'Administrador':'Vendedor';$('#adminNav').hidden=rol!=='admin';$('#loginError').textContent='';e.target.reset();await ir('inicio');}catch(x){$('#loginError').textContent=x.message;}};
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>ir(b.dataset.view));$('#logout').onclick=async()=>{try{await api('logout');carrito=[];productos=[];rol='';$('#app').hidden=true;$('#login').hidden=false;}catch(x){msg(x.message,true);}};

$('#togglePass').onclick=()=>{const p=$('#clave'),b=$('#togglePass'),show=p.type==='password';p.type=show?'text':'password';b.textContent=show?'Ocultar':'Ver';b.setAttribute('aria-label',show?'Ocultar contraseña':'Mostrar contraseña');b.setAttribute('aria-pressed',String(show));};
