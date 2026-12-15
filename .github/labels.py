"""Preview missing issue labels, or create only missing labels on explicit dispatch."""
import argparse
import os
from pathlib import Path
import subprocess

LABELS = {
    "bug": ("d73a4a", "Unexpected behavior"),
    "accessibility": ("f143ab", "Barrier affecting people with disabilities"),
    "enhancement": ("a2eeef", "New capability or improvement"),
    "documentation": ("0075ca", "Documentation feedback"),
    "regression": ("b60205", "Previously working behavior changed between builds"),
    "setup": ("006b75", "Import, verification, shader preparation or first launch"),
    "graphics": ("5319e7", "Rendering, HUD or overlay appearance"),
    "input": ("0052cc", "Controls, controller detection and prompts"),
    "progress": ("196f61", "Local saves, profiles, transfers, trophies and statistics"),
    "audio-video": ("a34178", "Sound, dialogue, movie playback and synchronization"),
    "language": ("1d76db", "Translation, text or language selection"),
    "performance": ("fbca04", "Comparable performance measurements"),
    "compatibility": ("0e8a16", "Test observations for a specific edition and version"),
}


def sync(repo, apply, run=subprocess.run):
    result = run(["gh", "api", "--paginate", f"repos/{repo}/labels?per_page=100",
                  "--jq", ".[].name"], text=True, capture_output=True, check=True)
    present = {name.casefold() for name in result.stdout.splitlines()}
    rows = ["## Issue labels", "", "| Label | Result |", "| --- | --- |"]
    for name, (color, description) in LABELS.items():
        state = "Already present"
        if name.casefold() not in present:
            state = "Missing"
            if apply:
                run(["gh", "label", "create", name, "--repo", repo, "--color", color,
                     "--description", description], check=True)
                state = "Created"
        rows.append(f"| {name} | {state} |")
    return "\n".join(rows) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    output = sync(os.environ["GITHUB_REPOSITORY"], args.apply)
    print(output)
    if os.getenv("GITHUB_STEP_SUMMARY"):
        Path(os.environ["GITHUB_STEP_SUMMARY"]).write_text(output, encoding="utf-8")

