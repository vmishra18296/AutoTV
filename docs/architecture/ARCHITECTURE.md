# AutoTV Architecture Overview

## 1. System Purpose

AutoTV is an **Automotive End-to-End Observability Platform** that provides distributed tracing, API health monitoring, anomaly detection, and root cause analysis across the complete IVI (In-Vehicle Infotainment) communication stack — from mobile app to instrument cluster.

## 2. Architecture Pattern

### MVVM + Repository Pattern

```
┌──────────────────────────────────────────────────┐
│  Presentation Layer (QML Dashboards)             │
├──────────────────────────────────────────────────┤
│  ViewModel Layer (Controllers - QML_ELEMENT)     │
├──────────────────────────────────────────────────┤
│  Service Layer (Engines, Analyzers, Detectors)   │
├──────────────────────────────────────────────────┤
│  Repository Layer (Interfaces + Implementations) │
├──────────────────────────────────────────────────┤
│  Data Layer (PostgreSQL)                         │
└──────────────────────────────────────────────────┘
```

- **QML Views**: Declarative UI, data-binding to controller properties
- **Controllers**: QObject-based ViewModels exposing Q_PROPERTY and Q_INVOKABLE
- **Services**: Business logic — trace lifecycle, RCA, anomaly detection
- **Repositories**: Data access abstraction via interfaces (testable with mocks)
- **Infrastructure**: WebSocket server, logging, plugin system

## 3. 8-Layer Communication Stack

| # | Layer | Protocol | Description |
|---|-------|----------|-------------|
| 1 | Mobile App | HTTP/REST | User-facing mobile application |
| 2 | API Layer | REST/gRPC | Backend gateway / API routing |
| 3 | Middleware | Internal | IVI middleware processing |
| 4 | Vehicle HAL | HAL | Hardware Abstraction Layer |
| 5 | SOME/IP | SOME/IP | Service-Oriented Middleware |
| 6 | Gateway ECU | Ethernet→CAN | Protocol translation |
| 7 | CAN/CAN FD | CAN 2.0/FD | Vehicle bus network |
| 8 | Instrument Cluster | Internal | Display/actuator ECU |

## 4. Key Design Decisions

### 4.1 Trace ID Generation
- **128-bit (32 hex chars)** trace IDs using `std::mt19937_64`
- **64-bit (16 hex chars)** span IDs
- Thread-safe singleton with `std::mutex`
- W3C Trace Context (`traceparent`) for context propagation

### 4.2 Anomaly Detection
- **Dual-method**: Z-score (configurable threshold, default 3.0) + IQR (1.5x fences)
- **Sliding window** per layer (configurable size, default 100)
- Real-time — anomalies detected on each `recordLatency()` call

### 4.3 Root Cause Analysis
- Graph-based: builds parent-child span graph
- Finds **earliest failed span without a failed parent**
- Generates **confidence score** based on cascading failure analysis
- Produces **human-readable recommendations** per layer/error type

### 4.4 Plugin Architecture
- `IProtocolPlugin` interface for protocol-specific parsing
- `IPluginFactory` for registration and instantiation
- Plugins: SOME/IP (header parsing), CAN FD (frame parsing), AUTOSAR (future)

### 4.5 Real-Time Streaming
- WebSocket server on port 8765
- Channel-based messaging (`trace.new`, `span.recorded`, `anomaly.detected`)
- JSON-encoded messages with channel + data payload

## 5. Technology Stack

| Component | Technology |
|-----------|-----------|
| Language | C++20 |
| UI Framework | Qt 6.8 (Quick, Controls2, Charts) |
| Build System | CMake 3.21+ |
| Database | PostgreSQL 15+ |
| Real-time | Qt WebSockets |
| Logging | Custom structured JSON logger |
| Testing | Qt Test framework |
| Tracing Format | W3C Trace Context (OpenTelemetry compatible) |

## 6. Data Flow

```
User Action → QML View → Controller → TraceEngine → TraceIdGenerator
                                          │
                                          ├── SpanBuilder (auto-latency via QElapsedTimer)
                                          ├── AnomalyDetector (z-score check)
                                          ├── Repository (PostgreSQL persist)
                                          └── WebSocket (broadcast to clients)
```

## 7. Concurrency Model

- **Main thread**: QML UI + Qt event loop
- **Worker threads**: Via `QtConcurrent::run()` for heavy queries
- **WebSocket**: Async I/O via Qt's event-driven model
- **Thread safety**: `std::mutex` guards on shared state (trace maps, ID generator)

## 8. AUTOSAR Adaptive Readiness

- Plugin interface designed for `ara::com` service proxy integration
- Structured logging compatible with DLT (Diagnostic Log and Trace)
- Service-oriented architecture aligns with AUTOSAR Adaptive platform
- Future: Diagnostic event reporting via UDS/DoIP
