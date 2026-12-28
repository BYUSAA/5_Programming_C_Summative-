#!/usr/bin/env python3
"""Build the full Programming C Summative report from the current verified run."""
import os, re
from datetime import datetime, timezone
from pathlib import Path
from docx import Document
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn

root=Path(__file__).resolve().parents[1]
out=root/"docs/final_submission/Programming_C_Summative_Report.docx"
log=root/"docs/test_results.md"
run=os.environ.get("GITHUB_RUN_ID","")
source=os.environ.get("GITHUB_SHA","")
evidence=os.environ.get("EVIDENCE_COMMIT","")
repo="https://github.com/BYUSAA/5_Programming_C_Summative-"
video="https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing"
wokwi="https://wokwi.com/projects/484587573021609985"
if not run.isdigit(): raise SystemExit("GITHUB_RUN_ID must be numeric")
for name,value in (("GITHUB_SHA",source),("EVIDENCE_COMMIT",evidence)):
    if not re.fullmatch(r"[0-9a-f]{40}",value): raise SystemExit(f"{name} must be a 40-character SHA")

def hyperlink(p,label,url):
    rid=p.part.relate_to(url,"http://schemas.openxmlformats.org/officeDocument/2006/relationships/hyperlink",is_external=True)
    h=OxmlElement("w:hyperlink"); h.set(qn("r:id"),rid)
    r=OxmlElement("w:r"); pr=OxmlElement("w:rPr")
    c=OxmlElement("w:color"); c.set(qn("w:val"),"0563C1"); pr.append(c)
    u=OxmlElement("w:u"); u.set(qn("w:val"),"single"); pr.append(u); r.append(pr)
    t=OxmlElement("w:t"); t.text=label; r.append(t); h.append(r); p._p.append(h)

def bullet(doc,text):
    p=doc.add_paragraph(style="List Bullet"); p.paragraph_format.space_after=Pt(2); p.add_run(text)

def table(doc,headers,rows):
    t=doc.add_table(rows=1,cols=len(headers)); t.style="Light Shading Accent 1"; t.autofit=True
    tr=t.rows[0]._tr.get_or_add_trPr(); h=OxmlElement("w:tblHeader"); h.set(qn("w:val"),"true"); tr.append(h)
    for i,value in enumerate(headers):
        cell=t.rows[0].cells[i]; cell.text=value
        sh=OxmlElement("w:shd"); sh.set(qn("w:fill"),"17365D"); cell._tc.get_or_add_tcPr().append(sh)
        for r in cell.paragraphs[0].runs: r.bold=True; r.font.size=Pt(8); r.font.color.rgb=RGBColor(255,255,255)
    for values in rows:
        row=t.add_row(); row._tr.get_or_add_trPr().append(OxmlElement("w:cantSplit"))
        for i,value in enumerate(values):
            row.cells[i].text=str(value)
            for p in row.cells[i].paragraphs:
                p.paragraph_format.space_after=Pt(1)
                for r in p.runs: r.font.size=Pt(8)
    doc.add_paragraph()

def note(doc,title,text):
    t=doc.add_table(rows=1,cols=1); t.style="Table Grid"; c=t.cell(0,0)
    sh=OxmlElement("w:shd"); sh.set(qn("w:fill"),"FFF2CC"); c._tc.get_or_add_tcPr().append(sh)
    p=c.paragraphs[0]; r=p.add_run(title); r.bold=True; r.font.color.rgb=RGBColor(23,54,93)
    c.add_paragraph(text); doc.add_paragraph()

d=Document()
s=d.sections[0]; s.top_margin=Inches(.65); s.bottom_margin=Inches(.65); s.left_margin=Inches(.75); s.right_margin=Inches(.75)
n=d.styles["Normal"]; n.font.name="Aptos"; n.font.size=Pt(9); n.font.color.rgb=RGBColor(45,51,59); n.paragraph_format.space_after=Pt(4)
for name,size,color in [("Title",27,"17365D"),("Heading 1",17,"17365D"),("Heading 2",12,"1F4E79")]:
    st=d.styles[name]; st.font.name="Aptos Display"; st.font.size=Pt(size); st.font.bold=True; st.font.color.rgb=RGBColor.from_string(color)
