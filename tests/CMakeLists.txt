cmake_minimum_required(VERSION 3.21)

find_package(Qt6 REQUIRED COMPONENTS Test Concurrent)

# Common source files needed by tests
set(TEST_COMMON_SOURCES
    ../src/core/tracing/trace_id_generator.cpp
    ../src/core/tracing/trace_context.cpp
    ../src/core/tracing/span.cpp
    ../src/core/tracing/distributed_tracer.cpp
    ../src/core/models/trace_models.cpp
    ../src/core/models/api_health_models.cpp
    ../src/core/models/crash_models.cpp
    ../src/core/logging/structured_logger.cpp
)

# Unit Tests - one executable per test file
set(UNIT_TESTS
    test_trace_id_generator
    test_trace_models
    test_payload_diff
    test_anomaly_detector
    test_root_cause_analyzer
    test_trace_context
    test_json_serializer
    test_someip_plugin
)

foreach(test_name ${UNIT_TESTS})
    add_executable(${test_name}
        unit/${test_name}.cpp
        ${TEST_COMMON_SOURCES}
        ../src/services/payload_diff/payload_diff_engine.cpp
        ../src/services/anomaly_engine/anomaly_detector.cpp
        ../src/services/rca_engine/root_cause_analyzer.cpp
        ../src/plugins/someip/someip_plugin.cpp
    )
    target_include_directories(${test_name} PRIVATE ../src)
    target_link_libraries(${test_name} PRIVATE
        Qt6::Core Qt6::Test Qt6::Concurrent Qt6::WebSockets Qt6::Sql)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Integration Tests
set(INTEGRATION_TESTS
    test_trace_engine_integration
    test_websocket_integration
)

foreach(test_name ${INTEGRATION_TESTS})
    add_executable(${test_name}
        integration/${test_name}.cpp
        ${TEST_COMMON_SOURCES}
        ../src/services/trace_engine/trace_engine.cpp
        ../src/services/payload_diff/payload_diff_engine.cpp
        ../src/services/anomaly_engine/anomaly_detector.cpp
        ../src/services/rca_engine/root_cause_analyzer.cpp
        ../src/websocket/websocket_server.cpp
    )
    target_include_directories(${test_name} PRIVATE ../src)
    target_link_libraries(${test_name} PRIVATE
        Qt6::Core Qt6::Test Qt6::WebSockets Qt6::Sql Qt6::Network)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Performance Tests
set(PERF_TESTS
    test_trace_throughput
    test_latency_detection
)

foreach(test_name ${PERF_TESTS})
    add_executable(${test_name}
        performance/${test_name}.cpp
        ${TEST_COMMON_SOURCES}
        ../src/services/trace_engine/trace_engine.cpp
        ../src/services/anomaly_engine/anomaly_detector.cpp
    )
    target_include_directories(${test_name} PRIVATE ../src)
    target_link_libraries(${test_name} PRIVATE
        Qt6::Core Qt6::Test Qt6::WebSockets Qt6::Sql)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
