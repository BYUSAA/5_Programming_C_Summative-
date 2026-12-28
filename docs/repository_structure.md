# Repository structure

The repository contains five independent assessment projects, shared documentation/tooling, project-specific screenshots and a shared evidence directory.

## Main directories

| Path | Purpose |
|---|---|
| `.github/workflows/` | GitHub Actions build/test, Arduino compile, Windows helper validation and evidence/report generation |
| `Project_1_Arduino_Occupancy/` | Arduino sketch, Wokwi project files, pin/circuit docs, manual test plan and screenshots |
| `Project_2_Linux_Monitoring/` | Bash menu controller in `scripts/`, shell libraries in `lib/`, configuration, sample/runtime logs and reports, tests and screenshots |
| `Project_3_Student_Records/` | C11 source/headers, sample student/course fixtures, generated report area, tests and screenshots |
| `Project_4_Sales_Management/` | C11 source/headers, sample transactions, generated report area, tests and screenshots |
| `Project_5_Document_Analyzer/` | C11 source/headers, sample text documents, report examples/generated area, tests and screenshots |
| `docs/` | Development guides, requirements mapping, test records, evidence index, submission material and presentation preparation |
| `evidence/screenshots/` | Shared assessment screenshot folder |
| `evidence/demo video/` | Google Drive video link documentation |
| `tools/` | Local checks, report/evidence helpers and Windows PowerShell scripts |

## Project-local conventions

- `src/` contains C or Arduino source.
- `include/` contains public C headers.
- Project 2's `scripts/` contains the executable menu controller; `lib/` contains reusable Bash functions.
- `data/sample/` and `input/sample/` contain committed fictional fixtures.
- `data/runtime/`, `logs/runtime/`, `reports/generated/` and `build/` are runtime/build locations and are ignored by Git.
- `tests/` contains unit and integration checks.
- `documentation/` records design, algorithms, file formats and error handling.
- Each project's `screenshots/` folder contains project-level captures; the shared evidence directory is a central index/location.

## Evidence provenance

A file's location or filename alone does not prove the feature it demonstrates. Open each image before citing it in the report. Keep personal Surface captures, live simulator captures and CI-generated renders clearly distinguished. Project 1's current circuit is Wokwi; the assignment brief names Tinkercad.
