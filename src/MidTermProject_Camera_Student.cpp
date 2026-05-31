/* INCLUDES FOR THIS PROJECT */
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <limits>
#include <opencv2/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/features2d.hpp>
#include <opencv2/xfeatures2d.hpp>
#include <opencv2/xfeatures2d/nonfree.hpp>

#include "dataStructures.h"
#include "matching2D.hpp"

using namespace std;

// Append a CSV line to file (creates the file if it doesn't exist)
inline void appendCSV(const std::string &file, const std::string &line) {
    std::ofstream out(file, std::ios::app);
    out << line << "\n";
}

/* MAIN PROGRAM */
int main(int argc, const char *argv[])
{
    /* INIT VARIABLES AND DATA STRUCTURES */

    // data location
    string dataPath = "../";

    // camera
    string imgBasePath = dataPath + "images/";
    string imgPrefix   = "KITTI/2011_09_26/image_00/data/000000"; // left camera, color
    string imgFileType = ".png";
    int imgStartIndex  = 0;  // first file index to load
    int imgEndIndex    = 9;  // last file index to load
    int imgFillWidth   = 4;  // e.g. img-0001.png

    // misc
    const size_t bufferSize = 2;  // ring buffer size
    vector<DataFrame> dataBuffer;
    bool bVis = false;

    // Benchmark setup (MP.7MP.9)
    std::vector<std::string> detectorList   = {"SHITOMASI","HARRIS","FAST","BRISK","ORB","AKAZE","SIFT"};
    std::vector<std::string> descriptorList = {"BRISK","BRIEF","ORB","FREAK","AKAZE","SIFT"};

    // reset CSVs
    {
        std::ofstream("results_keypoints.csv") << "detector,imgIndex,num_kp_roi,mean_size\n";
        std::ofstream("results_matches.csv")   << "detector,descriptor,imgIndex,num_matches\n";
        std::ofstream("results_timing.csv")    << "detector,descriptor,imgIndex,detect_ms,describe_ms\n";
    }

    // ===== Loop over detector × descriptor combinations =====
    for (const auto &detectorType : detectorList)
    {
        for (const auto &descriptorType : descriptorList)
        {
            // Skip invalid/fragile combos (especially on OpenCV 4.1.0)
            if (descriptorType == "AKAZE" && detectorType != "AKAZE") continue;
            if (descriptorType == "ORB"   && (detectorType == "SIFT" || detectorType == "HARRIS")) continue;

            std::cout << "\n=== Running combo: " << detectorType << " + " << descriptorType << " ===\n";
            dataBuffer.clear();

            // --- process the image sequence ---
            for (size_t imgIndex = 0; imgIndex <= imgEndIndex - imgStartIndex; imgIndex++)
            {
                // assemble filename
                std::ostringstream imgNumber;
                imgNumber << setfill('0') << setw(imgFillWidth) << imgStartIndex + imgIndex;
                string imgFullFilename = imgBasePath + imgPrefix + imgNumber.str() + imgFileType;

                // load and grayscale
                cv::Mat img = cv::imread(imgFullFilename);
                cv::Mat imgGray;
                cv::cvtColor(img, imgGray, cv::COLOR_BGR2GRAY);

                // MP.1 ring buffer
                DataFrame frame;
                frame.cameraImg = imgGray;
                dataBuffer.push_back(frame);
                if (dataBuffer.size() > bufferSize) dataBuffer.erase(dataBuffer.begin());

                // DETECT KEYPOINTS
                std::vector<cv::KeyPoint> keypoints;
                double t0 = (double)cv::getTickCount();
                if (detectorType == "SHITOMASI")
                    detKeypointsShiTomasi(keypoints, imgGray, false);
                else
                    detKeypointsModern(keypoints, imgGray, detectorType, false);
                double detect_ms = ((double)cv::getTickCount() - t0) / cv::getTickFrequency() * 1000.0;

                // MP.3 : filter to vehicle ROI
                cv::Rect vehicleRect(535, 180, 180, 150);
                {
                    std::vector<cv::KeyPoint> filtered;
                    filtered.reserve(keypoints.size());
                    for (const auto &kp : keypoints)
                        if (vehicleRect.contains(kp.pt)) filtered.push_back(kp);
                    keypoints.swap(filtered);
                }

                // MP.7 : log keypoint count + mean size
                double meanSize = 0.0;
                for (const auto &kp : keypoints) meanSize += kp.size;
                if (!keypoints.empty()) meanSize /= (double)keypoints.size();
                appendCSV("results_keypoints.csv",
                          detectorType + "," + std::to_string(imgIndex) + "," +
                          std::to_string(keypoints.size()) + "," + std::to_string(meanSize));

                // store kpts
                (dataBuffer.end() - 1)->keypoints = keypoints;

                // DESCRIBE
                cv::Mat descriptors;
                bool comboFailed = false;
                double describe_ms = 0.0;

                try
                {
                    t0 = (double)cv::getTickCount();
                    descKeypoints((dataBuffer.end() - 1)->keypoints,
                                  (dataBuffer.end() - 1)->cameraImg,
                                  descriptors, descriptorType);
                    describe_ms = ((double)cv::getTickCount() - t0) / cv::getTickFrequency() * 1000.0;
                }
                catch (const cv::Exception &e)
                {
                    std::cerr << "[WARN] Descriptor failed for combo "
                              << detectorType << " + " << descriptorType
                              << " on img " << imgIndex << ": " << e.what() << std::endl;
                    comboFailed = true;
                }

                // timing log (even if failed we log detect_ms; describe_ms may be 0)
                appendCSV("results_timing.csv",
                          detectorType + "," + descriptorType + "," + std::to_string(imgIndex) + "," +
                          std::to_string(detect_ms) + "," + std::to_string(describe_ms));

                if (comboFailed) break; // move to next combo

                (dataBuffer.end() - 1)->descriptors = descriptors;

                // MATCH (requires two frames)
                if (dataBuffer.size() > 1)
                {
                    std::vector<cv::DMatch> matches;

                    std::string matcherType = "MAT_BF";        // MP.8 requires BF
                    std::string selectorType = "SEL_KNN";      // use KNN + ratio
                    std::string descriptorCategory = (descriptorType == "SIFT") ? "DES_HOG" : "DES_BINARY";

                    matchDescriptors((dataBuffer.end() - 2)->keypoints, (dataBuffer.end() - 1)->keypoints,
                                     (dataBuffer.end() - 2)->descriptors, (dataBuffer.end() - 1)->descriptors,
                                     matches, descriptorCategory, matcherType, selectorType);

                    (dataBuffer.end() - 1)->kptMatches = matches;

                    // MP.8 : log number of matches
                    appendCSV("results_matches.csv",
                              detectorType + "," + descriptorType + "," +
                              std::to_string(imgIndex) + "," + std::to_string(matches.size()));

                    // Optional visualization toggle
                    if (bVis && imgIndex == 1)
                    {
                        cv::Mat matchImg = ((dataBuffer.end() - 1)->cameraImg).clone();
                        cv::drawMatches((dataBuffer.end() - 2)->cameraImg, (dataBuffer.end() - 2)->keypoints,
                                        (dataBuffer.end() - 1)->cameraImg, (dataBuffer.end() - 1)->keypoints,
                                        matches, matchImg,
                                        cv::Scalar::all(-1), cv::Scalar::all(-1),
                                        std::vector<char>(), cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);

                        std::string windowName = "Matching keypoints between two camera images";
                        cv::namedWindow(windowName, 7);
                        cv::imshow(windowName, matchImg);
                        std::cout << "Press key to continue..." << std::endl;
                        cv::waitKey(0);
                    }
                }
            } // end image loop

            std::cout << "Finished combo: " << detectorType << " + " << descriptorType << std::endl;
        } // end descriptor loop
    } // end detector loop

    std::cout << "\nAll combinations done. CSVs written:\n"
                 " - results_keypoints.csv\n"
                 " - results_matches.csv\n"
                 " - results_timing.csv\n";

    return 0;
}
