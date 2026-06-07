set(AUTOTV_SOURCES
    main.cpp
    core/models/trace_models.cpp
    core/models/api_health_models.cpp
    core/models/crash_models.cpp
    core/tracing/trace_context.cpp
    core/tracing/span.cpp
    core/tracing/trace_id_generator.cpp
    core/tracing/distributed_tracer.cpp
    core/logging/structured_logger.cpp
    core/logging/log_sink.cpp
    core/utils/uuid_generator.cpp
    core/utils/timestamp_utils.cpp
    core/utils/json_serializer.cpp
    repository/implementations/trace_repository.cpp
    repository/implementations/api_health_repository.cpp
    repository/implementations/crash_repository.cpp
    repository/implementations/session_repository.cpp
    services/trace_engine/trace_engine.cpp
    services/rca_engine/root_cause_analyzer.cpp
    services/anomaly_engine/anomaly_detector.cpp
    services/payload_diff/payload_diff_engine.cpp
    services/replay_engine/trace_replay_engine.cpp
    services/export/export_service.cpp
    services/export/csv_exporter.cpp
    services/export/json_exporter.cpp
    services/export/pdf_exporter.cpp
    controllers/trace_controller.cpp
    controllers/dashboard_controller.cpp
    controllers/health_controller.cpp
    controllers/replay_controller.cpp
    controllers/export_controller.cpp
    websocket/websocket_server.cpp
    websocket/log_stream_handler.cpp
    websocket/trace_stream_handler.cpp
)

set(AUTOTV_HEADERS
    core/models/trace_models.h
    core/models/api_health_models.h
    core/models/crash_models.h
    core/models/layer_types.h
    core/tracing/trace_context.h
    core/tracing/span.h
    core/tracing/trace_id_generator.h
    core/tracing/distributed_tracer.h
    core/logging/structured_logger.h
    core/logging/log_sink.h
    core/utils/uuid_generator.h
    core/utils/timestamp_utils.h
    core/utils/json_serializer.h
    repository/interfaces/i_trace_repository.h
    repository/interfaces/i_api_health_repository.h
    repository/interfaces/i_crash_repository.h
    repository/interfaces/i_session_repository.h
    repository/implementations/trace_repository.h
    repository/implementations/api_health_repository.h
    repository/implementations/crash_repository.h
    repository/implementations/session_repository.h
    services/trace_engine/trace_engine.h
    services/rca_engine/root_cause_analyzer.h
    services/anomaly_engine/anomaly_detector.h
    services/payload_diff/payload_diff_engine.h
    services/replay_engine/trace_replay_engine.h
    services/export/export_service.h
    services/export/csv_exporter.h
    services/export/json_exporter.h
    services/export/pdf_exporter.h
    controllers/trace_controller.h
    controllers/dashboard_controller.h
    controllers/health_controller.h
    controllers/replay_controller.h
    controllers/export_controller.h
    websocket/websocket_server.h
    websocket/log_stream_handler.h
    websocket/trace_stream_handler.h
    plugins/interfaces/i_protocol_plugin.h
)

qt_add_executable(AutoTV ${AUTOTV_SOURCES} ${AUTOTV_HEADERS})
set_target_properties(AutoTV PROPERTIES OUTPUT_NAME autotv)

qt_add_qml_module(AutoTV
    URI AutoTV
    VERSION 1.0
    NO_CACHEGEN
    QML_FILES
        qml/Main.qml
        qml/dashboards/TraceMonitor.qml
        qml/dashboards/ApiHealthDashboard.qml
        qml/dashboards/PayloadInspector.qml
        qml/dashboards/CrashAnalytics.qml
        qml/dashboards/LatencyHeatmap.qml
        qml/dashboards/ServiceTopologyMap.qml
        qml/dashboards/ReplaySessionViewer.qml
        qml/components/TraceCard.qml
        qml/components/SpanTimeline.qml
        qml/components/StatusBadge.qml
        qml/components/LatencyBar.qml
        qml/components/PayloadViewer.qml
        qml/components/TopologyNode.qml
        qml/components/SearchFilter.qml
        qml/components/ExportButton.qml
        qml/styles/AutoTVTheme.qml
)

target_include_directories(AutoTV PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/controllers
    ${PostgreSQL_INCLUDE_DIRS}
)

target_link_libraries(AutoTV PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::WebSockets
    Qt6::Sql
    Qt6::Charts
    Qt6::Concurrent
    Qt6::Network
    ${PostgreSQL_LIBRARIES}
)

# Install rules
install(TARGETS AutoTV
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
