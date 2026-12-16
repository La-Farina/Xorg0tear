/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glob.h>
#include <math.h>
static void readfile(const char *p){FILE *f=fopen(p,"r");char b[256];if(!f)return;while(fgets(b,sizeof b,f))printf("  %s",b);fclose(f);}
static void detect(void){glob_t g={0};printf("DRM connectors (kernel-reported):\n");if(glob("/sys/class/drm/card*-*/status",0,NULL,&g)==0){for(size_t i=0;i<g.gl_pathc;i++){printf("%s\n",g.gl_pathv[i]);readfile(g.gl_pathv[i]);}}else puts("  No connector status found");globfree(&g);puts("Active Xorg backend: unverified\nHardware synchronization: unverified\nTear-free: not guaranteed");}
int main(int argc,char **argv){if(argc==2 && !strcmp(argv[1],"--version")){puts("Xorg0tear 0.0.3");return 0;}if(argc==2 && (!strcmp(argv[1],"detect")||!strcmp(argv[1],"doctor")||!strcmp(argv[1],"status"))){detect();return 0;}if(argc==3&&!strcmp(argv[1],"refresh")){char *e;double hz=strtod(argv[2],&e);if(e==argv[2]||*e||!isfinite(hz)||hz<=0||hz>10000){fputs("Invalid refresh rate\n",stderr);return 2;}printf("%.3f Hz: %.6f ms per refresh (nominal only)\n",hz,1000/hz);return 0;}puts("Usage: x0tctl detect|doctor|status|--version|refresh HZ");return argc==1?0:2;}
