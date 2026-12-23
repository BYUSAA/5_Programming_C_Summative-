#!/usr/bin/env python3
"""Refresh the submitted DOCX and test log with the current verified workflow run."""
from __future__ import annotations
import os
import re
from pathlib import Path
from docx import Document

ROOT = Path(__file__).resolve().parents[1]
DOCX_PATH = ROOT / "docs" / "final_submission" / "Programming_C_Summative_Report.docx"
RESULTS_PATH = ROOT / "docs" / "test_results.md"
RUN_ID = os.environ.get("GITHUB_RUN_ID", "")
SOURCE_SHA = os.environ.get("GITHUB_SHA", "")
EVIDENCE_SHA = os.environ.get("EVIDENCE_COMMIT", "")

if not RUN_ID.isdigit():
    raise SystemExit("GITHUB_RUN_ID must be numeric")
for label, value in (("GITHUB_SHA", SOURCE_SHA), ("EVIDENCE_COMMIT", EVIDENCE_SHA)):
    if not re.fullmatch(r"[0-9a-f]{40}", value):
        raise SystemExit(f"{label} must be a 40-character lowercase commit SHA")
if not DOCX_PATH.is_file() or not RESULTS_PATH.is_file():
    raise SystemExit("The current DOCX report and docs/test_results.md must exist")


def update_paragraph(paragraph):
    original = "".join(run.text for run in paragraph.runs)
    if not original:
        return False
    updated = original
    updated = re.sub(r"(GitHub Actions run )\d+", rf"\g<1>{RUN_ID}", updated)
    updated = re.sub(r"(PASS on run )\d+", rf"\g<1>{RUN_ID}", updated)
    updated = re.sub(r"(checked source commit was )[0-9a-f]{40}", rf"\g<1>{SOURCE_SHA}", updated)
    updated = re.sub(r"(as )[0-9a-f]{40}( on main)", rf"\g<1>{EVIDENCE_SHA}\g<2>", updated)
    if "The subsequent documentation-only commit triggered a run" in updated:
        updated = (
            f"The checked source commit for this verification was {SOURCE_SHA}. "
            f"After evidence generation, the publisher committed the regenerated PNG/MP4 "
            f"bundle as {EVIDENCE_SHA} to main. Main-branch workflow runs are serialized "
            "so only one publisher can update the binary evidence files at a time."
        )
    if "The concurrency fix is a CI reliability improvement" in updated:
        updated = (
            "The latest evidence publication completed successfully under the workflow-level "
            "concurrency guard. This prevents concurrent bot commits from racing on binary PNG/MP4 files."
        )
    if updated == original or not paragraph.runs:
        return False
    paragraph.runs[0].text = updated
    for run in paragraph.runs[1:]:
        run.text = ""
    return True


doc = Document(DOCX_PATH)
changed = 0
for paragraph in doc.paragraphs:
    changed += int(update_paragraph(paragraph))
for table in doc.tables:
    for row in table.rows:
        for cell in row.cells:
            for paragraph in cell.paragraphs:
                changed += int(update_paragraph(paragraph))
footer_text = f"Verified run #{RUN_ID} | Source {SOURCE_SHA} | Evidence {EVIDENCE_SHA}"
for section in doc.sections:
    footer = section.footer
    metadata_paragraph = next(
        (p for p in footer.paragraphs if p.text.startswith("Verified run #")),
        None,
    )
    if metadata_paragraph is None:
        metadata_paragraph = footer.add_paragraph()
    metadata_paragraph.text = footer_text
    metadata_paragraph.alignment = 1
    for run in metadata_paragraph.runs:
        run.font.name = "Aptos"
        run.font.size = __import__("docx").shared.Pt(6.5)
        run.font.color.rgb = __import__("docx").shared.RGBColor(91, 101, 115)

doc.core_properties.comments = (
    f"Latest successful GitHub Actions run {RUN_ID}; source {SOURCE_SHA}; "
    f"evidence commit {EVIDENCE_SHA}. Manual Tinkercad and presentation evidence "
    "remains the student's responsibility."
)
doc.save(DOCX_PATH)

results = RESULTS_PATH.read_text(encoding="utf-8")
results = re.sub(r"(GitHub Actions run #)\d+", rf"\g<1>{RUN_ID}", results)
results = re.sub(r"(actions/runs/)\d+", rf"\g<1>{RUN_ID}", results)
results = re.sub(r"(triggered by source/documentation/workflow commit .)[0-9a-f]{40}(.)", rf"\g<1>{SOURCE_SHA}\g<2>", results)
results = re.sub(r"(published the regenerated PNG/MP4 bundle to the .main. branch as commit .)[0-9a-f]{40}(.)", rf"\g<1>{EVIDENCE_SHA}\g<2>", results)
results = re.sub(r"(published commit .)[0-9a-f]{40}(.)", rf"\g<1>{EVIDENCE_SHA}\g<2>", results)
RESULTS_PATH.write_text(results, encoding="utf-8")

all_text = "\n".join(p.text for p in doc.paragraphs)
all_text += "\n" + "\n".join(cell.text for table in doc.tables for row in table.rows for cell in row.cells)
for value in (RUN_ID, SOURCE_SHA, EVIDENCE_SHA):
    if value not in all_text or value not in results:
        raise SystemExit(f"Verification identifier was not propagated: {value}")
print(f"Updated submission report metadata in {changed} paragraph(s); run {RUN_ID}.")
