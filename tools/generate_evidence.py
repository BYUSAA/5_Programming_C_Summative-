#!/usr/bin/env python3
"""Generate reproducible terminal evidence and a silent demo-preview video.

The images are rendered from real program output captured by this CI run.
They are not screenshots of a student's desktop or of the Tinkercad simulator.
"""
from __future__ import annotations

import os
import pathlib
import shutil
import subprocess
import sys
import tempfile
import textwrap
import time
from typing import Mapping

from PIL import Image, ImageDraw, ImageFont

ROOT = pathlib.Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / "evidence"
SCREENSHOTS = EVIDENCE / "screenshots"
VIDEO_DIR = EVIDENCE / "demo video"
WIDTH, HEIGHT = 1440, 900


def load_font(size: int, bold: bool = False) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    candidates = [
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationMono-Bold.ttf" if bold else "/usr/share/fonts/truetype/liberation2/LiberationMono-Regular.ttf",
    ]
    for candidate in candidates:
        if pathlib.Path(candidate).exists():
            return ImageFont.truetype(candidate, size=size)
    return ImageFont.load_default()


def capture_command(
    command: list[str],
    *,
    cwd: pathlib.Path,
    env: Mapping[str, str] | None = None,
    input_text: str | None = None,
    timeout: int = 40,
) -> str:
    result = subprocess.run(
        command,
        cwd=cwd,
        env=dict(env or os.environ),
        input=input_text,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        timeout=timeout,
        check=False,
    )
    output = result.stdout or ""
    if result.returncode != 0:
        raise RuntimeError(
            f"Command failed ({result.returncode}): {' '.join(command)}\n{output[-4000:]}"
        )
    return output


def render_terminal(title: str, output: str, target: pathlib.Path, subtitle: str) -> None:
    image = Image.new("RGB", (WIDTH, HEIGHT), (17, 24, 39))
    draw = ImageDraw.Draw(image)
    draw.rounded_rectangle((30, 25, WIDTH - 30, HEIGHT - 25), radius=20, fill=(9, 14, 24), outline=(70, 83, 103), width=2)
    draw.rounded_rectangle((30, 25, WIDTH - 30, 112), radius=20, fill=(30, 41, 59))
    draw.rectangle((30, 85, WIDTH - 30, 112), fill=(30, 41, 59))
    draw.ellipse((55, 55, 73, 73), fill=(239, 90, 90))
    draw.ellipse((85, 55, 103, 73), fill=(235, 190, 75))
    draw.ellipse((115, 55, 133, 73), fill=(82, 190, 120))
    title_font = load_font(24, True)
    body_font = load_font(18)
    small_font = load_font(13)
    draw.text((165, 47), title[:76], font=title_font, fill=(238, 243, 250))

    raw_lines = output.replace("\r", "").splitlines() or ["(No output was produced)"]
    lines: list[str] = []
    for line in raw_lines:
        if not line:
            lines.append("")
            continue
        wrapped = textwrap.wrap(line, width=112, replace_whitespace=False, drop_whitespace=False)
        lines.extend(wrapped or [""])
    max_lines = 31
    if len(lines) > max_lines:
        lines = lines[:max_lines - 1] + ["... output shortened for evidence image ..."]
    y = 145
    for line in lines:
        draw.text((62, y), line, font=body_font, fill=(180, 225, 190) if line.strip().startswith(("PASS:", "ENTRY accepted", "EXIT accepted", "[Worker]")) else (215, 224, 238))
        y += 22
        if y > HEIGHT - 100:
            break

    draw.line((58, HEIGHT - 92, WIDTH - 58, HEIGHT - 92), fill=(65, 77, 96), width=1)
    draw.text((62, HEIGHT - 75), subtitle[:150], font=small_font, fill=(245, 190, 105))
    image.save(target, format="PNG", optimize=True)


