# AutoTV - Automotive End-to-End Observability Platform

Production-grade distributed tracing and observability for IVI (In-Vehicle Infotainment) systems, tracking API calls across 8 communication layers from Mobile App to Instrument Cluster.

## Features

- **Distributed Tracing** — Unique TraceID generation (W3C Trace Context), full span lifecycle
- **8-Layer Monitoring** — Mobile App → API → Middleware → HAL → SOME/IP → Gateway ECU → CAN/CAN FD → Instrument Cluster
- **Real-Time Streaming** — WebSocket server (port 8765) for live trace/log updates
- **Root Cause Analysis** — Automated failure attribution with confidence scoring
- **Anomaly Detection** — Z-score + IQR statistical methods with configurable thresholds
- **Payload Inspection** — Deep JSON diff engine for request/response comparison
- **Trace Replay** — Step-through playback with speed control
- **7 QML Dashboards** — TraceMonitor, ApiHealth, PayloadInspector, CrashAnalytics, LatencyHeatmap, ServiceTopology, ReplayViewer
- **Export** — CSV, JSON, and PDF report generation
- **Plugin Architecture** — Extensible protocol support (SOME/IP, CAN FD, AUTOSAR Adaptive)

## Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++20 |
| UI | Qt 6.8 (QML, Quick, Charts) |
| Build | CMake 3.21+ |
| Database | PostgreSQL 15+ |
| Real-time | Qt WebSockets |
| Tracing | OpenTelemetry-compatible (W3C Trace Context) |

## Project Structure

```
AutoTV/
├── src/
│   ├── core/           # Models, tracing, logging, utilities
│   ├── repository/     # Data access layer (interfaces + PostgreSQL)
│   ├── services/       # Business logic engines
│   ├── controllers/    # QML ViewModels (MVVM)
│   ├── websocket/      # Real-time streaming server
│   ├── plugins/        # Protocol plugins (SOME/IP, CAN FD, AUTOSAR)
│   ├── qml/            # QML dashboards and components
│   └── main.cpp
├── tests/
│   ├── unit/           # Unit tests (Qt Test)
│   ├── integration/    # Integration tests
│   └── performance/    # Throughput & latency benchmarks
├── db/migrations/      # PostgreSQL schema
├── config/             # Application configuration
├── docs/
│   ├── uml/            # PlantUML diagrams
│   └── architecture/   # Design documentation
└── CMakeLists.txt
```

## Prerequisites

- Qt 6.8+ (Core, Quick, QuickControls2, WebSockets, Sql, Charts, Concurrent, Network, Test)
- CMake 3.21+
- PostgreSQL 15+ with extensions: `uuid-ossp`, `pg_trgm`
- C++20 compatible compiler (GCC 12+, Clang 15+)

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.8.0/gcc_64
cmake --build . --parallel $(nproc)
```

### Build Options

| Option | Default | Description |
|--------|---------|-------------|
| `AUTOTV_ENABLE_TESTS` | ON | Build test executables |
| `AUTOTV_ENABLE_PLUGINS` | ON | Build protocol plugins |

## Database Setup

```bash
# Create database and user
sudo -u postgres createuser autotv_user
sudo -u postgres createdb autotv -O autotv_user

# Apply schema
psql -U autotv_user -d autotv -f db/migrations/001_initial_schema.sql
```

## Run

```bash
./build/AutoTV
```

The WebSocket server starts automatically on port 8765.

## Configuration

Edit `config/autotv.json` to configure:
- Database connection
- WebSocket port and limits
- Anomaly detection thresholds
- Plugin enable/disable
- Logging levels and sinks
- UI theme and refresh rates

## Testing

```bash
cd build
ctest --output-on-failure

# Or run individually:
./tests/unit/test_trace_id_generator
./tests/unit/test_anomaly_detector
./tests/performance/test_trace_throughput
```

## Architecture

See [docs/architecture/ARCHITECTURE.md](docs/architecture/ARCHITECTURE.md) for detailed design documentation.

## UML Diagrams

PlantUML sources in `docs/uml/`:
- `class_diagram_core.puml` — Core models and tracing
- `class_diagram_services.puml` — Services and repository layer
- `class_diagram_plugins.puml` — Plugin architecture
- `sequence_trace_flow.puml` — End-to-end trace lifecycle
- `sequence_rca_flow.puml` — Root cause analysis flow
- `sequence_anomaly_detection.puml` — Anomaly detection pipeline
- `component_diagram.puml` — High-level component view
- `deployment_diagram.puml` — Deployment topology

## License

Proprietary — HARMAN International
