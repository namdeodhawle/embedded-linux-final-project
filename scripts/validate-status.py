#!/usr/bin/env python3
"""Validate two genuine client responses; no hardware identity claims."""
import datetime
import json
import math
import sys

def read_status(path):
    with open(path, encoding="utf-8") as f:
        sample = json.load(f)
    for field, maximum in (("cpu_percent", 100), ("memory_percent", 100),
                           ("uptime_seconds", float("inf"))):
        n = sample[field]
        if type(n) not in (int, float) or not math.isfinite(n) or not 0 <= n <= maximum:
            raise ValueError(f"invalid {field}: {n!r}")
    ts = datetime.datetime.strptime(sample["timestamp"], "%Y-%m-%dT%H:%M:%SZ")
    return sample, ts

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Usage: validate-status.py FIRST.json SECOND.json")
    try:
        a, ta = read_status(sys.argv[1])
        b, tb = read_status(sys.argv[2])
        if b["uptime_seconds"] <= a["uptime_seconds"]:
            raise ValueError("uptime did not increase")
        if tb <= ta:
            raise ValueError("timestamp did not advance; check target clock")
    except (OSError, ValueError, TypeError, KeyError) as error:
        sys.exit(f"FAIL: {error}")
    print("PASS two valid JSON responses with increasing uptime and UTC timestamp")
