qt_add_library(autotv_plugin_someip STATIC
    someip_plugin.cpp
    someip_plugin.h
)

target_link_libraries(autotv_plugin_someip PRIVATE Qt6::Core)
target_include_directories(autotv_plugin_someip PRIVATE ${CMAKE_SOURCE_DIR}/src)
