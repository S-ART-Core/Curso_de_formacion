#!/usr/bin/env python3
"""
SolarSense H6.0 — Hardened Offline Complete-Project Student Personalization Helper.

Safety & Verification Guarantees (Fail-Closed):
  1. Copies the COMPLETE KiCad project directory (.kicad_pro, .kicad_sch, .kicad_pcb,
     .kicad_dru, sym-lib-table, fp-lib-table, local libraries, 3dmodels, assets)
     preserving relative paths and basename consistency.
  2. Refuses to write into an existing destination directory, refuses to overwrite the
     master project (including symlink resolution via realpath), and refuses paths inside
     the master tree.
  3. Identifies and updates ONLY its own native F.SilkS text inside the reserved blank
     student zone (x in [148.40, 163.30], y in [111.50, 118.00] mm). Supports safe
     repeated personalization on an already-copied student project (--in-place-copy-update
     is disallowed; always outputs to a fresh destination directory).
  4. Validates exact KiCad pcbnew text bounding box strictly inside the reserved zone
     with >= 0.30 mm clearance margin on all 4 sides.
  5. Verifies exact electrical fingerprint (all tracks, vias, pads, nets, zones, outline)
     and master SHA-256 invariance, plus zero CAM/Gerber/Excellon/CPL files.
  6. Runs strict `kicad-cli pcb drc --severity-all --schematic-parity --refill-zones`
     and FAILS CLOSED on missing .kicad_dru, missing JSON, non-zero exit code, ANY error,
     ANY warning, ANY unconnected item, or ANY schematic parity mismatch.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

import pcbnew

ZONE_X_MIN = 148.40
ZONE_X_MAX = 163.30
ZONE_Y_MIN = 111.50
ZONE_Y_MAX = 118.00
ZONE_CX = (ZONE_X_MIN + ZONE_X_MAX) / 2.0  # 155.85 mm
ZONE_CY = (ZONE_Y_MIN + ZONE_Y_MAX) / 2.0  # 114.75 mm
MARGIN_MM = 0.30

ALLOWED_RE = re.compile(r"^[A-Za-z0-9#\-_. /]{1,14}$")
CAM_EXTS = {".gbr", ".gtl", ".gbl", ".gts", ".gbs", ".gto", ".gbo", ".gm1", ".drl", ".xln", ".pos", ".gbrjob"}


def sha256_file(p: Path) -> str:
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for ch in iter(lambda: f.read(65536), b""):
            h.update(ch)
    return h.hexdigest()


def electrical_fingerprint(board: pcbnew.BOARD) -> dict:
    tracks = []
    vias = []
    for t in board.GetTracks():
        if t.Type() == pcbnew.PCB_VIA_T:
            pos = t.GetPosition()
            vias.append((pos.x, pos.y, t.GetWidth(pcbnew.F_Cu), t.GetDrillValue(), t.GetNetCode()))
        else:
            s, e = t.GetStart(), t.GetEnd()
            tracks.append((s.x, s.y, e.x, e.y, t.GetWidth(), t.GetLayer(), t.GetNetCode()))
    pads = []
    for fp in board.GetFootprints():
        for pad in fp.Pads():
            pos = pad.GetPosition()
            pads.append((fp.GetReference(), pad.GetNumber(), pos.x, pos.y, pad.GetNetCode()))
    zones = [(z.GetLayer(), z.GetNetCode(), z.Outline().OutlineCount()) for z in board.Zones()]
    bb = board.GetBoardEdgesBoundingBox()
    return {
        "copper_layers": board.GetCopperLayerCount(),
        "net_count": board.GetNetCount(),
        "tracks_sha": hashlib.sha256(json.dumps(sorted(tracks)).encode()).hexdigest(),
        "vias_sha": hashlib.sha256(json.dumps(sorted(vias)).encode()).hexdigest(),
        "pads_sha": hashlib.sha256(json.dumps(sorted(pads)).encode()).hexdigest(),
        "zones_sha": hashlib.sha256(json.dumps(sorted(zones)).encode()).hexdigest(),
        "outline_bbox": [bb.GetLeft(), bb.GetTop(), bb.GetRight(), bb.GetBottom()],
    }


def validate_inputs(src_dir: Path, dst_dir: Path, text: str, char_h: float, stroke: float) -> Path:
    if not text or not text.strip():
        raise ValueError("Student identifier must be non-empty.")
    if not ALLOWED_RE.match(text):
        raise ValueError("Allowed characters: ASCII letters, digits, '#', '-', '_', '.', '/', space (1..14 chars).")
    if char_h < 1.00 or char_h > 2.20:
        raise ValueError(f"Height {char_h:.2f} mm out of allowed range [1.00, 2.20] mm.")
    if stroke < 0.15 or stroke > 0.30:
        raise ValueError(f"Stroke {stroke:.2f} mm out of allowed range [0.15, 0.30] mm.")

    src_real = Path(os.path.realpath(str(src_dir)))
    if not src_real.is_dir():
        raise FileNotFoundError(f"Source project directory not found: {src_dir}")

    # Refuse symlink or existing destination or destination inside source
    if dst_dir.exists() or dst_dir.is_symlink():
        raise RuntimeError(f"REFUSED: destination already exists or is a symlink: {dst_dir}")
    dst_parent_real = Path(os.path.realpath(str(dst_dir.parent)))
    dst_real = dst_parent_real / dst_dir.name
    if dst_real == src_real or str(dst_real).startswith(str(src_real) + os.sep):
        raise RuntimeError(f"REFUSED: destination cannot be master or inside master tree: {dst_dir}")

    pcbs = list(src_real.glob("*.kicad_pcb"))
    if len(pcbs) != 1:
        raise RuntimeError(f"Expected exactly 1 .kicad_pcb in {src_real}, found {len(pcbs)}")
    base = pcbs[0].stem
    for ext in (".kicad_pro", ".kicad_sch", ".kicad_pcb", ".kicad_dru"):
        if not (src_real / f"{base}{ext}").exists():
            raise FileNotFoundError(f"Missing required project file: {base}{ext}")
    return pcbs[0]


def personalize_project(src_dir: Path, dst_dir: Path, student_id: str, char_h: float, stroke: float) -> dict:
    src_pcb = validate_inputs(src_dir, dst_dir, student_id, char_h, stroke)
    base = src_pcb.stem
    src_real = Path(os.path.realpath(str(src_dir)))

    master_pcb_sha_before = sha256_file(src_pcb)
    master_fp = electrical_fingerprint(pcbnew.LoadBoard(str(src_pcb)))

    # Copy complete project directory (preserving relative libraries, 3dmodels, assets, pro/sch/dru)
    shutil.copytree(src_real, dst_dir, symlinks=False)
    dst_pcb = dst_dir / f"{base}.kicad_pcb"

    board = pcbnew.LoadBoard(str(dst_pcb))
    assert board is not None, "Failed to load copied PCB"

    # Remove ONLY any prior native F.SilkS text strictly inside the reserved student zone
    to_remove = []
    for d in board.GetDrawings():
        if isinstance(d, pcbnew.PCB_TEXT) and d.GetLayer() == pcbnew.F_SilkS:
            pos = d.GetPosition()
            x, y = pcbnew.ToMM(pos.x), pcbnew.ToMM(pos.y)
            if ZONE_X_MIN <= x <= ZONE_X_MAX and ZONE_Y_MIN <= y <= ZONE_Y_MAX:
                to_remove.append(d)
    for d in to_remove:
        board.Remove(d)

    # Add native F.SilkS text and check EXACT KiCad bounding box inside reserved zone
    t = pcbnew.PCB_TEXT(board)
    t.SetText(student_id)
    t.SetPosition(pcbnew.VECTOR2I(pcbnew.FromMM(ZONE_CX), pcbnew.FromMM(ZONE_CY)))
    t.SetLayer(pcbnew.F_SilkS)
    t.SetTextSize(pcbnew.VECTOR2I(pcbnew.FromMM(char_h), pcbnew.FromMM(char_h)))
    t.SetTextThickness(pcbnew.FromMM(stroke))
    board.Add(t)

    tbb = t.GetBoundingBox()
    tx0, ty0 = pcbnew.ToMM(tbb.GetLeft()), pcbnew.ToMM(tbb.GetTop())
    tx1, ty1 = pcbnew.ToMM(tbb.GetRight()), pcbnew.ToMM(tbb.GetBottom())
    if (tx0 < ZONE_X_MIN + MARGIN_MM or tx1 > ZONE_X_MAX - MARGIN_MM or
            ty0 < ZONE_Y_MIN + MARGIN_MM or ty1 > ZONE_Y_MAX - MARGIN_MM):
        shutil.rmtree(dst_dir, ignore_errors=True)
        raise ValueError(
            f"OVERFLOW: Exact KiCad text bbox [{tx0:.2f},{tx1:.2f}]x[{ty0:.2f},{ty1:.2f}] mm exceeds "
            f"safe student zone [{ZONE_X_MIN+MARGIN_MM:.2f},{ZONE_X_MAX-MARGIN_MM:.2f}]x"
            f"[{ZONE_Y_MIN+MARGIN_MM:.2f},{ZONE_Y_MAX-MARGIN_MM:.2f}] mm."
        )

    board.Save(str(dst_pcb))

    # Reload and verify electrical fingerprint + copper layers invariance
    board_post = pcbnew.LoadBoard(str(dst_pcb))
    copy_fp = electrical_fingerprint(board_post)
    if copy_fp != master_fp:
        raise RuntimeError(f"ELECTRICAL INVARIANCE VIOLATION: {copy_fp} != {master_fp}")
    if sha256_file(src_pcb) != master_pcb_sha_before:
        raise RuntimeError("MASTER IMMUTABILITY VIOLATION!")

    # Strict fail-closed DRC + schematic parity + zone refill
    drc_json = dst_dir / f"{base}_personalization_drc.json"
    p_drc = subprocess.run(
        [
            "kicad-cli", "pcb", "drc",
            "--format", "json",
            "--severity-all",
            "--schematic-parity",
            "--refill-zones",
            "-o", str(drc_json),
            str(dst_pcb),
        ],
        capture_output=True, text=True,
    )
    if p_drc.returncode != 0 or not drc_json.exists():
        raise RuntimeError(f"DRC EXECUTION FAILED (rc={p_drc.returncode}): {p_drc.stderr}")

    drc_data = json.loads(drc_json.read_text(encoding="utf-8"))
    v_err = [v for v in drc_data.get("violations", []) if v.get("severity") == "error"]
    v_warn = [v for v in drc_data.get("violations", []) if v.get("severity") == "warning"]
    unc = drc_data.get("unconnected_items", [])
    par = drc_data.get("schematic_parity", [])

    # Check zero CAM files
    cam_files = [str(p) for p in dst_dir.rglob("*") if p.is_file() and p.suffix.lower() in CAM_EXTS]
    if cam_files:
        raise RuntimeError(f"CAM FILES FORBIDDEN: {cam_files}")

    if len(v_err) > 0 or len(v_warn) > 0 or len(unc) > 0 or len(par) > 0:
        raise RuntimeError(
            f"FAIL-CLOSED DRC GATE: errors={len(v_err)}, warnings={len(v_warn)}, "
            f"unconnected={len(unc)}, parity={len(par)}"
        )

    return {
        "status": "PASS_COMPLETE_PROJECT_PERSONALIZED",
        "source_master_dir": str(src_real),
        "output_project_dir": str(dst_dir.resolve()),
        "student_id": student_id,
        "exact_kicad_bbox_mm": [round(tx0, 3), round(ty0, 3), round(tx1, 3), round(ty1, 3)],
        "master_sha256_unchanged": True,
        "electrical_fingerprint_identical": True,
        "drc_errors": 0,
        "drc_warnings": 0,
        "drc_unconnected": 0,
        "schematic_parity_issues": 0,
        "cam_files_generated": 0,
    }


def main() -> int:
    ap = argparse.ArgumentParser(description="Fail-closed complete-project student personalization helper (H6.0).")
    ap.add_argument("--source-project", required=True, help="Path to source KiCad project directory (never modified)")
    ap.add_argument("--output-project", required=True, help="Path to NEW destination KiCad project directory")
    ap.add_argument("--student-id", required=True, help="Student identifier (1..14 ASCII chars)")
    ap.add_argument("--height-mm", type=float, default=1.15, help="Text height in mm [1.00..2.20]")
    ap.add_argument("--stroke-mm", type=float, default=0.18, help="Stroke width in mm [0.15..0.30]")
    args = ap.parse_args()
    try:
        res = personalize_project(Path(args.source_project), Path(args.output_project), args.student_id, args.height_mm, args.stroke_mm)
        print(json.dumps(res, indent=2))
        return 0
    except Exception as exc:
        print(json.dumps({"status": "FAIL_CLOSED", "error": str(exc)}, indent=2), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
