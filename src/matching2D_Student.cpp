#include <numeric>
#include <iostream>
#include "matching2D.hpp"

#include <opencv2/features2d.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/xfeatures2d.hpp>
#include <opencv2/xfeatures2d/nonfree.hpp>

using namespace std;

// -----------------------------------------------------------------------------
// MP.5 + MP.6 : Matching descriptors (BF / FLANN + NN / KNN ratio test)
// descriptorType here is a CATEGORY string from main: "DES_BINARY" or "DES_HOG"
// -----------------------------------------------------------------------------
void matchDescriptors(std::vector<cv::KeyPoint> &kPtsSource, std::vector<cv::KeyPoint> &kPtsRef,
                      cv::Mat &descSource, cv::Mat &descRef,
                      std::vector<cv::DMatch> &matches, std::string descriptorType,
                      std::string matcherType, std::string selectorType)
{
    // Choose norm based on descriptor CATEGORY
    int normType = (descriptorType == "DES_HOG") ? cv::NORM_L2 : cv::NORM_HAMMING;

    bool crossCheck = false;
    cv::Ptr<cv::DescriptorMatcher> matcher;

    if (matcherType == "MAT_BF")
    {
        matcher = cv::BFMatcher::create(normType, crossCheck);
    }
    else if (matcherType == "MAT_FLANN")
    {
        // FLANN requires float descriptors
        if (descSource.type() != CV_32F) descSource.convertTo(descSource, CV_32F);
        if (descRef.type()    != CV_32F) descRef.convertTo(descRef,    CV_32F);
        matcher = cv::FlannBasedMatcher::create();
    }
    else
    {
        throw std::runtime_error("Unknown matcherType: " + matcherType);
    }

    if (selectorType == "SEL_NN")
    {
        matcher->match(descSource, descRef, matches);
    }
    else if (selectorType == "SEL_KNN")
    {
        std::vector<std::vector<cv::DMatch>> knnMatches;
        matcher->knnMatch(descSource, descRef, knnMatches, 2);

        // MP.6: Lowe ratio test
        const float ratioThresh = 0.8f;
        matches.clear();
        matches.reserve(knnMatches.size());
        for (auto &m : knnMatches)
        {
            if (m.size() < 2) continue;
            if (m[0].distance < ratioThresh * m[1].distance)
                matches.push_back(m[0]);
        }
    }
    else
    {
        throw std::runtime_error("Unknown selectorType: " + selectorType);
    }
}

// -----------------------------------------------------------------------------
// MP.4 : Descriptor extraction (BRISK, BRIEF, ORB, FREAK, AKAZE, SIFT)
// -----------------------------------------------------------------------------
void descKeypoints(std::vector<cv::KeyPoint> &keypoints, cv::Mat &img,
                   cv::Mat &descriptors, std::string descriptorType)
{
    cv::Ptr<cv::DescriptorExtractor> extractor;

    if (descriptorType == "BRISK")
    {
        int threshold = 30, octaves = 3;
        float patternScale = 1.0f;
        extractor = cv::BRISK::create(threshold, octaves, patternScale);
    }
    else if (descriptorType == "BRIEF")
    {
        extractor = cv::xfeatures2d::BriefDescriptorExtractor::create();
    }
    else if (descriptorType == "ORB")
    {
        extractor = cv::ORB::create(1000);
    }
    else if (descriptorType == "FREAK")
    {
        extractor = cv::xfeatures2d::FREAK::create();
    }
    else if (descriptorType == "AKAZE")
    {
        extractor = cv::AKAZE::create(); // use with AKAZE detector
    }
    else if (descriptorType == "SIFT")
    {
        extractor = cv::xfeatures2d::SIFT::create();
    }
    else
    {
        throw std::runtime_error("Unknown descriptorType: " + descriptorType);
    }

    double t = (double)cv::getTickCount();
    extractor->compute(img, keypoints, descriptors);
    t = ((double)cv::getTickCount() - t) / cv::getTickFrequency();
    std::cout << descriptorType << " descriptor extraction in " << 1000.0 * t << " ms" << std::endl;
}

