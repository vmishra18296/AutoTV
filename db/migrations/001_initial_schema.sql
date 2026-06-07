-- AutoTV Database Schema
-- PostgreSQL 15+ compatible
-- Automotive End-to-End Observability Platform

-- Enable required extensions
CREATE EXTENSION IF NOT EXISTS "uuid-ossp";
CREATE EXTENSION IF NOT EXISTS "pg_trgm";

-- ============================================================
-- TRACES TABLE - Complete distributed traces
-- ============================================================
CREATE TABLE traces (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    trace_id VARCHAR(32) NOT NULL UNIQUE,
    session_id UUID NOT NULL,
    transaction_name VARCHAR(256) NOT NULL,
    start_time TIMESTAMPTZ NOT NULL,
    end_time TIMESTAMPTZ,
    total_latency_ms BIGINT DEFAULT 0,
    overall_status VARCHAR(20) NOT NULL DEFAULT 'success',
    context JSONB DEFAULT '{}',
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    
    CONSTRAINT chk_trace_status CHECK (
        overall_status IN ('success', 'failure', 'timeout', 'crash', 'retry')
    )
);

CREATE INDEX idx_traces_trace_id ON traces(trace_id);
CREATE INDEX idx_traces_session_id ON traces(session_id);
CREATE INDEX idx_traces_start_time ON traces(start_time DESC);
CREATE INDEX idx_traces_status ON traces(overall_status);
CREATE INDEX idx_traces_transaction ON traces(transaction_name);
CREATE INDEX idx_traces_latency ON traces(total_latency_ms);

-- ============================================================
-- SPANS TABLE - Individual spans within traces
-- ============================================================
CREATE TABLE spans (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    span_id VARCHAR(16) NOT NULL,
    trace_id VARCHAR(32) NOT NULL REFERENCES traces(trace_id) ON DELETE CASCADE,
    parent_span_id VARCHAR(16),
    operation_name VARCHAR(256) NOT NULL,
    layer VARCHAR(50) NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'success',
    start_time TIMESTAMPTZ NOT NULL,
    end_time TIMESTAMPTZ,
    latency_ms BIGINT DEFAULT 0,
    request_payload JSONB DEFAULT '{}',
    response_payload JSONB DEFAULT '{}',
    metadata JSONB DEFAULT '{}',
    events JSONB DEFAULT '[]',
    error_message TEXT,
    retry_count INTEGER DEFAULT 0,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    
    CONSTRAINT chk_span_status CHECK (
        status IN ('success', 'failure', 'timeout', 'crash', 'retry')
    ),
    CONSTRAINT chk_span_layer CHECK (
        layer IN ('Mobile App', 'API Layer', 'Middleware', 'Vehicle HAL', 
                  'SOME/IP', 'Gateway ECU', 'CAN/CAN FD', 'Instrument Cluster')
    )
);

CREATE INDEX idx_spans_trace_id ON spans(trace_id);
CREATE INDEX idx_spans_span_id ON spans(span_id);
CREATE INDEX idx_spans_layer ON spans(layer);
CREATE INDEX idx_spans_status ON spans(status);
CREATE INDEX idx_spans_start_time ON spans(start_time DESC);
CREATE INDEX idx_spans_latency ON spans(latency_ms);
CREATE INDEX idx_spans_operation ON spans(operation_name);

-- ============================================================
-- API_HEALTH_METRICS TABLE - Aggregated health metrics
-- ============================================================
CREATE TABLE api_health_metrics (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    endpoint_id VARCHAR(128) NOT NULL,
    endpoint_name VARCHAR(256) NOT NULL,
    layer VARCHAR(50) NOT NULL,
    total_requests INTEGER DEFAULT 0,
    success_count INTEGER DEFAULT 0,
    failure_count INTEGER DEFAULT 0,
    timeout_count INTEGER DEFAULT 0,
    retry_count INTEGER DEFAULT 0,
    success_rate DOUBLE PRECISION DEFAULT 0.0,
    avg_latency_ms BIGINT DEFAULT 0,
    p50_latency_ms BIGINT DEFAULT 0,
    p95_latency_ms BIGINT DEFAULT 0,
    p99_latency_ms BIGINT DEFAULT 0,
    max_latency_ms BIGINT DEFAULT 0,
    window_start TIMESTAMPTZ NOT NULL,
    window_end TIMESTAMPTZ NOT NULL,
    last_updated TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    
    CONSTRAINT chk_health_layer CHECK (
        layer IN ('Mobile App', 'API Layer', 'Middleware', 'Vehicle HAL', 
                  'SOME/IP', 'Gateway ECU', 'CAN/CAN FD', 'Instrument Cluster')
    )
);

