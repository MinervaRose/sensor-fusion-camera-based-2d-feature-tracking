# Summary: Feature Tracking Results

## MP.7  Average keypoints in ROI per detector

- **AKAZE**: 167.0 keypoints
- **BRISK**: 276.2 keypoints
- **FAST**: 149.1 keypoints
- **HARRIS**: 29.5 keypoints
- **ORB**: 203.3 keypoints
- **SHITOMASI**: 117.9 keypoints
- **SIFT**: 138.6 keypoints

## MP.8  Average matches per detector/descriptor (Top 10)

- **BRISK + BRIEF**: 189.3 matches
- **BRISK + SIFT**: 182.9 matches
- **BRISK + BRISK**: 174.4 matches
- **BRISK + FREAK**: 169.3 matches
- **BRISK + ORB**: 168.2 matches
- **ORB + ORB**: 143.9 matches
- **ORB + SIFT**: 142.4 matches
- **AKAZE + SIFT**: 141.1 matches
- **AKAZE + BRIEF**: 140.7 matches
- **AKAZE + AKAZE**: 139.9 matches

## MP.9  Average timing (ms) per combo (Top 10 fastest)

- **FAST + ORB**: detect 0.643 ms, describe 0.617 ms, total 1.260 ms
- **FAST + BRIEF**: detect 0.674 ms, describe 0.645 ms, total 1.320 ms
- **ORB + BRIEF**: detect 5.473 ms, describe 0.597 ms, total 6.070 ms
- **HARRIS + BRIEF**: detect 6.572 ms, describe 0.230 ms, total 6.802 ms
- **SHITOMASI + BRIEF**: detect 12.638 ms, describe 1.025 ms, total 13.663 ms
- **ORB + ORB**: detect 10.770 ms, describe 3.298 ms, total 14.068 ms
- **FAST + SIFT**: detect 0.646 ms, describe 13.600 ms, total 14.246 ms
- **SHITOMASI + ORB**: detect 14.231 ms, describe 0.676 ms, total 14.906 ms
- **HARRIS + SIFT**: detect 6.906 ms, describe 11.485 ms, total 18.391 ms
- **SHITOMASI + SIFT**: detect 6.928 ms, describe 13.810 ms, total 20.738 ms

## Top-3 Recommended Combinations (matches per ms)

1. **FAST + ORB**  avg matches 119.0, total 1.260 ms, efficiency 94.473
2. **FAST + BRIEF**  avg matches 122.1, total 1.320 ms, efficiency 92.536
3. **ORB + BRIEF**  avg matches 101.0, total 6.070 ms, efficiency 16.640
