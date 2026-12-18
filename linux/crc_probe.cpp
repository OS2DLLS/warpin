#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
static unsigned long table[256];
int main(){
  const unsigned long POLY=0xEBD88320UL;
  for(unsigned long i=0;i<256;++i){unsigned long r=i;for(int j=0;j<8;++j) r=(r&1)?(r>>1)^POLY:(r>>1); table[i]=r;}
  FILE* f=fopen("/home/andreas/Projekte/os2/vacuum-os2/build-os2/wpi-stage/libcn0.dll","rb");
  uint32_t crc=0xFFFFFFFF; int c; size_t n=0;
  while((c=fgetc(f))!=EOF){ crc = (uint32_t)(table[(crc ^ (char)c)&0xFF] ^ (crc>>8)); ++n; }
  fclose(f); crc ^= 0xFFFFFFFFUL;
  printf("bytes=%zu crc=%08x table1=%08lx\n", n, crc, table[1]);
  return 0;
}