def render_wokwi_reference(target: pathlib.Path) -> None:
    diagram_path = ROOT / "Project_1_Arduino_Occupancy" / "wokwi" / "diagram.json"
    import json

    diagram = json.loads(diagram_path.read_text(encoding="utf-8"))
    parts = {part["id"]: part for part in diagram["parts"]}
    image = Image.new("RGB", (WIDTH, HEIGHT), (15, 23, 42))
    draw = ImageDraw.Draw(image)
    title_font = load_font(30, True)
    head_font = load_font(21, True)
    body_font = load_font(18)
    small_font = load_font(14)
    draw.text((55, 42), "PROJECT 1 — SMART OCCUPANCY MONITOR", font=title_font, fill=(230, 241, 255))
    draw.text((57, 92), "Wokwi circuit reference generated from the checked-in diagram.json", font=body_font, fill=(151, 185, 217))

    # Visual wiring map: descriptive reference, not a simulator screenshot.
    draw.rounded_rectangle((60, 190, 500, 610), radius=26, fill=(25, 79, 133), outline=(105, 180, 236), width=4)
    draw.text((100, 220), "ARDUINO UNO R3", font=head_font, fill=(255, 255, 255))
    pin_rows = [
        ("D12 / D11", "LCD RS / E"), ("D5 / D4 / D3 / D2", "LCD D4–D7"),
        ("D7", "ENTRY button"), ("D8", "EXIT button"),
        ("D9", "GREEN LED"), ("D10", "RED LED"),
        ("5V / GND", "LCD power / common ground"),
    ]
    y = 280
    for pin, function in pin_rows:
        draw.rounded_rectangle((92, y, 455, y + 38), radius=8, fill=(35, 101, 163))
        draw.text((108, y + 7), pin, font=small_font, fill=(255, 255, 255))
        draw.text((285, y + 7), function, font=small_font, fill=(220, 238, 255))
        y += 46

    components = [
        ("LCD 16x2", "RS 12 · E 11 · D4–D7: 5,4,3,2", (34, 117, 100)),
        ("ENTRY pushbutton", "D7 ↔ GND · INPUT_PULLUP", (55, 91, 144)),
        ("EXIT pushbutton", "D8 ↔ GND · INPUT_PULLUP", (55, 91, 144)),
        ("GREEN LED", "D9 through 220Ω · cathode GND", (31, 129, 89)),
        ("RED LED", "D10 through 220Ω · cathode GND", (160, 66, 66)),
    ]
    y = 190
    for name, detail, color in components:
        draw.rounded_rectangle((610, y, 1365, y + 72), radius=14, fill=color, outline=(210, 225, 242), width=2)
        draw.text((640, y + 11), name, font=head_font, fill=(255, 255, 255))
        draw.text((640, y + 42), detail, font=small_font, fill=(242, 247, 252))
        y += 88

    draw.rounded_rectangle((60, 690, 1365, 790), radius=14, fill=(58, 43, 25), outline=(215, 157, 71), width=2)
    draw.text((85, 707), "IMPORTANT EVIDENCE LABEL", font=head_font, fill=(255, 207, 130))
    draw.text((85, 746), "This is a generated wiring reference from diagram.json — NOT a screenshot of a live Wokwi/Tinkercad simulation.", font=small_font, fill=(255, 235, 207))
    draw.text((60, 830), f"Verified parts in JSON: {len(parts)} · virtual connections: {len(diagram.get('connections', []))}", font=small_font, fill=(161, 181, 206))
    image.save(target, format="PNG", optimize=True)


def make_video(slides: list[pathlib.Path], target: pathlib.Path, work_dir: pathlib.Path) -> None:
    ffmpeg = shutil.which("ffmpeg")
    if not ffmpeg:
        raise RuntimeError("ffmpeg is required to create the requested demo preview video")
    listing = work_dir / "video_concat.txt"
    with listing.open("w", encoding="utf-8") as stream:
        for slide in slides:
            safe_path = str(slide.resolve()).replace("'", "'\\''")
            stream.write(f"file '{safe_path}'\n")
            stream.write("duration 4\n")
        safe_path = str(slides[-1].resolve()).replace("'", "'\\''")
        stream.write(f"file '{safe_path}'\n")
    subprocess.run(
        [ffmpeg, "-y", "-f", "concat", "-safe", "0", "-i", str(listing),
         "-vf", "fps=25,format=yuv420p", "-c:v", "libx264", "-preset", "veryfast",
         "-movflags", "+faststart", str(target)],
        check=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )


