/* SPDX-License-Identifier: GPL-3.0-only */
#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <glob.h>
struct cap { uint64_t id,value; };
struct res { uint64_t fb,crtc,connector,encoder; uint32_t nf,nc,nn,ne,minw,maxw,minh,maxh; };
struct mode { uint32_t clock; uint16_t hd,hs,he,ht,hskew,vd,vs,ve,vt,vscan; uint32_t refresh,flags,type; char name[32]; };
struct crtc { uint64_t connectors; uint32_t count,id,fb,x,y,gamma,valid; struct mode mode; };
struct seq { uint32_t id,active; uint64_t sequence; int64_t ns; };
#define IO(n,t) _IOWR('d',n,t)
static double hz(struct mode m){ if(!m.ht||!m.vt)return 0; double h=(double)m.clock*1000/m.ht/m.vt; if(m.flags&16)h*=2; if(m.flags&32)h/=2; if(m.vscan>1)h/=m.vscan; return h; }
static int enable(int fd,uint64_t id){struct cap c={id,1};return ioctl(fd,_IOW('d',0x0d,struct cap),&c)==0;}
static int inspect(const char *path){int fd=open(path,O_RDWR|O_CLOEXEC);printf("\n%s\n",path);if(fd<0){perror(path);return 1;} int planes=enable(fd,2),atomic=enable(fd,3);printf("Universal planes: %s\nAtomic client capability: %s\n",planes?"yes":"no",atomic?"yes":"no");struct res r={0};if(ioctl(fd,IO(0xa0,struct res),&r)<0){perror("resources");close(fd);return 1;}uint32_t count=r.nc; if(count>256){close(fd);return 1;}uint32_t ids[256]={0};r.crtc=(uintptr_t)ids;r.nf=r.nn=r.ne=0;if(ioctl(fd,IO(0xa0,struct res),&r)<0||r.nc>count){puts("Resource enumeration changed or failed");close(fd);return 1;}for(uint32_t i=0;i<r.nc;i++){struct crtc c={.id=ids[i]};if(ioctl(fd,IO(0xa1,struct crtc),&c)<0){perror("GETCRTC");continue;}if(!c.valid)continue;struct seq s={.id=c.id};int timing=ioctl(fd,IO(0x3b,struct seq),&s)==0;printf("CRTC %u: %ux%u %.3f Hz\n",c.id,c.mode.hd,c.mode.vd,hz(c.mode));printf("Sequence query: %s\nCandidate: %s\n",timing?"available":"unavailable",atomic?"atomic completion (untested)":timing?"vblank (untested)":"legacy flip or software (untested)");}close(fd);return 0;}
int main(int argc,char **argv){if(argc==2&&!strcmp(argv[1],"--self-test")){struct mode m={.clock=277042,.ht=2640,.vt=1749};double h=hz(m);if(h<59.9||h>60.1)return 1;m.clock=165000;m.ht=1000;m.vt=1000;if(hz(m)!=165)return 1;puts("Refresh tests passed");return 0;}if(argc>2)return 2;int rc=0;if(argc==2)rc=inspect(argv[1]);else{glob_t g={0};if(glob("/dev/dri/card[0-9]*",0,NULL,&g)){puts("No DRM cards found");rc=1;}else for(size_t i=0;i<g.gl_pathc;i++)rc|=inspect(g.gl_pathv[i]);globfree(&g);}puts("No scanout changes made. Synchronization and tear-free output unverified.");return rc;}
