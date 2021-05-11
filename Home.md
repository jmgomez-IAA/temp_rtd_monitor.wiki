# Sensing Temperature using RTD IAA-E-D34-V1-0

The purpose is to adquire temperature data from a PT1000 RTD and visualize it.

## Scope
This project is related with the MEU-MTD of PLATO 2.0. The MTD is equiped with 8 PT1000 transducers to monitorize the evolution of the temperature during the test. The Lakeshore 218 available is able to monitor the temperature of the 8 RTDs, but a portable solution should be designed to be send with the MTD. 

## Design
The IAA-E-D34 board is a hut for RPI3 that allows to measures of 4 RTDs. It includes an ADC and an Analog Multiplexer. This design uses dual-matched current source from the ADC to excite the RTDs. The current is switched between the four RTDs using the Analog Mux.

[! Block Diagram](images/dwg_iaa-e-d34_block-diagram.jpg)

### ADC ADS1248
The ADS1248 provides a complete front-end solution for temperature sensor applications including thermal couples, thermistors, and RTDs.
The ADS1248 is a highly-integrated, precision, 24-bit ADC. 
The ADS1248 features an on board, low-noise, programmable gain amplifier(PGA), a precision ΔΣ ADC with a single-cycle settling digital filter, and an internal oscillator. 
The ADS1248 also provides a built-in, very low-drift voltage reference with a 10-Ma output capacity, and two matched programmable current digital-to-analog converters(DACs). 

ADS1248 has the following features:
	- Four differential inputs.
	- Matched current source for RTD excitation.
	- PGA with gain up to 128.
	- Internal reference with provision to configure for external reference.
	- SPI for configuration and ADC sample reading.
	- Chip Select and START to control sampling.

### Dual 4:1 Analog Switch TS3A5017D
TS3A5017D is used to switch excitation current between RTDs. The TS3A5017 is a dual single-pole quadruple-throw (4:1) analog switch that operates from 2.3 to 3.6 V and can handle analog signals.

### Power Supply
The design runs on +3.3V supply. The supply should be stable. The RPI3, which acts as mezzanine board should provide the +3.3V.

### Interfaces
The acquisition system is connected in a sandwich with a RPI3 board which will control the ADC using the SPI interface.

## Design Specifications


|        PARAMETERS               |       SPECIFICATIONS AND FEATURE       |
| ------------------------------  |  ------------------------------------- |
| Temperature Sensing Range       |  -30ºC to 100ºC                        |
| Measurement Accuracy            |  < ± 0.1º                              |
| ADC resolution and type         | 24-bit,ΔΣ ADC with differential inputs |
| ADC interface for digital data  |    SPI                                 |
| RTD Sensor type                 |  2-, 3-, and 4-wire input              |
| Number of RTD inputs            |  4                                     |
| Current sources and<br>excitation current range  | Dual matched current source 0.1 mA |
| Resistance measurement method   |             Ratiometric                |
| DC input voltage                |                   3.3 V                |
| AC power supply                 |                   3.3 V                |
| Indication                      |     LED for the RTD in use.            |
| Interface connectors            | 4-pin screw-type terminal block for each RTD <br>40-pin Socket Connector with long tails <br>4mm Brass Socket PSU |								


