

include_directories(/home/lss/soft/build/release-install-cpp11/include)
link_directories(/home/lss/soft/build/release-install-cpp11/lib)

# 不要设置 EXECUTABLE_OUTPUT_PATH，继承父目录的 CMAKE_RUNTIME_OUTPUT_DIRECTORY

set(SRC_LIST muduo_server.cpp)
add_executable(server ${SRC_LIST})
target_link_libraries(server muduo_net muduo_base pthread)
