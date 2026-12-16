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
#include <poll.h>
#include <time.h>
/* Linux DRM UAPI: native unsigned long fields in legacy wait-vblank. */
struct cap { uint64_t capability, value; };
struct seq { uint32_t crtc_id, active; uint64_t sequence; int64_t sequence_ns; };
struct req { uint32_t type, sequence; unsigned long signal; };
struct reply { uint32_t type, sequence; long tval_sec, tval_usec; };
union vblank { struct req request; struct reply reply; };
#define GET_CAP _IOWR('d', 0x0c, struct cap)
#define GET_SEQ _IOWR('d', 0x3b, struct seq)
#define WAIT_VBLANK _IOWR('d', 0x3a, union vblank)
#define EVENT 0x04000000u
#define RELATIVE 1u
struct resources { uint64_t fb, crtc, connector, encoder; uint32_t nfb,ncrtc,nconnector,nencoder,minw,maxw,minh,maxh; };
#define GET_RES _IOWR('d', 0xa0, struct resources)
static void caps(int fd){const struct {uint64_t id; const char *name;} list[]={{1,"DUMB_BUFFER"},{2,"VBLANK_HIGH_CRTC"},{5,"PRIME"},{6,"TIMESTAMP_MONOTONIC"},{7,"ASYNC_PAGE_FLIP"},{8,"CURSOR_WIDTH"},{9,"CURSOR_HEIGHT"},{0x10,"ADDFB2_MODIFIERS"},{0x11,"PAGE_FLIP_TARGET"},{0x12,"CRTC_IN_VBLANK_EVENT"},{0x13,"SYNCOBJ"}}; for(size_t i=0;i<sizeof list/sizeof *list;i++){struct cap c={list[i].id,0};if(ioctl(fd,GET_CAP,&c)==0)printf("%s: %llu\n",list[i].name,(unsigned long long)c.value);else printf("%s: %s\n",list[i].name,strerror(errno));}}
static void probe(int fd,unsigned index,uint32_t id){struct seq s={.crtc_id=id};printf("CRTC index %u id %u\n",index,id);if(ioctl(fd,GET_SEQ,&s)==0)printf("  sequence=%llu active=%u timestamp_ns=%lld\n",(unsigned long long)s.sequence,s.active,(long long)s.sequence_ns);else printf("  GET_SEQUENCE: %s\n",strerror(errno));if(index>31)return;uint32_t select=index<<1;union vblank v={0};v.request.type=select;if(ioctl(fd,WAIT_VBLANK,&v)==0)printf("  VBlank query: sequence=%u time=%ld.%06ld\n",v.reply.sequence,v.reply.tval_sec,v.reply.tval_usec);else printf("  VBlank query: %s\n",strerror(errno));for(unsigned i=0;i<5;i++){memset(&v,0,sizeof v);v.request.type=select|RELATIVE|EVENT;v.request.sequence=1;v.request.signal=0x58305400u+i;if(ioctl(fd,WAIT_VBLANK,&v)<0){printf("  VBlank event request: %s\n",strerror(errno));break;}struct pollfd p={fd,POLLIN,0};int r=poll(&p,1,500);if(r<=0||!(p.revents&POLLIN)){puts("  VBlank event: timeout or poll error");break;}unsigned char b[4096];ssize_t n=read(fd,b,sizeof b);if(n<32){puts("  VBlank event: short read or error");break;}uint32_t type,len,sec,usec,sequence;uint64_t cookie;memcpy(&type,b,4);memcpy(&len,b+4,4);memcpy(&cookie,b+8,8);memcpy(&sec,b+16,4);memcpy(&usec,b+20,4);memcpy(&sequence,b+24,4);if(type!=1||len<32||len>(uint32_t)n||cookie!=0x58305400u+i){puts("  Unexpected event");break;}printf("  event %u: sequence=%u timestamp=%u.%06u\n",i+1,sequence,sec,usec);}}
int main(int argc,char **argv){if(argc!=2){fprintf(stderr,"Usage: x0t-probe /dev/dri/cardN\n");return 2;}int fd=open(argv[1],O_RDWR|O_CLOEXEC|O_NONBLOCK);if(fd<0){perror(argv[1]);return 1;}caps(fd);struct resources r={0};if(ioctl(fd,GET_RES,&r)<0){perror("GET_RESOURCES");close(fd);return 1;}uint32_t ids[64]={0};if(r.ncrtc>64){puts("Too many CRTCs");close(fd);return 1;}uint32_t count=r.ncrtc;r.crtc=(uintptr_t)ids;r.nfb=r.nconnector=r.nencoder=0;if(ioctl(fd,GET_RES,&r)<0||r.ncrtc>count){puts("CRTC enumeration failed or changed");close(fd);return 1;}for(unsigned i=0;i<r.ncrtc;i++)probe(fd,i,ids[i]);puts("Physical tear-free output and page flips: unverified. No modeset or flip attempted.");close(fd);return 0;}
