cmake_minimum_required(VERSION 3.10)
project(FNAtF)

set(CMAKE_CXX_STANDARD 11)

set(SFML_DIR "${CMAKE_SOURCE_DIR}/lib/cmake/SFML")
find_package(SFML REQUIRED COMPONENTS graphics window system audio)

add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

if(WIN32)
    set(SFML_DLLS 
        openal32.dll
        sfml-audio-2.dll
        sfml-graphics-2.dll
        sfml-system-2.dll
        sfml-window-2.dll
        sfml-audio-d-2.dll
        sfml-graphics-d-2.dll
        sfml-system-d-2.dll
        sfml-window-d-2.dll
    )
    foreach(dll ${SFML_DLLS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/bin/${dll}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    endforeach()
endif()