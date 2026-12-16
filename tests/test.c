#include "core.h"
#include <assert.h>
int main(void){x0t_state s={0};assert(!x0t_ready(&s));x0t_damage(&s);assert(x0t_ready(&s));x0t_submitted(&s);assert(!x0t_ready(&s));x0t_damage(&s);assert(!x0t_ready(&s));x0t_completed(&s);assert(x0t_ready(&s));x0t_submitted(&s);x0t_failed(&s);assert(x0t_ready(&s));x0t_submitted(&s);x0t_completed(&s);assert(s.completed==2 && s.submitted==3);assert(!x0t_ready(&s));return 0;}
