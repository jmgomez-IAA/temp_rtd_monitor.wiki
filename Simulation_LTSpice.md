# Design Simulation

## Voltage Divider

The first aproximation to RTD measurement is to use a voltage divider to convert the current through the PT1000 to voltage. The design is as simple as to connect in series a resistor with a fixed known value. Measure the voltage in the middle of the resistor, which changes depending on the temperature at the PT1000.

![RTD with Voltage Divider](images/rtd_jm_dwg_base_rtd_schematic.png)

The output range for the PT1000 in this configuration for the temperatures 0º to 100º, is [2.36V, 2.8V].

![RTD with Voltage Divider Simulation](images/rtd_jm_dwg_base_rtd_simulation.png)

The Simulation files are in
[Voltage Divider](../blob/master/sim/rtd_jm_sim_base_rtd_Voltage_Divider.asc)

The software use a Loop-up table to translate from resistance to temperature
[Arduino Mega Base RTD Adquisition](../blob/master/src/mega_base_rtd_readval/mega_base_rtd_readval.ino)

## Ratiometric measurement with Amplification
We use an operational amplifier to add gain to the temperature signal and we configure the PT1000 in a ratiometric measurement.

![RTD with ratiometric and Amplification](images/rtd_jm_dwg_amp_rtd_schematic.png)

The signal conditioned is now in the range [0,4V, 2,4V] for [0º, 100º]

![RTD with ratiometric and Amplification Simulation](images/rtd_jm_dwg_amp_rtd_simulation.png)

The Simulation files are in [Ratiometric with Amplification](rtd_jm_sim_amp_rtd_Voltage_Divider_wAmp.asc)

The transference funcion is a linear approximation y = 53.5077*x - 24.9047.


We calculate the transference function to convert from volts to temperature using the simulation data of the circuit, which is imported to gnuplot where we approximate the transference function using linear regression:

```gnuplot
Gnuplot Script

gnuplot> f(x) = m * x + q
gnuplot> fit f(x) 'sim_pt1000_oamp.dat' using 2:0 via m, q
iter chisq delta/lim lambda m q
0 3.7297306925e+05 0.00e+00 3.06e+00 4.792430e-03 -4.327013e+00
1 8.3305066179e+04 -3.48e+05 3.06e-01 8.703347e-03 4.922016e+01
2 8.2121200768e+04 -1.44e+03 3.06e-02 3.879531e-01 4.896055e+01
3 2.7959601231e+04 -1.94e+05 3.06e-03 2.251514e+01 1.819175e+01
4 1.2453556100e+01 -2.24e+08 3.06e-04 5.307957e+01 -2.430943e+01
5 7.1201961318e+00 -7.49e+04 3.06e-05 5.350762e+01 -2.490464e+01
6 7.1201960272e+00 -1.47e-03 3.06e-06 5.350768e+01 -2.490472e+01
iter chisq delta/lim lambda m q

After 6 iterations the fit converged.
final sum of squares of residuals : 7.1202
rel. change during last iteration : -1.46909e-08

degrees of freedom (FIT_NDF) : 98
rms of residuals (FIT_STDFIT) = sqrt(WSSR/ndf) : 0.269546
variance of residuals (reduced chisquare) = WSSR/ndf : 0.0726551

Final set of parameters Asymptotic Standard Error ======================= ==========================
m = 53.5077 +/- 0.04997 (0.09338%)
q = 24.9047 +/ 0.07453 (0.2992%)

correlation matrix of the fit parameters:
m q
m 1.000
q -0.932 1.000

gnuplot> set xrange [0:5]
gnuplot> plot 'sim_pt1000_oamp.dat' using 2:0 ls 1 t 'Datos simulacion'
gnuplot> plot 'sim_pt1000_oamp.dat' using 2:0 ls 1 t 'Datos simulacion', f(x) ls 2 t 'Linear regression'
```

![Transference function linear regresion vs Simulation data](mega_amp_rtd_transference_adjust.png)

The basic software in the Arduino IDE reads the ADC values and calculate the temperature using the transfer fuction.

[Arduino Mega Conditioned RTD Adquisition](../blob/master/src/mega_amp_rtd_readval/mega_amp_rtd_readval.ino)