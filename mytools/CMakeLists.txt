# mytools/CMakeLists.txt (修正版本)
cmake_minimum_required(VERSION 3.10)
project(mytools)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# 获取项目根目录
get_filename_component(PROJECT_ROOT "${CMAKE_SOURCE_DIR}/.." ABSOLUTE)

# 设置 OpenVolumeMesh 头文件路径
set(OVM_INCLUDE "${PROJECT_ROOT}/OVMbuild/src")
set(OVM_LIB_DIR "${PROJECT_ROOT}/OVMbuild/Build/bin")
set(OVM_LIB_DIR2 "${PROJECT_ROOT}/OVMbuild/Build/lib")
set(OVM_INCLUDE2 "${PROJECT_ROOT}/external/OpenVolumeMesh/src")
set(OVM_INCLUDE3 "${PROJECT_ROOT}/external/timekeeper/src")
set(OVM_INCLUDE4 "${PROJECT_ROOT}/external")

# 设置 HexHex 配置目录
set(HEXHEX_CONFIG "${PROJECT_ROOT}/src")

# 检查路径
if(NOT EXISTS ${OVM_INCLUDE})
    message(FATAL_ERROR "OpenVolumeMesh 头文件未找到: ${OVM_INCLUDE}")
endif()
if(NOT EXISTS ${OVM_INCLUDE2})
    message(FATAL_ERROR "OpenVolumeMesh 头文件2未找到: ${OVM_INCLUDE2}")
endif()
if(NOT EXISTS ${OVM_INCLUDE3})
    message(FATAL_ERROR "OpenVolumeMesh 头文件3未找到: ${OVM_INCLUDE3}")
endif()
if(NOT EXISTS ${OVM_INCLUDE4})
    message(FATAL_ERROR "OpenVolumeMesh 头文件4未找到: ${OVM_INCLUDE4}")
endif()

if(NOT EXISTS ${HEXHEX_CONFIG})
    message(FATAL_ERROR "HexHex 配置目录未找到: ${HEXHEX_CONFIG}")
endif()

message(STATUS "使用 OpenVolumeMesh 头文件: ${OVM_INCLUDE}")
message(STATUS "使用 HexHex 配置目录: ${HEXHEX_CONFIG}")

# 包含目录
include_directories(
    ${OVM_INCLUDE}
    ${OVM_INCLUDE2}
    ${OVM_INCLUDE3}
    ${OVM_INCLUDE4}
    ${HEXHEX_CONFIG}
)
link_directories(
    ${OVM_LIB_DIR}
    ${OVM_LIB_DIR2}
)

# # 添加必要的编译定义
# add_definitions(-DOPENVOLUMEMESH_STATIC_DEFINE)

# 创建可执行文件
add_executable(tetgen2ovm src/tetgen2ovm.cpp)

# 链接 OpenVolumeMesh 动态库导入库 (MinGW)
target_link_libraries(tetgen2ovm PRIVATE OpenVolumeMesh)

# 设置输出目录
set_target_properties(tetgen2ovm PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

message(STATUS "构建配置完成 - 使用头文件模式")