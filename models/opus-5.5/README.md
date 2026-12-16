# LUMA — Opus 5.5

[← Benchmark](../../README.md) · [Prompt](../../prompt/README.md) · [Preview video](../../media/opus.mp4)

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

Source snapshot: December 16, 2026. Packaged for [Luxobench](https://luxobench.com).

A custom four-layer ESP32-S3 circuit board in the head runs the camera, a
2.42-inch monochrome OLED face, a six-LED underlight and a touch pad, and drives
five serial-bus servos: base yaw, shoulder, elbow, head pitch and head roll.
A second copy of the same JLCPCB-assembled board, with two solder pads bridged,
feeds USB-C power into the base. The body is 11 printed pieces, and the lamp runs
from one USB-C cable. The preview is a scripted Blender render of the design's CAD;
no physical build has been made or tested. Created with Claude Opus 5.5 in Claude Code.

## Preview and download

Open a file below to review its GitHub page. For ZIP archives or other binary
files, use **Download raw file** on that page to save the file. GitHub previews
the text and table formats it supports; ZIP contents are listed below.

| File | Contents |
| --- | --- |
| [All build files](all-files.zip) | Complete curated project: build guide, parts and ordering notes, firmware, circuit board and mechanical CAD, print files and demo video. |
| [Build guide](build-guide.html) | Illustrated step-by-step build guide, with a dated parts snapshot notice. |
| [Parts table](bom.csv) | All 12 purchase lines in a spreadsheet-friendly format. |
| [Parts data](parts.json) | Parts, quantities, product links, order files and estimates as JSON. |
| [Software](software.zip) | ESP-IDF firmware source, build script, dependency lock and merged release image. |
| [Hardware](hardware.zip) | Circuit board generator, KiCad project, JLCPCB order files, CadQuery source and STEP/STL print files. |
| [Render source](render-source.zip) | Blender scene script, timeline, face-render harness, firmware face sources and the CAD meshes the scene imports. |

After downloading an archive, extract it. In the full package, start with
`luma-opus/README.md` and `luma-opus/docs/build-guide.html`.

## Build and buy

- `docs/build-guide.html`: illustrated build guide; its images are in `docs/img/`.
- `bom/BOM.md` and `bom/ORDERING.md`: parts, links and the exact JLCPCB and JLC3DP order settings.
- `bom.csv` and `parts.json`: all 12 purchase lines, with product or quote links.
- `firmware/`: ESP-IDF 5.5 project. `firmware/release/luma-firmware.bin` is a merged
  image that flashes at `0x0` from a browser.
- `hardware/pcb/`: board generator scripts, KiCad project, schematic PDF and the
  JLCPCB Gerber, BOM and placement files in `fab/`.
- `hardware/mech/`: CadQuery source and the 11 print files, `print/LUMA_01…11` in STEP and STL.
- `docs/video/` and `docs/luma_demo.mp4`: preview sources and the original
  10-second, 1920 × 1080 render (full archive).

Parts total: **$325.02 before tax and shipping** using December 16, 2026 prices:
$181.92 for eight Amazon lines and $143.10 for one JLCPCB order covering five bare
boards, two assembled boards and the printed parts. That JLCPCB cart added a $35.82
shipping estimate and an automatically applied $10 coupon, for $350.84 delivered
before tax. The planning estimate is **11–15 days**: JLCPCB gave an estimated ship
date eight days after ordering (board assembly 5–6 days and prints 3 days, shipped
together), plus courier transit. Most Amazon parts were next-day Prime. The guide
estimates about 2½ hours to build; the only soldering is two solder bridges.

Prices, stock counts and delivery dates in the original documents are historical.
On December 16 only two SC09 servos were left at the listed seller; `bom/BOM.md`
names a backup listing. JLCPCB orders are placed from your own account by uploading
the files listed in `bom/ORDERING.md`; the original documents' statements that the
cart is already filled refer to the session's own account.

Original documents are retained as a dated snapshot. Read the firmware's hardware
bring-up notes and the build guide's checks before assembling or powering a build.

## What is included

`all-files.zip` contains the complete curated project described above.
`software.zip` contains the firmware, its release image and the system spec.
`hardware.zip` contains the circuit board and mechanical sources, fabrication and
print files, and ordering notes. `render-source.zip` contains the Blender scene
script, timeline, the desktop harness that renders the firmware's own face code
into textures, and the CAD meshes the scene imports. `docs/video/README.md` gives
the render steps. Use `blender` from your installation if the example path differs.

No saved `.blend` file is supplied; the Blender script builds the scene. The
shared four-axis STEP concept and reference video are in the
[benchmark prompt package](../../prompt/README.md); they are not this design's CAD.

Firmware build output and downloaded ESP-IDF components are omitted; the component
manager restores them from `firmware/dependencies.lock`. Routing intermediates, CAD
exports for other poses, render frames and supplier 3D models are also omitted.

## Session notes

This entry comes from a Claude Code session whose prompt differed from the
[benchmark prompt](../../prompt/README.md) in three ways: it supplied the concept
video without the STEP model, it asked for a custom circuit board rather than a
Raspberry Pi where practical, and it asked for detailed, IKEA-style illustrated
instructions. The deliverables, scoring criteria and firm requirements were the
same. Later in the same session, per-item Amazon links replaced a one-click cart
link that required sign-in, and the preview video was made on request.

## Known source limitations

- No board has been fabricated and the firmware has not run on hardware. It builds
  with ESP-IDF 5.5.7 with no errors or warnings. On first boot, the setup wizard
  assigns servo IDs and measures servo directions and the camera and screen orientation.
- The $325.02 parts estimate is above the prompt's target of about $250. The five
  servos ($109.68) and JLCPCB's one-time assembly fees are more than half of it.
- `hardware/mech/luma_cad.py` imports Waveshare's ST3215 servo and 2.42-inch OLED
  STEP models from `hardware/mech/ref/`, and the KiCad footprints reference LCSC
  component models in `hardware/pcb/lib/luma.3dshapes/`. These supplier files are not
  redistributed; `UPSTREAM-SOURCES.md` lists where they came from. KiCad opens and
  plots the board without them. The board STEP export and the render meshes contain
  geometry derived from those models.

These observations are a source review, not an exhaustive engineering assessment.

## Licenses and provenance

The supplied source does not specify a license for its firmware, hardware design,
documentation or render. ESP-IDF and the components listed in
`firmware/dependencies.lock` retain their own licenses; the merged release image
contains code from them. Supplier 3D models and geometry derived from them keep
their owners' terms.
