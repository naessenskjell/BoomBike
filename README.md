## Deployment

Simply start the docker containers. Navigate to http://SERVER-IP:3000 for the dashboard. The credentials can be changed inside the .env file before starting the docker containers.

default username: admin\
default password: admin123

## System overview

```
Bike --BLE--> Gateway
                 | (MQTT publish over WiFi)
                 v
          Mosquitto Broker
                 | (MQTT subscribe)
                 v
         MQTT Bridge (Python)
                 | (HTTP/Influx Line Protocol)
                 v
              InfluxDB 
                 | (HTTP API)
                 v
              Grafana 
```

## Test MQTT commands

on a Windows machine:
```
mosquitto_pub -h localhost -t bike/data -m "{\"speed\":15,\"temp\":20.1}"
```

Gateway should just be able to publish to the MQTT broker.

## Change default dashboard

Go to the Grafana server and set up the dashboard as you want it to be. Then go to edit->settings->JSON Model and copy the json configuration. Put this in /grafana/dashboards/BoomBike.json and it will be the default configuration when deploying the container.
