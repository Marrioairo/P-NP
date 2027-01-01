#include <stdint.h>
static uint64_t S;static unsigned R(unsigned n){S^=S<<13;S^=S>>7;S^=S<<17;return (S>>13)%n;}
