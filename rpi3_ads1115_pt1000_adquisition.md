# ADS1115 and RPI3

The RPI3 does not include an ADC, but with ADS1115 which is a 16bit 4Ch ADC with PGA and I2C communication we can achieve the required accuracy.

We have purchased the hut [4-Channel 16-Bit ADC for Raspberry Pi](https://wiki.seeedstudio.com/4-Channel_16-Bit_ADC_for_Raspberry_Pi-ADS1115/) from RS-Online (Part Number: 188-7103).

The ADC is already supported by Raspbian, but it is better to not include it as Device Driver in the DTD. It is better to manage it from Python using the Circuit Python library [ADS1x15](https://circuitpython.readthedocs.io/projects/ads1x15/en/latest/index.html)

The ADC does not provide IDAC so we have to excite the resistor. We should produce the current over the RTD to 0.1mA with the 3V3 voltage present on the board.

RPI3 has enough power to solve the Callendar-Van Dusen Equation to convert from resistance to temperature. PT100/PT1000 temperatures calculation suffers from accuracy issues for large sub-zero temperatures. [UliEngineering](https://github.com/ulikoehler/UliEngineering) implements a polynomial-fit based algorithm to provide 58.6μ°C peak-error over the full defined temperature range from -200 ºC to +850 °C.

[Accurate calculation of PT100/PT1000 temperature from resistance](https://techoverflow.net/2016/01/02/accurate-calculation-of-pt100pt1000-temperature-from-resistance/)

> La instalación requiere python 3.6 ya que usa f-strings.
> 
>    After executing Numpy crashes it requires:
>    python3 libf77blas.so.3: cannot open shared object fil
>    sudo apt-get install python-scipy
>    sudo apt update
>    sudo apt install libatlas-base-dev
> Requiere python 3.6, ya quye usa f-strings


Finally to reduce noise we should filter frequencies out of our interest [Improve Noise Immunity On RTD Ratiometric Measurements](https://www.electronicdesign.com/technologies/analog/article/21796022/improve-noise-immunity-on-rtd-ratiometric-measurements) .


