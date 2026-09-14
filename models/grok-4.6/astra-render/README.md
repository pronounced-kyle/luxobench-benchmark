# Grok 4.6 LUNA — 3D model and animation by GPT-6 Astra

The 3D model assembly and animation in this folder were created by **GPT-6 Astra**
from the final **Grok 4.6** build's STL files, parts list, and firmware. This is an
independent addition made after the Grok submission, not Grok's original one-shot
render or evidence of working hardware. The original Grok files and preview
remain in the [original submission archives](../README.md).

The assembly is approximate: missing mounts, component geometry, and movement
are visual interpretations. The 10-second portrait preview is 720 × 1080 at
24 fps. It shows scripted base yaw, monochrome expressions, and an underlight;
no hand or human appears.

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

## Files

- [Animation](../../../media/grok-astra.mp4): the independent H.264 preview.
- [scene.blend](scene.blend): the self-contained, editable Blender scene with
  baked animation. Opening it does not require running scripts. Saved file-browser
  directory metadata has been made generic for publication; geometry and animation
  are unchanged.
- [source.zip](source.zip): scene construction, firmware-style face rasterizer,
  rendering and encoding scripts, desk environment, seven unchanged final Grok
  STL files, this README, and both manifests.
- [video-manifest.json](video-manifest.json): video metadata, validation results,
  and SHA-256 hashes for the published animation and scene.
- [source-manifest.json](source-manifest.json): original STL hashes and provenance.

Intermediate frames, preview stills, logs, caches, and backups are excluded.

## What follows the final build

The rendered design uses the open 144 mm base, paired 118/108 mm printed arm
links, two elbow drums, and 118 × 42 mm head with its two 22 mm shell halves.
It shows two MG996R servo proxies, rubber bands, visible wiring, coin ballast,
a centred camera, and an eight-LED ring beneath the head. The original product
image's closed base, steel springs, and oversized display are not used.

The source STL vertex geometry is retained in the Blender file. Render modifiers
union overlapping shell surfaces at 0.2 mm resolution and add small edge highlights;
the original STLs are unchanged. These are shading treatments, not repaired or
validated manufacturing files.

## Assembly interpretations

Grok did not supply a complete assembled CAD model. The pose, servo carrier,
rubber-band anchors, wrist attachment, component details, and black display
backing are illustrative placements, not additional engineered deliverables.
The camera boss in the source faces the shell cavity and its claimed hole is
solid; the render adds the intended forward-facing camera lens as a proxy.

The specified 2.42-inch, 128 × 64 OLED implies an approximately 55 × 27.5 mm
active display. It appears centred in a wider black surround, with slight
masking by the source's 100 × 26 mm bezel aperture. Grok's source does not
provide that mounting adaptation. Exact supplier component geometry was not
supplied; electronic components are visual proxies.

Only base yaw is animated. The incomplete parallelogram and alleged passive
head levelling are not depicted as validated mechanisms. The underlight's
brightness is illustrative, not measured photometry. No firmware execution,
physical build, electrical validation, or printability validation is claimed.

## Reproduce

Created with Blender 5.2.1 LTS, Cycles, and a Metal GPU. The renderer selects a
supported GPU backend and can fall back to CPU. Encoding requires Python 3,
FFmpeg, and FFprobe.

Extract `source.zip` and run from its root directory to rebuild the scene and
render the animation:

```sh
blender -b --python source/build_scene.py
blender -b --python source/render_animation.py -- preview
blender -b --python source/render_animation.py -- animation
python3 source/encode_animation.py
```

To render the downloaded scene without rebuilding, place `scene.blend` in that
directory and rename it to `luna-grok.blend`, then run the rendering and encoding
commands above. The scripts produce `luna-grok-animation.mp4`; the website hosts
the same bytes as `grok-astra.mp4`. The archive's published video manifest records
the website filenames; encoding a new render creates a fresh local manifest.

The desk environment comes from the existing Luxo project. Original engineering
assets retain their original authorship; this independent visualization does not
establish a license for those assets or add validated manufacturing deliverables.
