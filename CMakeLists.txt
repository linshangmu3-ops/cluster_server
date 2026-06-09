cmake_minimum_required(VERSION 3.0)
project(main)

set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)

# 设置所有可执行文件的输出路径（必须在 add_subdirectory 之前）
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Runtime output directory" FORCE)

# 也将库和归档输出到同一目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Library output directory" FORCE)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Archive output directory" FORCE)

# 使用多配置生成器（如 Visual Studio），为每个配置设置输出目
foreach(CONF Debug Release RelWithDebInfo MinSizeRel)
	string(TOUPPER ${CONF} CONF_UPPER)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONF_UPPER} "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Runtime output directory for ${CONF}" FORCE)
	set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONF_UPPER} "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Library output directory for ${CONF}" FORCE)
	set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONF_UPPER} "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Archive output directory for ${CONF}" FORCE)
endforeach()



#头文件搜索目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/include/server)
include_directories(${CMAKE_SOURCE_DIR}/include/server/db)
include_directories(${CMAKE_SOURCE_DIR}/include/server/model)
include_directories(${CMAKE_SOURCE_DIR}/include/server/redis)


# 引入子目录
add_subdirectory(src)
