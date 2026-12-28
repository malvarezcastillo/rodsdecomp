# Upstream

- Source: https://github.com/intent-driven-dev/intent-driven-template/tree/1d57f2c292459767df95516733700b0c29f94c2b/openspec/schemas/intent-driven
- Repository: https://github.com/intent-driven-dev/intent-driven-template (Hari Krishnan, intent-driven.dev)
- Upstream schema: `intent-driven` (`openspec/schemas/intent-driven`)
- Commit: `1d57f2c292459767df95516733700b0c29f94c2b` (committed 2026-11-22)
- Vendored: 2026-11-25
- Licence: MIT, Copyright (c) 2026 Intent-Driven Template Contributors (see `LICENSE`, copied from the repository's `LICENSE.md`)
- Checked with OpenSpec 2.2.0: `openspec schema validate aiw-intent-driven` passes.

The template's copy is newer than the one in https://github.com/intent-driven-dev/openspec-schemas (last changed 2026-08-16), so the template is the upstream we follow.

## Changes

- Renamed the schema to `aiw-<name>` (directory and `name`), the prefix reserved for the archetype's managed files.
- The two mentions of the `architectural-decision-records` skill say "if installed": the template does not carry that skill.
- Left out the schema's `README.md`; this file and `STAGES.md` take its place.
- `templates/` copied unchanged.

Everything else, including the method and wording, is the authors'.

## Merging from upstream

On each release of the template, diff its `openspec/schemas/intent-driven/` against this directory, keep the changes above, and publish a new archetype version.
