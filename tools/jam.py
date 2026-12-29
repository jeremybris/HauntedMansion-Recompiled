"""The game's data archive, mansion.jam (High Voltage's JAM2), read out of the disc image.
usage: jam.py list [regex] | jam.py get <regex> <folder>"""
import os,re,struct,sys
ISO='assets/HauntedMansion.iso'
def opened():
    f=open(ISO,'rb');f.seek(0x10014);rs,rz=struct.unpack('<II',f.read(8));f.seek(rs*2048);d=f.read(rz);st=[0]
    while st:
        l,r,s,z,a,n=struct.unpack_from('<HHIIBB',d,st.pop())if False else struct.unpack_from('<HHIIBB',d,(o:=st.pop()))
        if d[o+14:o+14+n].lower()==b'mansion.jam':return f,s*2048
        st+=[x*4 for x in(l,r)if x]
def files():
    f,at=opened();f.seek(at);h=f.read(0x24)
    size,=struct.unpack_from('<I',h,8);nn,ne=struct.unpack_from('<HH',h,0x1c)if False else struct.unpack_from('<HH',h,0x1c)
    f.seek(at);b=f.read(size+0x40000);nn,ne=struct.unpack_from('<HH',b,0x1c)
    p=0x20;N=[b[p+8*i:p+8*i+8].split(b'\0')[0].decode('latin1')for i in range(nn)];p+=8*nn
    E=[b[p+4*i:p+4*i+4].split(b'\0')[0].decode('latin1')for i in range(ne)];p+=4*ne
    return f,at,b,N,E,p
if __name__=='__main__':
    f,at,b,N,E,p=files();print(len(N),E,hex(p),b[p:p+96].hex(' ',2))
