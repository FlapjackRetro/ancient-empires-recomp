"""Replay artifact pickup, movement and placement using a disposable DOS fixture."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import struct
import subprocess
from uuid import uuid4

ROOT = Path(__file__).resolve().parents[1]


def stage_game(source, run):
    exe = bytearray((source / "AEPROG.EXE").read_bytes())
    if hashlib.sha1(exe).hexdigest() != "c35c216e15fc7eacecf943f648a1c83013787512":
        raise ValueError("The artifact replay needs AEPROG.EXE version 1.01")

    # Remap two in-level File menu callbacks in the fixture's DATA segment.
    # Award two pieces per pickup, then call the puzzle entry used by the
    # chamber. All board initialization, input and rendering run in-game.
    callbacks = 0x200 + 0xFA30 + 0x0C77
    struct.pack_into("<HH", exe, callbacks, 0x8AA2, 0x8BAB)
    (run / "AEPROG.EXE").write_bytes(exe)
    shutil.copyfile(source / "AE001.DAT", run / "AE001.DAT")

    # Give sign-in two initialized Explorer slots with tutorials disabled.
    data = bytearray((source / "AE000.DAT").read_bytes())
    start, end = struct.unpack_from("<II", data, 4 * 0x3D)
    profile = b"Artifact\0" + bytes.fromhex("05 00 10 00 01 00 01 00 00 00 FF FF 04 00 00 00 00 00")
    if end > len(data) or end - start != 2 + 10 * len(profile):
        raise ValueError("Unexpected AE000.DAT player table")
    data[start + 2:start + 2 + 2 * len(profile)] = profile * 2
    (run / "AE000.DAT").write_bytes(data)


def pixels(run, second, x, y, width, height):
    """Read a rectangle in logical (320x200) coordinates from the doubled frame."""
    path = run / f"shot_{second:03d}.0.ppm"
    frame = path.read_bytes()
    header = b"P6\n640 400\n255\n"
    if not frame.startswith(header) or len(frame) != len(header) + 640 * 400 * 3:
        raise ValueError(f"Invalid frame: {path}")
    rows = []
    for row in range(y * 2, (y + height) * 2):
        offset = len(header) + (row * 640 + x * 2) * 3
        rows.append(frame[offset:offset + width * 6])
    return b"".join(rows)


def verify_board(run):
    # Compare the piece's interior so a flashing selection border is harmless.
    source_cell = (32, 47, 24, 16)
    second_cell = (68, 47, 24, 16)
    target_cell = (144, 58, 24, 16)
    piece = pixels(run, 49, *source_cell)
    if piece != pixels(run, 54, *second_cell):
        raise ValueError("Right did not move the held piece into the next cell")
    if piece == pixels(run, 49, *target_cell) or piece != pixels(run, 59, *target_cell):
        raise ValueError("Enter did not place the piece in the empty board cell")
    if piece == pixels(run, 59, *source_cell):
        raise ValueError("The original cell still contains the piece")
    # The bottom instruction changes from pickup to drop while holding a piece.
    prompt = (196, 165, 123, 15)
    pickup = pixels(run, 49, *prompt)
    if pickup == pixels(run, 52, *prompt) or pickup != pixels(run, 59, *prompt):
        raise ValueError("Unexpected pickup/drop instructions")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", type=Path, default=ROOT.parent / "Empires")
    default_exe = "build/Release/empires.exe" if os.name == "nt" else "build/empires"
    parser.add_argument("--exe", type=Path, default=ROOT / default_exe)
    args = parser.parse_args()
    out = ROOT / "out" / "test_artifact"
    run = out / uuid4().hex
    run.mkdir(parents=True)
    print(f"Artifact replay files: {run}", flush=True)
    stage_game(args.game_dir, run)

    keys = ["1=ENTER,4=DOWN,5=ENTER,9=ENTER,13=ENTER,19=F2,21=DOWN,22=DOWN,23=ENTER,26=Y,28=ENTER,29=ENTER,30=SHOT"]
    for t in range(31, 43, 2):
        keys.extend([f"{t}=F2", f"{t + 1}=ENTER"])
    keys += ["44=F2,45=DOWN,46=ENTER,49=SHOT", "50=ENTER,52=SHOT",
             "53=RIGHT,54=SHOT,55=RIGHT,56=RIGHT,57=ENTER,59=SHOT"]
    with (run / "run.log").open("w") as log:
        result = subprocess.run([str(args.exe.resolve()), "--headless", "--game-dir", ".",
                                 "--keys", ",".join(keys), "--frame-dir", ".", "--frame-every",
                                 "99999", "--max-seconds", "60"], cwd=run, stdout=log,
                                stderr=subprocess.STDOUT, timeout=75)
    if result.returncode or (run / "misses.txt").exists():
        raise SystemExit(f"Artifact replay failed (exit 0x{result.returncode & 0xFFFFFFFF:08X}); see {run}")
    verify_board(run)
    print("PASS artifact piece pickup, movement and placement")


if __name__ == "__main__":
    main()
