qt_add_library(autotv_plugin_canfd STATIC
    canfd_plugin.cpp
    canfd_plugin.h
)
target_link_libraries(autotv_plugin_canfd PRIVATE Qt6::Core)
target_include_directories(autotv_plugin_canfd PRIVATE ${CMAKE_SOURCE_DIR}/src)
