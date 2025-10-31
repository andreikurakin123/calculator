file(GLOB_RECURSE SRC_FILES
    calculator/*.cpp
    ui/*.cpp
    main.cpp
)

add_executable(calc ${SRC_FILES})

if(UNIX)
    target_link_libraries(calc dl)
endif()
