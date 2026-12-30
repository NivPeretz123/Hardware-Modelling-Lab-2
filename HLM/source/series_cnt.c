#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void series_cnt(
	//Input
	const logic1*   rst_i,
	const logic1*   clk_i,
	const logic1*   ena_i,
	const logic1*   valid_i,
	const logic8*		len_i,		// maximum series length is 255
	
	//Output
	logic1*     		detect_o
)
{
	static logic1 detect_q;
	static uint8_t cnt_v;

	/* Async reset */
	if (rst_i->sig) {
		logic1_rst(&detect_q);
		cnt_v = 0;
	} else if (clk_i->sig) {
		/* Sync enable */
		if (ena_i->sig) {
			/* Update the counter - Up if the valid is on (and len have not reached), or to 0 otherwised */
			if (valid_i->sig) {
				/* Do not pass the len_i to avoid overflow in the cnt_v variable */
				if (cnt_v < len_i->sig) {
					cnt_v++;
				}
			} else {
				cnt_v = 0;
			}
			
			/* Set detect line - only if reach the len and len!=0
			   Check count >= len consider the case that the len became shorter on the fly */
			if ((len_i->sig > 0) && (cnt_v >= len_i->sig)) {
				detect_q.sig = 1;
			} else {
				detect_q.sig = 0;
			}
		}
	}

	detect_o->sig = detect_q.sig;
}
