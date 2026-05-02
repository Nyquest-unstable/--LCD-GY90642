set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(ToolchainDir /home/zc/stm32mp135/original/CoreMP135_buildroot/output/host/bin)
set(CMAKE_C_COMPILER ${ToolchainDir}/arm-buildroot-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER ${ToolchainDir}/arm-buildroot-linux-gnueabihf-g++)

set(CMAKE_FIND_ROOT_PATH /home/zc/stm32mp135/original/CoreMP135_buildroot/output/host/arm-buildroot-linux-gnueabihf/sysroot)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mcpu=cortex-a7 -mfloat-abi=hard -mfpu=vfpv4-d16 -marm -march=armv7ve+fp")
set(CMAKE_C_FLAGS_DEBUG "-g -O0")
set(CMAKE_C_FLAGS_RELEASE "-O2")