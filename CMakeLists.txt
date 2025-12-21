cmake_minimum_required(VERSION 3.10)
project(FNAtF)

set(CMAKE_CXX_STANDARD 11)

if(MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++")
endif()

# if(WIN32 AND NOT MINGW)
#     set_target_properties(${PROJECT_NAME} PROPERTIES
#         WIN32_EXECUTABLE TRUE
#     )
# endif()

set(CMAKE_CONFIGURATION_TYPES "Release" CACHE STRING "" FORCE)
set(CMAKE_BUILD_TYPE "Release" CACHE STRING "" FORCE)
set(SFML_DIR "${CMAKE_SOURCE_DIR}/lib/cmake/SFML")
find_package(SFML REQUIRED COMPONENTS graphics window system audio)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/System.cpp
    src/GameLogic.cpp
    src/Animatronics.cpp
    src/Game.cpp
)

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
        # sfml-audio-d-2.dll
        # sfml-graphics-d-2.dll
        # sfml-system-d-2.dll
        # sfml-window-d-2.dll
    )
    foreach(dll ${SFML_DLLS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/bin/${dll}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    endforeach()

    set(ICON_PATH "${CMAKE_SOURCE_DIR}/assets/icon.ico")
    set(RC_PATH "${CMAKE_SOURCE_DIR}/assets/icon.rc")
    
    if(EXISTS ${ICON_PATH})
        if(NOT EXISTS ${RC_PATH})
            file(WRITE ${RC_PATH} "IDI_ICON1 ICON \"icon.ico\"\n")
        endif()
        target_sources(${PROJECT_NAME} PRIVATE ${RC_PATH})
    endif()
endif()