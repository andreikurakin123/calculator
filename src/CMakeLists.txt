file(GLOB SRC_FILES
    calculator/Calculator/*.cpp
    calculator/Interpreter/*.cpp
    calculator/Parser/*.cpp
    calculator/PluginManager/*.cpp
    terminal/*.cpp
    main.cpp
)

add_executable(calc ${SRC_FILES})

set_target_properties(calc PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

target_include_directories(calc PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(UNIX)
    target_link_libraries(calc dl)
endif()
