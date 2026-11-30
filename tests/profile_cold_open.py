"""Compare the exact released binaries on one disposable CI desktop."""
import os,sys,json,time,subprocess,hashlib,random,math,atexit,ctypes as c,ctypes.wintypes as w
from pathlib import Path
from PIL import Image,ImageDraw
from process_resources import process_resources
from window_test_helpers import u,g,wins,label,BI
g.BitBlt.argtypes=[w.HDC,c.c_int,c.c_int,c.c_int,c.c_int,w.HDC,c.c_int,c.c_int,w.DWORD]
g.BitBlt.restype=w.BOOL
if os.getenv('GITHUB_ACTIONS')!='true':raise SystemExit('Isolated CI only; never run on user desktop')
root=Path(__file__).resolve().parents[1];out=root/'build/cold-open';out.mkdir(parents=True,exist_ok=True)
fixtures=out/'photos';fixtures.mkdir(exist_ok=True)
colors=[];manifest=[]
for i in range(3):
    color=(40+(i*61)%180,70+(i*97)%150,40+(i*43)%190)
    if max(color)-min(color)<50:color=(240,color[1],40)
    colors.append(color)
    rng=random.Random(52000+i)
    im=Image.frombytes('RGB',(1500,1000),rng.randbytes(1500*1000*3)).resize((6000,4000),Image.Resampling.BICUBIC)
    draw=ImageDraw.Draw(im)
    for x,y in [(.25,.25),(.75,.25),(.5,.5),(.25,.75),(.75,.75)]:
        px,py=int(im.width*x),int(im.height*y);draw.rectangle((px-150,py-150,px+150,py+150),fill=color)
    path=fixtures/(f'{i:03}.jpg');im.save(path,quality=95,progressive=i%3==0)
    manifest.append({'file':path.name,'bytes':path.stat().st_size,'sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'progressive':i%3==0})
    del im,draw
    print('Fixture',i,manifest[-1]['bytes'],flush=True)
probe=root/'build/jpeg-tests/probe_jpeg_stages.exe'
if probe.exists():
    result=subprocess.run([str(probe),*[str(fixtures/f'{i:03}.jpg') for i in range(3)]],capture_output=True,text=True,check=True)
    print(result.stdout,flush=True)
    (out/'jpeg-stages.txt').write_text(result.stdout)
def wait(fn,seconds=20):
    end=time.perf_counter()+seconds
    while time.perf_counter()<end:
        if fn():return time.perf_counter()
        time.sleep(.001)
    raise AssertionError('timeout: '+str([(name,label(handle)) for handle,name in wins(p.pid)]))
def pixel_ready(h,index):
    if f'{index:03}.jpg' not in label(h):return False
    r=w.RECT();u.GetClientRect(h,c.byref(r))
    origin=w.POINT(0,0);assert u.ClientToScreen(h,c.byref(origin))
    dc=u.GetDC(None);mem=g.CreateCompatibleDC(dc)
    bitmap=g.CreateCompatibleBitmap(dc,1,r.bottom);old=g.SelectObject(mem,bitmap)
    try:
        assert g.BitBlt(mem,0,0,1,r.bottom,dc,origin.x+r.right//2,origin.y,0x00CC0020)
        g.SelectObject(mem,old)
        bi=BI();bi.size=c.sizeof(BI);bi.width=1;bi.height=-r.bottom;bi.planes=1;bi.bits=32
        pixels=(c.c_ubyte*(r.bottom*4))()
        assert g.GetDIBits(mem,bitmap,0,r.bottom,pixels,c.byref(bi),0)
        expected=colors[index];matches=0
        for i in range(8,57):
            offset=int(r.bottom*i/64)*4
            actual=(pixels[offset+2],pixels[offset+1],pixels[offset])
            if max(abs(a-b) for a,b in zip(actual,expected))<=14:
                matches+=1
                if matches>=3:return True
        return False
    finally:
        g.SelectObject(mem,old);g.DeleteObject(bitmap);g.DeleteDC(mem);u.ReleaseDC(None,dc)
def percentile(xs,p):return sorted(xs)[max(0,math.ceil(len(xs)*p)-1)]

runs=[]
for mode in ['fullscreen','window','maximized']:
    for iteration in range(3):
        for version in ['52','72','candidate']:
            folder=root/'build'/('released-'+version)
            exe=next(folder.rglob('fyto.exe'))
            (exe.parent/'fyto.ini').write_text('[fyto]\nappdata=0\nmultiple_instances=1\ndefaults_version=5\nshow_caption=0\nshow_menu=0\nshow_status=0\nshow_controls=0\nshow_thickframe=0\npreload_next=0\n',encoding='ascii')
            (exe.parent/'associations.ini').write_text('[fyto]\nSetupVersion=1\n',encoding='ascii')
            for index in [0,1]:
                trace=out/(f'{mode}-{iteration}-{version}-{index}.tsv')
                env=dict(os.environ,FYTO_AUDIT_COLD=str(trace.resolve())) if version=='candidate' else os.environ
                h=None;p=None;start=time.perf_counter()
                try:
                    p=subprocess.Popen([str(exe.resolve()),'/'+mode,str((fixtures/f'{index:03}.jpg').resolve())],cwd=exe.parent,env=env)
                    wait(lambda:any(f'{index:03}.jpg' in label(handle) for handle,_ in wins(p.pid)))
                    h=next(handle for handle,_ in wins(p.pid) if f'{index:03}.jpg' in label(handle))
                    ready=wait(lambda:pixel_ready(h,index))
                    row={'iteration':iteration,'version':version,'file':index,'mode':mode,'first_visible_ms':(ready-start)*1000}
                    runs.append(row);print(json.dumps(row),flush=True)
                    time.sleep(.1)
                finally:
                    if h:u.PostMessageW(h,0x10,0,0)
                    if p:
                        try:p.wait(timeout=8)
                        except subprocess.TimeoutExpired:p.kill();p.wait()
                if trace.exists():
                    data=trace.read_text();print(data,flush=True)
                    events=[line for line in data.splitlines() if '\tdecode-begin\t' in line and line.endswith(f'{index:03}.jpg')]
                    assert len(events)==1,('redundant decode',mode,index,len(events))
(out/'results.json').write_text(json.dumps(runs,indent=2))

for index in [0,1]:
    def timings(version):
        return [r['first_visible_ms'] for r in runs if r['version']==version and r['file']==index and r['mode']=='fullscreen']
    a=timings('candidate');b=timings('52');old=timings('72')
    assert len(a)==3 and len(b)==3 and len(old)==3
    mean=lambda v:sum(v)/len(v)
    assert mean(a)<=mean(b)*1.15+20,('slower than 52',index,a,b)
    assert mean(a)<=mean(old)*.75,('startup improvement below 25 percent',index,a,old)
print('First-open speed and single-decode gates passed',flush=True)
