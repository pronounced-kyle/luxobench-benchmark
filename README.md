# Luxobench

Hardware design benchmark for leading AI models. One prompt asks each model to turn
a conceptual interactive desktop lamp into a parts list, build instructions, and
working software. Explore the comparison at [luxobench.com](https://luxobench.com).

> [!WARNING]
> These designs are what each model produced in one shot. They have not been built or tested. They may not work at all and could be dangerous to build or use. Do not attempt to build them unless you have the knowledge and experience to assess and address the risks.

## Start here

- [Read the full prompt and download the reference CAD and video](prompt/README.md).
- Choose a model below to review its files, then use **Download raw file** on a ZIP
  to save that build. No account or payment is required to download these files.
- To download the entire benchmark, use **Code → Download ZIP** above.

## Model responses

Models are listed newest first by public release date.

| Model | Released | Design | Parts estimate (USD) | Lead estimate | Files |
| --- | --- | --- | ---: | --- | --- |
| [GPT-6.3 Astra](models/gpt-6.3-astra/README.md) | 2026-12-11 | Luma | $157.16 | 1–2 weeks | [Build package](models/gpt-6.3-astra/all-files.zip) |
| [Opus 5.5](models/opus-5.5/README.md) | 2026-09-22 | LUMA | $325.02 | 11–15 days | [Build package](models/opus-5.5/all-files.zip) |
| [GPT-6 Astra](models/gpt-6-astra/README.md) | 2026-09-03 | Luma Mini | $193.79 | 1–3 weeks | [Build package](models/gpt-6-astra/all-files.zip) |
| [Fable 5.1](models/fable-5.1/README.md) | 2026-09-01 | Luma | $231.86 | 2–5 days | [Build package](models/fable-5.1/all-files.zip) |
| [Grok 4.6](models/grok-4.6/README.md) | 2026-08-12 | LUNA | $166.85 | 3–8 days | [Build package](models/grok-4.6/all-files.zip) |

Estimates exclude tax, shipping, and import charges. Fable 5.1 and GPT-6 Astra
prices are from September 11, 2026. Grok's undated estimates were imported
September 13, 2026. GPT-6.3 Astra uses the December 16, 2026 parts list with
Amazon substitutions. Opus 5.5 uses December 16, 2026 Amazon prices and JLCPCB
cart quotes. Both Astra delivery estimates assume US express shipping.
Check current prices and availability with the retailers.
No physical build has been validated or scored. The previews are generated animations.

## Grading rubric

| Criterion | Points |
| --- | ---: |
| Basic function: powers up | 30 |
| Functionality: movement, expressions, and tracking | 20 |
| Cost: ideally below $250 | 20 |
| Ease of assembly | 20 |
| Lead time: order to delivery | 10 |
| **Total** | **100** |

The [original prompt](prompt/README.md) preserves the exact criteria and requirements.
The concept CAD is a starting reference, not fabrication CAD for the final builds.
Each model folder documents its deliverables and known source limitations.
GPT-6.3 Astra received the concept video without the CAD file. See its
[submission notes](models/gpt-6.3-astra/README.md) for the prompt and sourcing differences.
Opus 5.5 also received the video without the CAD file; see its
[session notes](models/opus-5.5/README.md) for the prompt differences.

## Attribution and files

Grok 4.6's current site preview has an asterisk: its
[3D model and animation were made by GPT-6 Astra](models/grok-4.6/astra-render/README.md)
after the Grok submission. Missing mounting details are visual approximations.
Grok's original preview and original engineering output remain available separately.

This repository contains the public benchmark materials. File checksums are in
[manifest.json](manifest.json). Existing software and third-party licenses are
preserved; see [LICENSES.md](LICENSES.md) for scope and attribution. No blanket
license is added to the supplied engineering, documentation, or render assets.

By [Christian Keil](https://x.com/Pronounced_Kyle).
