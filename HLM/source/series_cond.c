#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void series_cond(
	//Input
  TOP_TYPE*					x1_i,
  TOP_TYPE*					x2_i,
	const logic8*			detecode_i,
	const logic8*			coef1_i,
	const logic8*			coef2_i,
	
	//Output
  logic1*						valid_o
)
{
	uint32_t lhsc_v, rhsc_v, diff_v;	// lhsc=left-hand side condition, rhsc=right-hand side condition
	logic1 valid_w; 

  switch(detecode_i->sig){
	
		// to do
		
	}
	
	diff_v = (lhsc_v > rhsc_v) ? lhsc_v - rhsc_v : rhsc_v - lhsc_v;
	valid_w.sig = (diff_v <= TOLERANCE);
	
	// to do

}

