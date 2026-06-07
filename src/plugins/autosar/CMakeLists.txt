qt_add_library(autotv_plugin_autosar STATIC
    autosar_plugin.cpp
    autosar_plugin.h
)
target_link_libraries(autotv_plugin_autosar PRIVATE Qt6::Core)
target_include_directories(autotv_plugin_autosar PRIVATE ${CMAKE_SOURCE_DIR}/src)
