#!/usr/bin/env python3
# analyze_results.py  no external deps

import csv
from collections import defaultdict, namedtuple
from math import inf

Key = namedtuple("Key", ["detector", "descriptor"])

def read_rows(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))

def to_float(s, default=0.0):
    try:
        return float(s)
    except:
        return default

def avg(lst):
    return sum(lst) / len(lst) if lst else 0.0

def fmt(x, n=3):
    return f"{x:.{n}f}"

def main():
    # Load CSVs
    kp_rows   = read_rows("results_keypoints.csv")   # detector,imgIndex,num_kp_roi,mean_size
    match_rows= read_rows("results_matches.csv")     # detector,descriptor,imgIndex,num_matches
    time_rows = read_rows("results_timing.csv")      # detector,descriptor,imgIndex,detect_ms,describe_ms

    # --- MP.7: average #keypoints in ROI per detector ---
    kp_by_det = defaultdict(list)
    for r in kp_rows:
        kp_by_det[r["detector"]].append(int(r["num_kp_roi"]))
    print("\n=== MP.7: Average keypoints in ROI per detector ===")
    kp_summary = []
    for det, vals in sorted(kp_by_det.items()):
        m = avg(vals)
        kp_summary.append((det, m))
        print(f"{det:10s}  avg_kp={fmt(m,1)}")
    
    # --- MP.8: average #matches per (detector, descriptor) ---
    matches_by_combo = defaultdict(list)
    for r in match_rows:
        key = Key(r["detector"], r["descriptor"])
        matches_by_combo[key].append(int(r["num_matches"]))
    print("\n=== MP.8: Average matches per (detector, descriptor) ===")
    match_summary = []
    for key, vals in matches_by_combo.items():
        m = avg(vals)
        match_summary.append((key, m))
    for key, m in sorted(match_summary, key=lambda x: x[1], reverse=True)[:10]:
        print(f"{key.detector:10s} + {key.descriptor:7s}  avg_matches={fmt(m,1)}")

    # --- MP.9: average times per (detector, descriptor) ---
    time_by_combo = defaultdict(lambda: {"detect": [], "describe": []})
    for r in time_rows:
        key = Key(r["detector"], r["descriptor"])
        time_by_combo[key]["detect"].append(to_float(r["detect_ms"]))
        time_by_combo[key]["describe"].append(to_float(r["describe_ms"]))
    print("\n=== MP.9: Average timing (ms) per (detector, descriptor) ===")
    timing_summary = []
    for key, d in time_by_combo.items():
        det_ms  = avg(d["detect"])
        desc_ms = avg(d["describe"])
        total   = det_ms + desc_ms
        timing_summary.append((key, det_ms, desc_ms, total))
    for key, det_ms, desc_ms, total in sorted(timing_summary, key=lambda x: x[3])[:10]:
        print(f"{key.detector:10s} + {key.descriptor:7s}  detect={fmt(det_ms)}  describe={fmt(desc_ms)}  total={fmt(total)}")

    # --- Rank Top-3 by efficiency = avg_matches / total_ms ---
    # Merge match_summary + timing_summary
    times = { (k.detector, k.descriptor): total for (k, _, __, total) in timing_summary }
    eff = []
    for (k, m) in match_summary:
        total = times.get((k.detector, k.descriptor), None)
        if total is None or total <= 0: 
            continue
        eff.append((k, m, total, m/total))
    eff_sorted = sorted(eff, key=lambda x: x[3], reverse=True)[:3]

    print("\n=== TOP-3 combos (matches per millisecond) ===")
    if not eff_sorted:
        print("No combos found (check CSVs).")
    else:
        for rank, (k, m, total, e) in enumerate(eff_sorted, 1):
            print(f"{rank}. {k.detector:10s} + {k.descriptor:7s}  avg_matches={fmt(m,1)}  total_ms={fmt(total)}  efficiency={fmt(e)}")

    # Optional: write a brief markdown summary file to include in your report
    with open("summary_report.md", "w") as f:
        f.write("# Summary: Feature Tracking Results\n\n")
        f.write("## MP.7  Average keypoints in ROI per detector\n\n")
        for det, m in kp_summary:
            f.write(f"- **{det}**: {fmt(m,1)} keypoints\n")
        f.write("\n## MP.8  Average matches per detector/descriptor (Top 10)\n\n")
        for key, m in sorted(match_summary, key=lambda x: x[1], reverse=True)[:10]:
            f.write(f"- **{key.detector} + {key.descriptor}**: {fmt(m,1)} matches\n")
        f.write("\n## MP.9  Average timing (ms) per combo (Top 10 fastest)\n\n")
        for key, det_ms, desc_ms, total in sorted(timing_summary, key=lambda x: x[3])[:10]:
            f.write(f"- **{key.detector} + {key.descriptor}**: detect {fmt(det_ms)} ms, describe {fmt(desc_ms)} ms, total {fmt(total)} ms\n")
        f.write("\n## Top-3 Recommended Combinations (matches per ms)\n\n")
        if eff_sorted:
            for rank, (k, m, total, e) in enumerate(eff_sorted, 1):
                f.write(f"{rank}. **{k.detector} + {k.descriptor}**  avg matches {fmt(m,1)}, total {fmt(total)} ms, efficiency {fmt(e)}\n")
        else:
            f.write("No data.\n")
    print("\nWrote summary_report.md")
    
if __name__ == "__main__":
    main()
