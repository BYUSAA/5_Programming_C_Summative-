#!/usr/bin/env python3
"""Generate reproducible terminal evidence and a silent demo-preview video.

The images are rendered from real program output captured by this CI run.
They are not screenshots of a student's desktop or of the Tinkercad simulator.
"""
from __future__ import annotations

import errno
import fcntl
import os
import pathlib
import pty
import re
import select
import shutil
import struct
import subprocess
import sys
import tempfile
import termios
import textwrap
import time
from typing import Mapping

from PIL import Image, ImageDraw, ImageFont

ROOT = pathlib.Path(__file__).resolve().parents[1]
EVIDENCE = ROOT / "evidence"
SCREENSHOTS = EVIDENCE / "screenshots"
VIDEO_DIR = EVIDENCE / "demo video"
WIDTH, HEIGHT = 1600, 900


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
    """Capture a real command in a pseudo-terminal so prompts and typed input echo naturally."""
    master, slave = pty.openpty()
    fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", 42, 168, 0, 0))
    process = subprocess.Popen(
        command,
        cwd=cwd,
        env=dict(env or os.environ),
        stdin=slave,
        stdout=slave,
        stderr=slave,
        close_fds=True,
    )
    os.close(slave)
    captured = bytearray()
    started = time.monotonic()

    def drain_until_idle(idle_seconds: float) -> None:
        last_data = time.monotonic()
        while time.monotonic() - last_data < idle_seconds:
            if time.monotonic() - started > timeout:
                process.kill()
                raise TimeoutError(f"Command timed out: {' '.join(command)}")
            ready, _, _ = select.select([master], [], [], min(0.05, idle_seconds))
            if not ready:
                if process.poll() is not None:
                    continue
                continue
            try:
                chunk = os.read(master, 65536)
            except OSError as error:
                if error.errno == errno.EIO:
                    return
                raise
            if not chunk:
                return
            captured.extend(chunk)
            last_data = time.monotonic()

    try:
        if input_text:
            # Send one canonical input line at a time. Waiting for the terminal
            # to become quiet between lines keeps prompts and typed values paired.
            for line in input_text.splitlines(keepends=True):
                try:
                    os.write(master, line.encode("utf-8"))
                except OSError as error:
                    if error.errno in (errno.EIO, errno.EBADF):
                        break
                    raise
                drain_until_idle(0.07)
        drain_until_idle(0.12)
        return_code = process.wait(timeout=max(1, timeout - (time.monotonic() - started)))
        drain_until_idle(0.05)
    except Exception:
        if process.poll() is None:
            process.kill()
        process.wait()
        raise
    finally:
        os.close(master)

    output = captured.decode("utf-8", errors="replace").replace("\r\n", "\n").replace("\r", "\n")
    output = re.sub(r"\x1B\[[0-?]*[ -/]*[@-~]", "", output)
    output = re.sub(r"\x1B[@-_]", "", output)
    output = re.sub(r"[\x00-\x08\x0B\x0C\x0E-\x1F\x7F]", "", output)
    if return_code != 0:
        raise RuntimeError(
            f"Command failed ({return_code}): {' '.join(command)}\n{output[-4000:]}"
        )
    return output


def focus_output(output: str, patterns: list[str], limit: int = 25) -> str:
    """Keep meaningful real stdout lines from a scripted run for a readable evidence frame."""
    selected = [
        line.strip()
        for line in output.replace("\r", "").splitlines()
        if any(re.search(pattern, line, re.IGNORECASE) for pattern in patterns)
    ]
    # Preserve order but remove adjacent duplicate menu headings / prompts.
    compact: list[str] = []
    for line in selected:
        if line and (not compact or line != compact[-1]):
            compact.append(line)
    return "\n".join(compact[-limit:]) or "\n".join(output.splitlines()[-limit:])


def load_ui_font(size: int, bold: bool = False) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    candidates = [
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
    ]
    for candidate in candidates:
        if pathlib.Path(candidate).exists():
            return ImageFont.truetype(candidate, size=size)
    return ImageFont.load_default()


