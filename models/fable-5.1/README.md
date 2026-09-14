# Luma — Fable 5.1

[← Benchmark](../../README.md) · [Prompt](../../prompt/README.md) · [Preview video](../../media/claude.mp4)

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

Source snapshot: September 11, 2026. Packaged for [Luxobench](https://luxobench.com).

A Raspberry Pi 3 A+ drives a 2-inch face, camera, two servo axes and two LED rings
on a weighted telescoping stand. The Blender video previews the final proposed
build. Its motion is scripted; a physical build has not been validated in these
source materials. Fable 5.1 is the model attribution supplied for Luxobench.

## Preview and download

Open a file below to review its GitHub page. For ZIP archives or other binary
files, use **Download raw file** on that page to save the file. GitHub previews
the PDF, text and table formats it supports; ZIP contents are listed below.

| File | Contents |
| --- | --- |
| [All build files](all-files.zip) | Complete curated project: instructions, parts, software, Blender generator and demo video. |
| [Build guide](build-guide.html) | Illustrated assembly manual, with a dated parts snapshot notice. |
| [Parts table](bom.csv) | All 18 purchase lines in a spreadsheet-friendly format. |
| [Parts data](parts.json) | Parts, quantities, product links and estimates as JSON. |
| [Software](software.zip) | Application, setup, configuration, tests and face-detection model. |
| [Render source](render-source.zip) | Blender generator, animated face frames, timeline and supporting software. |
| [Model license](LICENSE-YuNet.txt) | License for the bundled YuNet face-detection model. |

After downloading an archive, extract it and start with the included build
instructions. The HTML build guide can be downloaded and opened in a browser.

## Build and buy

- `docs/luma-assembly-manual.html`: original illustrated assembly manual.
- `docs/BOM.md`, `docs/BUILD.md`, `docs/WIRING.md`: original detailed instructions.
- `bom.csv` and `parts.json`: all 18 purchase lines, with direct product links.
- `software/`: application, hardware setup, simulator, example config and tests.
- `render/`: Blender scene generator, animated face frames and timeline.
- `render/luma-render.mp4`: 10-second, 720 × 1080 preview at 24 fps (full archive).

Parts total: **$231.86 before tax and shipping** using September 11, 2026 prices.
The original estimate was 2–5 days for parts, plus about 3 hours assembly and
software setup. Prices, stock counts and delivery dates in the original docs are
historical. Check the retailer for your current total and delivery destination.

Original documents are retained as a dated snapshot. Read their hardware checks,
calibration and known limitations before assembling or powering a build.

## What is included

`all-files.zip` contains the complete curated project described above.
`software.zip` contains the application and its tests, installer and model.
`render-source.zip` contains the scene, face frames, timeline and software needed
to regenerate them. Documentation in that archive explains the original render
workflow. Use `blender` from your installation if the example macOS path differs.

No saved `.blend` file is supplied by this source. The Blender script creates the
scene; its `--save` option saves a `.blend` while running the render. The shared
four-axis STEP concept is available separately on Luxobench; it is not CAD for
this final two-axis design and is not included in these build archives.
The `hardware/CONCEPT-DIMENSIONS.md` source compares the build with that concept.

Generated output frames, virtual environments, caches and local render logs are
omitted. All 240 small face-texture frames are included for scene regeneration.
Some software tests require a user-provided portrait through `LUMA_TEST_FACE`;
no personal photos are included.

## Licenses and provenance

The original Python package declares MIT in `software/pyproject.toml`.
The bundled YuNet ONNX model has its own upstream MIT notice at
`software/luma/models/LICENSE-YuNet.txt`; preserve it when redistributing the model.
See `UPSTREAM-SOURCES.md` for its official source. The supplied source does not
specify separate licensing terms for its hardware design, documentation or render.
