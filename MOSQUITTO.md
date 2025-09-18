# Mosquitto Broker Quick Start

## Install (Windows)
- Download from https://mosquitto.org/download/
- Install service and start Mosquitto

## Basic test
```
# Subscribe to alerts and telemetry
mosquitto_sub -h 127.0.0.1 -t "devices/+/alerts" -v
mosquitto_sub -h 127.0.0.1 -t "devices/+/telemetry" -v

# Publish a test alert
mosquitto_pub -h 127.0.0.1 -t devices/esp32-001/alerts -m '{"device_id":"esp32-001","alert_type":"test","ts":"now"}'
```

## mosquitto.conf (example)
```
listener 1883 0.0.0.0
allow_anonymous true
# For TLS and auth, disable anonymous and configure password_file / certs
```

For production, enable authentication and TLS.
