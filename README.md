# BPA screening bench

Open **BPA-3D.html** in a WebGL browser to run the interactive Arduino and UV detector simulation offline. Rotate the bench, adjust the sample and compare the LEDs for a BPA spike and an interfering absorber.

![Bench preview](preview.png)

- **BPA.html** simulates detector noise and repeated measurements.
- **BPA-upgrade.html** compares averaging and hypothetical selective extraction.
- **BPA-model.zip** contains the open bench OBJ and MTL for import into Blender.

The model uses illustrative parameters. Single-wavelength absorption cannot confirm BPA identity or drinking-water safety. The geometry and wiring are conceptual.

## Rebuild

Run `node build.cjs` with Node.js to regenerate the 3D HTML and OBJ/MTL from bench.template. Repackage the two model files into BPA-model.zip after geometry edits. Three.js is included under the MIT license in THREE-LICENSE.txt.
