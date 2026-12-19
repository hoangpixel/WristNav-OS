// Original static WristNav artwork. The only output is a local download.
"use strict";
const W = 320, H = 385, scale = 4;
const work = document.createElement("canvas");
work.width = W * scale;
work.height = H * scale;
const g = work.getContext("2d", { alpha: false });
g.scale(scale, scale);
g.lineCap = g.lineJoin = "round";
const mint = "#50ffbd", ink = "#061015", white = "#f6fcff";
function box(x,y,w,h,r,color) {
  g.fillStyle = color;
  g.beginPath();
  g.roundRect(x,y,w,h,r);
  g.fill();
}
function line(path, color, width) {
  g.lineWidth = width;
  g.strokeStyle = color;
  g.stroke(new Path2D(path));
}
function fill(path,color) {
  g.fillStyle = color;
  g.fill(new Path2D(path));
}
function dot(x,y,r,color) {
  g.beginPath();
  g.arc(x,y,r,0,2*Math.PI);
  g.fillStyle = color;
  g.fill();
}
function label(text,x,y,size,weight,color,align="left",tracking=0) {
  g.font = weight + " " + size + 'px "Segoe UI", Arial, sans-serif';
  g.letterSpacing = tracking + "px";
  g.textAlign = align;
  g.fillStyle = color;
  g.fillText(text,x,y);
}

function drawMap() {
  // Schematic riverfront and street grid. No map tiles, real route or coordinates.
  box(0,130,W,207,0,"#101e28");
  g.save();
  g.translate(148,244);
  g.rotate(-0.32);
  for (let i=-5; i<=5; i++) {
    for (let j=-4; j<=4; j++) {
      const x=i*54, y=j*35;
      const park=(i===-2 && j===-1) || (i===1 && j===2);
      box(x+2,y+2,49,30,4,park ? "#15443c" : "#1d303b");
      if ((i+j)%2===0) box(x+28,y+2,3,30,0,"#101e28");
    }
  }
  g.restore();
  const river="M-20 167 C79 186 6 273 100 349";
  line(river,"#142430",39);
  line(river,"#175079",31);
  line(river,"#1a5e86",23);
  for (const road of ["M-10 276 L347 158","M66 156 L135 360","M-8 344 L342 229",
                      "M0 213 H326","M165 140 V348","M249 150 L307 337"]) {
    line(road,"#0d1c26",12);
    line(road,"#405464",6);
  }
  const route="M165 347 V228 Q165 213 180 213 H262";
  line(route,"#041b20",17);
  line("M165 346 V278","#85959d",9);
  line("M165 278 V228 Q165 213 180 213 H262",mint,9);
  dot(262,213,12,ink);
  dot(262,213,9,white);
  dot(262,213,4,ink);
  dot(165,278,32,"#40ffbc24");
  dot(165,278,22,"#032923");
  const pointer="M165 258 L179 292 L165 285 L151 292 Z";
  line(pointer,"#05221b",6);
  fill(pointer,white);
  fill("M165 267 L173 286 L165 282 L157 286 Z",mint);
  // Compass rose
  dot(286,292,17,"#071419");
  label("N",286,304,10,800,white,"center");
  fill("M278 281 L291 290 L284 290 L281 295 Z",mint);
}

