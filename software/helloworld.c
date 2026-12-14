/******************************************************************************
*
* Copyright (C) 2009 - 2014 Xilinx, Inc.  All rights reserved.
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in
* all copies or substantial portions of the Software.
*
* Use of the Software is limited solely to applications:
* (a) running on a Xilinx device, or
* (b) that interact with a Xilinx device through a bus or interconnect.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
* XILINX  BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
* WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF
* OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*
* Except as contained in this notice, the name of the Xilinx shall not be used
* in advertising or otherwise to promote the sale, use or other dealings in
* this Software without prior written authorization from Xilinx.
*
******************************************************************************/

/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

#include <stdio.h>
#include "platform.h"
#include "xil_printf.h"
#include "xil_io.h"

#define FIFO_BASE_ADDR 0x43C10000U
#define FIFO_RESET_OFFSET 0x04U
#define FIFO_WRITE_OFFSET 0x08U
#define FIFO_READ_OFFSET 0x0CU
#define FIFO_COUNT_OFFSET 0x18U
#define FIFO_STATUS_OFFSET 0x14U
#define FIFO_DATA_OFFSET 0x10U

static unsigned int fifo_read_reg(unsigned int offset)
{
		return Xil_In32(FIFO_BASE_ADDR + offset);
}
static void fifo_write_reg(unsigned int offset, unsigned int value)
{
		Xil_Out32(FIFO_BASE_ADDR + offset, value);
}

int main()
{
    init_platform();

    printf("\r\n===============\r\n");
    printf("AXI FIFO Test\r\n");
    printf("\r\n===============\r\n");

    // Resetting FIFO
    printf("\r\nResetting FIFO...\r\n");
    fifo_write_reg(FIFO_RESET_OFFSET, 1);
    fifo_write_reg(FIFO_RESET_OFFSET, 0);
    printf("FIFO reset complete.\r\n");

    // Write data FIFO test
    printf("\r\nWriting data FIFO test...\r\n");
    fifo_write_reg(FIFO_WRITE_OFFSET, 10);
    fifo_write_reg(FIFO_WRITE_OFFSET, 20);
    fifo_write_reg(FIFO_WRITE_OFFSET, 30);
    printf("Write commands complete.\r\n");

    //Read FIFO data count
    unsigned int fifo_count;
    fifo_count = fifo_read_reg(FIFO_COUNT_OFFSET);
    printf("\r\nFIFO data Count: %u\r\n", fifo_count);

    // Read FIFO status
    unsigned int fifo_status;
    fifo_status = fifo_read_reg(FIFO_STATUS_OFFSET);
    printf("FIFO status: 0x%08X\r\n", fifo_status);

    // Read three values from FIFO
    printf("\r\nReading data from FIFO...\r\n");
    unsigned int read_data;
    unsigned int status;
    int i;
    unsigned int timeout;
    for (i = 0; i < 3; i++)
    {
    	// request one FIFO read
    	fifo_write_reg(FIFO_READ_OFFSET, 1);
    	// wait until read data becomes valid
    	timeout = 1000000U;
    	do {
    		 status = fifo_read_reg(FIFO_STATUS_OFFSET);
    		 timeout--;
    	} while (((status & 0x10U) == 0U) && (timeout > 0));
    	if (timeout == 0U && (status & 0x10U) == 0U)
    	{
    		printf("ERROR: FIFO read timeout!\r\n");
    		break;
    	}
    	// Read FIFO output
    	read_data = fifo_read_reg(FIFO_DATA_OFFSET);
    	printf("FIFO Read %u: %u\r\n", (unsigned int)(i + 1), read_data);

    }

    // Check FIFO data count after reading
    fifo_count = fifo_read_reg(FIFO_COUNT_OFFSET);
    printf("\r\nFinal FIFO data count: %u\r\n", fifo_count);
    if (fifo_count == 0U)
    {
    	printf("FIFO is empty.\r\n");
    }
    else
    {
    	printf("FIFO still contains %u entries.\r\n", fifo_count);
    }


    cleanup_platform();
    return 0;
}
