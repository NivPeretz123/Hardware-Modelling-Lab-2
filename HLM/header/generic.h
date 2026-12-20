#ifndef GENERIC_H
#define GENERIC_H
#define CONSOLE_PRINT_EN 0	// if console printing is needed (in addition to list file) write 1 else write 0

/*******************************************************************************
                  Generic constants of the Testbench
*******************************************************************************/
#define TB_SIG_NUM        11            // the total testbench signals number
#define TB_SERIES_TYPE    uint16_t     // the type of the system's input series
/*******************************************************************************
                   Generic constants of the Top-level module 
*******************************************************************************/
#define TOP_TYPE       			logic16
#define TOP_WIDTH       		16
#define TOP_MASK       			0xFFFF
#define ABS_8BIT(x)         ((x & 0x80) ? (~x + 1) & 0xFF : x & 0xFF)
#define TOP_RST       			logic16_rst
#define TOP_SYNC       			logic16_sync

#define TOLERANCE						8
#define BIT 								1

#endif // GENERIC_H
