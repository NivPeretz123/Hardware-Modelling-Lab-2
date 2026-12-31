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
	const TOP_TYPE*    		x_i,
	const logic8*			detecode_i,
	const logic8*			coef1_i,
	const logic8*			coef2_i,
	const logic8*			len_i,		// maximum series length is 255
	
	//Output
	TOP_TYPE*    			x_tag_min_o,
	logic1*             	detect_o,
	TOP_TYPE*    			x1_o,
	TOP_TYPE*    			x2_o
)
{
	static TOP_TYPE x1_w, x2_w;
	static logic1 valid_w;

	samp_arr(rst_i, clk_i, ena_i, x_i, &x1_w, &x2_w);

	series_cond(rst_i, &x1_w, &x2_w, detecode_i, coef1_i, coef2_i, x_tag_min_o, &valid_w);

	series_cnt(rst_i, clk_i, ena_i, &valid_w, len_i, detect_o);

	x1_o->sig = x1_w.sig;
	x2_o->sig = x2_w.sig;

	TOP_SYNC(&x1_w);
	TOP_SYNC(&x2_w);
}
