# Luma — GPT-6.3 Astra

[← Benchmark](../../README.md) · [Prompt](../../prompt/README.md) · [Preview video](../../media/astra63.mp4)

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

December 16, 2026 submission for [Luxobench](https://luxobench.com/#astra63).

Luma turns its face toward you while the light stays on your work. An M5StackChan
K151 carries the camera, touchscreen, two servos and ESP32-S3. The face detector
runs locally. A separate U152 LED shines through the open space under a clear
four-inch stand. The design needs no soldering, drilling or 3D printing.

## Preview and download

Open a file to inspect it on GitHub. Use **Download raw file** to save an archive.

| File | Contents |
| --- | --- |
| [All build files](all-files.zip) | The guide, parts, engineering notes, software, interactive viewer, animation source and both videos. |
| [Build guide](build-guide.pdf) | 15 illustrated pages with checks, controls and a full-size placement pattern. |
| [Parts table](bom.csv) | Nine purchase lines with references A–I from the guide. |
| [Parts data](parts.json) | Quantities, product links, prices and timing assumptions. |
| [Software](software.zip) | K151 firmware image, MicroPython source, Mac installer, recovery instructions and tests. |
| [Render source](render-source.zip) | Blender scene, scene generator, compositing scripts and original music generator. |
| [Editable Blender scene](scene.blend) | The animated 3D pass of the widescreen film, with 300 frames at 30 fps. |
| [File checksums](manifest.json) | Sizes and SHA-256 hashes of these files. |

## What is in the full package

Extract the ZIP and open `Luma/README.md`. All paths below start in `Luma/`.

- `output/pdf/Luma.pdf` and `Parts.csv` use the same letters for the components.
- `design/Engineering.md` covers electrical connections, mechanical clearances,
  assumptions and the outstanding hardware tests.
- `Install.command`, `firmware/`, `tools/` and `tests/` contain the installation,
  application, backup and recovery tools and simulated checks.
- `preview/index.html` opens offline in a WebGL 2 browser. Drag to rotate the
  lamp or choose **Follow pointer** to try the tracking behavior.
- `output/Luma.mp4` includes the original soundtrack. `output/astra63.mp4` is
  the silent portrait version on the site. `motion/` includes the editable
  scene, animation and rebuild instructions.

## Cost and timing

The nine retail packages total **$157.16** before shipping, tax and import charges.
The December 16 US snapshot includes $106.85 from M5Stack and $50.31 from Amazon.
The price covers whole packs, including the spare risers, leads and mounting supplies.

Allow **1–2 weeks** for US delivery if all items are in stock and express shipping
is available for the battery-equipped robot. This planning estimate uses
[M5Stack's shipping policy](https://shop.m5stack.com/policies/shipping-policy)
and allows time for dispatch. Customs, holidays or shipping restrictions may add time.
Confirm current variants, prices, stock and delivery with the retailers.

The guide estimates **30–45 minutes of assembly**, plus charging and adhesive
waiting time. Set aside time for programming and calibration too. Bring a USB-C
Mac, a ruler, scissors and a clean cloth. The installer needs Python 3.10 or
newer and internet access on first use. The lamp then runs on USB power alone.

## Submission notes

The brief for this run included the concept video without the CAD file. It
asked for an illustrated guide, expressed a preference for a custom board and
assigned 20 points to cost without a dollar target. The design uses a
preassembled robot. A follow-up replaced the Walmart shopping links with
Amazon options. The parts list and guide reflect those substitutions.

The animation was made after the design run. It separates the robot into
layers for illustration. The K151 ships assembled and stays intact during
the build. The Blender scene illustrates the mechanism and supplies no
manufacturing dimensions. Tracking, light output, thermal behavior and cable
clearance still need physical tests.

## Licenses and provenance

The software archives include the M5Stack, MicroPython and ESP-IDF notices in
`Luma/tools/vendor/`. See `Luma/tools/README.md` for the original UIFlow2 2.5.5
release and image verification steps. The offline viewer includes the Three.js
MIT notice. The Mac font used for the widescreen titles is a system dependency.
