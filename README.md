<div align="center">

# 📷 Sensor Fusion — Camera-Based 2D Feature Tracking

### Keypoint Detection, Description, and Matching for Autonomous Vehicle Perception

![C++](https://img.shields.io/badge/C++-Computer_Vision-blue?style=for-the-badge&logo=cplusplus)
![OpenCV](https://img.shields.io/badge/OpenCV-Feature_Tracking-green?style=for-the-badge&logo=opencv)
![Sensor Fusion](https://img.shields.io/badge/Sensor_Fusion-Camera_Perception-orange?style=for-the-badge)
![Autonomous Driving](https://img.shields.io/badge/Autonomous_Driving-Object_Tracking-red?style=for-the-badge)
![Computer Vision](https://img.shields.io/badge/Computer_Vision-Keypoint_Matching-purple?style=for-the-badge)

Udacity Sensor Fusion Nanodegree Project

</div>

---

# Overview

Before an autonomous vehicle can understand motion, estimate object trajectories, or fuse information from multiple sensors, it must first establish correspondences between successive camera frames.

This project explores one of the fundamental building blocks of computer vision:

**2D Feature Tracking**

The objective is to detect visual features in a sequence of images, describe them mathematically, and match them across frames in order to identify persistent points of interest.

The project evaluates multiple detector and descriptor combinations to compare their performance in terms of:

- Detection quality
- Matching accuracy
- Computational efficiency

---

## Feature Tracking Example

<p align="center">
  <img src="images/keypoints.png" width="820">
</p>

---

# Project Objectives

The goals of this project were to:

- Detect visual keypoints in camera images
- Extract robust feature descriptors
- Match features across image sequences
- Compare detector performance
- Compare descriptor performance
- Evaluate computational efficiency
- Build a reusable perception pipeline

---

# Why Feature Tracking Matters

Feature tracking is one of the foundational technologies behind:

- Visual odometry
- SLAM (Simultaneous Localization and Mapping)
- Structure-from-Motion
- Object Tracking
- Autonomous Driving
- Augmented Reality
- Robotics Navigation

A reliable tracking system allows a vehicle to recognize the same physical object across multiple frames and estimate how it moves relative to the camera.

---

# Processing Pipeline

```text
Image Sequence
        ↓
Keypoint Detection
        ↓
Descriptor Extraction
        ↓
Feature Matching
        ↓
Performance Evaluation
```

---

# Keypoint Detectors Evaluated

The project compares several popular feature detectors.

## Harris

One of the classic corner detectors.

Characteristics:

- Historically important
- Corner-focused
- Computationally heavier than modern alternatives

---

## FAST

Features from Accelerated Segment Test.

Characteristics:

- Very fast
- Widely used in real-time applications
- Efficient for embedded systems

---

## BRISK

Binary Robust Invariant Scalable Keypoints.

Characteristics:

- Scale invariant
- Rotation invariant
- Efficient binary descriptor support

---

## ORB

Oriented FAST and Rotated BRIEF.

Characteristics:

- Computationally efficient
- Suitable for real-time systems
- Common in robotics applications

---

## AKAZE

Accelerated KAZE Features.

Characteristics:

- Non-linear scale space
- Strong detection performance
- Good balance between speed and robustness

---

## SIFT

Scale-Invariant Feature Transform.

Characteristics:

- Highly robust
- Scale invariant
- Rotation invariant
- Often considered a benchmark feature detector

---

# Descriptor Extraction

After keypoints are detected, descriptors are generated to create a mathematical representation of each feature.

Descriptors evaluated include:

- BRISK
- BRIEF
- ORB
- FREAK
- AKAZE
- SIFT

These descriptors are later used to identify corresponding features across image frames.

---

# Feature Matching

Once descriptors are extracted, the project matches features between successive images.

Two matching approaches are evaluated:

## Brute Force Matching

Every descriptor is compared against every candidate.

Advantages:

- Simple
- Reliable

Disadvantages:

- Computationally expensive

---

## FLANN Matching

Fast Library for Approximate Nearest Neighbors.

Advantages:

- Faster search
- Better scalability

Disadvantages:

- Additional complexity

---

# Ring Buffer Optimization

The project introduces a ring buffer architecture to manage image data efficiently.

Benefits include:

- Reduced memory consumption
- Faster processing
- Scalable image sequence handling

Instead of storing every frame, only the most recent images are retained.

---

# Evaluation Criteria

Detector and descriptor combinations are compared according to:

## Detection Performance

- Number of detected keypoints
- Stability across frames

## Matching Performance

- Match quality
- Match consistency

## Computational Performance

- Detection speed
- Descriptor extraction speed
- Matching speed

---

# Technical Skills Demonstrated

## Computer Vision

- Feature Detection
- Descriptor Extraction
- Feature Matching
- Visual Tracking

## Autonomous Systems

- Camera-Based Perception
- Object Tracking Foundations
- Sensor Data Processing

## Software Engineering

- Modern C++
- OpenCV
- Performance Evaluation
- Memory Optimization

---

# Repository Structure

```text
src/
├── matching2D.cpp
├── matching2D.hpp
├── dataStructures.h

images/
├── KITTI/

README.md
```

---

# Key Concepts Explored

- Feature Detection
- Feature Description
- Feature Matching
- Harris Corners
- FAST
- BRISK
- ORB
- AKAZE
- SIFT
- FLANN
- Computer Vision
- Sensor Fusion

---

# Why This Project Matters

Modern autonomous vehicles combine information from:

- Cameras
- LiDAR
- Radar
- GPS
- IMU Sensors

Before sensor fusion can occur, reliable visual features must first be extracted and tracked.

This project provides the camera-based perception foundation upon which later object tracking, localization, and sensor fusion systems are built.

---

# Related Sensor Fusion Projects

This repository is part of a broader autonomous systems portfolio including:

- LiDAR Obstacle Detection
- Camera-Based 2D Feature Tracking
- 3D Object Tracking
- Extended Kalman Filter Sensor Fusion
- Kidnapped Vehicle Localization
- Highway Path Planning
- PID Control

Together these projects cover perception, localization, planning, and control for autonomous systems.

---

# Learning Outcomes

This project provided practical experience with:

- Computer Vision Pipelines
- Keypoint Detection
- Feature Description
- Descriptor Matching
- Performance Benchmarking
- Camera-Based Perception Systems

It also serves as a foundation for more advanced sensor fusion workflows involving camera and LiDAR integration.

---

# Build Instructions

## Dependencies

- CMake
- OpenCV
- GCC / G++
- Modern C++ Compiler

## Build

```bash
mkdir build
cd build

cmake ..
make
```

Run:

```bash
./2D_feature_tracking
```

---

# Disclaimer

This repository is provided for educational and portfolio purposes.

Students may study the code and reports for learning purposes, but submitting this work as coursework would constitute plagiarism and may violate academic integrity policies.

Copyright © Sabrina Palis