h=s.header.paragraphs[0]; h.text="PROGRAMMING C SUMMATIVE  |  TECHNICAL REPORT"; h.alignment=WD_ALIGN_PARAGRAPH.RIGHT
for r in h.runs: r.font.size=Pt(7); r.font.color.rgb=RGBColor(105,114,125)
f=s.footer.paragraphs[0]; f.text=f"Byusa M Martin De Poles  |  CI run #{run}"; f.alignment=WD_ALIGN_PARAGRAPH.CENTER
for r in f.runs: r.font.size=Pt(7); r.font.color.rgb=RGBColor(105,114,125)

# Cover
p=d.add_paragraph(); p.paragraph_format.space_before=Pt(80); p.alignment=WD_ALIGN_PARAGRAPH.CENTER
r=p.add_run("PROGRAMMING C\nSUMMATIVE ASSESSMENT"); r.bold=True; r.font.size=Pt(27); r.font.color.rgb=RGBColor(23,54,93)
p=d.add_paragraph(); p.alignment=WD_ALIGN_PARAGRAPH.CENTER; p.add_run("Technical Report and Implementation Summary").font.size=Pt(15)
p=d.add_paragraph(); p.alignment=WD_ALIGN_PARAGRAPH.CENTER; p.paragraph_format.space_before=Pt(24)
for line in ["Student: Byusa M Martin De Poles","Student ID: 811201785","Assessment value: 30 points","Five practical projects and one individual presentation criterion",f"Generated: {datetime.now(timezone.utc):%d %B %Y, %H:%M UTC}"]:
    p.add_run(line+"\n")
p=d.add_paragraph(); p.alignment=WD_ALIGN_PARAGRAPH.CENTER; p.paragraph_format.space_before=Pt(20); hyperlink(p,"Public GitHub repository",repo)
p=d.add_paragraph(); p.alignment=WD_ALIGN_PARAGRAPH.CENTER; hyperlink(p,"Individual demonstration video (Google Drive)",video)
d.add_page_break()

d.add_heading("Executive Summary",1)
d.add_paragraph("This report documents five individual programming projects: an Arduino occupancy monitor, a Bash system-health manager, a C student academic-records system, a C sales-processing system and a POSIX-threaded document analyzer. Together they address embedded I/O, shell scripting, structures, pointers, dynamic memory, manual algorithms, file persistence, function pointers, callbacks and concurrent file processing.")
d.add_paragraph("The repository separates the projects into independent folders with source code, headers or shell libraries, tests, supporting documentation and fictional sample data. Projects 3-5 use C11 and Make/GCC; Project 2 is modular Bash; Project 1 is an Arduino sketch with a Wokwi circuit.")
note(d,"Simulator requirement difference","The assignment brief specifies Tinkercad. The current repository circuit and link use Wokwi. These are different platforms. Obtain lecturer approval for Wokwi or reproduce and verify the circuit in Tinkercad if that simulator is mandatory.")
d.add_heading("Assessment Structure",2)
table(d,["Criterion","Points","Implementation and evidence"],[
["Project 1 - Smart Occupancy","5","Arduino sketch, Wokwi circuit, compile and diagram checks; live simulation remains manual."],
["Project 2 - Linux Monitoring","5","Bash menu, resource/process monitoring, logs, reports and tests."],
["Project 3 - Student Records","5","C structures, dynamic memory, CRUD, algorithms, analytics and persistence."],
["Project 4 - Sales Processing","5","Function pointers, callbacks, memory, manual algorithms and reports."],
["Project 5 - Document Analyzer","5","POSIX workers, keyword analysis, joins and per-file reports."],
["Presentation / Recording","5","10-15-minute individual demonstration and explanation."]
])
d.add_heading("Repository and Environment",2)
d.add_paragraph("Repository: "+repo)
d.add_paragraph("The C applications target GCC on Ubuntu or Ubuntu on WSL 2. Project 2 uses standard Linux utilities including ps, free, df, awk, hostname, uname and uptime. Project 1 targets Arduino Uno with LiquidCrystal.")

