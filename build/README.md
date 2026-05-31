# 2D Feature Tracking Mid-Term Project

## MP.0 Mid-Term Report Summary

This writeup describes how each rubric point (MP.1 to MP.9) was addressed and verified.

| Task | Description | Implemented |
|------|--------------|--------------|
| MP.1 | Implemented ring buffer to hold up to 2 images in memory; the oldest is removed when a new one arrives. | Yes |
| MP.2 | Added multiple keypoint detectors (HARRIS, FAST, BRISK, ORB, AKAZE, SIFT) selectable by string. | Yes |
| MP.3 | Cropped keypoints to the preceding vehicle using bounding box (535, 180, 180, 150). | Yes |
| MP.4 | Integrated keypoint descriptors (BRIEF, ORB, FREAK, AKAZE, SIFT) selectable by string. | Yes |
| MP.5 | Implemented both Brute-Force and FLANN matchers. | Yes |
| MP.6 | Added KNN matching with distance ratio test (0.8 threshold). | Yes |
| MP.7 | Counted number of keypoints in the vehicle ROI for each detector and logged results to CSV. | Yes |
| MP.8 | Counted number of matched keypoints for all detector/descriptor combinations. | Yes |
| MP.9 | Logged timing for detection and description, analyzed data, and identified Top-3 combinations. | Yes |

All results are supported by CSV output files (`results_keypoints.csv`, `results_matches.csv`, `results_timing.csv`) and the summary report (`summary_report.md`).

---

## Objective
Implement a full feature-tracking pipeline using OpenCV, evaluate keypoint detectors and descriptors, and identify the best-performing combinations for real-time vehicle tracking.

---

## MP.1 Data Buffer
Implemented a ring buffer of size 2 using a vector of `DataFrame` objects. The oldest frame is erased once the buffer exceeds capacity.

## MP.2 Keypoint Detection
Integrated multiple detectors (`SHITOMASI`, `HARRIS`, `FAST`, `BRISK`, `ORB`, `AKAZE`, `SIFT`) selectable via string parameter.

## MP.3 Keypoint Cropping
Filtered keypoints inside the vehicle ROI: `cv::Rect(535, 180, 180, 150)` to focus evaluation on the preceding vehicle.

## MP.4 Descriptors
Implemented descriptors (`BRIEF`, `ORB`, `FREAK`, `AKAZE`, `SIFT`), selectable via string parameter.

## MP.5 Matching
Implemented Brute-Force (BF) and FLANN-based matchers, switchable via `matcherType`.

## MP.6 KNN and Ratio Test
Added KNN matching (`k=2`) and a ratio test (`t=0.8`) to remove ambiguous matches.

## MP.7 Keypoint Statistics
Average number of keypoints in vehicle ROI:

| Detector | Avg. Keypoints |
|-----------|----------------|
| AKAZE | 167.0 |
| BRISK | 276.2 |
| FAST | 149.1 |
| HARRIS | 29.5 |
| ORB | 203.3 |
| SHITOMASI | 117.9 |
| SIFT | 138.6 |

## MP.8 Matching Results
Top 10 combinations by average matches:

| Detector | Descriptor | Avg. Matches |
|-----------|-------------|--------------|
| BRISK | BRIEF | 189.3 |
| BRISK | SIFT | 182.9 |
| BRISK | BRISK | 174.4 |
| BRISK | FREAK | 169.3 |
| BRISK | ORB | 168.2 |
| ORB | ORB | 143.9 |
| ORB | SIFT | 142.4 |
| AKAZE | SIFT | 141.1 |
| AKAZE | BRIEF | 140.7 |
| AKAZE | AKAZE | 139.9 |

## MP.9 Timing and Efficiency
Fastest 10 combinations by average total time (ms):

| Detector | Descriptor | Total Time (ms) |
|-----------|-------------|----------------|
| FAST | ORB | 1.26 |
| FAST | BRIEF | 1.32 |
| ORB | BRIEF | 6.07 |
| HARRIS | BRIEF | 6.80 |
| SHITOMASI | BRIEF | 13.66 |
| ORB | ORB | 14.07 |
| FAST | SIFT | 14.25 |
| SHITOMASI | ORB | 14.91 |
| HARRIS | SIFT | 18.39 |
| SHITOMASI | SIFT | 20.74 |

### **Top-3 Recommended Combinations (Efficiency = matches/ms)**
| Rank | Detector | Descriptor | Avg. Matches | Total (ms) | Efficiency | Comment |
|------|-----------|-------------|--------------|-------------|-------------|----------|
| 1 | FAST | ORB | 119.0 | 1.26 | 94.47 | Best overall speed-accuracy trade-off |
| 2 | FAST | BRIEF | 122.1 | 1.32 | 92.54 | Very fast and robust |
| 3 | ORB | BRIEF | 101.0 | 6.07 | 16.64 | Balanced performance |

---

## Conclusion
The project successfully demonstrates a complete feature detection, description, and matching pipeline.  
**FAST + ORB** and **FAST + BRIEF** emerge as the best real-time combinations for vehicle tracking achieving high efficiency and robustness while staying under 2 ms total processing time per frame.

---

**Generated CSVs:**  
- `results_keypoints.csv`  
- `results_matches.csv`  
- `results_timing.csv`  
- `summary_report.md`

**Author:** Sabrina Palis  
**Course:** Udacity Sensor Fusion Nanodegree