def render_terminal(title: str, output: str, target: pathlib.Path, subtitle: str) -> None:
    """Render genuine CI stdout in a clearly-labelled Windows Terminal-style preview."""
    image = Image.new("RGB", (WIDTH, HEIGHT), (12, 31, 57))
    draw = ImageDraw.Draw(image)
    ui = load_ui_font(17)
    ui_bold = load_ui_font(18, True)
    body_font = load_font(17)
    tiny = load_ui_font(12)

    # Soft Windows-style desktop background.
    draw.ellipse((-220, 250, 720, 1190), fill=(20, 63, 111))
    draw.ellipse((720, -400, 1740, 680), fill=(18, 53, 96))
    draw.ellipse((930, 400, 1830, 1280), fill=(24, 74, 123))
    draw.rectangle((0, 0, WIDTH, 48), fill=(7, 17, 32))
    draw.text((26, 13), "Windows 11-style render  •  CI execution evidence", font=ui, fill=(214, 228, 245))
    draw.text((WIDTH - 430, 13), "Rendered frame  •  1600 × 900", font=tiny, fill=(160, 185, 214))

    # Windows Terminal application frame.
    left, top, right, bottom = 70, 76, WIDTH - 70, 805
    draw.rounded_rectangle((left, top, right, bottom), radius=16, fill=(18, 22, 31), outline=(96, 116, 143), width=2)
    draw.rounded_rectangle((left, top, right, top + 66), radius=16, fill=(34, 41, 53))
    draw.rectangle((left, top + 44, right, top + 66), fill=(34, 41, 53))
    draw.rounded_rectangle((left + 18, top + 9, left + 320, top + 52), radius=9, fill=(20, 26, 36))
    draw.text((left + 34, top + 20), "Ubuntu (GitHub Actions)  ▾", font=ui_bold, fill=(239, 244, 250))
    draw.text((left + 345, top + 19), "+", font=ui_bold, fill=(214, 226, 241))
    draw.text((left + 390, top + 20), "⌄", font=ui, fill=(169, 187, 210))
    draw.text((left + 520, top + 20), "Windows Terminal  |  " + title[:54], font=tiny, fill=(185, 201, 222))

    # Windows window controls.
    control_y = top + 33
    for x in (right - 112, right - 74):
        draw.rectangle((x - 13, control_y - 8, x + 13, control_y + 8), outline=(160, 176, 198), width=1)
    draw.line((right - 36, control_y - 8, right - 20, control_y + 8), fill=(235, 169, 169), width=2)
    draw.line((right - 36, control_y + 8, right - 20, control_y - 8), fill=(235, 169, 169), width=2)

    canvas_top = top + 67
    draw.rectangle((left + 2, canvas_top, right - 2, bottom - 48), fill=(12, 16, 23))
    draw.text((left + 28, canvas_top + 18),
              "GitHub Actions  /  Ubuntu hosted runner  /  captured program output",
              font=load_font(14, True), fill=(106, 194, 255))
    draw.text((left + 28, canvas_top + 36), subtitle[:145], font=tiny, fill=(137, 166, 199))

    raw_lines = output.replace("\r", "").splitlines() or ["(No output was produced)"]
    lines: list[str] = []
    for line in raw_lines:
        if not line:
            lines.append("")
            continue
        wrapped = textwrap.wrap(line, width=124, replace_whitespace=False, drop_whitespace=False)
        lines.extend(wrapped or [""])
    max_lines = 27
    if len(lines) > max_lines:
        lines = lines[-(max_lines - 1):]
        lines.insert(0, "... earlier terminal output is above the visible scrollback ...")
    y = canvas_top + 52
    for line in lines:
        lower = line.lower()
        if line.strip().startswith(("PASS:", "[Thread", "[Worker]")) or "successfully" in lower or "completed" in lower:
            fill = (128, 220, 165)
        elif "error" in lower or "warning" in lower or "failed" in lower:
            fill = (255, 174, 135)
        else:
            fill = (221, 228, 238)
        draw.text((left + 28, y), line, font=body_font, fill=fill)
        y += 22
        if y > bottom - 104:
            break

    status_top = bottom - 48
    draw.rectangle((left + 2, status_top, right - 2, bottom - 2), fill=(30, 45, 63))
    draw.text((left + 22, status_top + 14), "Ubuntu hosted runner  •  Windows Terminal-style composition", font=tiny, fill=(184, 208, 234))
    draw.text((right - 565, status_top + 14), "Actual application output  •  rendered preview", font=tiny, fill=(255, 211, 143))

    # Windows 11 centered taskbar.
    task_top = 835
    draw.rounded_rectangle((330, task_top, 1270, 888), radius=17, fill=(28, 39, 54), outline=(83, 105, 132), width=1)
    sx, sy = 472, 852
    draw.rectangle((sx, sy, sx + 12, sy + 12), fill=(91, 172, 240))
    draw.rectangle((sx + 15, sy, sx + 27, sy + 12), fill=(91, 172, 240))
    draw.rectangle((sx, sy + 15, sx + 12, sy + 27), fill=(91, 172, 240))
    draw.rectangle((sx + 15, sy + 15, sx + 27, sy + 27), fill=(91, 172, 240))
    draw.rounded_rectangle((530, 850, 760, 876), radius=12, fill=(44, 57, 75))
    draw.text((547, 855), "Search", font=tiny, fill=(175, 192, 213))
    for i, color in enumerate(((65, 147, 222), (84, 181, 126), (196, 143, 78), (115, 148, 219))):
        x = 795 + i * 53
        draw.rounded_rectangle((x, 850, x + 31, 881), radius=8, fill=color)
    draw.text((1300, 849), time.strftime("%H:%M"), font=tiny, fill=(230, 239, 248))
    draw.text((1300, 868), time.strftime("%d/%m/%Y"), font=tiny, fill=(186, 204, 224))
    draw.rounded_rectangle((42, 788, 565, 820), radius=8, fill=(76, 54, 29), outline=(205, 154, 88), width=1)
    draw.text((55, 797), "CI RENDER  •  NOT A PERSONAL WINDOWS SCREENSHOT", font=tiny, fill=(255, 225, 183))
    image.save(target, format="PNG", optimize=True)


