"""Idle prefetch must not repeatedly create decoders for intentionally skipped files."""
from pathlib import Path
import os,sys,time,subprocess,shutil,json,argparse,ctypes as c,ctypes.wintypes as w
from PIL import Image
from window_test_helpers import u,g,wins,label
if os.getenv('GITHUB_ACTIONS')!='true':raise SystemExit('Isolated CI only')
p=argparse.ArgumentParser();p.add_argument('--viewer',required=True);p.add_argument('--label',required=True);p.add_argument('--expect-loop',action='store_true');args=p.parse_args()
root=Path(__file__).resolve().parents[1];out=root/'build/prefetch-idle'/args.label;out.mkdir(parents=True,exist_ok=True)
viewer=out/'fyto.exe';shutil.copy2(args.viewer,viewer)
(viewer.parent/'fyto.ini').write_text('[fyto]\nappdata=0\nmultiple_instances=1\ndefaults_version=5\nshow_caption=0\nshow_menu=0\nshow_status=0\nshow_controls=0\npreload_next=1\ncache_last=1\n',encoding='ascii')
(viewer.parent/'associations.ini').write_text('[fyto]\nSetupVersion=1\n',encoding='ascii')
def wait(fn,limit=15):
 end=time.monotonic()+limit
 while time.monotonic()<end:
  if fn():return
  time.sleep(.005)
 raise AssertionError('timeout')
def ready(h,name,color):
 if label(h)!=name:return False
 r=w.RECT();u.GetClientRect(h,c.byref(r));dc=u.GetDC(h)
 try:
  v=g.GetPixel(dc,r.right//2,r.bottom//2);rgb=(v&255,(v>>8)&255,(v>>16)&255)
  return max(abs(a-b) for a,b in zip(rgb,color))<=10
 finally:u.ReleaseDC(h,dc)
results=[]
for ext in ['png','tiff']:
 folder=out/ext;folder.mkdir(exist_ok=True)
 a=folder/'00.jpg';b=folder/('01.'+ext)
 Image.new('RGB',(6000,4000),(210,40,90)).save(a,quality=95)
 im=Image.new('RGB',(6000,4000),(40,190,80))
 im.save(b,**({'compression':'tiff_lzw'} if ext=='tiff' else {}));del im
 trace=out/(ext+'.tsv')
 if trace.exists():trace.unlink()
 process=None;h=None
 def count():
  if not trace.exists():return 0
  rows=[line.split('\t') for line in trace.read_text(encoding='utf8',errors='replace').splitlines()]
  return sum(len(r)>=8 and r[3]=='worker' and Path(r[-1]).name==b.name for r in rows)
 try:
  process=subprocess.Popen([str(viewer.resolve()),'/fullscreen',str(a.resolve())],cwd=out,env=dict(os.environ,FYTO_AUDIT_COLD=str(trace.resolve())))
  wait(lambda:any(n=='fyto' for _,n in wins(process.pid)))
  h=next(h for h,n in wins(process.pid) if n=='fyto');wait(lambda:ready(h,a.name,(210,40,90)))
  time.sleep(1.2);first=count();time.sleep(.8);second=count()
  print(json.dumps({'format':ext,'label':args.label,'workers_after_1_2s':first,'workers_after_2s':second}),flush=True)
  if args.expect_loop:assert second>=2,(ext,'baseline did not reproduce',first,second)
  else:assert first==1 and second==1,(ext,'idle prefetch loop',first,second)
  assert u.PostMessageW(h,0x100,0x27,0)
  wait(lambda:ready(h,b.name,(40,190,80)))
  results.append({'format':ext,'workers':second,'explicit_open_correct':True})
 finally:
  if h:u.PostMessageW(h,0x10,0,0)
  if process:
   try:process.wait(timeout=8)
   except subprocess.TimeoutExpired:process.kill();process.wait()
(out/'results.json').write_text(json.dumps(results,indent=2))
