#!/bin/bash

# Flash script for STM32 boards using OpenOCD

set -e

# Configuration
OPENOCD_CFG="interface/stlink-v2-1.cfg"
TARGET_CFG="target/stm32f4x.cfg"

# Colors
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

# Check arguments
if [ $# -eq 0 ]; then
    echo "Usage: $0 [board1|board2|both]"
    exit 1
fi

# Check for OpenOCD
command -v openocd >/dev/null 2>&1 || {
    echo -e "${RED}Error: openocd not found${NC}"
    echo "Please install OpenOCD"
    exit 1
}

flash_board() {
    local board_name=$1
    local binary_file=$2
    
    echo -e "\n${GREEN}Flashing $board_name...${NC}"
    echo "Binary: $binary_file"
    
    if [ ! -f "$binary_file" ]; then
        echo -e "${RED}Error: Binary file not found: $binary_file${NC}"
        return 1
    fi
    
    # Run OpenOCD
    if openocd -f $OPENOCD_CFG \
               -f $TARGET_CFG \
               -c "program $binary_file verify reset exit"; then
        echo -e "${GREEN}✓ $board_name flashed successfully${NC}"
        return 0
    else
        echo -e "${RED}✗ Failed to flash $board_name${NC}"
        return 1
    fi
}

case $1 in
    board1)
        flash_board "Board 1 (C)" "board1.bin"
        ;;
    board2)
        flash_board "Board 2 (C++)" "board2.bin"
        ;;
    both)
        flash_board "Board 1 (C)" "board1.bin"
        flash_board "Board 2 (C++)" "board2.bin"
        ;;
    *)
        echo "Invalid option: $1"
        echo "Usage: $0 [board1|board2|both]"
        exit 1
        ;;
esac
