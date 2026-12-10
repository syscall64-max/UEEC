from generate import make
import itertools, pathlib, subprocess, sys
path=pathlib.Path("build/exit.ueec")
count=0
for bits,wire,endian,fmt,layout,status in itertools.product((16,32,64),("little","big"),("little","big"),range(3),("monolithic","scattered","hybrid"),(0,1,42)):
    path.write_bytes(make(bits,endian,wire,fmt,status))
    r=subprocess.run([*sys.argv[1:],"build/vcpu",layout,str(path)],capture_output=True)
    assert (r.returncode,r.stderr)==(status,f"vCPU: exit {status}\n".encode()),(bits,wire,endian,fmt,layout,status,r)
    count+=1
b=make()
for bad in (b[:-1],b"bad"+b[3:],b[:59]+bytes([255])+b[60:],b[:-1]+b'\x00'):
    path.write_bytes(bad)
    r=subprocess.run([*sys.argv[1:],"build/vcpu","monolithic",str(path)],capture_output=True)
    assert r.returncode==125 and b"vCPU: exit" not in r.stderr,r
print(f"PASS {count} positive executions + 4 malformed cases")