def render_wokwi_reference(target: pathlib.Path) -> None:
    """Render a detailed Windows/Tinkercad-style circuit concept; never claim it is a live capture."""
    import json

    diagram_path = ROOT / "Project_1_Arduino_Occupancy" / "wokwi" / "diagram.json"
    diagram = json.loads(diagram_path.read_text(encoding="utf-8"))
    parts = {part["id"]: part for part in diagram["parts"]}
    image = Image.new("RGB", (WIDTH, HEIGHT), (238, 243, 249))
    draw = ImageDraw.Draw(image)
    ui = load_ui_font(15)
    ui_bold = load_ui_font(17, True)
    title_font = load_ui_font(23, True)
    tiny = load_ui_font(12)

    # Browser chrome and Tinkercad-inspired application header.
    draw.rectangle((0, 0, WIDTH, 42), fill=(27, 37, 51))
    draw.ellipse((18, 14, 30, 26), fill=(240, 108, 98))
    draw.ellipse((38, 14, 50, 26), fill=(240, 190, 86))
    draw.ellipse((58, 14, 70, 26), fill=(89, 190, 125))
    draw.rounded_rectangle((100, 8, 630, 34), radius=12, fill=(48, 60, 76))
    draw.text((118, 13), "circuit-reference.local / occupancy-monitor", font=tiny, fill=(218, 229, 241))
    draw.rectangle((0, 42, WIDTH, 100), fill=(255, 255, 255))
    draw.text((24, 59), "CIRCUIT DESIGN", font=title_font, fill=(31, 105, 180))
    draw.text((250, 64), "Arduino Uno  /  Smart Occupancy Monitoring", font=ui_bold, fill=(40, 54, 70))
    draw.rounded_rectangle((1080, 55, 1200, 87), radius=8, fill=(232, 244, 255), outline=(74, 143, 207), width=1)
    draw.text((1092, 63), "Reference", font=ui_bold, fill=(31, 105, 180))
    draw.text((1220, 64), "Pin map", font=ui, fill=(84, 99, 117))
    draw.text((1375, 64), "Sketch", font=ui_bold, fill=(44, 67, 91))

    # Work area with subtle circuit-grid points.
    canvas_right = 1295
    draw.rectangle((0, 100, canvas_right, 826), fill=(246, 249, 252))
    for x in range(24, canvas_right, 20):
        for y in range(118, 820, 20):
            draw.ellipse((x, y, x + 2, y + 2), fill=(220, 229, 238))

    # Breadboard with power rails and contact rows.
    bx1, by1, bx2, by2 = 665, 385, 1235, 735
    draw.rounded_rectangle((bx1, by1, bx2, by2), radius=12, fill=(246, 247, 244), outline=(167, 176, 184), width=3)
    draw.line((bx1 + 18, by1 + 24, bx2 - 18, by1 + 24), fill=(220, 83, 84), width=3)
    draw.line((bx1 + 18, by1 + 44, bx2 - 18, by1 + 44), fill=(61, 133, 209), width=3)
    draw.line((bx1 + 18, by2 - 44, bx2 - 18, by2 - 44), fill=(220, 83, 84), width=3)
    draw.line((bx1 + 18, by2 - 24, bx2 - 18, by2 - 24), fill=(61, 133, 209), width=3)
    draw.text((bx1 + 18, by1 + 2), "+", font=tiny, fill=(200, 68, 69))
    draw.text((bx1 + 18, by1 + 30), "−", font=tiny, fill=(53, 120, 193))
    draw.line((bx1 + 20, by1 + 174, bx2 - 20, by1 + 174), fill=(193, 199, 204), width=2)
    for row in range(10):
        for col in range(47):
            x = bx1 + 29 + col * 11
            y = by1 + 82 + row * 9
            draw.ellipse((x, y, x + 3, y + 3), fill=(126, 137, 145))

    # Arduino Uno board, USB, microcontroller and headers.
    ax1, ay1, ax2, ay2 = 85, 340, 610, 705
    draw.rounded_rectangle((ax1, ay1, ax2, ay2), radius=28, fill=(36, 112, 169), outline=(20, 73, 117), width=4)
    draw.rounded_rectangle((ax1 - 48, ay1 + 100, ax1 + 28, ay1 + 190), radius=10, fill=(165, 174, 182), outline=(96, 107, 117), width=3)
    # Keep the board branding below the pin labels so the header remains readable.
    draw.text((ax1 + 58, ay1 + 52), "ARDUINO UNO R3", font=ui_bold, fill=(246, 251, 255))
    draw.rounded_rectangle((ax1 + 194, ay1 + 125, ax1 + 390, ay1 + 263), radius=8, fill=(24, 31, 40), outline=(182, 195, 205), width=3)
    draw.text((ax1 + 250, ay1 + 188), "ATmega328P", font=tiny, fill=(182, 195, 205))
    for pin in range(14):
        x = ax1 + 42 + pin * 34
        draw.rounded_rectangle((x, ay1 + 4, x + 12, ay1 + 16), radius=3, fill=(25, 35, 44), outline=(199, 207, 213), width=1)
        draw.text((x - 2, ay1 + 22), str(pin), font=tiny, fill=(245, 248, 252))
    for pin in range(6):
        x = ax1 + 350 + pin * 31
        draw.rounded_rectangle((x, ay2 - 19, x + 12, ay2 - 7), radius=3, fill=(25, 35, 44), outline=(199, 207, 213), width=1)
        draw.text((x, ay2 - 43), f"A{pin}", font=tiny, fill=(245, 248, 252))
    draw.text((ax1 + 35, ay2 - 66), "DIGITAL PINS  |  POWER  |  ANALOG IN", font=tiny, fill=(231, 241, 250))

    # LCD 1602 with example initial state.
    lx1, ly1, lx2, ly2 = 720, 145, 1180, 315
    draw.rounded_rectangle((lx1, ly1, lx2, ly2), radius=12, fill=(55, 64, 65), outline=(38, 47, 49), width=4)
    draw.rectangle((lx1 + 28, ly1 + 27, lx2 - 28, ly2 - 34), fill=(101, 151, 103), outline=(28, 52, 32), width=4)
    draw.text((lx1 + 54, ly1 + 53), "Inside: 0/10", font=load_font(24, True), fill=(12, 43, 22))
    draw.text((lx1 + 54, ly1 + 92), "Available: 10", font=load_font(24, True), fill=(12, 43, 22))
    draw.text((lx1 + 28, ly2 - 23), "LCD 16x2  •  RS 12  E 11  D4–D7: 5,4,3,2", font=tiny, fill=(237, 243, 244))

    def draw_button(x: int, y: int, color: tuple[int, int, int], label: str) -> None:
        draw.rounded_rectangle((x, y, x + 112, y + 70), radius=10, fill=(212, 218, 224), outline=(115, 128, 139), width=2)
        draw.ellipse((x + 28, y + 8, x + 84, y + 58), fill=color, outline=(80, 89, 100), width=2)
        draw.text((x + 12, y + 75), label, font=ui_bold, fill=(43, 57, 70))
    draw_button(735, 495, (58, 171, 104), "ENTRY · D7")
    draw_button(885, 495, (202, 76, 79), "EXIT · D8")

    # Status LEDs and current-limiting resistors.
    draw.ellipse((1070, 508, 1126, 564), fill=(78, 199, 126), outline=(33, 102, 63), width=3)
    draw.text((1050, 574), "GREEN · D9", font=tiny, fill=(38, 78, 54))
    draw.rounded_rectangle((1138, 526, 1225, 547), radius=7, fill=(225, 207, 166), outline=(137, 122, 91), width=2)
    draw.ellipse((1070, 632, 1126, 688), fill=(214, 78, 77), outline=(113, 44, 45), width=3)
    draw.text((1050, 700), "RED · D10", font=tiny, fill=(106, 42, 42))
    draw.rounded_rectangle((1138, 650, 1225, 671), radius=7, fill=(225, 207, 166), outline=(137, 122, 91), width=2)

    # Color-coded wire routes derived from the source pin map.
    wires = [
        ([(610, 375), (650, 375), (650, 220), (720, 220)], (54, 156, 86), 5),
        ([(610, 392), (642, 392), (642, 240), (720, 240)], (43, 85, 166), 5),
        ([(610, 420), (652, 420), (652, 525), (735, 525)], (66, 166, 111), 4),
        ([(610, 443), (635, 443), (635, 568), (885, 568)], (224, 124, 58), 4),
        ([(610, 466), (645, 466), (645, 536), (1070, 536)], (51, 148, 91), 4),
        ([(610, 488), (660, 488), (660, 660), (1070, 660)], (200, 70, 75), 4),
    ]
    for points, color, width in wires:
        draw.line(points, fill=color, width=width, joint="curve")

    # Components sidebar.
    draw.rectangle((canvas_right, 100, WIDTH, 826), fill=(255, 255, 255), outline=(203, 213, 224), width=2)
    draw.text((1320, 124), "COMPONENTS", font=ui_bold, fill=(49, 65, 82))
    draw.rounded_rectangle((1320, 163, 1575, 199), radius=7, fill=(247, 249, 251), outline=(190, 201, 213), width=1)
    draw.text((1332, 173), "Search components", font=tiny, fill=(121, 135, 150))
    component_labels = ["Arduino Uno R3", "Breadboard", "LCD 16x2", "Pushbutton ×2", "LED Green / Red", "220Ω Resistors", "Jumper wires"]
    y = 224
    for label in component_labels:
        draw.rounded_rectangle((1320, y, 1575, y + 52), radius=8, fill=(248, 250, 252), outline=(221, 227, 234), width=1)
        draw.ellipse((1333, y + 15, 1353, y + 35), fill=(86, 153, 207))
        draw.text((1364, y + 17), label, font=tiny, fill=(54, 68, 84))
        y += 62

    # A compact pin-level summary makes the drawing traceable to all 21 JSON connections.
    draw.text((1320, y + 1), "WIRING MAP · 21 LINKS", font=ui_bold, fill=(49, 65, 82))
    y += 22
    wiring_lines = [
        "POWER: 5V -> LCD VDD, A",
        "GROUND: GND -> VSS, RW, K",
        "LCD: D12 -> RS | D11 -> E",
        "DATA: D5/D4/D3/D2 -> D4/D5/D6/D7",
        "ENTRY: D7 -> button; button -> GND",
        "EXIT: D8 -> button; button -> GND",
        "GREEN: D9 -> 220R -> LED A; C -> GND",
        "RED: D10 -> 220R -> LED A; C -> GND",
    ]
    for line in wiring_lines:
        draw.text((1322, y), line, font=tiny, fill=(84, 100, 116))
        y += 16

    draw.rounded_rectangle((35, 760, 1260, 811), radius=9, fill=(94, 58, 27), outline=(203, 151, 82), width=2)
    draw.text((54, 770), "ILLUSTRATIVE CIRCUIT MOCKUP — NOT A LIVE TINKERCAD / WOKWI SCREENSHOT", font=ui_bold, fill=(255, 226, 182))
    draw.text((54, 792), "Pin map: LCD D12/D11/D5/D4/D3/D2  •  Entry D7  •  Exit D8  •  Green D9  •  Red D10",
              font=tiny, fill=(255, 240, 216))

    # Windows 11 taskbar.
    draw.rectangle((0, 826, WIDTH, HEIGHT), fill=(30, 42, 58))
    draw.rounded_rectangle((505, 838, 1095, 887), radius=16, fill=(47, 61, 79), outline=(85, 102, 126), width=1)
    draw.rectangle((655, 850, 670, 865), fill=(92, 175, 239))
    draw.rectangle((674, 850, 689, 865), fill=(92, 175, 239))
    draw.rectangle((655, 870, 670, 885), fill=(92, 175, 239))
    draw.rectangle((674, 870, 689, 885), fill=(92, 175, 239))
    draw.rounded_rectangle((711, 850, 870, 876), radius=12, fill=(60, 75, 94))
    draw.text((728, 855), "Search", font=tiny, fill=(190, 205, 222))
    for i, color in enumerate(((57, 145, 224), (85, 180, 125), (181, 135, 73))):
        x = 900 + i * 44
        draw.rounded_rectangle((x, 848, x + 30, 878), radius=7, fill=color)
    draw.text((1402, 844), time.strftime("%H:%M"), font=tiny, fill=(232, 239, 247))
    draw.text((1402, 866), time.strftime("%d/%m/%Y"), font=tiny, fill=(188, 205, 224))
    draw.text((24, 867), "Generated concept preview  •  use Tinkercad for assessed simulation evidence", font=tiny, fill=(214, 223, 235))
    draw.text((35, 118), f"Diagram JSON: {len(parts)} defined parts  •  {len(diagram.get('connections', []))} connections", font=tiny, fill=(101, 119, 138))
    image.save(target, format="PNG", optimize=True)


