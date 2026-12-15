"""Generate a Markdown comparison from numeric workflow inputs. No network access."""
from decimal import Decimal
import os
import re
import sys
from urllib.parse import urlencode

METRICS = {
    "fps": ("Average FPS", "FPS"),
    "low": ("1% low", "FPS"),
    "p99": ("p99 frame time", "ms"),
    "cpu": ("CPU", "%"),
    "gpu": ("GPU", "%"),
    "memory": ("Resident memory", "MiB"),
}


def report(values):
    rows = []
    for key, (title, unit) in METRICS.items():
        raw = values.get(key, "").strip()
        if not raw:
            continue
        parts = raw.split()
        if len(parts) != 2 or not all(re.fullmatch(r"[0-9]{1,8}(?:\.[0-9]{1,4})?", v) for v in parts):
            raise ValueError(f"{title} needs two values separated by a space. Use up to eight digits before the decimal point and up to four decimal places. Omit units and thousands separators.")
        a, b = map(Decimal, parts)
        if unit == "%" and max(a, b) > 100:
            raise ValueError(f"{title} must be between 0 and 100.")
        if unit in ("FPS", "ms") and min(a, b) == 0:
            raise ValueError(f"{title} must be positive.")
        change = b - a
        delta_unit = "pp" if unit == "%" else unit
        rows.append(f"| {title} ({unit}) | {a} | {b} | {change:+f} {delta_unit} |")
    if not rows:
        raise ValueError("Provide at least one pair, for example 13.87 13.93 in GPU.")
    # Only formatted numeric rows and fixed captions go into GitHub URLs.
    measurements = "\n".join([
        "| Measurement | A | B | B − A |", "| --- | ---: | ---: | ---: |",
        *rows, "", "pp = percentage points.",
    ])
    tracker = "https://github.com/VasyanVC/Reclassified/issues"
    drafts = []
    for template, label in [("comparison", "Draft a comparison"), ("regression", "Draft a regression")]:
        query = urlencode({"template": template + ".yml", "results": measurements})
        drafts.append(f"[{label}]({tracker}/new?{query})")
    return "\n".join([
        "## Run comparison", "", "| Measurement | A | B | B − A |",
        "| --- | ---: | ---: | ---: |", *rows, "",
        "pp = percentage points. A higher p99 means a longer frame time.",
        "Record the edition, patch, builds, scene and repetitions when sharing these values.",
        "A single pair cannot establish a regression.", "",
        " · ".join(drafts), "",
        "These links open editable issue forms. Review the numbers and add context before submitting.",
        "If a report already exists, copy the table below into a reply instead.", "",
        "```markdown", measurements, "```", "",
    ])


if __name__ == "__main__":
    try:
        summary = report({k: os.getenv("PAIR_" + k.upper(), "") for k in METRICS})
    except ValueError as error:
        print(f"::error::{error}")
        sys.exit(1)
    print(summary)
    if os.getenv("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as output:
            output.write(summary)

