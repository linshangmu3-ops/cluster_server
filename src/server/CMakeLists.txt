
#定义了一个SRC_LIST变量,包含了该目录下所有的源文件
aux_source_directory(. SRC_LIST)
# friendmodel.cpp 位于 model 子目录，使用相对路径以便 CMake 能找到它
list(APPEND SRC_LIST model/friendmodel.cpp)
aux_source_directory(./db DB_LIST)
aux_source_directory(./model MODEL_LIST)
aux_source_directory(./redis REDIS_LIST)

#指定生成可执行文件
add_executable(ChatServer ${SRC_LIST} ${DB_LIST} ${MODEL_LIST} ${REDIS_LIST})


set_target_properties(ChatServer PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
  ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

#指定可执行文件链接时需要依赖的库文件
find_package(nlohmann_json CONFIG QUIET)
if(NOT nlohmann_json_FOUND)
	find_package(nlohmann_json REQUIRED)
endif()

target_link_libraries(ChatServer PRIVATE muduo_net muduo_base mysqlclient pthread hiredis nlohmann_json::nlohmann_json)