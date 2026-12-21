file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

foreach(source ${TEST_SOURCES})
    get_filename_component(name ${source} NAME_WE)
    add_executable(
        ${name}
        ${source}
        ${Distortion_SOURCE_DIR}/src/rle.cpp
        ${Distortion_SOURCE_DIR}/src/image.cpp
    )
    target_include_directories(
        ${name} PRIVATE
        ${Distortion_SOURCE_DIR}/inc
        ${Distortion_SOURCE_DIR}/lodepng
    )
    # Bounds-check std::vector::operator[] in libstdc++
    target_compile_definitions(
        ${name} PRIVATE _GLIBCXX_ASSERTIONS)
    target_link_libraries(${name} PRIVATE lodepng)
    add_test(NAME ${name} COMMAND ${name})
endforeach()
