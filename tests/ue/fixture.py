"""Write the flat, two-car synthetic UE fixture into a fresh directory."""
import struct
import sys
from pathlib import Path

d = Path(sys.argv[1])
d.mkdir(parents=True, exist_ok=False)
(d / 'cars.txt').write_text('car TestA\ndriver DriverA\ncar TestB\ndriver DriverB\n', encoding='utf8')
n=1200;m=81
with open(d/'track.bin','xb') as f:
 f.write(struct.pack('<4s2i2f',b'ATK1',n,m,-10,.25))
 for i in range(n): f.write(struct.pack('<9fi4B',i,0,0,1,0,16,8,8,16,0,0,0,0,0))
 f.write(bytes(n*m*4)+bytes([200])*n*m)
