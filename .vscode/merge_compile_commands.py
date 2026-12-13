#!/usr/bin/env python3
"""Merge every <project>/build/compile_commands.json into .vscode/compile_commands.json."""
import glob
import json
import os

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
merged = []
for path in sorted(glob.glob(os.path.join(root, "*", "build", "compile_commands.json"))):
    with open(path) as f:
        merged += json.load(f)

with open(os.path.join(root, ".vscode", "compile_commands.json"), "w") as f:
    json.dump(merged, f, indent=1)
print(f"merged {len(merged)} entries")
