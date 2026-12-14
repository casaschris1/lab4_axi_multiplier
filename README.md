# lab4_axi_multiplier
# FPGA-Based AXI Multiplier, BRAM, and FIFO

## Project Overview

Designed and implemented a 16-bit multiplier, Block RAM (BRAM) storage system, and custom FIFO peripheral using Verilog on the Zybo Z7-10 FPGA development board.

The system uses AXI4-Lite communication between the programmable logic and the Zynq ARM processor. Embedded C applications were developed to perform multiplication operations, store results in BRAM, and control FIFO operations.

## Hardware and Software

- Digilent Zybo Z7-10
- Xilinx Vivado 2023.1
- Xilinx Vitis 2023.1
- Verilog HDL
- Embedded C
- AXI4-Lite
- Block RAM (BRAM)
- UART communication

## System Features

### 16-Bit Multiplier

- Two 16-bit unsigned inputs
- 32-bit multiplication output
- Memory-mapped AXI registers
- Software-controlled multiplication operations

### BRAM Storage

- AXI BRAM Controller integration
- Storage of 32 multiplication results
- Word-addressable memory
- Serial terminal display of stored results

### Custom FIFO

- 16-bit data width
- 32-entry storage capacity
- Software-controlled reset
- FIFO write and read operations
- Data count monitoring
- Empty, full, almost-empty, and almost-full flags

## AXI Address Map

| Peripheral | Base Address |
|------------|--------------|
| AXI BRAM Controller | 0x40000000 |
| AXI Multiplier | 0x43C00000 |
| AXI FIFO | 0x43C10000 |

## FIFO Register Map

| Offset | Register | Description |
|--------|----------|-------------|
| 0x00 | FPGA_REV_REG | FPGA revision |
| 0x04 | FIFO_RST_REG | FIFO reset |
| 0x08 | WR_DATA_REG | Write data |
| 0x0C | RD_REQ_REG | Read request |
| 0x10 | RD_DATA_REG | Read data |
| 0x14 | STATUS_REG | FIFO status flags |
| 0x18 | DATA_COUNT_REG | Number of stored entries |
| 0x1C | CONFIG_REG | FIFO configuration |
| 0x20 | THRESHOLD_REG | FIFO thresholds |

## Simulation and Hardware Results

### Multiplier and BRAM

The embedded C application performed 32 multiplication operations and stored the results in BRAM. The stored values were retrieved and displayed through the serial terminal.

| Operation | Product |
|-----------|---------|
| 1 x 1 | 1 |
| 2 x 2 | 4 |
| 3 x 3 | 9 |
| ... | ... |
| 32 x 32 | 1024 |

### FIFO Hardware Verification

The custom FIFO was tested on the physical FPGA board by writing three values and reading them back in first-in, first-out order.

| Test | Result |
|------|--------|
| FIFO reset | Passed |
| Write data | 10, 20, 30 |
| Data count after writing | 3 |
| First read | 10 |
| Second read | 20 |
| Third read | 30 |
| Final data count | 0 |
| FIFO empty verification | Passed |

The hardware test confirmed successful AXI communication, FIFO data storage, sequential data retrieval, and data count monitoring.

## Repository Structure

    FPGA-AXI-Multiplier-BRAM-FIFO/
    ├── rtl/
    │   ├── multiplier/
    │   └── fifo/
    ├── testbench/
    ├── software/
    │   ├── multiplier_bram.c
    │   └── fifo_test.c
    ├── images/
    └── README.md

## Skills Demonstrated

- FPGA and digital logic design
- Verilog HDL programming
- Custom AXI-Lite peripheral development
- BRAM and FIFO memory systems
- Embedded C programming
- Memory-mapped register access
- Hardware and software integration
- Simulation and physical hardware verification

## Academic Project

ECE 520/L - System-on-Chip Design

Lab 4: Custom AXI-Lite IP

## Project Demonstration

### 16-Bit Multiplier Simulation

![Multiplier Waveform](images/multiplier_waveform.png)

### Zynq SoC Block Design

![Block Design](images/block_design.png)

### AXI Memory Address Map

![Address Map](images/address_map.png)

### Multiplier Hardware Verification

![Multiplier Results](images/multiplier_results.png)

### BRAM Storage Verification

![BRAM Results](images/bram_results.png)

### FIFO Hardware Verification

![FIFO Results](images/fifo_results.png)
