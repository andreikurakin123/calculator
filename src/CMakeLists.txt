file(GLOB_RECURSE SRC_FILES
    calculator/*.cpp
    ui/*.cpp
    terminal/*.cpp
    main.cpp
)

add_executable(calc ${SRC_FILES})

target_include_directories(calc PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(UNIX)
    target_link_libraries(calc dl)
endif()
