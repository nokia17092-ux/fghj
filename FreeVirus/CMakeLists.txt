cmake_minimum_required(VERSION 3.10)
project(FreeVirus)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Статическая линковка
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")

set(RESOURCE_FILE ${CMAKE_CURRENT_SOURCE_DIR}/resource.rc)
set(RESOURCE_OBJ ${CMAKE_CURRENT_BINARY_DIR}/resource.o)

add_custom_command(
    OUTPUT ${RESOURCE_OBJ}
    COMMAND windres ${RESOURCE_FILE} -o ${RESOURCE_OBJ}
    DEPENDS ${RESOURCE_FILE}
)

set(SOURCES
    main.cpp
    persistence.cpp
    input_blocker.cpp
    matrix_engine.cpp
    popup_spammer.cpp
    audio_engine.cpp
    fake_screens.cpp
    lock_screen.cpp
    encryption_sim.cpp
    ${RESOURCE_OBJ}
)

add_executable(FreeVirus ${SOURCES})

target_link_libraries(FreeVirus gdi32 winmm advapi32 wininet)

target_compile_options(FreeVirus PRIVATE -mwindows)
