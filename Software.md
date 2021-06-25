# Software
The system is based on NODE-RED, Mosquitto and MQTT for Python.
Python based

# Install
- Hardware RPI3 Control and ADC Adquisition

## SPIDEV
First we need to enable the SPI interface to communicate with the ADC. We could either enable it with raspi-config/Interface/SPI or adding the SPI to the DeviceTree configuration file with __dtparam=spi=on__
```
~]# nano /boot/config.txt
dtparam=spi=on
```

## Python
```
~]# apt-get install  python3-pip python3.7 git libatlas-base-dev ansible
~]# python3.7 -m pip install pip
```
### Test
```
~]$ python3 -V
Python 3.7.3
~]$ python3 -m pip -V
pip 18.1 from /usr/lib/python3/dist-packages/pip (python 3.7)
```

## RPI3 Hardware and Communications
```
~]# python3.7 -m pip install RPi.GPIO
~]# python3.7 -m pip install spide
```

## UliEngineering 
```
~]# python3.7 -m pip install UliEngineering
~]# python3.7 -m pip install scipy
```

### Test
```
~]$ python3
Python 3.7.3 (default, Jan 22 2021, 20:04:44) 
[GCC 8.3.0] on linux
Type "help", "copyright", "credits" or "license" for more information.
>>> from UliEngineering.EngineerIO import *
>>> format_value(0.015, "V")
'15.0 mV'
>>> quit()
```
- IOT and Data Visualization with NODE-RED

## PAHO-MQTT para Python
 ```
~]# python3 -m pip install paho-mqtt
```

# Test NODE-RED Framework

```python 
#!/usr/bin/python3.7
"""! @brief Basic example of PAHO MQTT Client for Mosquitto+NODE-RED"""

##
# @file test_mqtt.py
#
# @brief Publish to mqtt borker Mosquitto the termperature data store in JSON objecy.
# @author Juan Manuel Gomez
#
# @Copyright (c) IAA-CSIC. All rights reserved.

# Imports
import sys
import random
import time
import datetime

# mqtt client
import paho.mqtt.client as mqtt
import json

# Define MQTT Connectins
MQTT_HOST = "localhost"
MQTT_PORT = 1883
MQTT_KEEPALIVE_INTERVAL = 45
MQTT_TOPIC = "iot/mtd_temp"
MQTT_CLIENTID =  f'python-mqtt-{random.randint(0, 1000)}'

def on_connect(client, userdata, flags, rc):
    print("Connected flags ",str(flags),"result code ",str(rc))

#Begin the main program
def main():

    send_msg = { 't_j1': 1, 't_j2': 2, 't_j3': 3, 't_j4': 4}

    MQTT_MSG=json.dumps({"t_j1": 12,"t_j2":41,"t_j3": 40,"t_j4":  15});

    # Initialize MQTT client
    mqtt_client = mqtt.Client(MQTT_CLIENTID)
    mqtt_client.username_pw_set(username="your_user",password="your_pass")
    mqtt_client.on_connect = on_connect
    mqtt_client.connect (MQTT_HOST,MQTT_PORT, MQTT_KEEPALIVE_INTERVAL)

    time.sleep(1)
    try:
        while True:
            print( json.dumps(send_msg) )
            mqtt_client.publish(MQTT_TOPIC, payload=json.dumps(send_msg)) 

            send_msg["t_j1"] = random.randint(0,100)
            send_msg["t_j2"] = random.randint(0,100)
            send_msg["t_j3"] = random.randint(0,100)
            send_msg["t_j4"] = random.randint(0,100)
            time.sleep(2)

    except KeyboardInterrupt:
        print('End program')

    mqtt_client.disconnect()


if __name__ == "__main__":
   main()
```
