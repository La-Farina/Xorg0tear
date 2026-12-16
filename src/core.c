/* SPDX-License-Identifier: GPL-3.0-only */
#include "core.h"
void x0t_damage(x0t_state *s) { s->dirty=true; }
bool x0t_ready(const x0t_state *s) { return s->dirty && !s->pending; }
void x0t_submitted(x0t_state *s) { if(x0t_ready(s)){s->dirty=false;s->pending=true;s->submitted++;} }
void x0t_completed(x0t_state *s) { if(s->pending){s->pending=false;s->completed++;} }
void x0t_failed(x0t_state *s) { if(s->pending){s->pending=false;s->dirty=true;} }