CREATE INDEX idx_health_endpoint ON api_health_metrics(endpoint_id);
CREATE INDEX idx_health_layer ON api_health_metrics(layer);
CREATE INDEX idx_health_window ON api_health_metrics(window_start, window_end);

-- ============================================================
-- CRASH_EVENTS TABLE - Crash analytics
-- ============================================================
CREATE TABLE crash_events (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    crash_id VARCHAR(64) NOT NULL UNIQUE,
    trace_id VARCHAR(32) REFERENCES traces(trace_id) ON DELETE SET NULL,
    span_id VARCHAR(16),
    layer VARCHAR(50) NOT NULL,
    service_name VARCHAR(128) NOT NULL,
    error_message TEXT NOT NULL,
    stack_trace TEXT,
    signal_type VARCHAR(20),
    device_info JSONB DEFAULT '{}',
    context_data JSONB DEFAULT '{}',
    occurrence_count INTEGER DEFAULT 1,
    is_resolved BOOLEAN DEFAULT FALSE,
    first_seen TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    last_seen TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    resolved_at TIMESTAMPTZ,
    
    CONSTRAINT chk_crash_layer CHECK (
        layer IN ('Mobile App', 'API Layer', 'Middleware', 'Vehicle HAL', 
                  'SOME/IP', 'Gateway ECU', 'CAN/CAN FD', 'Instrument Cluster')
    )
);

CREATE INDEX idx_crash_trace ON crash_events(trace_id);
CREATE INDEX idx_crash_layer ON crash_events(layer);
CREATE INDEX idx_crash_service ON crash_events(service_name);
CREATE INDEX idx_crash_resolved ON crash_events(is_resolved);
CREATE INDEX idx_crash_last_seen ON crash_events(last_seen DESC);

-- ============================================================
-- ANOMALY_EVENTS TABLE - Anomaly detection results
-- ============================================================
CREATE TABLE anomaly_events (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    anomaly_id VARCHAR(64) NOT NULL UNIQUE,
    trace_id VARCHAR(32) REFERENCES traces(trace_id) ON DELETE SET NULL,
    layer VARCHAR(50) NOT NULL,
    metric_name VARCHAR(128) NOT NULL,
    expected_value DOUBLE PRECISION NOT NULL,
    actual_value DOUBLE PRECISION NOT NULL,
    deviation_percent DOUBLE PRECISION NOT NULL,
    confidence DOUBLE PRECISION NOT NULL,
    severity VARCHAR(20) NOT NULL DEFAULT 'medium',
    description TEXT,
    detected_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    acknowledged BOOLEAN DEFAULT FALSE,
    
    CONSTRAINT chk_anomaly_severity CHECK (
        severity IN ('low', 'medium', 'high', 'critical')
    )
);

CREATE INDEX idx_anomaly_layer ON anomaly_events(layer);
CREATE INDEX idx_anomaly_severity ON anomaly_events(severity);
CREATE INDEX idx_anomaly_detected ON anomaly_events(detected_at DESC);

