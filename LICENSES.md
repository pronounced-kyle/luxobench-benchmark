# Licenses and attribution

[Back to the benchmark](README.md).

The materials are freely accessible to download. Existing license notices remain
with their respective files; public availability does not replace those terms.
This repository adds no blanket license to the supplied hardware designs,
engineering documents, models, or renders.

- **Fable 5.1 / Luma:** its Python package declares MIT in `software/pyproject.toml`
  inside the archives. The YuNet face-detection model retains its upstream
  [MIT notice](models/fable-5.1/LICENSE-YuNet.txt), also bundled with the model.
- **GPT-6 Astra / Luma Mini:** the software's MIT license is included in
  `luma-real/software/LICENSE`. The render font retains the SIL Open Font License
  in `luma-real/render/source/FONT-LICENSE.txt`. Third-party dependencies retain
  their own licenses.
- **Grok 4.6 / LUNA:** the supplied engineering assets do not specify a separate
  license. The original outputs retain their authorship. The additional Blender
  model and animation are credited to GPT-6 Astra and are not part of Grok's
  original submission or validated manufacturing output.
- **GPT-6.3 Astra / Luma** includes M5Stack UIFlow2 2.5.5. The full and software
  archives include notices for M5Stack, MicroPython and ESP-IDF in
  `Luma/tools/vendor/`. The offline viewer in the full build includes the
  Three.js MIT license in `Luma/preview/index.html`.
- **Opus 5.5 / LUMA:** the supplied source does not specify a license for its
  firmware, hardware design, documentation or render. ESP-IDF and the components
  listed in `firmware/dependencies.lock` retain their own licenses; the merged
  firmware image contains code from them. Supplier 3D models are not included;
  geometry derived from them keeps its owners' terms.

Read each model's README and the included notices before redistributing or reusing
material. Model names and marks belong to their respective owners.
