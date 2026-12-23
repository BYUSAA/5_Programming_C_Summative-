# Repository structure

The repository has one root README, shared development tooling and five independent project directories.

## Root-level directories

| Path | Purpose |
|---|---|
| `.github/workflows/` | GitHub Actions build, test, Arduino compile, PowerShell syntax check and evidence generation |
| `.vscode/` | Editor extension recommendations |
| `Project_1_Arduino_Occupancy/` | Arduino sketch, Wokwi source, wiring documentation, manual tests and screenshots |
| `Project_2_Linux_Monitoring/` | Bash entry point, shell libraries, configuration, runtime/sample reports and logs, tests |
| `Project_3_Student_Records/` | C headers/source, sample database, academic report samples, tests and Makefile |
| `Project_4_Sales_Management/` | C headers/source, sample transactions, sales report samples, tests and Makefile |
| `Project_5_Document_Analyzer/` | C headers/source, sample documents, report examples, tests and Makefile |
| `docs/` | Requirement mapping, development instructions, testing records, evidence and presentation materials |
| `evidence/screenshots/` | CI-rendered output images and space for genuine Surface/Tinkercad screenshots |
| `evidence/demo video/` | Silent automated preview plus the student's own individual presentation recording |
| `tools/windows/` | PowerShell launcher and screenshot folder helper |
| `tools/` | Evidence-generation and other repository utilities |

## Project-local conventions

- `src/` contains executable source code.
- `include/` contains C public headers.
- `lib/` contains reusable shell libraries for Project 2.
- `data/sample/` and `input/sample/` hold committed fictional fixtures.
- `data/runtime/`, `logs/runtime/`, `reports/generated/` and `build/` are generated locally and ignored by Git.
- `tests/` contains unit/integration checks and test fixtures.
- `documentation/` explains design decisions and implementation details.
- `screenshots/` is reserved for genuine project-level captures; the central evidence folder provides a single index.

## Evidence provenance

Files beginning `project2_`, `project3_`, `project4_`, and `project5_` under central screenshots are rendered from actual CI program output. They are not screenshots from the student's Surface. The Project 1 wiring artwork is a generated mockup from the Wokwi diagram, not a live Tinkercad screenshot.
