# Three-wavelength BPA screening bench

Open **BPA-3D.html** locally in a WebGL browser. Choose a sample, toggle molecularly imprinted polymer (MIP) extraction and press **Scan three wavelengths**. Rotate the model or use Explode to inspect the parts. The cutaway shows a simulated beam. The model is conceptual and the wiring is schematic.

![Bench preview](preview.png)

## Try these samples

With extraction enabled, the following results illustrate how the assumptions affect screening.

| Preset | Indicator | Interpretation |
| --- | --- | --- |
| Blank or trace (1 µg/L) | Green | Below threshold |
| BPA (10 µg/L) or mixture | Red | BPA-like signal |
| Flat background | Green | Equal absorption cancels |
| Mismatch | Yellow | Sloped spectrum fails the consistency check |
| Mimic | Red | False positive with zero BPA |

The simulated 100× volume ratio assumes 80% BPA recovery, 1% flat or sloped background recovery and 30% mimic recovery. The cartridge is a separate sample preparation step. Use a matched process blank that undergoes the same extraction as the sample. The Arduino reads the resulting extract directly. It does not apply a second enrichment factor.

## Arduino Uno firmware

Open [BPA_Detector.ino](Arduino/BPA_Detector/BPA_Detector.ino) in Arduino IDE with the Uno AVR core. It uses the bundled Wire library. The previous A0 sketch is available in commit 362ce32. The new version requires different hardware.

| Uno pin | Connection |
| --- | --- |
| D4, D5, D6 | Active-high enables for external 255, 278 and 310 nm constant-current drivers, respectively |
| D7 | Lid sensing contact to GND when closed, internal pull-up |
| D8, D9, D10 | Red, green and yellow indicator anodes through individual 330 ohm resistors, cathodes grounded |
| A4, A5 | SDA and SCL for a 5 V compatible ADS1115 module at 0x48, common ground |

Connect the conditioned UV photodiode signal to ADS1115 AIN0. Use a linear, increasing output within the supply rails and below 4.096 V. See the [ADS1115 datasheet](https://www.ti.com/lit/ds/symlink/ads1115.pdf). Use simulated inputs for initial bench tests. Never power UV LEDs directly from GPIO. Use default-off driver enables, a UV-tight enclosure and an independent hardware cutoff that removes driver power when opened. Software lid polling cannot provide that protection.

At 9600 baud, send **B** with the process blank and **M** with the sample. Each scan reads the dark offset then averages eight conversions for each wavelength. Repeat B after reset, a failed scan or a change of optical conditions. Yellow can also indicate invalid readings or a missing blank. Check Serial Monitor for details.

## Calibration limits

For each wavelength the sketch calculates A = log10(blank / sample) after dark subtraction. The demo subtracts half the sum of A255 and A310 from A278. Its synthetic BPA absorption ratios are [0.25, 1, 0.02], giving a corrected response of 0.865 and a channel difference of 0.23 per unit of BPA A278. Yellow takes priority if the measured difference deviates from 0.23 × corrected / 0.865 by more than 0.003 or if any absorbance or corrected result is below −0.005. Otherwise corrected values above 0.005 produce red.

These spectra, recovery rates and thresholds are illustrative. Calibrate each channel with measured process blanks, known standards, mixtures and likely interferents. Validate independently before interpreting results. Similar absorbers can fool the test. No indicator establishes BPA identity, absence or water safety.

## Project files

- **BPA.html** demonstrates single-channel noise.
- **BPA-upgrade.html** compares averaging and selective extraction.
- **BPA-model.zip** contains an open-bench OBJ and MTL for Blender.

Run `node build.cjs` to regenerate the 3D HTML and OBJ/MTL from bench.template, then `node test.cjs` to compare preset results with the sketch arithmetic translated into JavaScript. Repackage the OBJ and MTL after geometry edits. Three.js is included under the MIT license in THREE-LICENSE.txt.
