#include <stm32c031xx.h>
#define SYST_CSR_ENABLE      (1U<<0)
#define SYST_CSR_CLKSOURCE   (1U<<2)
#define SYST_CSR_COUNTFLAG   (1U<<16)
#define SYST_CLK             48000000
#define BASE_VALUE           (SYST_CLK/1000) -1
void delayMs(uint32_t delay) {
	if(delay==0) return;
	uint32_t reload =BASE_VALUE;
	if (reload > 0xFFFFFFUL) reload =0xFFFFFFUL;
	SysTick-> CTRL = 0U;
	SysTick-> LOAD = reload;
	SysTick-> VAL = 0U;
	SysTick-> CTRL = SYST_CSR_CLKSOURCE | SYST_CSR_ENABLE;
	while(delay--){
		while ((SysTick->CTRL & SYST_CSR_COUNTFLAG) == 0U);
}
	SysTick-> CTRL = 0U;
	SysTick-> VAL = 0U;
}

