#include <stdio.h>
#include "lib/logic_type.h"
#include "header/generic.h"
#include "header/series.h"
#include "lib/sim.h"
#include "source/top.c"

#define RST_DURATION 			2

const char* list_file_path = "C:\\TestPrograms\\CLion\\output\\list.txt";

int main() {

	FILE* flist_ptr = NULL;

	if (!(flist_ptr = fopen(list_file_path, "w"))) {
		perror("Error! can't open file \n");
		return 1;
	}

    //================================================================================================
    //                          Test-Bench declaration and initialization part
    //================================================================================================    
    logic1    rst_i,clk_i,ena_i;
    TOP_TYPE	x_i;
		logic8		detecode_i,coef1_i,coef2_i,len_i; // max(len_i)=255
		logic1    detect_o;
		TOP_TYPE	xderv_min_o, x1_o, x2_o;
		uint32_t clk_cycle;
    
		
    char* tb_signame[TB_SIG_NUM] = 
    {
      "clk_cycle",
      "rst_i",
      "ena_i", 
      "x_i",
      "detecode_i", 
      "coef1_i",
      "coef2_i",
      "len_i",
			"xderv_min_o",
      "detect_o",
			"x1_o",
			"x2_o"
    };
    
    int64_t tb_sig[TB_SIG_NUM][6] = 
    {
      {0, BIT, DEC_FORMAT},					// clk_cycle
      {0, BIT, BIN_FORMAT},					// rst_i
			{0, BIT, BIN_FORMAT},					// ena_i
      {0, TOP_WIDTH, HEX_FORMAT},		// x_i
      {0, 8, HEX_FORMAT},						// detecode_i
      {0, 8, HEX_FORMAT},						// coef1_i
      {0, 8, HEX_FORMAT},						// coef2_i
      {0, 8, DEC_FORMAT},						// len_i
			{0, TOP_WIDTH, HEX_FORMAT},		// xderv_min_o
			{0, BIT, BIN_FORMAT},					// detect_o
			{0, TOP_WIDTH, HEX_FORMAT},		// x1_o
			{0, TOP_WIDTH, HEX_FORMAT}		// x2_o
    };
    //===============================================================================================
    //                              Test-Bench body part
    //===============================================================================================
    sim_init(tb_sig, tb_signame, TB_SIG_NUM);         // Initialization of the signal value printing format width
    sim_circuit_io_names(tb_sig, tb_signame, TB_SIG_NUM, flist_ptr);

		// Simulation-loop
		for(rst_i.sig = 1, ena_i.sig = 1, clk_i.sig = 1, clk_cycle = 0;
				clk_cycle<SERIES_LEN;
				clk_cycle++
		){

      if(clk_cycle > RST_DURATION) rst_i.sig=0;
			x_i.sig = series[clk_cycle];

			switch (clk_cycle) {
				case 0:
					detecode_i.sig = 0;
					len_i.sig = 2;
					coef1_i.sig = 24;
					coef2_i.sig = 32;
					break;
				case 10:
					detecode_i.sig = 1;
					len_i.sig = 1;
					coef1_i.sig = 1;
					coef2_i.sig = 2;
					break;
				case 15:
					detecode_i.sig = 3;
					len_i.sig = 1;
					coef1_i.sig = 110;
					coef2_i.sig = 1;
					break;
				case 25:
					detecode_i.sig = 0;
					len_i.sig = 1;
					coef1_i.sig = 5;
					coef2_i.sig = 0xE0;		// 0xE0 = -32
					break;
				case 50:
					detecode_i.sig = 2;
					len_i.sig = 1;
					coef1_i.sig = 2;
					coef2_i.sig = 1;
					break;
				case 55:
					detecode_i.sig = 0;
					len_i.sig = 2;
					coef1_i.sig = 24;
					coef2_i.sig = 4;
					break;
				default: 
					break;	
			}

      top(
        &rst_i, 
        &clk_i,
        &ena_i, 
        &x_i,
        &detecode_i, 
        &coef1_i,
        &coef2_i,
        &len_i,
				&xderv_min_o,
        &detect_o,
				&x1_o,
				&x2_o
      );

			TOP_SYNC(&x_i);

      {
      int k=0;
      tb_sig[k++][0] = clk_cycle;
      tb_sig[k++][0] = rst_i.sig;
      tb_sig[k++][0] = ena_i.sig;
      tb_sig[k++][0] = x_i.sig;
      tb_sig[k++][0] = detecode_i.sig;
      tb_sig[k++][0] = coef1_i.sig;
      tb_sig[k++][0] = coef2_i.sig;
      tb_sig[k++][0] = len_i.sig;
			tb_sig[k++][0] = xderv_min_o.sig;
      tb_sig[k++][0] = detect_o.sig;
			tb_sig[k++][0] = x1_o.sig;
			tb_sig[k++][0] = x2_o.sig;
      }

      sim_circuit_io_list(tb_sig, TB_SIG_NUM, flist_ptr);

    }
	//===============================================================================================
	//                              End of the Test-Bench body part
	//===============================================================================================
	fclose(flist_ptr);

# if CONSOLE_PRINT_EN == 1
	getchar(); // hold the console screen on
#endif
    return 0;

}