// -----------------------------------------------------------------------------
// Original Shi-Tomasi detector
// -----------------------------------------------------------------------------
void detKeypointsShiTomasi(std::vector<cv::KeyPoint> &keypoints, cv::Mat &img, bool bVis)
{
    int blockSize = 4;
    double maxOverlap = 0.0;
    double minDistance = (1.0 - maxOverlap) * blockSize;
    int maxCorners = img.rows * img.cols / max(1.0, minDistance);

    double qualityLevel = 0.01;
    double k = 0.04;

    double t = (double)cv::getTickCount();
    std::vector<cv::Point2f> corners;
    cv::goodFeaturesToTrack(img, corners, maxCorners, qualityLevel, minDistance,
                            cv::Mat(), blockSize, false, k);

    for (auto &pt : corners)
    {
        cv::KeyPoint kp;
        kp.pt = cv::Point2f(pt.x, pt.y);
        kp.size = blockSize;
        keypoints.push_back(kp);
    }

    t = ((double)cv::getTickCount() - t) / cv::getTickFrequency();
    std::cout << "Shi-Tomasi detection with n=" << keypoints.size()
              << " keypoints in " << 1000.0 * t << " ms" << std::endl;

    if (bVis)
    {
        cv::Mat visImage = img.clone();
        cv::drawKeypoints(img, keypoints, visImage, cv::Scalar::all(-1),
                          cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
        cv::imshow("Shi-Tomasi Results", visImage);
        cv::waitKey(0);
    }
}

// -----------------------------------------------------------------------------
// MP.2 : Modern detectors (HARRIS, FAST, BRISK, ORB, AKAZE, SIFT)
// -----------------------------------------------------------------------------
void detKeypointsModern(std::vector<cv::KeyPoint> &keypoints, cv::Mat &imgGray,
                        std::string detectorType, bool bVis)
{
    keypoints.clear();

    if (detectorType == "HARRIS")
    {
        int blockSize = 2, aperture = 3;
        double k = 0.04;
        int minResponse = 100;
        int nmsSize = 2 * blockSize + 1;

        cv::Mat dst = cv::Mat::zeros(imgGray.size(), CV_32FC1);
        cv::cornerHarris(imgGray, dst, blockSize, aperture, k);
        cv::Mat dstNorm;
        cv::normalize(dst, dstNorm, 0, 255, cv::NORM_MINMAX, CV_32FC1);

        for (int y = 0; y < dstNorm.rows; ++y)
        {
            for (int x = 0; x < dstNorm.cols; ++x)
            {
                float resp = dstNorm.at<float>(y, x);
                if ((int)resp < minResponse) continue;

                bool isMax = true;
                for (int dy = -nmsSize / 2; dy <= nmsSize / 2 && isMax; ++dy)
                    for (int dx = -nmsSize / 2; dx <= nmsSize / 2 && isMax; ++dx)
                    {
                        int yy = std::min(std::max(y + dy, 0), dstNorm.rows - 1);
                        int xx = std::min(std::max(x + dx, 0), dstNorm.cols - 1);
                        if (dstNorm.at<float>(yy, xx) > resp) isMax = false;
                    }

                if (isMax)
                {
                    cv::KeyPoint kp;
                    kp.pt = cv::Point2f((float)x, (float)y);
                    kp.response = resp;
                    kp.size = 2.0f * aperture;
                    keypoints.push_back(kp);
                }
            }
        }
    }
    else
    {
        cv::Ptr<cv::FeatureDetector> detector;

        if (detectorType == "FAST")
            detector = cv::FastFeatureDetector::create(30, true, cv::FastFeatureDetector::TYPE_9_16);
        else if (detectorType == "BRISK")
            detector = cv::BRISK::create();
        else if (detectorType == "ORB")
            detector = cv::ORB::create(1000);
        else if (detectorType == "AKAZE")
            detector = cv::AKAZE::create();
        else if (detectorType == "SIFT")
            detector = cv::xfeatures2d::SIFT::create();
        else
            throw std::runtime_error("Unknown detectorType: " + detectorType);

        detector->detect(imgGray, keypoints);
    }

    std::cout << detectorType << " detection with n=" << keypoints.size() << " keypoints" << std::endl;

    if (bVis)
    {
        cv::Mat vis = imgGray.clone();
        cv::drawKeypoints(imgGray, keypoints, vis, cv::Scalar::all(-1),
                          cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
        cv::imshow(detectorType + " Keypoints", vis);
        cv::waitKey(0);
    }
}