# Projects
d.add_heading("Project 1 - Smart Occupancy Monitoring and Access Control",1)
d.add_paragraph("The system models a facility with a maximum occupancy of 10. ENTRY and EXIT buttons change the count. A 16x2 LCD displays the number inside and available spaces. The green LED is on while capacity remains; the red LED is on at full capacity. The allowed occupancy range is 0-10.")
table(d,["Function","Arduino Uno connection"],[
["LCD RS / Enable","D12 / D11"],["LCD D4-D7","D5 / D4 / D3 / D2"],["ENTRY / EXIT","D7 / D8 to GND; INPUT_PULLUP"],["Green / red LEDs","D9 / D10 with 220-ohm resistors"],["Serial Monitor","9600 baud"]])
for x in [
"OccupancyRecord groups occupancy, capacity and accepted/rejected event counters. A pointer to the record is allocated using checked malloc().",
"Functions such as registerEntry(), registerExit(), validateEntry(), validateExit(), updateLedStatus() and updateOccupancyDisplay() use pointers to access/update the record.",
"DebouncedButton structures store stable state, last reading and change time. millis() implements 35 ms debounce and 250 ms periodic LCD refresh; delay() is not used.",
"Entry while full and exit while empty are rejected without changing the count. Serial output reports events and occupancy statistics.",
"The occupancy record remains allocated for the embedded program lifetime. The sketch has no ordinary shutdown path; allocation failure is checked."
]: bullet(d,x)
d.add_heading("Verification boundary",2)
d.add_paragraph("CI validated the sketch and Wokwi diagram, source synchronization and Arduino Uno compilation. These checks do not prove live button, LCD, LED or Serial Monitor behavior. Those require manual operation and observation. Current Wokwi project: "+wokwi)

d.add_heading("Project 2 - Linux System Health and Resource Monitoring Manager",1)
d.add_paragraph("The menu controller is Project_2_Linux_Monitoring/scripts/system_monitor.sh. It sources reusable modules from lib/ and provides system information, CPU, memory, disk, process search, safe process termination, report generation, activity history, log clearing and system-log inspection.")
table(d,["Menu","Operation","Module"],[
["1","System identity, OS, kernel, date/time, uptime","system_info.sh"],["2","CPU sample, top processes, threshold","cpu_monitor.sh"],["3","Memory totals, availability, threshold","memory_monitor.sh"],["4","Mounted filesystem usage and warnings","disk_monitor.sh"],["5-6","Process search and guarded SIGTERM","process_manager.sh"],["7","Timestamped report in selected directory","report_generator.sh"],["8-9","View and confirmed log clearing","activity_logger.sh"],["10","Journal/readable system-log inspection","system_log_viewer.sh"]])
for x in [
"CPU use is calculated from two /proc/stat samples. Memory uses free; disk uses df; processes use ps. Default CPU, memory and disk thresholds are 80%, 80% and 85%.",
"Menu choices and thresholds are validated. Missing commands, unavailable process IDs, unreadable logs and non-writable report directories are handled with messages.",
"Termination refuses root-mode operation, protects critical/self PIDs, checks target ownership, displays the selected process and requires exact YES confirmation. SIGTERM only is sent.",
"Timestamped health reports contain system, CPU/process, memory and disk information. Activity history records monitoring and management events."
]: bullet(d,x)
d.add_paragraph("The integration suite exercises the actual menu, system information, CPU/memory/disk sampling, threshold validation, logs, system-log inspection, selected report paths, health-report generation and protected-process checks. Run as a normal user, not with sudo.")

d.add_heading("Project 3 - Student Academic Records and Performance Analytics",1)
d.add_paragraph("Student and Course structures represent identity/programme data and a student's course results. The menu supports student registration, listing, detail view, update, deletion, course registration, mark updates, performance view, search, sorting, analytics, saving and reloading.")
for x in [
"StudentDatabase owns a dynamically resized Student array; each student owns a dynamically resized Course array. Checked allocation/reallocation grows storage; deletion and cleanup release nested allocations.",
"Manual search supports ID, first name, last name and programme. Manual sorting supports ID, alphabetical name, average and programme; qsort() is not used.",
"A course passes at 50% of its maximum mark. Overall average is weighted: total marks obtained divided by total maximum marks, multiplied by 100.",
"Analytics include student/course totals, cohort weighted average, highest/lowest student average, pass/fail counts, average by course and students per programme.",
"Loading validates records and reconstructs nested allocations. Saving uses a temporary sibling file and atomic rename; corrupt/truncated records are rejected."
]: bullet(d,x)
d.add_paragraph("The fictional fixture has Ada Lovelace with 90/100 in CS101 and 42/60 in MA102 (82.50%), and Alan Turing with 76/100 in SE201 (76.00%). The cohort weighted average is 80.00%. Menu option 11 generates a live report.")
d.add_paragraph("Tests cover dynamic growth, memory ownership, CRUD, validation, weighted calculations, search/sort, analytics, save/reload and malformed-file handling.")

