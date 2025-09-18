# Node-RED Flows

## Files
- ../flows/alerts_dashboard.json — Alerts flow: subscribes to `devices/+/alerts`, displays latest alert, optional FCM forward.
- ../flows/telemetry_dashboard.json — Telemetry dashboard: charts for PM2.5, CO₂ gauge, and latest telemetry table.

## Import
1. Open Node-RED → Menu → Import → Clipboard
2. Paste the JSON from the file
3. Configure the MQTT broker node (host, port, credentials)
4. Deploy

## Optional FCM
- In alerts_dashboard.json, set the Authorization header to your FCM server key.
- Configure `to` as `/topics/alerts` or a specific device token.

## Tips
- Use QoS=1 for alerts topic.
- If your broker requires TLS, replace the broker with a TLS-enabled config and import certificates.
