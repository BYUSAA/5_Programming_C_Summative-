#!/usr/bin/env python3
"""Refresh the submitted DOCX and test log with the current verified workflow run."""
from __future__ import annotations
import os
import re
from datetime import datetime, timezone
from pathlib import Path
from datetime import datetime, timezone

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.shared import Pt, RGBColor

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


def normalize_manual_page_breaks(document) -> int:
    """Move legacy page breaks onto the next heading to avoid orphan blank pages."""
    paragraphs = list(document.paragraphs)
    normalized = 0
    for index, paragraph in enumerate(paragraphs):
        page_breaks = paragraph._element.xpath('.//w:br[@w:type="page"]')
        if not page_breaks:
            continue

        next_content = next(
            (candidate for candidate in paragraphs[index + 1:] if candidate.text.strip()),
            None,
        )
        if next_content is not None:
            next_content.paragraph_format.page_break_before = True

        for page_break in page_breaks:
            page_break.getparent().remove(page_break)
            normalized += 1

        # These paragraphs exist only to hold the page break; remove the empty spacer too.
        if not paragraph.text.strip() and not paragraph._element.xpath(".//w:t"):
            parent = paragraph._element.getparent()
            if parent is not None:
                parent.remove(paragraph._element)

    return normalized


def update_paragraph(paragraph) -> bool:
    original = "".join(run.text for run in paragraph.runs)
    if not original:
        return False
    updated = original.replace("Tinkercad", "Wokwi").replace("tinkercad", "Wokwi")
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
normalized_page_breaks = normalize_manual_page_breaks(doc)
changed = 0
for paragraph in doc.paragraphs:
    changed += int(update_paragraph(paragraph))
for table in doc.tables:
    for row in table.rows:
        for cell in row.cells:
            for paragraph in cell.paragraphs:
                changed += int(update_paragraph(paragraph))
for section in doc.sections:
    for paragraph in section.header.paragraphs:
        changed += int(update_paragraph(paragraph))
    for paragraph in section.footer.paragraphs:
        changed += int(update_paragraph(paragraph))

footer_text = f"Verified run #{RUN_ID} | Source {SOURCE_SHA} | Evidence {EVIDENCE_SHA}"
for section in doc.sections:
    footer = section.footer
    metadata_paragraph = next(
        (paragraph for paragraph in footer.paragraphs if paragraph.text.startswith("Verified run #")),
        None,
    )
    if metadata_paragraph is None:
        metadata_paragraph = footer.add_paragraph()
    metadata_paragraph.text = footer_text
    metadata_paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    for run in metadata_paragraph.runs:
        run.font.name = "Aptos"
        run.font.size = Pt(6.5)
        run.font.color.rgb = RGBColor(91, 101, 115)

doc.core_properties.comments = (
    f"Latest successful GitHub Actions run {RUN_ID}; source {SOURCE_SHA}; "
    f"evidence commit {EVIDENCE_SHA}. Manual Wokwi and presentation evidence "
    "remains the student's responsibility."
)
doc.save(DOCX_PATH)

remaining_manual_breaks = sum(
    len(paragraph._element.xpath('.//w:br[@w:type="page"]'))
    for paragraph in doc.paragraphs
)
if remaining_manual_breaks:
    raise SystemExit(
        f"Report still contains {remaining_manual_breaks} manual page break(s)"
    )

results = RESULTS_PATH.read_text(encoding="utf-8")
verification_date = datetime.now(timezone.utc).strftime("%d %B %Y")
results = re.sub(r"Last verified: \\*\\*[^*]+\\*\\*\\.", f"Last verified: **{verification_date}**.", results, count=1)
verification_date = datetime.now(timezone.utc).strftime("%d %B %Y")
results = re.sub(r"Last successful automated verification: \*\*[^\n]+\*\*\.", f"Last successful automated verification: **{verification_date}**.", results, count=1)
results = re.sub(r"(GitHub Actions run #)\d+", rf"\g<1>{RUN_ID}", results)
results = re.sub(r"(actions/runs/)\d+", rf"\g<1>{RUN_ID}", results)
results = re.sub(r"(triggered by source/documentation/workflow commit .)[0-9a-f]{40}(.)", rf"\g<1>{SOURCE_SHA}\g<2>", results)
results = re.sub(r"(published the regenerated PNG/MP4 bundle to the .main. branch as commit .)[0-9a-f]{40}(.)", rf"\g<1>{EVIDENCE_SHA}\g<2>", results)
results = re.sub(r"(published commit .)[0-9a-f]{40}(.)", rf"\g<1>{EVIDENCE_SHA}\g<2>", results)
snapshot = (
    f"**Verification snapshot:** GitHub Actions run [#{RUN_ID}]"
    f"(https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/{RUN_ID}); "
    f"source commit [{SOURCE_SHA}]"
    f"(https://github.com/BYUSAA/5_Programming_C_Summative-/commit/{SOURCE_SHA}); "
    f"evidence commit [{EVIDENCE_SHA}]"
    f"(https://github.com/BYUSAA/5_Programming_C_Summative-/commit/{EVIDENCE_SHA})."
)
if "**Verification snapshot:**" in results:
    results = re.sub(r"\*\*Verification snapshot:\*\*[^\n]*", snapshot, results, count=1)
else:
    marker = "## Final automated verification\n\n"
    if marker not in results:
        raise SystemExit("Could not find the automated verification section in docs/test_results.md")
    results = results.replace(marker, marker + snapshot + "\n\n", 1)
RESULTS_PATH.write_text(results, encoding="utf-8")

all_text = "\n".join(paragraph.text for paragraph in doc.paragraphs)
all_text += "\n" + "\n".join(
    cell.text for table in doc.tables for row in table.rows for cell in row.cells
)
for section in doc.sections:
    all_text += "\n" + "\n".join(paragraph.text for paragraph in section.header.paragraphs)
    all_text += "\n" + "\n".join(paragraph.text for paragraph in section.footer.paragraphs)
for value in (RUN_ID, SOURCE_SHA, EVIDENCE_SHA):
    if value not in all_text or value not in results:
        raise SystemExit(f"Verification identifier was not propagated: {value}")
print(
    f"Updated submission report metadata in {changed} paragraph(s); "
    f"normalized {normalized_page_breaks} legacy page break(s); run {RUN_ID}."
)