d.add_heading("Project 4 - Sales Transaction Processing and Analysis System",1)
d.add_paragraph("Each transaction stores unique ID, product, quantity, unit price, computed total and date. The menu supports CRUD, function-pointer operations, callback processing, search, manual sorting, reports, saving and loading.")
for x in [
"Menu option 5 dispatches a selected calculation through a sales_operation_t function pointer and operation table.",
"Menu option 6 passes transaction predicate callbacks into filtering/counting functions. Comparator callbacks drive manual sorting.",
"Calculations include total revenue, average transaction value, highest/lowest transaction and total units. Reports also support revenue for a selected product.",
"Transaction storage grows dynamically and is released on cleanup. Validation rejects duplicate IDs, invalid quantities/prices and invalid dates. Search/sort does not use qsort().",
"Database save/load uses validated records and safe temporary-file replacement."
]: bullet(d,x)
d.add_paragraph("The fictional sample fixture contains three Notebooks at 12.50 each and ten Pens at 1.25 each. Revenue is 50.00; average transaction is 25.00; 13 units were sold; Notebook revenue is 37.50.")
d.add_paragraph("Tests cover CRUD, validation, function-pointer dispatch, callbacks, manual search/sort, reporting, repeated report names, persistence and malformed-file handling.")

d.add_heading("Project 5 - Multi-threaded Document Search and Analysis System",1)
d.add_paragraph("The command-line application accepts a keyword and multiple text files. It creates one POSIX worker thread per input file using pthread_create(). Each worker analyzes its own file. The main thread joins every successfully created worker with pthread_join() before summarizing results.")
for x in [
"Matching is case-insensitive for ASCII text and counts non-overlapping keyword occurrences.",
"The application counts lines, occurrences and lines with at least one match. Matching line numbers are 1-based; a line is counted once even if it contains several occurrences.",
"Each worker writes a separate report containing input path, worker number, keyword, line count, occurrence count, matching-line count, line numbers and processing status.",
"Errors include invalid arguments, path/keyword limits, allocation failures, thread creation/join failures, missing/unreadable files, read errors and report-write failures. Other successfully created workers are still joined."
]: bullet(d,x)
d.add_paragraph('Example: ./build/document_analyzer "IoT" input/sample/document1.txt input/sample/document2.txt input/sample/document3.txt. The committed examples show 4, 2 and 1 occurrences. Live reports are written under reports/generated/.')
d.add_paragraph("Tests cover case-insensitive matching, exact counts/line numbers, multiple workers, no-match/missing-file handling, duplicate basenames, report writing and invalid arguments.")

