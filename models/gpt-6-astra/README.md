# Luma Mini — GPT-6 Astra

[← Benchmark](../../README.md) · [Prompt](../../prompt/README.md) · [Preview video](../../media/codex.mp4)

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

Source snapshot: September 11, 2026. Packaged for [Luxobench](https://luxobench.com).

A Raspberry Pi 4 controls a stock Waveshare two-axis pan/tilt camera kit. The
camera and directional LED move together; the small monochrome OLED faces
upward on the stationary rear platform. The build requires no custom printing,
drilling or soldering. The video is a scripted CGI preview; a physical prototype
has not been assembled or tested.

## Preview and download

Open a file below to review its GitHub page. For ZIP archives or other binary
files, use **Download raw file** on that page to save the file. GitHub previews
the PDF, text and table formats it supports; ZIP contents are listed below.

| File | Contents |
| --- | --- |
| [All build files](all-files.zip) | Complete curated project: build guide, engineering notes, parts, software, editable scene and demo video. |
| [Build guide](build-guide.pdf) | 20-page public edition covering the build and purchasing information. |
| [Parts table](bom.csv) | All six purchase lines in a spreadsheet-friendly format. |
| [Parts data](parts.json) | Parts, quantities, product links and estimates as JSON. |
| [Software](software.zip) | Python application, configuration, installer, service, commissioning tools and tests. |
| [Render source](render-source.zip) | Blender scene generator, desk assets, font, encoding scripts and supporting software. |
| [Editable Blender scene](scene.blend) | Saved visual model and animation, ready to open in Blender. |
| [File checksums](manifest.json) | File sizes and SHA-256 checksums for these downloads. |

After downloading an archive, extract it. In the full package, start with
`luma-real/README.md` and `luma-real/Luma-Mini-Build-Guide.pdf`.

## What is in the full package

- `MECHANICAL.md`, `ELECTRICAL.md`, `ACCEPTANCE.md` and `VALIDATION.md`: assembly,
  electrical design, commissioning criteria and validation notes.
- `design/`: mechanical and wiring diagrams, plus source references.
- `procurement/`: parts data, CSV and public purchasing notes.
- `software/`: application, hardware protocol, installation, configuration,
  service, commissioning tools and tests.
- `render/`: a 14-second, 1080 × 1620 video, still image, editable Blender scene,
  generator scripts, assets and render instructions.

There is no custom manufacturing CAD: this design uses the stock kit mechanism.
The Blender scene is a visual model. The shared concept lamp is a separate
reference and cannot be built from this kit's parts list.

## Cost and timing

Parts total: **$193.79 before tax, shipping and import charges**, using the
September 11, 2026 snapshot. The planning estimate is **1–3 weeks for US delivery
with express shipping**, then an afternoon for assembly, software installation
and commissioning. Confirm current prices, exact variants and delivery dates
with the retailers. The parts list specifies the US power-plug option.

## Licenses and provenance

Software retains its original MIT license in `luma-real/software/LICENSE`.
The bundled Liberation Mono font retains its SIL Open Font License in
`luma-real/render/source/FONT-LICENSE.txt`. Supplier firmware and third-party
dependencies retain their own licenses. Original engineering documents are
preserved as a dated snapshot; follow their hardware checks and commissioning
instructions before use.
