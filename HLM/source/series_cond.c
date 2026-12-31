#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

#include "nonzero_min.c"

void series_cond(
	//Input
	const logic1*			rst_i,
	TOP_TYPE*				x1_i,
	TOP_TYPE*				x2_i,
	const logic8*			detecode_i,
	const logic8*			coef1_i,
	const logic8*			coef2_i,

	//Output
	TOP_TYPE*				x_tag_min_o,
	logic1*					valid_o
)
{
	uint32_t lhsc_v, rhsc_v, diff_v; // lhsc=left-hand side condition, rhsc=right-hand side condition
	logic1 valid_w;

	switch (detecode_i->sig) {
		case 0:
			lhsc_v = x1_i->prev;
			rhsc_v = x2_i->prev + (int8_t) coef1_i->sig;
			break;

		case 1:
			lhsc_v = x1_i->prev;
			rhsc_v = ABS_8BIT(coef2_i->sig) * x2_i->prev;
			break;

		case 2:
			lhsc_v = x1_i->prev;
			rhsc_v = ABS_8BIT(coef2_i->sig) * x2_i->prev + (int8_t) coef1_i->sig;
			break;

		default:
			/* when the detectcode is invalid, write |rhsc_v - lhsc_v| > TOLERANCE to unset the valid line */
			lhsc_v = 0;
			rhsc_v = TOLERANCE + 1;
			break;
	}

	/* if the result is negative - truncate to 0 (as answered in the FAQ file in the moodle) */
	if (rhsc_v & (1U << (TOP_WIDTH - 1))) {
		rhsc_v = 0;
	}

	diff_v = (lhsc_v > rhsc_v) ? lhsc_v - rhsc_v : rhsc_v - lhsc_v;
	valid_w.sig = (diff_v <= TOLERANCE);

	/* set the output line */
	valid_o->sig = valid_w.sig;
	valid_o->sig = valid_w.sig;

	nonzero_min(x1_i, x2_i, rst_i, x_tag_min_o);
}
