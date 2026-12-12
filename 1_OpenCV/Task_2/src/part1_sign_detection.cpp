#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>

#include <iostream>
#include <filesystem>
#include <opencv4/opencv2/core/fast_math.hpp>
#include <opencv4/opencv2/core/types.hpp>
#include <opencv4/opencv2/imgcodecs.hpp>
#include <opencv4/opencv2/imgproc.hpp>
#include <opencv4/opencv2/videoio.hpp>
#include <string>
#include <vector>
#include <algorithm>

bool extract(const cv::Mat& img,
             const cv::Mat& hsv,
             cv::Mat& marked,
             bool blue,
             int number)
{
    cv::Mat mask;
    if(blue){
        cv::inRange(hsv, cv::Scalar(96,90,60),cv::Scalar(132,255,255),mask);

    }
    else{
        cv::inRange(hsv, cv::Scalar(68,65,55),cv::Scalar(95,255,255),mask);
    }
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT,cv::Size(5,5));

    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    std::vector<cv::Point> best;

    double bestArea = 0.0;

    for(const auto& edge : contours){
        double area = cv::contourArea(edge);
        if(area < img.total()*0.005){
            continue;
        }

        if(area <= bestArea){
            continue;
        }

        std::vector<cv::Point> hull;
        std::vector<cv::Point> quad;

        cv::convexHull(edge, hull);
        double perimeter = cv::arcLength(hull, true);
        double epsilon = 0.025*perimeter;

        cv::approxPolyDP(hull, quad, epsilon, true);

        if(quad.size() != 4){
            continue;
        }
        cv::RotatedRect box = cv::minAreaRect(quad);

        if(area < 0.65*box.size.area()){
            continue;
        }
        best = quad;
        bestArea = area;
    }
    if(best.empty()){
        return false;
    }
    cv::Scalar color;
    if(blue){
        color = cv::Scalar(255, 0, 0);

    }
    else{
        color = cv::Scalar(0, 200, 0);

    }
    cv::polylines(marked, best, true, color, 3);

    std::sort(
        best.begin(), 
        best.end(), 
        [](cv::Point a, cv::Point b){
            return a.x < b.x;
        }
    );

    if(best[0].y > best[1].y){
        std::swap(best[0],best[1]);
    }
    if(best[2].y > best[3].y){
        std::swap(best[2],best[3]);
    }
    std::vector<cv::Point2f> src{
        best[0],
        best[2],
        best[3],
        best[1]
    };
    double top = cv::norm(src[1] - src[0]);
    double bottom = cv::norm(src[2] - src[3]);
    double left = cv::norm(src[3] - src[0]);
    double right = cv::norm(src[2] - src[1]);

    int w = 1 + cvRound(std::max(top, bottom));
    int h = 1 + cvRound(std::max(left, right));

    std::vector<cv::Point2f> dst{
        {0,0},
        {float(w-1), 0},
        {float(w-1), float(h-1)},
        {0, float(h-1)}
    };
    cv::Mat transform = cv::getPerspectiveTransform(src, dst);
    
    cv::Mat crop;

    cv::warpPerspective(img, crop, transform, cv::Size(w, h));

    std::string name = blue ? "blue" : "green";

    std::string path = name + "/part1_" + name + "_" + std::to_string(number) + ".png";

    return cv::imwrite(path, crop);
}

int main(){
    std::filesystem::create_directories("blue");
    std::filesystem::create_directories("green");
    std::filesystem::create_directories("output");

    for(int i = 1 ; i <= 3 ; ++i){
        std::string path = cv::format("images/test%d.png", i);

        std::cout << "Processing: " << path << '\n';

        cv::Mat img = cv::imread(path);

        if(img.empty()){
            std::cerr << "Cannot read:" << path << '\n';
            return 1;
        }
        cv::Mat hsv;
        cv::Mat marked = img.clone();

        cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

        if(!extract(img , hsv, marked , true, i)){
            std::cerr << "Blue sign failed:" << path << '\n';
            return 1;
        }
        if(!extract(img , hsv, marked , false , i)){
            std::cerr << "Green sign failed:" << path <<'\n';
            return 1;
        }
        std::string outputPath = cv::format("output/part1_marked_%d.png", i);

        if(!cv::imwrite(outputPath, marked)){
            std::cerr << "Save failed:" << outputPath << '\n';
            return 1;
        }
        std::cout << "Comleted:" << path << '\n';
    }
    std::cout << "All images completed.\n";
    
    return 0;
}