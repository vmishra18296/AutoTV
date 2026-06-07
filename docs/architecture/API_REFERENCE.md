# AutoTV API Reference

## Controllers (QML-Exposed ViewModels)

### TraceController

| Method/Property | Type | Description |
|----------------|------|-------------|
| `recentTraces` | Q_PROPERTY (QVariantList) | List of recent TraceSummary objects |
| `activeTraceCount` | Q_PROPERTY (int) | Number of active (in-flight) traces |
| `errorCount` | Q_PROPERTY (int) | Error count in last 24 hours |
| `startTrace(name)` | Q_INVOKABLE QString | Start new transaction, returns traceId |
| `recordSpan(traceId, op, layer, status, latency, req, resp, error)` | Q_INVOKABLE bool | Record a layer span |
| `completeTrace(traceId)` | Q_INVOKABLE bool | Complete and persist trace |
| `getTraceDetail(traceId)` | Q_INVOKABLE QVariant | Get full trace with all spans |
| `analyzeRootCause(traceId)` | Q_INVOKABLE QVariant | Run RCA on a trace |
| `searchTraces(query)` | Q_INVOKABLE void | Search traces, updates recentTraces |
| `refresh()` | Q_INVOKABLE void | Reload data from repository |

**Signals:**
- `traceCompleted(QString traceId)`
- `spanRecorded(QString traceId, QVariant span)`
- `errorOccurred(QString message)`

---

### DashboardController

| Method/Property | Type | Description |
|----------------|------|-------------|
| `layerLatencies` | Q_PROPERTY (QVariantList) | Avg latency per layer |
| `serviceHealth` | Q_PROPERTY (QVariantList) | Health status per service |
| `topology` | Q_PROPERTY (QVariantList) | Service topology edges |
| `refresh()` | Q_INVOKABLE void | Reload all dashboard data |

---

### HealthController

| Method/Property | Type | Description |
|----------------|------|-------------|
| `crashes` | Q_PROPERTY (QVariantList) | Recent crash events |
| `anomalies` | Q_PROPERTY (QVariantList) | Recent anomaly events |
| `crashSummary` | Q_PROPERTY (QVariant) | Aggregate crash statistics |
| `resolveCrash(crashId)` | Q_INVOKABLE bool | Mark crash as resolved |
| `refresh()` | Q_INVOKABLE void | Reload data |

**Signals:**
- `anomalyDetected(QVariant event)`
- `crashResolved(QString crashId)`

---

### ReplayController

| Method/Property | Type | Description |
|----------------|------|-------------|
| `isPlaying` | Q_PROPERTY (bool) | Playback state |
| `currentSpan` | Q_PROPERTY (QVariant) | Currently displayed span |
| `progress` | Q_PROPERTY (double) | 0.0 - 1.0 progress |
| `speed` | Q_PROPERTY (double) | Playback speed multiplier |
| `totalSpans` | Q_PROPERTY (int) | Total span count in loaded trace |
| `loadTrace(traceId)` | Q_INVOKABLE void | Load trace for replay |
| `play()` | Q_INVOKABLE void | Start/resume playback |
| `pause()` | Q_INVOKABLE void | Pause playback |
| `stop()` | Q_INVOKABLE void | Stop and reset |
| `seek(index)` | Q_INVOKABLE void | Jump to span index |
| `stepForward()` | Q_INVOKABLE void | Next span |
| `stepBackward()` | Q_INVOKABLE void | Previous span |
| `setSpeed(factor)` | Q_INVOKABLE void | Set speed (0.25x - 4.0x) |

---

### ExportController

| Method/Property | Type | Description |
|----------------|------|-------------|
| `exportTraces(format, filePath)` | Q_INVOKABLE bool | Export traces (csv/json/pdf) |
| `exportCurrentTrace(traceId, format, filePath)` | Q_INVOKABLE bool | Export single trace |

---

## WebSocket API (Port 8765)

### Connection
```
ws://localhost:8765
```

### Message Format (JSON)
```json
{
  "channel": "trace.completed",
  "timestamp": "2026-01-15T10:30:00.000Z",
  "data": { ... }
}
```

### Channels

| Channel | Direction | Description |
|---------|-----------|-------------|
| `welcome` | Server→Client | Sent on connection |
| `trace.new` | Server→Client | New trace started |
| `span.recorded` | Server→Client | Span added to active trace |
| `trace.completed` | Server→Client | Trace finished |
| `anomaly.detected` | Server→Client | Anomaly alert |
| `log.entry` | Server→Client | Structured log emission |

---

## Database Schema (Key Tables)

| Table | Purpose |
|-------|---------|
| `traces` | Top-level trace records |
| `spans` | Individual layer spans (FK → traces) |
| `api_health_metrics` | Per-layer health metrics |
| `crash_events` | Crash/failure events |
| `anomaly_events` | Detected anomalies |
| `sessions` | Monitoring sessions |
| `service_topology` | Layer connectivity graph |
