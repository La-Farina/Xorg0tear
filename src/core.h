/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef X0T_CORE_H
#define X0T_CORE_H
#include <stdint.h>
#include <stdbool.h>
typedef struct { uint64_t submitted, completed; bool pending, dirty; } x0t_state;
void x0t_damage(x0t_state *s);
bool x0t_ready(const x0t_state *s);
void x0t_submitted(x0t_state *s);
void x0t_completed(x0t_state *s);
void x0t_failed(x0t_state *s);
#endif