function drawFace() {
  box(0,0,W,H,0,ink);
  g.save();
  g.beginPath();
  g.rect(0,108,W,219);
  g.clip();
  drawMap();
  g.restore();
  const shade = g.createLinearGradient(0,108,0,185);
  shade.addColorStop(0,ink);
  shade.addColorStop(1,"#06101500");
  box(0,108,W,77,0,shade);
  label("08:42",17,52,50,700,white,"left",-2);
  box(153,23,57,24,7,"#ffcb66");
  label("DEMO",181.5,40,13,800,ink,"center",0.6);
  label("82%",267,42,17,700,white,"right");
  box(273,28,27,15,4,"#c5e0da");
  box(275,30,23,11,2,ink);
  box(276,31,18,9,1.5,mint);
  box(301,32,2,7,1,"#c5e0da");

  // Turn card
  box(10,71,300,114,25,"#00000055");
  box(10,66,300,114,25,"#12332f");
  box(19,75,94,96,19,mint);
  line("M47 146 V123 Q47 108 62 108 H87 M73 94 L87 108 L73 122",ink,11);
  label("250",127,126,54,750,mint,"left",-2);
  label("m",222,125,28,650,mint);
  label("Nguyễn Huệ",129,158,24,600,white);

  box(0,327,W,58,0,ink);
  line("M0 327 H320","#344751",1);
  line("M160 341 V372","#38505b",1);
  label("ETA",23,362,13,700,"#9db6c4","left",0.7);
  label("08:56",138,366,28,700,white,"right",-0.6);
  label("3,8",243,366,28,700,white,"right");
  label("km",251,365,19,600,mint);
}

function pack(pixels) {
  // Interoperable single-image profile documented by ProbeWatch. See W0.1.
  const start = 448 + 16;
  const bytes = new Uint8Array(start + 8 + pixels.length * 2);
  const view = new DataView(bytes.buffer);
  const u32 = (at, value) => view.setUint32(at, value, true);
  u32(0, 0x1234a55a);
  u32(4, 65536);
  u32(16, bytes.length);
  u32(20, 65536);
  u32(24, 1);
  u32(28, 0x20003);
  u32(32, start);
  const utf8 = new TextEncoder();
  bytes.set(utf8.encode("wristnav_demo_w01"),40);
  bytes.set(utf8.encode("WristNav DEMO"),104);
  u32(448, 0x02000001);
  u32(456, start);
  u32(460, bytes.length-start);
  bytes.set([40,6,0,0],start);
  view.setUint16(start+4,W,true);
  view.setUint16(start+6,H,true);
  pixels.forEach((p,i) => view.setUint16(start+8+2*i,p,true));
  return bytes;
}

function download(blob,ext) {
  const a = document.createElement("a");
  a.download = "wristnav-demo." + ext;
  a.href = URL.createObjectURL(blob);
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
}

drawFace();
const canvas = document.querySelector("canvas");
const ctx = canvas.getContext("2d", {alpha:false});
ctx.imageSmoothingQuality = "high";
ctx.drawImage(work,0,0,W,H);
const frame = ctx.getImageData(0,0,W,H);
const rgb = frame.data;
const pixels = new Uint16Array(W*H);
const testing = location.hash === "#verify";
const original = testing && rgb.slice();
for (let i=0; i<pixels.length; i++) {
  const k=4*i, r=rgb[k]>>3, green=rgb[k+1]>>2, b=rgb[k+2]>>3;
  pixels[i] = r*2048 + green*32 + b;
  // Preview the quantized colors, using bit replication to return to RGB888.
  rgb[k] = (r<<3)|(r>>2);
  rgb[k+1] = (green<<2)|(green>>4);
  rgb[k+2] = (b<<3)|(b>>2);
}
ctx.putImageData(frame,0,0);
const file = pack(pixels);
if (testing) {
  // Headless check receives the design, package and displayed pixels independently.
  function base64(data) {
    let s="";
    for (let i=0;i<data.length;i+=8192) s+=String.fromCharCode(...data.subarray(i,i+8192));
    return btoa(s);
  }
  document.body.textContent = [original,file,ctx.getImageData(0,0,W,H).data].map(base64).join("|");
} else {
  document.querySelector("output").textContent = "1 × RGB565  ·  " + file.length + " B";
  document.querySelector("#bin").onclick = () => download(new Blob([file]),"bin");
  document.querySelector("#png").onclick = () => canvas.toBlob(blob => download(blob,"png"));
  document.querySelectorAll("button").forEach(btn => btn.disabled=false);
}