def render_title_card(title: str, body: list[str], target: pathlib.Path, closing: bool = False) -> None:
    """Build an editorial Windows 11-style intro/closing card for the silent preview."""
    image = Image.new("RGB", (WIDTH, HEIGHT), (10, 25, 46))
    draw = ImageDraw.Draw(image)
    ui = load_ui_font(18)
    small = load_ui_font(15)
    heading = load_ui_font(42, True)
    subheading = load_ui_font(25, True)
    draw.ellipse((-300, 280, 620, 1200), fill=(17, 62, 111))
    draw.ellipse((850, -420, 1830, 680), fill=(21, 66, 116))
    draw.ellipse((920, 430, 1810, 1280), fill=(24, 83, 132))
    draw.rectangle((0, 0, WIDTH, 48), fill=(7, 17, 32))
    draw.text((28, 14), "Windows 11-style preview • Programming C Summative", font=ui, fill=(221, 232, 246))
    draw.text((WIDTH - 255, 15), "1600 × 900 preview", font=small, fill=(159, 181, 207))

    draw.rounded_rectangle((110, 120, WIDTH - 110, 775), radius=28,
                           fill=(19, 31, 49), outline=(78, 111, 149), width=2)
    draw.text((165, 175), "INDIVIDUAL PROGRAMMING ASSESSMENT", font=small, fill=(105, 192, 250))
    draw.text((160, 225), title, font=heading, fill=(246, 249, 253))

    y = 325
    for line in body:
        draw.rounded_rectangle((160, y, WIDTH - 160, y + 56), radius=10,
                               fill=(31, 49, 72), outline=(65, 92, 124), width=1)
        draw.text((184, y + 15), line, font=subheading if not closing else ui, fill=(224, 235, 248))
        y += 72

    if not closing:
        draw.text((160, 690), "Five-project implementation • reproducible CI program output", font=ui, fill=(175, 198, 224))
    else:
        draw.text((160, 690), "Use real Tinkercad and Surface captures for the assessed submission.", font=ui, fill=(175, 198, 224))

    draw.rounded_rectangle((160, 720, 1080, 755), radius=8, fill=(83, 53, 27), outline=(205, 154, 88), width=1)
    draw.text((178, 730), "AUTOMATED SILENT PREVIEW  •  NOT A PERSONAL DEVICE CAPTURE",
              font=small, fill=(255, 225, 183))
    draw.rectangle((0, 826, WIDTH, HEIGHT), fill=(30, 42, 58))
    draw.rounded_rectangle((540, 840, 1060, 888), radius=15, fill=(47, 61, 79), outline=(85, 102, 126), width=1)
    for i, color in enumerate(((92, 175, 239), (57, 145, 224), (85, 180, 125), (181, 135, 73))):
        x = 680 + i * 49
        draw.rounded_rectangle((x, 850, x + 30, 878), radius=7, fill=color)
    draw.text((1370, 850), time.strftime("%H:%M"), font=small, fill=(232, 239, 247))
    image.save(target, format="PNG", optimize=True)


