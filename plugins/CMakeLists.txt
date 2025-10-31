# Список всех исходников плагинов
set(PLUGIN_SOURCES
    funcsin.cpp
    funccos.cpp
    functan.cpp
    funcsqrt.cpp
    funcln.cpp
    funcpow.cpp
    funcdeg.cpp
)

# Для каждого исходника создаём отдельную библиотеку
foreach(src ${PLUGIN_SOURCES})
    get_filename_component(plugin_name ${src} NAME_WE)
    add_library(${plugin_name} SHARED ${src})
    set_target_properties(${plugin_name} PROPERTIES
        PREFIX ""  # убираем lib на Linux/macOS
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
    )
endforeach()
