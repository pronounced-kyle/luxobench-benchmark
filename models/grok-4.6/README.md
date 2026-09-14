# LUNA — Grok 4.6

[← Benchmark](../../README.md) · [Prompt](../../prompt/README.md) · [Preview video](../../media/grok-astra.mp4) · [Original Grok preview](../../media/grok.mp4)

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

Created with Grok.

**Site preview:** the 3D model and animation shown on Luxobench were made by
**GPT-6 Astra**, based on Grok's final build files. See the separately credited
[Blender render package](astra-render/README.md). Missing mounting details are
visual approximations. The original Grok video remains in `all-files.zip`.

Supplied model output imported **September 13, 2026** for [Luxobench](https://luxobench.com).
The model label was supplied by the benchmark owner. The source contains no Git history
or reliable original pricing timestamp; import date is not a verified price date.

A Seeed XIAO ESP32-S3 Sense supplies the camera and controller. A 2.42-inch monochrome
OLED provides the face, two MG996R servos provide yaw and lean, an eight-LED ring provides
the light, and a printed body with rubber-band counterbalance provides the structure.
The source proposes a 144 mm base and approximately 280 mm assembled height.

## Parts and cost

**$166.85 before tax and shipping** is the model's displayed estimate: $130.85 for
12 Amazon purchase lines, $34 for the printed body, $2 of coin ballast, and $0 for
rubber bands assumed on hand. All 15 lines are in [bom.csv](bom.csv) and
[parts.json](parts.json). These are source estimates, not independently verified
prices, stock, variants or quotes. The printed-body link leads to a print service,
not a preconfigured kit checkout; manufacturing and shipping must be quoted there.

**Lead time: 3–8 days** from the source's printed-body estimate; its Amazon claim is
2-day Prime. The source estimates **about 4 hours of assembly** once prints arrive.
Delivery depends on supplier stock, service, destination and the selected shipping.
Additional tools, postage, pigtails/adapters or fabrication corrections may add cost.

### Household parts

The source assumes eight #64 rubber bands are already available, priced at $0.
Its eight US quarters contribute $2 total ballast value (M8 washers are an alternative).
They are household supplies, not retailer purchase links; replacing them can change cost.

## Review the deliverables

- [build-guide.html](build-guide.html): standalone reader with the original ten build steps,
  wiring table, print quantities, firmware notes, provenance and known discrepancies.
- [all-files.zip](all-files.zip): complete curated engineering package, source documents,
  firmware, geometry, scene components and the supplied 17-second product video/stills.
- [software.zip](software.zip): original Arduino sketch, flash notes and known limitations.
- [print-STLs.zip](print-STLs.zip): seven original STL files, print quantities and the
  original Python geometry generator. Ten physical printed pieces are specified.
- [scene-source.zip](scene-source.zip): original Three.js lamp scene and supporting React
  viewer/face components. This is an excerpt, not the original complete web application.
- [manifest.json](manifest.json): SHA-256 fingerprints of the allowlisted source files.
- [firmware/LUNA/LUNA.ino](firmware/LUNA/LUNA.ino): reviewable original firmware.
- [mechanical/prints](mechanical/prints): reviewable original geometry.

The 17-second 720 × 1080 product film is copied from `public/product/luna-portrait.mp4`
in the supplied output. It is a design visualization, not footage of working hardware.
No Blender file or video-generation workflow was supplied. The Three.js scene is a
separate interactive visualization; it is not claimed to reproduce that film.
The shared input STEP model and reference video remain in the benchmark's separate
[prompt package](../../prompt/README.md) and are not presented as Grok's manufacturing output.

## Known source limitations

- The camera code tracks the centroid of changes between grayscale frames. It does not identify people, faces, waves or thumbs-up gestures.
- The firmware stops processing camera frames while asleep. Consequently camera motion cannot wake it from its 45-second inactivity sleep; a serial or web command is needed.
- Step 9 describes a serial 'r' range sweep, but the supplied sketch has no 'r' handler. Its serial handlers are c, s, w and 1–4.
- The guide describes a six-wire ribbon but lists seven signals. The mechanical source includes solid drill/axle hints; STL fit, holes, servo mounting, load capacity and electrical behavior have not been validated.
- The optional underlight diffuser mentioned in the guide is not among the seven supplied STL files. Additional pigtails/adapters and some tools mentioned in the guide are not separate priced BOM lines.
- The displayed $166.85 total adds the 15 source line estimates once. The $2 ballast line is the total face value of eight quarters. An unused quantity-multiplying source helper would count that value eight times and return $180.85.

These observations are a source review, not an exhaustive engineering assessment.
The original engineering, firmware and source snippets remain byte-for-byte unchanged
in the bundles. No firmware compile, hardware build, electrical validation, load test,
printability validation or demonstrated gesture recognition is claimed.

## Reproduction and provenance

The benchmark archives were curated from an explicit filename allowlist without
launching the supplied app. ZIP entries use fixed timestamps and are checked.
The original firmware, geometry generator, scene excerpts, and source records
are included for inspection and reproduction; website packaging tools are separate.
The source STL generator uses `OUT = "/workspace/public/prints"`; choose an appropriate
output location in a working copy before running it. It is archived without alteration.

Platform/authentication/connector code, environment files, sessions, saved checkouts,
reference attachments, browser logs, screenshots and `.grok` metadata are excluded.
The source's Amazon affiliate cart helper is excluded. Public BOM links use direct
product pages without affiliate tags. The scene dependency summary records the source's
package versions, but no third-party dependency code or credential is bundled.
The local firmware AP password is a model-supplied default, not a private account credential.
The supplied source does not specify a separate license for these engineering assets.