def make_video(slides: list[pathlib.Path], target: pathlib.Path, _work_dir: pathlib.Path) -> None:
    """Create a silent 25-fps preview with gentle fades between verified evidence frames."""
    ffmpeg = shutil.which("ffmpeg")
    if not ffmpeg:
        raise RuntimeError("ffmpeg is required to create the requested demo preview video")
    if not slides:
        raise ValueError("At least one evidence slide is required for the demo preview")

    frame_seconds = 5.0
    fade_seconds = 0.30
    frames_per_second = 25
    command = [ffmpeg, "-y"]
    for slide in slides:
        if not slide.is_file():
            raise FileNotFoundError(f"Evidence slide is missing: {slide}")
        command.extend([
            "-loop", "1", "-framerate", str(frames_per_second),
            "-t", f"{frame_seconds:.2f}", "-i", str(slide),
        ])

    filters: list[str] = []
    for index in range(len(slides)):
        filters.append(
            f"[{index}:v]scale={WIDTH}:{HEIGHT}:flags=lanczos,setsar=1,"
            f"fps={frames_per_second},format=yuv420p,"
            f"fade=t=in:st=0:d={fade_seconds:.2f},"
            f"fade=t=out:st={frame_seconds - fade_seconds:.2f}:d={fade_seconds:.2f},"
            f"setpts=PTS-STARTPTS[v{index}]"
        )
    inputs = "".join(f"[v{index}]" for index in range(len(slides)))
    filters.append(f"{inputs}concat=n={len(slides)}:v=1:a=0[out]")

    command.extend([
        "-filter_complex", ";".join(filters),
        "-map", "[out]",
        "-an",
        "-c:v", "libx264",
        "-preset", "medium",
        "-crf", "19",
        "-pix_fmt", "yuv420p",
        "-movflags", "+faststart",
        "-metadata", "title=Programming C Summative - CI evidence preview",
        "-metadata", "comment=Silent generated preview; not a personal device recording",
        str(target),
    ])
    subprocess.run(
        command,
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
            ("project2_main_menu.png", "Linux Monitor — Main Menu", "0\n",
             "Menu rendered from the Bash application's actual output.",
             [r"LINUX SYSTEM HEALTH MANAGER", r"^[0-9]+[.]", r"^0[.] Exit", r"Select an option"]),
            ("project2_system_information.png", "Linux Monitor — System Information", "1\n0\n",
             "Actual hostname, OS, kernel, current time and uptime from this CI runner.",
             [r"SYSTEM INFORMATION", r"Hostname:", r"Operating system:", r"Kernel:", r"Architecture:", r"Current date/time:", r"Uptime:"]),
            ("project2_cpu_monitoring.png", "Linux Monitor — CPU", "2\n100\n0\n",
             "Actual /proc/stat CPU sample, process snapshot and threshold result from this CI runner.",
             [r"CPU UTILIZATION", r"CPU utilization:", r"Top CPU processes:", r"PID USER", r"^[ ]*[0-9]+[ ]+[^ ]+", r"CPU usage.*threshold", r"CPU threshold", r"WARNING: CPU"]),
            ("project2_memory_monitoring.png", "Linux Monitor — Memory", "3\n100\n0\n",
             "Actual free-memory totals and threshold result from this CI runner.",
             [r"MEMORY UTILIZATION", r"^Total:", r"^Used:", r"^Available:", r"^Utilization:", r"Memory use.*threshold", r"WARNING: Memory"]),
            ("project2_disk_monitoring.png", "Linux Monitor — Disk", "4\n100\n0\n",
             "Actual df filesystem table and threshold result from this CI runner.",
             [r"DISK UTILIZATION", r"Filesystem", r"^/dev/", r"^overlay", r"^tmpfs", r"Disk warning", r"threshold"]),
            ("project2_process_search.png", "Linux Monitor — Process Search", "5\npython\n0\n",
             "Actual ps process list and search output from this CI runner.",
             [r"RUNNING PROCESSES", r"PID USER", r"^[ ]*[0-9]+[ ]+[^ ]+", r"Enter process name", r"python"]),
            ("project2_system_log_inspection.png", "Linux Monitor — System Log Inspection", "10\n0\n",
             "Reads the controlled readable sample log configured for this test run.",
             [r"SYSTEM LOG INSPECTION", r"kernel:", r"network:", r"Viewed the last"]),
        ]
        for filename, title, user_input, subtitle, patterns in p2_scenarios:
            output = p2_run(filename, user_input)
            focused_output = focus_output(output, patterns, limit=24)
            target = SCREENSHOTS / filename
            render_terminal(title, focused_output, target, subtitle)
            generated.append(target)

        report_dir = p2_work / "selected-report-location"
        output = p2_run("report", f"7\n{report_dir}\n0\n")
        report_files = sorted(report_dir.glob("system_health_*.txt"))
        if not report_files:
            raise RuntimeError("The user-selected health report was not created by the application.")
        report_path = report_files[-1]
        report_contents = report_path.read_text(encoding="utf-8")
        report_output = (
            f"User-selected destination: {report_dir}\n"
            f"Generated report: {report_path.name}\n\n"
            f"{report_contents}"
        )
        target = SCREENSHOTS / "project2_user_selected_health_report.png"
        render_terminal("Linux Monitor — User-Selected Health Report", report_output, target,
                        "Actual report file read back from the output directory selected during the Bash menu session.")
        generated.append(target)

        log_output = p2_run("activity", "8\n0\n")
        log_focus = focus_output(log_output, [
            r"ACTIVITY HISTORY", r"Application started", r"Application exited",
            r"Displayed system", r"CPU usage", r"Memory utilization",
            r"Disk utilization", r"Viewed the",
        ], limit=24)
        target = SCREENSHOTS / "project2_activity_log.png"
        render_terminal("Linux Monitor — Activity History", log_focus, target,
                        "Actual timestamped activity log generated during this CI evidence run.")
        generated.append(target)

        sleeper = subprocess.Popen(["sleep", "60"])
        try:
            term_output = p2_run("termination", f"6\n{sleeper.pid}\nYES\n0\n")
            term_focus = focus_output(term_output, [
                r"SAFE PROCESS TERMINATION", r"PID to terminate", r"Target:",
                r"sleep", r"Send SIGTERM", r"SIGTERM sent", r"could not terminate",
            ], limit=24)
            target = SCREENSHOTS / "project2_safe_process_termination.png"
            render_terminal("Linux Monitor — Safe Process Termination", term_focus, target,
                            "Confirmed SIGTERM against a disposable sleep process created only for this CI run.")
            generated.append(target)
        finally:
            if sleeper.poll() is None:
                sleeper.terminate()
                sleeper.wait(timeout=5)

        # Project 3: run a complete fictional student workflow, then focus the actual output.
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
        p3_workflow = focus_output(p3_output, [
            r"Student 100[12] registered successfully",
            r"Course CS10[12] added",
            r"Student updated successfully",
            r"Marks updated",
            r"Students sorted",
            r"Ada Byron",
            r"1001\s+\|\s+Ada Byron",
        ], limit=25)
        p3_image = SCREENSHOTS / "project3_student_records_workflow.png"
        render_terminal("Student Records - Actual CRUD and course workflow", p3_workflow, p3_image,
                        "Actual C application output using fictional students in an isolated CI database.")
        generated.append(p3_image)

        p3_report = p3_dir / "reports" / "generated" / "academic_report.txt"
        if p3_report.exists():
            report_image = SCREENSHOTS / "project3_academic_report.png"
            render_terminal("Student Records - Generated academic report",
                            p3_report.read_text(encoding="utf-8"), report_image,
                            "Actual academic report file generated by the compiled Student Records application.")
            generated.append(report_image)

        # Project 4: add/update records, run function-pointer dispatch and predicate callbacks.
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
        p4_focus = focus_output(p4_output, [
            r"Transaction 50[12] added",
            r"Transaction updated",
            r"function-pointer dispatch",
            r"Total revenue",
            r"Callback operations",
            r"Matching transactions",
            r"Callback matched",
            r"Notebook\s+\|\s+3 units",
            r"Ergonomic Mouse",
            r"Transactions sorted using",
            r"Report saved to",
        ])
        p4_image = SCREENSHOTS / "project4_sales_function_pointers_callbacks.png"
        render_terminal("Sales Management - Function pointers and callbacks", p4_focus, p4_image,
                        "Actual menu output from the compiled C program; fictional sample transactions.")
        generated.append(p4_image)

        p4_reports = sorted((p4_dir / "reports" / "generated").glob("sales_report_*.txt"))
        if p4_reports:
            p4_report_image = SCREENSHOTS / "project4_generated_sales_report.png"
            render_terminal("Sales Management - Saved report",
                            p4_reports[-1].read_text(encoding="utf-8"), p4_report_image,
                            "Actual timestamped sales report generated by the application.")
            generated.append(p4_report_image)

        # Project 5: use short, relative paths so the worker lifecycle is readable.
        p5_dir = temp / "p5"
        p5_input_dir = p5_dir / "input"
        p5_input_dir.mkdir(parents=True)
        p5_bin = ROOT / "Project_5_Document_Analyzer" / "build" / "document_analyzer"
        p5_names = ("document1.txt", "document2.txt", "document3.txt")
        for name in p5_names:
            shutil.copy2(ROOT / "Project_5_Document_Analyzer" / "input" / "sample" / name,
                         p5_input_dir / name)
        p5_inputs = [f"input/{name}" for name in p5_names]
        p5_output = capture_command([str(p5_bin), "IoT", *p5_inputs], cwd=p5_dir, env=os.environ.copy())
        p5_image = SCREENSHOTS / "project5_multithreaded_document_analysis.png"
        render_terminal("Document Analyzer - Concurrent POSIX worker threads", p5_output, p5_image,
                        "Actual pthread output from three sample documents; each thread owns a separate result.")
        generated.append(p5_image)

        # Use the actual reports written by the worker threads as additional evidence.
        report_files = sorted((p5_dir / "reports" / "generated").glob("*_report.txt"))
        if report_files:
            report_summaries = ["PER-FILE DOCUMENT SEARCH REPORTS", "Keyword: IoT"]
            for report_path in report_files[:3]:
                fields = {}
                for line in report_path.read_text(encoding="utf-8").splitlines():
                    if ": " in line:
                        key, value = line.split(": ", 1)
                        fields[key] = value
                report_summaries.append(
                    f"Thread {fields.get('Worker thread', '?')} | "
                    f"{pathlib.Path(fields.get('Input file', report_path.name)).name} | "
                    f"{fields.get('Total lines processed', '?')} lines | "
                    f"{fields.get('Keyword occurrences', '?')} occurrences | "
                    f"{fields.get('Lines containing keyword', '?')} matching lines | "
                    f"Line(s): {fields.get('Matching line numbers', 'None')} | "
                    f"{fields.get('Processing status', 'UNKNOWN')}"
                )
            report_image = SCREENSHOTS / "project5_generated_per_file_reports.png"
            render_terminal("Document Analyzer - Per-file worker reports", "\n".join(report_summaries), report_image,
                            "Summary extracted from the actual three report files written by worker threads.")
            generated.append(report_image)

        # Use a curated subset as a silent narrated-by-text preview (not a student's presentation).
        intro_path = SCREENSHOTS / "00_preview_title_card.png"
        render_title_card(
            "Programming C Summative",
            [
                "Project 1  •  Smart Occupancy Monitoring",
                "Project 2  •  Linux System Health Manager",
                "Project 3  •  Student Academic Records",
                "Project 4  •  Sales Transactions and Callbacks",
                "Project 5  •  Multi-threaded Document Analyzer",
            ],
            intro_path,
        )
        generated.append(intro_path)

        outro_path = SCREENSHOTS / "99_preview_closing_card.png"
        render_title_card(
            "Five projects. One assessment.",
            [
                "Source, unit tests and integration checks",
                "Arduino Uno compile and Windows launcher validation",
                "CI output previews are supplementary evidence",
                "Tinkercad simulation and individual 10-15 minute presentation remain required",
            ],
            outro_path,
            closing=True,
        )
        generated.append(outro_path)

        slide_names = [
            "00_preview_title_card.png",
            "project1_wokwi_wiring_reference.png",
            "project2_cpu_monitoring.png",
            "project3_student_records_workflow.png",
            "project3_academic_report.png",
            "project4_sales_function_pointers_callbacks.png",
            "project4_generated_sales_report.png",
            "project5_multithreaded_document_analysis.png",
            "project5_generated_per_file_reports.png",
            "99_preview_closing_card.png",
        ]
        slides = [SCREENSHOTS / name for name in slide_names if (SCREENSHOTS / name).exists()]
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
        "Video: `demo video/automated_demo_preview.mp4` — short silent CI-generated project preview. It is not a personal screen recording and does not replace the required narrated 10–15-minute individual demonstration.",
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
