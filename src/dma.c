#include "dma.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>

typedef struct {
    uint32_t srcEndP;
    uint32_t dstEndP;
    uint32_t chCtl;
    uint32_t unused;
} dmaEntry_t;

static dmaEntry_t dmaTable[64]__attribute__((aligned(1024)));

static uint32_t src[16];
static uint32_t dst[16];
static uint32_t ctl[16];

void DMA_Init(void) {
    SYSCTL_RCGCDMA_R |= (1 << 0);
    UDMA_CFG_R |= (1 << 0);
    UDMA_CTLBASE_R = (uint32_t)dmaTable;
    UDMA_PRIOSET_R |= (1 << 30);
    UDMA_ALTCLR_R |= (1 << 30);
    UDMA_USEBURSTCLR_R |= (1 << 30);
    UDMA_REQMASKCLR_R |= (1 << 30);
    dmaTable[30].srcEndP = (uint32_t)&src[15];
    dmaTable[30].dstEndP = (uint32_t)&dst[15];
    dmaTable[30].chCtl = UDMA_CHCTL_DSTINC_32
                        | UDMA_CHCTL_DSTSIZE_32
                        | UDMA_CHCTL_SRCINC_32
                        | UDMA_CHCTL_SRCSIZE_32
                        | UDMA_CHCTL_ARBSIZE_1
                        | UDMA_CHCTL_XFERMODE_AUTO
}
