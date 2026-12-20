# VibeLang port

Module: `evaluation/matched/catalogue/vibelang.py` (slug `vibelang`, KEY `vibelang`).

VibeLang is not an agentlanguages.dev entry. It joins by request, through the
same module interface and rules as the catalogue ports.

## Toolchain

- Source: https://github.com/smithersai/vibelang at
  `805dc4f74acd2c1b5457ab63716ac1e16490a93b` (main, 18 December 2026), the
  development compiler in `packages/compiler` (`vibelang` 0.1.0-dev.0).
  VERSION is recorded as `805dc4f7`. The npm `latest` tag still installs the
  legacy 0.0.x design, which the project tells users not to use.
- License: Apache-2.0 for the compiler package (the repository is MIT).
- Tool: `tools/VibeLang/compiler/bin/vibelang`, sha256
  `1844fca63178acc3cb936d9781473d351718358dbf03e0020765385bec5703cd`.
  Dependencies come from the package's own lockfile with `npm ci
  --ignore-scripts --omit=dev`: TypeScript 6.0.3 and four small packages.
- Type declarations: `@types/node` 26.6.12 in `tools/VibeLang/types`, so the
  driver's use of `process` type checks under `strict`.
- Size: 29 MB.

## Route (rule 7)

VibeLang is TypeScript with opt-in syntax plugins listed in
`vibe.config.json`. With no plugins it checks and emits with unmodified
TypeScript. The three plugins that exist (Effect syntax, proofs, Smithers
workflows) add nothing to integer and byte loops, and their repositories are
private during development. So the port is plain TypeScript, and the project
has no `vibe.config.json`, which the documentation describes as the stock
TypeScript setup.

The source is exactly the TypeScript entry's emitted `Suite.ts`. The only
difference from the TypeScript entry is the compiler: VibeLang type checks
the file and emits JavaScript, where the TypeScript entry is run by Node's
own type stripping.

## Build and launch

- Build (in the build folder): the module writes `tsconfig.json` (`target`
  es2024, CommonJS, `strict`, Node's declarations from the tools folder) and
  runs `node vibelang -p .`, which writes `suite.js`. About 1.8 s.
- Launch: `node suite.js <k> <inputs...>` with the `node` on PATH, the same
  Node 26.14.0 that runs the TypeScript entry. RUN_ENV is empty.
- The compiler declares `node >= 26.15.1` for the 26 line. It runs on 26.14.0
  without error; npm only warns.

## Check results

- `check vibelang --extra`: built in 1.8 s, 0 failing launches, 18580 answers
  checked, slowest launch 0.03 s (fletcher).

## Departures from the shared conventions

- None of its own: integers are JavaScript numbers and `/` is `Math.trunc`,
  as in the TypeScript and JavaScript entries. The study's values stay below
  2^53, so every answer is exact.

## Compiler bugs found

None.

## For a reviewer

- Token counts equal the TypeScript entry's, since the source is the same.
- With a `tsconfig.json` and no plugins, `vibelang` hands the build to the
  bundled TypeScript CLI. That is the documented behaviour, not a shortcut.
