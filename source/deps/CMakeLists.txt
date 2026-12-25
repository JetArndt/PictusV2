set(DEPS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
set(DEPS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PARENT_SCOPE)

find_program(CARGO_EXECUTABLE cargo REQUIRED)
set(PICTUS_RUST_CRATE_DIR ${CMAKE_SOURCE_DIR}/rust/pictus_core)
set(PICTUS_RUST_TARGET_DIR ${CMAKE_BINARY_DIR}/rust)
set(PICTUS_RUST_LIBRARY ${PICTUS_RUST_TARGET_DIR}/release/libpictus_core.a)
file(GLOB PICTUS_RUST_SOURCES ${PICTUS_RUST_CRATE_DIR}/src/*.rs)
add_custom_command(
	OUTPUT ${PICTUS_RUST_LIBRARY}
	COMMAND ${CARGO_EXECUTABLE} build --release --manifest-path ${PICTUS_RUST_CRATE_DIR}/Cargo.toml --target-dir ${PICTUS_RUST_TARGET_DIR}
	DEPENDS
		${PICTUS_RUST_CRATE_DIR}/Cargo.toml
		${PICTUS_RUST_SOURCES}
	WORKING_DIRECTORY ${PICTUS_RUST_CRATE_DIR}
	COMMENT "Building Rust pictus_core library"
	VERBATIM)
add_custom_target(pictus_core_rust DEPENDS ${PICTUS_RUST_LIBRARY})

add_subdirectory (orz)
add_subdirectory (Metadata)
add_subdirectory (illa)
add_subdirectory (UnitTest++)
