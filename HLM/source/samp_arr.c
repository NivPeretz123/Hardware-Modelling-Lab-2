#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void samp_arr(
	//Input
	const logic1*    	rst_i,
	const logic1*    	clk_i,
	const logic1*    	ena_i,
    const TOP_TYPE*		x_i,
	
	//Output
  TOP_TYPE*     		x1_o,
	TOP_TYPE*     		x2_o
)
{
	static TOP_TYPE x1_q, x2_q;
	

	if (clk_i->sig) {
		if (rst_i->sig) {
			TOP_RST(&x1_q);
			TOP_RST(&x2_q);
		}
		else if (ena_i->sig) {
			x1_q.sig = x_i->prev;
			x2_q.sig = x1_q.prev;
		}
	}
	*x1_o = x1_q;
	*x2_o = x2_q;
  

	TOP_SYNC(&x1_q);
	TOP_SYNC(&x2_q);
}
