#pragma once

#include <opencv2/core.hpp>
#include <vector>


struct Armor {
    std::vector<cv::Point2f> corners;
    bool red;
};

std::vector<Armor> Binary(const cv::Mat& bgr, cv::Mat& mask);

extern "C" std::vector<std::vector<cv::Point2i>> Detect(const cv::Mat& bgr);