-- ============================================================
-- SESSIONS TABLE - Replay session data
-- ============================================================
CREATE TABLE sessions (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    session_id UUID NOT NULL UNIQUE,
    session_name VARCHAR(256),
    start_time TIMESTAMPTZ NOT NULL,
    end_time TIMESTAMPTZ,
    trace_count INTEGER DEFAULT 0,
    error_count INTEGER DEFAULT 0,
    metadata JSONB DEFAULT '{}',
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE INDEX idx_sessions_start ON sessions(start_time DESC);
CREATE INDEX idx_sessions_session_id ON sessions(session_id);

-- ============================================================
-- SERVICE_TOPOLOGY TABLE - Service dependency graph
-- ============================================================
CREATE TABLE service_topology (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    source_service_id VARCHAR(128) NOT NULL,
    target_service_id VARCHAR(128) NOT NULL,
    source_layer VARCHAR(50) NOT NULL,
    target_layer VARCHAR(50) NOT NULL,
    request_count INTEGER DEFAULT 0,
    error_rate DOUBLE PRECISION DEFAULT 0.0,
    avg_latency_ms BIGINT DEFAULT 0,
    last_updated TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    
    UNIQUE(source_service_id, target_service_id)
);

CREATE INDEX idx_topology_source ON service_topology(source_service_id);
CREATE INDEX idx_topology_target ON service_topology(target_service_id);

-- ============================================================
-- VIEWS for common queries
-- ============================================================

-- Trace summary view
CREATE OR REPLACE VIEW v_trace_summary AS
SELECT 
    t.trace_id,
    t.transaction_name,
    t.start_time,
    t.total_latency_ms,
    t.overall_status,
    COUNT(s.id) AS span_count,
    COUNT(CASE WHEN s.status != 'success' THEN 1 END) AS error_count,
    MAX(s.latency_ms) AS max_span_latency
FROM traces t
LEFT JOIN spans s ON t.trace_id = s.trace_id
GROUP BY t.trace_id, t.transaction_name, t.start_time, t.total_latency_ms, t.overall_status;

-- Layer health view
CREATE OR REPLACE VIEW v_layer_health AS
SELECT 
    layer,
    COUNT(*) AS total_spans,
    COUNT(CASE WHEN status = 'success' THEN 1 END) AS success_count,
    COUNT(CASE WHEN status != 'success' THEN 1 END) AS error_count,
    AVG(latency_ms)::BIGINT AS avg_latency_ms,
    PERCENTILE_CONT(0.95) WITHIN GROUP (ORDER BY latency_ms)::BIGINT AS p95_latency_ms,
    PERCENTILE_CONT(0.99) WITHIN GROUP (ORDER BY latency_ms)::BIGINT AS p99_latency_ms,
    MAX(latency_ms) AS max_latency_ms
FROM spans
WHERE start_time > NOW() - INTERVAL '1 hour'
GROUP BY layer;

-- ============================================================
-- FUNCTIONS
-- ============================================================

-- Function to calculate latency percentiles for a layer
CREATE OR REPLACE FUNCTION get_layer_latency_stats(
    p_layer VARCHAR,
    p_window_hours INTEGER DEFAULT 1
)
RETURNS TABLE (
    avg_ms BIGINT,
    p50_ms BIGINT,
    p95_ms BIGINT,
    p99_ms BIGINT,
    max_ms BIGINT,
    sample_count BIGINT
) AS $$
BEGIN
    RETURN QUERY
    SELECT 
        AVG(latency_ms)::BIGINT,
        PERCENTILE_CONT(0.50) WITHIN GROUP (ORDER BY latency_ms)::BIGINT,
        PERCENTILE_CONT(0.95) WITHIN GROUP (ORDER BY latency_ms)::BIGINT,
        PERCENTILE_CONT(0.99) WITHIN GROUP (ORDER BY latency_ms)::BIGINT,
        MAX(latency_ms),
        COUNT(*)
    FROM spans
    WHERE layer = p_layer
      AND start_time > NOW() - (p_window_hours || ' hours')::INTERVAL;
END;
$$ LANGUAGE plpgsql;

-- Function for root cause analysis
CREATE OR REPLACE FUNCTION find_root_cause(p_trace_id VARCHAR)
RETURNS TABLE (
    span_id VARCHAR,
    layer VARCHAR,
    operation_name VARCHAR,
    error_message TEXT,
    latency_ms BIGINT,
    is_likely_root_cause BOOLEAN
) AS $$
BEGIN
    RETURN QUERY
    SELECT 
        s.span_id,
        s.layer,
        s.operation_name,
        s.error_message,
        s.latency_ms,
        (s.parent_span_id IS NULL OR NOT EXISTS (
            SELECT 1 FROM spans p 
            WHERE p.span_id = s.parent_span_id 
              AND p.trace_id = s.trace_id 
              AND p.status != 'success'
        )) AS is_likely_root_cause
    FROM spans s
    WHERE s.trace_id = p_trace_id
      AND s.status != 'success'
    ORDER BY s.start_time ASC;
END;
$$ LANGUAGE plpgsql;