d.add_heading("Automated Verification Record",1)
d.add_paragraph(f"Latest successful GitHub Actions run: #{run}. Tested source commit: {source}. Evidence publication commit: {evidence}.")
table(d,["Workflow job","Result","Scope"],[
["Linux build and integration","PASS","make check; strict C builds, Bash integration and source/diagram validation."],
["AddressSanitizer / UndefinedBehaviorSanitizer","PASS","C unit/integration suites with memory and undefined-behavior instrumentation."],
["Arduino Uno compile","PASS","Arduino CLI compile for arduino:avr:uno with LiquidCrystal."],
["Windows PowerShell validation","PASS","Parser checks for Windows helper scripts."],
["Evidence and report generation","PASS","CI output renders, automated preview and DOCX/PDF regeneration."]
])
p=d.add_paragraph(); p.add_run("Workflow: "); hyperlink(p,f"GitHub Actions run #{run}",f"{repo}/actions/runs/{run}")
p=d.add_paragraph(); p.add_run("Source commit: "); hyperlink(p,source,f"{repo}/commit/{source}")
p=d.add_paragraph(); p.add_run("Evidence commit: "); hyperlink(p,evidence,f"{repo}/commit/{evidence}")
d.add_heading("Evidence Provenance and Remaining Manual Work",1)
d.add_paragraph("CI terminal renders are created on GitHub-hosted runners, not on the student's Surface. The Project 1 wiring reference is generated from the Wokwi diagram and is not proof that the circuit was operated. The short silent automated preview is not the required 10-15-minute individual presentation.")
for x in [
"Operate the Project 1 simulator accepted by the lecturer and record initial state, accepted entry/exit, full capacity, rejected entry, zero occupancy, rejected exit and Serial Monitor behavior. Resolve the Tinkercad-versus-Wokwi difference.",
"Run Projects 2-5 in the student's Ubuntu/WSL environment and review screenshots against the features they are claimed to demonstrate.",
"Confirm the Google Drive presentation link opens for the lecturer and verify the recording is 10-15 minutes and contains the student's own explanations. This report includes the link but has not independently verified access, duration or contents.",
"Review screenshots/reports for hostnames, usernames, paths and other personal machine information before submission."
]: bullet(d,x)
p=d.add_paragraph(); p.add_run("Individual presentation video: "); hyperlink(p,"Open Google Drive recording",video)
d.add_heading("Conclusion and Submission",2)
d.add_paragraph("The repository contains the five technical implementations and automated checks for the tested paths. The strongest submission combines source code, successful CI records, observed manual executions and the individual presentation. Complete remaining manual checks and describe them accurately.")
d.add_paragraph("The assignment specifies an LMS file upload and accepts PDF, DOC and DOCX. Upload the final report in the assignment slot. Keep the GitHub repository public until the Registrar's Office publishes grades, as required by the brief.")
d.core_properties.title="Programming C Summative - Technical Report"
d.core_properties.subject="Five-project Programming C summative assessment"
d.core_properties.author="Byusa M Martin De Poles"
d.core_properties.comments=f"Generated from successful workflow run {run}; source {source}; evidence {evidence}. Manual simulator/presentation evidence remains separate."
out.parent.mkdir(parents=True,exist_ok=True); d.save(out)
date=datetime.now(timezone.utc).strftime("%d %B %Y")
log.write_text(f"""# Test results and verification record

## Latest successful automated run

**Result:** PASS  
**Workflow:** [GitHub Actions run #{run}]({repo}/actions/runs/{run})  
**Tested source commit:** [{source}]({repo}/commit/{source})  
**CI evidence commit:** [{evidence}]({repo}/commit/{evidence})  
Last successful automated verification: **{date}**.

| Job | Result | What was verified |
|---|---|---|
| Linux build and integration | PASS | make check, strict C11 builds, Bash integration and Arduino source/diagram validation. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C unit/integration checks under memory and undefined-behavior instrumentation. |
| Arduino Uno compile | PASS | Arduino CLI compile for arduino:avr:uno with LiquidCrystal. |
| Windows PowerShell validation | PASS | Parser validation of Windows helper scripts. |
| Evidence/report generation | PASS | CI output renders, automated preview and DOCX/PDF report refresh. |

## Project coverage

- **Project 1:** Sketch structure/pointer/allocation/timing checks, Wokwi diagram validation, source synchronization and Arduino Uno compilation. Live button, LCD, LED and Serial Monitor behavior is not verified by CI. The assignment asks for Tinkercad; the current project uses Wokwi.
- **Project 2:** Interactive menu, system information, CPU/memory/disk sampling, thresholds, process safety, activity logging, system-log inspection, selected report destinations and health-report generation.
- **Project 3:** C11 build, dynamic student/course arrays, CRUD, validation, weighted calculations, manual search/sort, analytics, persistence and malformed-file handling.
- **Project 4:** C11 build, transactions, validation, function-pointer dispatch, predicate/comparator callbacks, manual search/sort, reports, persistence and malformed-file handling.
- **Project 5:** C11/pthread build, case-insensitive search, occurrence/line counts, worker lifecycle/joins, per-file reports, no-match/missing-file handling and invalid arguments.

## Evidence provenance and remaining manual work

CI renders are produced on GitHub-hosted runners, not on the student's Surface. The Project 1 wiring image is generated from the Wokwi diagram, not from a live simulator. The short automated preview is not the 10-15-minute individual presentation.

Remaining manual work: resolve the Tinkercad/Wokwi simulator requirement; operate and record the accepted simulator; review personal screenshots; personally demonstrate Projects 2-5; and verify the Drive presentation's access, duration and contents.

Presentation link: [Google Drive demonstration video]({video}). The link is included in the report and README files but has not been independently verified for access or recording length.

A successful CI run verifies only the paths exercised on GitHub runners. It does not guarantee a grade or replace the required manual demonstration and presentation.
""",encoding="utf-8")
doc=Document(out)
body="\n".join(p.text for p in doc.paragraphs)+"\n"+"\n".join(c.text for t in doc.tables for row in t.rows for c in row.cells)
for term in ["Project 1 - Smart Occupancy","Project 2 - Linux System Health","Project 3 - Student Academic","Project 4 - Sales Transaction","Project 5 - Multi-threaded",run,source,evidence]:
    if term not in body: raise SystemExit("Missing report content: "+term)
print("Generated current submission report for workflow run "+run)
