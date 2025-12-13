set(PLUGIN_SOURCES
    funcsin.cpp
    funccos.cpp
    functan.cpp
    funcln.cpp
    funcpow.cpp
    funcsqrt.cpp
    funcdeg.cpp
    funcadd.cpp
    funcsub.cpp
    funcmul.cpp
    funcdiv.cpp
)

foreach(src ${PLUGIN_SOURCES})
    get_filename_component(plugin_name ${src} NAME_WE)
    add_library(${plugin_name} SHARED ${src})
    
    target_compile_definitions(${plugin_name} PRIVATE _USE_MATH_DEFINES)

    set_target_properties(${plugin_name} PROPERTIES
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endforeach()
