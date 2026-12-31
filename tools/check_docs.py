#!/usr/bin/env python3
"""Check the programs in the documentation.

- Every piece of code in the guide "A complete game" is in examples/platform.s16.
- examples/hello.s16 and stars.s16 are the programs of "Your first game".
- With --build, all programs with a title are compiled. This needs the program `starling`,
  see docs/src/guides/c.md.
"""

import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GUIDES = ROOT / "docs" / "src"


def blocks(page, language="[a-z]*"):
    return re.findall(rf"^```{language}\n(.*?)^```$", page.read_text("utf-8"), re.S | re.M)


def main():
    errors = []

    game = (ROOT / "examples" / "platform.s16").read_text("utf-8")
    for block in blocks(GUIDES / "guides" / "complete-game.md"):
        if not block.startswith("starling ") and block not in game:
            errors.append("complete-game.md: not in examples/platform.s16:\n" + block)

    examples = [(ROOT / "examples" / f"{name}.s16").read_text("utf-8") for name in ("hello", "stars")]
    if blocks(GUIDES / "guides" / "starling-16-first-game.md", "lua") != examples:
        errors.append("starling-16-first-game.md: other programs than examples/hello.s16 and stars.s16")

    if "--build" in sys.argv[1:]:
        programs = [
            (f"{page.relative_to(ROOT)}, program {number}", block)
            for page in sorted(GUIDES.rglob("*.md"))
            for number, block in enumerate(blocks(page, "lua"), 1)
            if block.startswith("-- title:")
        ]
        files = [*(ROOT / "examples").rglob("*.s16"), *(ROOT / "template").glob("*.s16")]
        programs += [(str(file.relative_to(ROOT)), file.read_text("utf-8")) for file in files]
        with tempfile.TemporaryDirectory() as folder:
            source, rom = Path(folder, "game.s16"), Path(folder, "game.rom")
            for name, text in programs:
                source.write_text(text, "utf-8")
                done = subprocess.run(["starling", "build", source, rom], capture_output=True, text=True)
                if done.returncode:
                    errors.append(f"{name}: {done.stderr.strip()}")
        print(f"{len(programs)} programs compiled")

    for error in errors:
        print(error, file=sys.stderr)
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
