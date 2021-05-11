# MEU Mass Thermal Unit (MTD)
The MTD consists of a representative structure with thermal dummies of the flight, it is the first deliverable qualified for space.

There are two idential MEU Units:

MEU MTD CI#1610000 0001 

MEU MTD CI#1610000 0002

## MTD Diagram

The MEU sub-units are simulated with resitors that dissipate heat when they are excited with a current. The MEU MTD CI#1610000 0001 is equiped with 8 PT1000 temperature sensors, in order to monitor the evolution of the temperature during the thermal tests.

The Frame 2 includes the SPW Router Dummy and two DPUs Dummys:
![Sensor Disposition Frame 2](images/meu_mtd_frame2_sensor-disposition)

The Frame 3 includes only the dummy for the DPUs:
![Sensor Disposition Frame 3](images/meu_mtd_frame3_sensor-disposition)

## Interfaces

The power interfaces J1 and J2 are connected to the resistor, and when a current is introduced the generate heat.
The interfaces J72 and J82 are connected to the PT1000s and are used to monitor the temperature.