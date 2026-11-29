'use strict';
const repo='https://github.com/lit-kei/AtCoder', raw='https://raw.githubusercontent.com/lit-kei/AtCoder/main/';
const $=id=>document.getElementById(id), norm=s=>s.normalize('NFKC').toLowerCase(), enc=p=>p.split('/').map(encodeURIComponent).join('/');
const groups=new Map(); let limit=30, ready=false, failed=0, current='';
const el=(tag,t)=>{const n=document.createElement(tag);if(t!==undefined)n.textContent=t;return n;};
function link(t,url){const a=el('a',t);a.href=url;a.target='_blank';a.rel='noopener';return a;}
function btn(t,fn){const b=el('button',t);b.type='button';b.onclick=fn;return b;}
function kind(f){return ['review.md','memo.txt','main.cpp'].includes(f.name)?f.name:'other';}
function words(){return norm($('q').value).trim().split(/\s+/).filter(Boolean);}
function excerpt(f,terms){const lines=f.text.split('\n');const line=lines.find(l=>terms.some(t=>norm(l).includes(t)))||lines.find(l=>l.trim())||'';let pos=terms.length?Math.max(0,norm(line).indexOf(terms.find(t=>norm(line).includes(t))||'')):0;let start=Math.max(0,pos-60);return (start?'…':'')+line.slice(start,start+240)+(line.length>start+240?'…':'');}
function render(){if(!ready)return;const terms=words(), selected=new Set([...$('filters').querySelectorAll('input:checked')].map(i=>i.value));const hits=[...groups].map(([path,files])=>{const active=files.filter(f=>selected.has(kind(f)));const text=norm(path+' '+active.map(f=>f.name+' '+f.text).join('\n'));return {path,files,active,match:active.length&&terms.every(t=>text.includes(t))};}).filter(g=>g.match).sort((a,b)=>b.path.localeCompare(a.path,'en',{numeric:true}));$('status').textContent=hits.length+' 件の記録'+(failed?'（'+failed+' ファイル取得失敗）':'');$('results').replaceChildren();for(const g of hits.slice(0,limit)){const card=el('article'),h=el('h2',g.path);card.append(h);const matches=g.active.filter(f=>terms.some(t=>norm(f.name+' '+f.text).includes(t)));const preview=(matches.length?matches:g.active).find(f=>f.name==='review.md')||(matches.length?matches:g.active)[0];if(preview){const p=el('p',preview.name+' · '+excerpt(preview,terms));p.className='snippet';card.append(p);}const actions=el('div');actions.className='actions';for(const f of g.files)actions.append(btn(f.name,()=>view(g,f)));actions.append(link('GitHub ↗',repo+'/tree/main/'+enc(g.path)));card.append(actions);$('results').append(card);}$('more').hidden=hits.length<=limit;}
function renderFile(g,f){
 const out=$('content');out.replaceChildren();$('copy').textContent='コピー';
 if(/\.md$/i.test(f.name)&&window.marked&&window.DOMPurify&&!f.error){
  out.className='markdown';
  out.innerHTML=DOMPurify.sanitize(marked.parse(f.text,{gfm:true}),{USE_PROFILES:{html:true}});
  for(const a of out.querySelectorAll('a[href]')){
   const href=a.getAttribute('href');
   if(href.startsWith('#'))continue;
   try{
    const u=new URL(href,raw+enc(f.path));
    if(u.protocol!=='https:'&&u.protocol!=='http:'){a.removeAttribute('href');continue;}
    if(u.href.startsWith(raw)){
     const path=decodeURIComponent(u.href.slice(raw.length).split(/[?#]/)[0]);
     const slash=path.lastIndexOf('/'), dir=path.slice(0,slash), files=groups.get(dir), file=files?.find(x=>x.path===path);
     if(file){a.href=repo+'/blob/main/'+enc(path);a.onclick=e=>{if(!e.ctrlKey&&!e.metaKey&&!e.shiftKey&&!e.altKey){e.preventDefault();view({path:dir,files},file);out.scrollTop=0;$('viewer').scrollTop=0;}};}
     else a.href=repo+'/blob/main/'+enc(path)+u.hash;
    }else a.href=u.href;
    a.target='_blank';a.rel='noopener noreferrer';
   }catch{a.removeAttribute('href');}
  }
  for(const img of out.querySelectorAll('img[src]')){try{const u=new URL(img.getAttribute('src'),raw+enc(f.path));if(u.protocol==='https:'){img.src=u.href;img.loading='lazy';}else img.remove();}catch{img.remove();}}
  for(const table of out.querySelectorAll('table')){const wrap=el('div');wrap.className='table-scroll';table.replaceWith(wrap);wrap.append(table);}
 }else{out.className='plain';out.append(el('pre',f.text||(f.error?'取得できませんでした。GitHubで確認してください。':'（空のファイル）')));}
}
function view(g,f){$('tabs').replaceChildren();for(const file of g.files){const b=btn(file.name,()=>view(g,file));b.setAttribute('aria-current',String(file===f));$('tabs').append(b);}$('file-title').textContent=g.path+'/'+f.name;$('source').href=repo+'/blob/main/'+enc(f.path);current=f.text;renderFile(g,f);if(!$('viewer').open)$('viewer').showModal();}
$('close').onclick=()=>$('viewer').close();$('copy').onclick=async()=>{try{await navigator.clipboard.writeText(current);$('copy').textContent='コピー済み';}catch{$('copy').textContent='コピー失敗';}};$('viewer').addEventListener('close',()=>{$('copy').textContent='コピー';});$('q').addEventListener('input',()=>{limit=30;render();});$('filters').addEventListener('change',()=>{limit=30;render();});$('more').onclick=()=>{limit+=30;render();};
async function load(){try{let files;try{const r=await fetch('search-index.json',{cache:'no-cache'});if(!r.ok)throw Error();files=await r.json();}catch{const r=await fetch('https://api.github.com/repos/lit-kei/AtCoder/git/trees/main?recursive=1');if(!r.ok)throw Error('GitHub API: '+r.status);const tree=await r.json();if(tree.truncated)throw Error('ファイル一覧が途中で切れています');const paths=tree.tree.filter(x=>x.type==='blob'&&x.path.includes('/')&&!x.path.startsWith('web/')&&!x.path.startsWith('.')&&/\.(md|txt|cpp)$/i.test(x.path));files=[];let i=0,done=0;await Promise.all(Array.from({length:8},async()=>{while(i<paths.length){const p=paths[i++].path;let text='',error=false;try{const res=await fetch(raw+enc(p));if(!res.ok)throw Error();text=await res.text();}catch{error=true;}files.push({path:p,text,error});$('status').textContent='読み込み中 '+(++done)+' / '+paths.length;}}));}for(const f of files){const parts=f.path.split('/');f.name=parts.pop();const path=parts.join('/');if(f.error)failed++;if(!groups.has(path))groups.set(path,[]);groups.get(path).push(f);}for(const list of groups.values())list.sort((a,b)=>a.name.localeCompare(b.name));ready=true;render();}catch(e){$('status').textContent='読み込みに失敗しました：'+e.message+'。再読み込みしてください。';}}$('status').textContent='検索データを読み込み中…';load();