cmake_minimum_required(VERSION 4.0)
project(AuthenticationManager VERSION 0.9.0)

message("CMAKE_PREFIX_PATH = ${CMAKE_PREFIX_PATH}")
include(../cmake/common.cmake)
cmake_policy(SET CMP0091 NEW)

set(CMAKE_CXX_STANDARD 23)
SET(CMAKE_EXPORT_COMPILE_COMMANDS 1)
message("cmake_generator_platform=${CMAKE_GENERATOR_PLATFORM}")
message("cmake_cl_64=${CMAKE_CL_64}")
find_package(gRPC CONFIG REQUIRED)
find_package(Boost 1.88 COMPONENTS process system filesystem serialization thread date_time regex json REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)


#user proto
get_filename_component(user_proto "../protos/user.proto" ABSOLUTE)
get_filename_component(user_proto_path "${user_proto}" PATH)

set(user_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/user.pb.cc")
set(user_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/user.pb.h")
set(user_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/user.grpc.pb.cc")
set(user_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/user.grpc.pb.h")
add_custom_command(
      OUTPUT "${user_proto_srcs}" "${user_proto_hdrs}" "${user_grpc_srcs}" "${user_grpc_hdrs}"
      COMMAND ${_PROTOBUF_PROTOC}
      ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
        --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
        -I "${user_proto_path}"
        --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
        "${user_proto}"
      DEPENDS "${user_proto}"
      COMMENT "Building user protos..."
)

#authentication proto
get_filename_component(authentication_proto "../protos/authentication.proto" ABSOLUTE)
get_filename_component(authentication_proto_path "${authentication_proto}" PATH)

set(authentication_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/authentication.pb.cc")
set(authentication_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/authentication.pb.h")
set(authentication_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/authentication.grpc.pb.cc")
set(authentication_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/authentication.grpc.pb.h")
add_custom_command(
      OUTPUT "${authentication_proto_srcs}" "${authentication_proto_hdrs}" "${authentication_grpc_srcs}" "${authentication_grpc_hdrs}"
      COMMAND ${_PROTOBUF_PROTOC}
      ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
        --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
        -I "${authentication_proto_path}"
        --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
        "${authentication_proto}"
      DEPENDS "${authentication_proto}"
      COMMENT "Building authentication protos..."
)

#setting_manager proto
get_filename_component(setting_proto "../protos/setting.proto" ABSOLUTE)
get_filename_component(setting_proto_path "${setting_proto}" PATH)

set(setting_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/setting.pb.cc")
set(setting_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/setting.pb.h")
set(setting_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/setting.grpc.pb.cc")
set(setting_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/setting.grpc.pb.h")
add_custom_command(
      OUTPUT "${setting_proto_srcs}" "${setting_proto_hdrs}" "${setting_grpc_srcs}" "${setting_grpc_hdrs}"
      COMMAND ${_PROTOBUF_PROTOC}
      ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
        --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
        -I "${setting_proto_path}"
        --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
        "${setting_proto}"
      DEPENDS "${setting_proto}"
      COMMENT "Building setting_manager protos..."
)



include_directories("${CMAKE_CURRENT_BINARY_DIR}")


if (MSVC)
    set(WIN32FL WIN32)
    set(PCRE2_LIBRARIES "${VCPKG_ROOT}/installed/${VCPKG_TARGET_TRIPLET}/lib/pcre2-16.lib")
    SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} /MP /bigobj /D_UNICODE /DWIN32 /DNOMINMAX")
    add_compile_options(-DNO_PNG)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    #set_property(GLOBAL PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
	SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -fno-common -pedantic -pedantic-errors -Wall -Wextra -Werror \
  -Wno-deprecated-enum-enum-conversion -Wno-missing-field-initializers -Wmissing-include-dirs -Woverloaded-virtual -Wredundant-decls \
	-Wshadow -Wswitch-default -Wundef -Wno-switch-default -Wno-unused-parameter -Wno-shadow -Wno-unused-but-set-parameter")
endif()

#user protos
set_source_files_properties(${user_grpc_srcs} ${user_grpc_hdrs} ${user_proto_srcs} ${user_proto_hdrs} PROPERTIES GENERATED TRUE)
add_library(user_grpc_proto ${user_grpc_srcs} ${user_grpc_hdrs} ${user_proto_srcs} ${user_proto_hdrs} ${user_proto})
target_link_libraries(user_grpc_proto ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF})

#authentication protos
set_source_files_properties(${authentication_grpc_srcs} ${authentication_grpc_hdrs} ${authentication_proto_srcs} ${authentication_proto_hdrs} PROPERTIES GENERATED TRUE)
add_library(authentication_grpc_proto ${authentication_grpc_srcs} ${authentication_grpc_hdrs} ${authentication_proto_srcs} ${authentication_proto_hdrs} ${authentication_proto})
target_link_libraries(authentication_grpc_proto user_grpc_proto ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF})

#setting protos
set_source_files_properties(${setting_grpc_srcs} ${setting_grpc_hdrs} ${setting_proto_srcs} ${setting_proto_hdrs} PROPERTIES GENERATED TRUE)
add_library(setting_grpc_proto ${setting_grpc_srcs} ${setting_grpc_hdrs} ${setting_proto_srcs} ${setting_proto_hdrs} ${setting_proto})
target_link_libraries(setting_grpc_proto user_grpc_proto ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF})

message("plugin = ${_GRPC_CPP_PLUGIN_EXECUTABLE}")
message("reflection= ${_REFLECTION}, grpc_grpcpp = ${_GRPC_GRPCPP}, protobuf_libprotobuf = ${_PROTOBUF_LIBPROTOBUF}")
include_directories("${CMAKE_CURRENT_BINARY_DIR}")


message("cmake lib path = ${CMAKE_LIBRARY_PATH}")

if (MSVC)
    set(WIN32FL WIN32)
    set(PCRE2_LIBRARIES "${VCPKG_ROOT}/installed/${VCPKG_TARGET_TRIPLET}/lib/pcre2-16.lib")
    SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} /MP /bigobj /D_UNICODE /DWIN32 /DNOMINMAX")
    add_compile_options(-DNO_PNG)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    #set_property(GLOBAL PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
	SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -fno-common -pedantic -pedantic-errors -Wall -Wextra -Werror \
  -Wno-deprecated-enum-enum-conversion -Wno-missing-field-initializers -Wmissing-include-dirs -Woverloaded-virtual -Wredundant-decls \
	-Wshadow -Wswitch-default -Wundef -Wno-switch-default -Wno-unused-parameter -Wno-shadow -Wno-unused-but-set-parameter")
endif()

function(SetIncludeDirMin LibName)
    target_include_directories(${LibName} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

file(GLOB all_SRC
    "../sqlite3/sqlite3.c" "../sqlite3/*.h" 
    "../wpSQL/wpSQLDatabase.cpp" "../wpSQL/wpSQLDatabase.h" 
    "../wpSQL/rDb.cpp" "../wpSQL/rDb.h" 
    "../wpSQL/rDb-SQLite3.cpp"
    "../wpSQL/dbbackup.cpp"
    "../wpSQL/checkSchema.cpp"
    "../net/net.cpp" "../net/net.h"
    "../net/md5.cpp" "../net/md5.h"
    "../net/sha01.cpp" "../net/sha01.h"
    "../net/sha256.cpp" "../net/sha256.h"
    "../net/guid.cpp" "../net/guid.h"
    "../zip/ZIP.cpp" "../zip/ZIP.h"
    ${setting_grpc_srcs}
    ${setting_proto_srcs}
    ${user_grpc_srcs}
    ${user_proto_srcs}
    ${authentication_grpc_srcs}
    ${authentication_proto_srcs}
    "main.cpp"
    "settingdb.cpp" "settingdb.h"
    "gRPC_Client.cpp" "gRPC_Client.h"
)

add_executable(setting_manager ${WIN32FL} ${all_SRC})

if(MSVC) 
    target_link_libraries(setting_manager 
        fmt::fmt-header-only ${Boost_LIBRARIES}
        ${PCRE2_LIBRARIES}
        user_grpc_proto authentication_grpc_proto
        setting_grpc_proto ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF}
	      mailio nlohmann_json::nlohmann_json
    )

    set_target_properties(setting_manager PROPERTIES LINK_FLAGS /SUBSYSTEM:CONSOLE)

else()
    target_link_libraries(setting_manager
        user_grpc_proto authentication_grpc_proto
        setting_grpc_proto ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF}
        fmt::fmt-header-only ${Boost_LIBRARIES}
	      mailio nlohmann_json::nlohmann_json
        -luuid
        -ldl
        -lssl
        -lcrypto
    )

endif()

target_include_directories(setting_manager PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(setting_manager PUBLIC -DPARTIO_USE_ZLIB -DNO_REPORT -DNO_XLS -DSQLITE_ENABLE_FTS5 -DSQLITE_ENABLE_FTS4)
