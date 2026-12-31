#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

void nonzero_min(
	//Input
	const TOP_TYPE*    x1_i,
	const TOP_TYPE*    x2_i,
	const logic1*      rst_i,

	//Output
	TOP_TYPE*          x_tag_min_o
)
{
	static TOP_TYPE prev_min_q;
	TOP_TYPE diff_w, min_w;
	logic1 ena_w;

	/* latch enable is the inverted reset */
	ena_w.sig = !rst_i->sig;

	/* |x2 - x1| */
	diff_w.sig = (x1_i->sig >= x2_i->sig) ? x1_i->sig - x2_i->sig : x2_i->sig - x1_i->sig;

	/* preset: reset loads 0xFFFF */
	if (!ena_w.sig) {
		prev_min_q.sig = TOP_MASK;
	}

	/* minimum of the two, a zero difference is ignored */
	min_w.sig = (diff_w.sig != 0 && diff_w.sig < prev_min_q.sig) ? diff_w.sig : prev_min_q.sig;

	/* latch is open: store the new minimum */
	if (ena_w.sig) {
		prev_min_q.sig = min_w.sig;
	}

	x_tag_min_o->sig = min_w.sig;
}