def main() -> int:
    SCREENSHOTS.mkdir(parents=True, exist_ok=True)
    VIDEO_DIR.mkdir(parents=True, exist_ok=True)
    generated: list[pathlib.Path] = []

    with tempfile.TemporaryDirectory(prefix="summative-evidence-") as temporary:
        temp = pathlib.Path(temporary)
        render_wokwi_reference(SCREENSHOTS / "project1_wokwi_wiring_reference.png")
        generated.append(SCREENSHOTS / "project1_wokwi_wiring_reference.png")

        # Project 2: each image is from a real invocation of the Bash application.
        p2_script = ROOT / "Project_2_Linux_Monitoring" / "scripts" / "system_monitor.sh"
        p2_work = temp / "p2"
        p2_work.mkdir()
        (p2_work / "system.log").write_text(
            "2026-12-23T08:00:00Z kernel: demo boot message\n"
            "2026-12-23T08:01:00Z network: interface ready\n",
            encoding="utf-8",
        )
        p2_base_env = os.environ.copy()
        p2_base_env.update({
            "MONITOR_CONFIG": str(p2_work / "missing.conf"),
            "SYSTEM_LOG_FILE": str(p2_work / "system.log"),
            "SYSTEM_LOG_LINES": "10",
        })

        def p2_run(name: str, input_text: str, extra_env: dict[str, str] | None = None) -> str:
            run_dir = p2_work / name
            run_dir.mkdir(parents=True, exist_ok=True)
            env = p2_base_env.copy()
            env.update({
                "MONITOR_LOG_FILE": str(run_dir / "activity.log"),
                "MONITOR_REPORT_DIR": str(run_dir / "reports"),
            })
            if extra_env:
                env.update(extra_env)
            return capture_command(["bash", str(p2_script)], cwd=run_dir, env=env, input_text=input_text)

        p2_scenarios = [
            ("project2_main_menu.png", "Linux Monitor — Main Menu", "0\n", "Menu rendered from the Bash program's actual output."),
            ("project2_system_information.png", "Linux Monitor — System Information", "1\n0\n", "Actual hostname, OS, kernel, current time and uptime from this CI runner."),
            ("project2_cpu_monitoring.png", "Linux Monitor — CPU", "2\n100\n0\n", "Actual /proc/stat CPU sample and process list from this CI runner."),
            ("project2_memory_monitoring.png", "Linux Monitor — Memory", "3\n100\n0\n", "Actual free-memory statistics from this CI runner."),
            ("project2_disk_monitoring.png", "Linux Monitor — Disk", "4\n100\n0\n", "Actual df filesystem data from this CI runner."),
            ("project2_process_search.png", "Linux Monitor — Process Search", "5\npython\n0\n", "Actual ps listing and search output from this CI runner."),
            ("project2_system_log_inspection.png", "Linux Monitor — System Log Inspection", "10\n0\n", "Reads the controlled readable sample log configured for this test run."),
        ]
        for filename, title, user_input, subtitle in p2_scenarios:
            output = p2_run(filename, user_input)
            target = SCREENSHOTS / filename
            render_terminal(title, output, target, subtitle)
            generated.append(target)

        report_dir = p2_work / "selected-report-location"
        output = p2_run("report", f"7\n{report_dir}\n0\n")
        target = SCREENSHOTS / "project2_user_selected_health_report.png"
        render_terminal("Linux Monitor — User-Selected Health Report", output, target,
                        "Demonstrates menu option 7 using a user-selected output directory.")
        generated.append(target)

        log_output = p2_run("activity", "8\n0\n")
        target = SCREENSHOTS / "project2_activity_log.png"
        render_terminal("Linux Monitor — Activity History", log_output, target,
                        "Actual timestamped activity log generated during this CI evidence run.")
        generated.append(target)

        sleeper = subprocess.Popen(["sleep", "60"])
        try:
            term_output = p2_run("termination", f"6\n{sleeper.pid}\nYES\n0\n")
            target = SCREENSHOTS / "project2_safe_process_termination.png"
            render_terminal("Linux Monitor — Safe Process Termination", term_output, target,
                            "Terminates only a disposable sleep process created by this CI evidence run.")
            generated.append(target)
        finally:
            if sleeper.poll() is None:
                sleeper.terminate()
                sleeper.wait(timeout=5)

        # Project 3: full CRUD/course/search/sort/report/persistence workflow.
        p3_dir = temp / "p3"
        p3_dir.mkdir()
        p3_bin = ROOT / "Project_3_Student_Records" / "build" / "student_records"
        p3_input = (
            "1\n1001\nAda\nLovelace\nComputing\n2\n"
            "1\n1002\nGrace\nHopper\nComputing\n1\n"
            "6\n1001\nCS101\nProgramming\n90\n100\n"
            "6\n1002\nCS102\nAlgorithms\n40\n100\n"
            "4\n1001\nAda\nByron\nComputer Science\n3\n"
            "7\n1001\nCS101\n95\n"
            "9\nByron\n10\n3\n1001\n8\n1001\n11\n12\n0\n"
        )
        p3_env = os.environ.copy()
        p3_env["STUDENT_DB_PATH"] = str(p3_dir / "students.db")
        p3_output = capture_command([str(p3_bin)], cwd=p3_dir, env=p3_env, input_text=p3_input)
        p3_image = SCREENSHOTS / "project3_student_records_workflow.png"
        render_terminal("Student Records — CRUD, Courses, Search, Sort and Analytics", p3_output, p3_image,
                        "Fictional test students; actual compiled C executable and generated academic report.")
        generated.append(p3_image)

        # Project 4: CRUD, function-pointer execution, callbacks, report and persistence.
        p4_dir = temp / "p4"
        p4_dir.mkdir()
        p4_bin = ROOT / "Project_4_Sales_Management" / "build" / "sales_manager"
        p4_input = (
            "1\n501\nNotebook\n3\n12.5\n2026-12-18\n"
            "1\n502\nMouse\n1\n10\n2026-12-18\n"
            "3\n502\nErgonomic Mouse\n2\n15\n2026-12-19\n"
            "5\n1\n6\n1\n20\n6\n2\nMouse\n7\nNotebook\n8\n4\n9\nNotebook\n10\n0\n"
        )
        p4_env = os.environ.copy()
        p4_env["SALES_DB_PATH"] = str(p4_dir / "transactions.db")
        p4_output = capture_command([str(p4_bin)], cwd=p4_dir, env=p4_env, input_text=p4_input)
        p4_image = SCREENSHOTS / "project4_sales_function_pointers_callbacks.png"
        render_terminal("Sales Management — Function Pointers, Callbacks and Reports", p4_output, p4_image,
                        "Fictional sample transactions; actual compiled C executable and saved timestamped report.")
        generated.append(p4_image)

        # Project 5: real concurrent workers processing the supplied sample documents.
        p5_dir = temp / "p5"
        p5_dir.mkdir()
        p5_bin = ROOT / "Project_5_Document_Analyzer" / "build" / "document_analyzer"
        p5_inputs = [
            str(ROOT / "Project_5_Document_Analyzer" / "input" / "sample" / name)
            for name in ("document1.txt", "document2.txt", "document3.txt")
        ]
        p5_output = capture_command([str(p5_bin), "IoT", *p5_inputs], cwd=p5_dir, env=os.environ.copy())
        p5_image = SCREENSHOTS / "project5_multithreaded_document_analysis.png"
        render_terminal("Document Analyzer — Concurrent POSIX Threads", p5_output, p5_image,
                        "Actual pthread workers; each input document receives a separate generated report.")
        generated.append(p5_image)

        # Use the actual report generated by the worker threads as an additional image.
        report_files = sorted((p5_dir / "reports" / "generated").glob("*_report.txt"))
        if report_files:
            report_text = "\n\n".join(path.read_text(encoding="utf-8") for path in report_files[:3])
            report_image = SCREENSHOTS / "project5_generated_per_file_reports.png"
            render_terminal("Document Analyzer — Per-File Reports", report_text, report_image,
                            "Report files written by the real worker threads during this CI run.")
            generated.append(report_image)

        # Use a curated subset as a silent narrated-by-text preview (not a student's presentation).
        slide_names = [
            "project1_wokwi_wiring_reference.png",
            "project2_system_information.png",
            "project3_student_records_workflow.png",
            "project4_sales_function_pointers_callbacks.png",
            "project5_multithreaded_document_analysis.png",
        ]
        slides = [SCREENSHOTS / name for name in slide_names]
        video_path = VIDEO_DIR / "automated_demo_preview.mp4"
        make_video(slides, video_path, temp)

    manifest = [
        "# Generated evidence manifest",
        "",
        "This evidence bundle was generated by a GitHub Actions run on the repository source. Terminal-style images render actual stdout from compiled programs and Bash executions on the CI runner.",
        "",
        "**These assets do not claim to be screenshots of the student's computer, a live Tinkercad circuit, or a narrated 10–15-minute student presentation.** The Project 1 image is a wiring reference derived from the checked-in Wokwi diagram, not proof of Tinkercad simulation.",
        "",
        f"Generated screenshots: {len(generated)}",
        "",
        "Video: `demo video/automated_demo_preview.mp4` — short silent project walkthrough preview. It does not replace the required individual live demonstration or recording.",
        "",
    ]
    (EVIDENCE / "README.md").write_text("\n".join(manifest), encoding="utf-8")
    print(f"Generated {len(generated)} evidence screenshots and {video_path.name}")
    for path in generated:
        print(f"EVIDENCE: {path.relative_to(ROOT)}")
    print(f"VIDEO: {video_path.relative_to(ROOT)} ({video_path.stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as error:  # give CI a useful diagnostic on any broken scenario
        print(f"Evidence generation failed: {error}", file=sys.stderr)
        raise
