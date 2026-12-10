from generate import make
import itertools, pathlib, subprocess, sys
path=pathlib.Path("build/exit.ueec")
count=0
for bits,wire,endian,fmt,layout,status in itertools.product((16,32,64),("little","big"),("little","big"),range(3),("monolithic","scattered","hybrid"),(0,1,42)):
    path.write_bytes(make(bits,endian,wire,fmt,status))
    r=subprocess.run([*sys.argv[1:],"build/vcpu",layout,str(path)],capture_output=True)
    assert not r.stdout and (r.returncode,r.stderr)==(status,f"vCPU: exit {status}\n".encode()),(bits,wire,endian,fmt,layout,status,r)
    count+=1
b=make()
for bad in (b[:-1],b"bad"+b[3:],b[:59]+bytes([255])+b[60:],b[:-1]+b'\x00'):
    path.write_bytes(bad)
    r=subprocess.run([*sys.argv[1:],"build/vcpu","monolithic",str(path)],capture_output=True)
    assert r.returncode==125 and b"vCPU: exit" not in r.stderr,r
print(f"PASS {count} positive executions + 4 malformed cases")
write_count=0
for bits,wire,endian,fmt,layout in itertools.product((16,32,64),("little","big"),("little","big"),range(3),("monolithic","scattered","hybrid")):
    msg=b"Hello, UEEC!\n"
    for payload,addr,length,expected in [(msg,0x3000,len(msg),msg),(msg,0x3007,4,b"UEEC"),(b"",0x3000,0,b"")]:
        path.write_bytes(make(bits,endian,wire,fmt,42,payload,addr,length))
        r=subprocess.run([*sys.argv[1:],"build/vcpu",layout,str(path)],capture_output=True)
        assert (r.returncode,r.stdout,r.stderr)==(42,expected,b"vCPU: exit 42\n"),(bits,wire,endian,fmt,layout,r)
        write_count+=1
for kw in (dict(address=0x2fff),dict(address=0x4000),dict(length=999),dict(fd=2),dict(cleanup=0)):
    path.write_bytes(make(message=b"Hello",**kw))
    r=subprocess.run([*sys.argv[1:],"build/vcpu","monolithic",str(path)],capture_output=True)
    assert r.returncode==125 and not r.stdout and b"vCPU: exit" not in r.stderr,r
print(f"PASS {write_count} WRITE executions + 5 malformed WRITE cases")
