#ifndef __IEMD_DACQ_H__
#define __IEMD_DACQ_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int IEMD_DACQ_Init(void);
void IEMD_DACQ_Start(void);
void IEMD_DACQ_Stop(void);

#ifdef __cplusplus
}
#endif

#endif // __IEMD_DACQ_H__