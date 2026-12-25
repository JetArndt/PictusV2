cmake_minimum_required (VERSION 2.8)

find_package(PNG REQUIRED)
find_package(TIFF REQUIRED)
find_package(ZLIB REQUIRED)
find_package(WebP REQUIRED)
find_package(JPEG REQUIRED)

FILE(GLOB ALL_HEADER_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/*.h)
FILE(GLOB ALL_CPP_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

include_directories(${DEPS_DIRECTORY} ${PNG_INCLUDE_DIRS} ${TIFF_INCLUDE_DIRS} ${ZLIB_INCLUDE_DIRS} ${WEBP_INCLUDE_DIRS} ${JPEG_INCLUDE_DIRS})

find_program(CARGO_EXECUTABLE cargo REQUIRED)
set(PICTUS_RUST_CRATE_DIR ${CMAKE_SOURCE_DIR}/rust/pictus_core)
set(PICTUS_RUST_TARGET_DIR ${CMAKE_BINARY_DIR}/rust)
set(PICTUS_RUST_LIBRARY ${PICTUS_RUST_TARGET_DIR}/release/libpictus_core.a)
add_custom_command(
	OUTPUT ${PICTUS_RUST_LIBRARY}
	COMMAND ${CARGO_EXECUTABLE} build --release --manifest-path ${PICTUS_RUST_CRATE_DIR}/Cargo.toml --target-dir ${PICTUS_RUST_TARGET_DIR}
	DEPENDS
		${PICTUS_RUST_CRATE_DIR}/Cargo.toml
		${PICTUS_RUST_CRATE_DIR}/src/lib.rs
	WORKING_DIRECTORY ${PICTUS_RUST_CRATE_DIR}
	COMMENT "Building Rust pictus_core library"
	VERBATIM)
add_custom_target(pictus_core_rust DEPENDS ${PICTUS_RUST_LIBRARY})

add_library(illa STATIC ${ALL_CPP_SRCS} ${ALL_HEADER_SRCS} filter_rust.h)
add_dependencies(illa pictus_core_rust)
target_link_libraries(illa orz tiff jpeg png webp webpdemux Metadata ${Boost_LIBRARIES} ${PNG_LIBRARIES} ${TIFF_LIBRARIES} ${ZLIB_LIBRARIES} ${WEBP_LIBRARIES} ${JPEG_LIBRARIES} ${PICTUS_RUST_LIBRARY} Threads::Threads)
