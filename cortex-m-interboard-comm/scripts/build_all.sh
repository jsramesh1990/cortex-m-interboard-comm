#!/bin/bash

# Build script for both C and C++ projects

set -e  # Exit on error

echo "========================================="
echo "Building Cortex-M Inter-Board Communication"
echo "========================================="

# Check for required tools
command -v arm-none-eabi-gcc >/dev/null 2>&1 || {
    echo "Error: arm-none-eabi-gcc not found"
    echo "Please install ARM GCC toolchain"
    exit 1
}

command -v cmake >/dev/null 2>&1 || {
    echo "Error: cmake not found"
    exit 1
}

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Function to build a project
build_project() {
    local project_name=$1
    local project_dir=$2
    local build_type=${3:-Release}
    
    echo -e "\n${GREEN}Building $project_name ($build_type)${NC}"
    echo "========================================="
    
    cd "$project_dir" || exit 1
    
    # Create build directory
    rm -rf build
    mkdir -p build
    cd build
    
    # Configure and build
    if cmake .. -DCMAKE_BUILD_TYPE=$build_type \
                -DCMAKE_TOOLCHAIN_FILE=../arm-gcc-toolchain.cmake; then
        if make -j$(nproc); then
            echo -e "${GREEN}✓ $project_name built successfully${NC}"
            return 0
        else
            echo -e "${RED}✗ Make failed for $project_name${NC}"
            return 1
        fi
    else
        echo -e "${RED}✗ CMake configure failed for $project_name${NC}"
        return 1
    fi
}

# Build both projects
echo -e "\n${GREEN}Starting build process...${NC}"

# Build Board 1 (C)
if build_project "Board 1 (C)" "../board1_c" "Debug"; then
    # Copy binaries to root
    cp board1_c.bin ../../board1.bin
    cp board1_c.hex ../../board1.hex
else
    echo -e "${RED}Failed to build Board 1${NC}"
    exit 1
fi

# Build Board 2 (C++)
if build_project "Board 2 (C++)" "../board2_cpp" "Debug"; then
    # Copy binaries to root
    cp board2_cpp.bin ../../board2.bin
    cp board2_cpp.hex ../../board2.hex
else
    echo -e "${RED}Failed to build Board 2${NC}"
    exit 1
fi

echo -e "\n${GREEN}=========================================${NC}"
echo -e "${GREEN}Build completed successfully!${NC}"
echo -e "${GREEN}=========================================${NC}"
echo -e "\nGenerated files:"
echo "  - board1.bin / board1.hex (C implementation)"
echo "  - board2.bin / board2.hex (C++ implementation)"
echo -e "\nTo flash the boards, run:"
echo "  ./scripts/flash_boards.sh board1"
echo "  ./scripts/flash_boards.sh board2"
