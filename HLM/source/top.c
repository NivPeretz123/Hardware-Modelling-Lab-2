#include "samp_arr.c"
#include "series_cnt.c"
#include "series_cond.c"
/*******************************************************************************
                                Top module
*******************************************************************************/
void top(
	//Input
  const logic1*    		rst_i,
	const logic1*    		clk_i,
	const logic1*    		ena_i,
  const TOP_TYPE*    	x_i,
  const logic8*				detecode_i,
	const logic8*				coef1_i,
	const logic8*				coef2_i,
	const logic8*				len_i,		// maximum series length is 255
	
	//Output
  logic1*         	detect_o,
	TOP_TYPE*    			x1_o,
	TOP_TYPE*    			x2_o
)
{
	static TOP_TYPE	x1_w, x2_w;
	static logic1 valid_w;
	
	samp_arr(
		// to do
	);
	
	series_cond(
		// to do
	);
	
	series_cnt(
		// to do
	);
	
	// to do

}






