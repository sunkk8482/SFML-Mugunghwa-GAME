cmake_minimum_required(VERSION 3.16)
project(mugunghwa LANGUAGES CXX)

find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

add_executable(mugunghwa src/main.cpp src/Game.cpp)
target_include_directories(mugunghwa PRIVATE include)
target_compile_features(mugunghwa PRIVATE cxx_std_17)
target_link_libraries(mugunghwa PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)

add_custom_command(TARGET mugunghwa POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:mugunghwa>/assets"
    COMMENT "Copying game assets next to the executable")

if(WIN32 AND NOT SFML_STATIC_LIBRARIES)
    foreach(component sfml-graphics sfml-window sfml-system sfml-audio)
        add_custom_command(TARGET mugunghwa POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:${component}>" "$<TARGET_FILE_DIR:mugunghwa>")
    endforeach()
    # SFML's Windows audio backend also needs OpenAL at runtime.
    get_filename_component(SFML_PACKAGE_ROOT "${SFML_DIR}/../../.." ABSOLUTE)
    if(EXISTS "${SFML_PACKAGE_ROOT}/bin/openal32.dll")
        add_custom_command(TARGET mugunghwa POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${SFML_PACKAGE_ROOT}/bin/openal32.dll" "$<TARGET_FILE_DIR:mugunghwa>")
    endif()
endif()

if(MSVC)
    target_compile_options(mugunghwa PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mugunghwa PRIVATE -Wall -Wextra -Wpedantic)
endif()
