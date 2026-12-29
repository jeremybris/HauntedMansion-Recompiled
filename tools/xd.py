"""Disassembles a function: xd.py <hex address> [instructions]; strings and names from config/game.toml are shown."""
import re,struct,sys,capstone
d=open('assets/default.xbe','rb').read();n,so=struct.unpack_from('<II',d,0x11C);S=[]
for i in range(n):
    fl,va,vs,ro,rs,na=struct.unpack_from('<6I',d,so-0x10000+i*0x38);S.append((va,vs,ro,rs))
def rd(v,k):
    for va,vs,ro,rs in S:
        if va<=v<va+rs:return d[ro+v-va:ro+v-va+k]
    return b''
N={int(m[2],16):m[1] for m in re.finditer(r'^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)',open('config/game.toml').read(),re.M)}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32);a=int(sys.argv[1],16);k=int(sys.argv[2]) if len(sys.argv)>2 else 60
for i in md.disasm(rd(a,k*8),a):
    note=''
    for x in re.findall(r'0x([0-9a-f]{5,8})',i.op_str):
        v=int(x,16)
        if v in N:note+=' '+N[v]
        s=rd(v,60).split(b'\0')[0]
        if len(s)>3 and all(32<=c<127 for c in s):note+=' "%s"'%s.decode()
    print('%06X  %-7s %s %s'%(i.address,i.mnemonic,i.op_str,note and ';'+note));k-=1
    if not k:break
