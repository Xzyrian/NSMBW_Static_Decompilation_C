/* tools/coverage/cov.h - force-included into the recompiled chunks by build_cov.sh (a survey tool,
 * not part of the port): every recompiled function's entry counts, by address (16-byte units). */
#include "ppc_context.h"
#undef PPC_ENTER
extern uint32_t ppc_cov[0x400000];
#define PPC_ENTER(a) (ppc_cov[((a) >> 4) & 0x3FFFFFu]++)
