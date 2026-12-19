# BPA screening bench

Open **BPA-3D.html** in a WebGL browser to run the interactive Arduino and UV detector simulation offline. Rotate the bench, adjust the sample and compare the LEDs for a BPA spike and an interfering absorber.

![Bench preview](preview.png)

- **BPA.html** simulates detector noise and repeated measurements.
- **BPA-upgrade.html** compares averaging and hypothetical selective extraction.
- **BPA-model.zip** contains the open bench OBJ and MTL for import into Blender.

The model uses illustrative parameters. Single-wavelength absorption cannot confirm BPA identity or drinking-water safety. The geometry and wiring are conceptual.

## Rebuild

Run `node build.cjs` with Node.js to regenerate the 3D HTML and OBJ/MTL from bench.template. Repackage the two model files into BPA-model.zip after geometry edits. Three.js is included under the MIT license in THREE-LICENSE.txt.

## Arduino Uno firmware

Open [BPA_Detector.ino](Arduino/BPA_Detector/BPA_Detector.ino) in Arduino IDE, select Arduino Uno and upload. Connect a conditioned detector output that increases with light to A0 (0 to 5 V, common ground). Connect D8 to the red LED and D9 to the green LED, each through its own 330 ohm resistor to the anode, with cathodes grounded. The sketch does not drive the UV source.

Open Serial Monitor at 9600 baud. Send **B** with the water blank in place. Replace it with the sample and send **M**. Repeat B after reset or any change in optical conditions. Each command averages 32 readings. LEDs retain the last result until the next command. Both off means no valid result.

Red means absorbance above 0.005 and green means below or equal. This example threshold differs from the 3D demo's fixed 9-count drop. Measure the dark offset and set DARK before use. Validate the threshold with repeated blanks and standards. The apparent BPA equivalent assumes all absorption is from BPA at 278 nm in a 1 cm cell. Neither LED confirms BPA presence, absence or water safety.
