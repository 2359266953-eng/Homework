#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <vector>

int main(){
    cv::Mat img = cv::imread("input/shapes.png");
    if(img.empty()){
        std::cerr << "Cannnot read input/shapes.png\n";
        return 1;
    }

    std::filesystem::create_directories("output");
    cv::Mat bg, mask;

    cv::inRange(img, cv::Scalar(248,248,248),cv::Scalar(255,255,255),bg);

    cv::bitwise_not(bg, mask);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<double> areas;
    int limit = 1;

    for(const auto& edge : contours){
        double area = cv::contourArea(edge);
        areas.push_back(area);
        limit = std::max(limit, static_cast<int>(std::ceil(area)));
    }

    const char* win = "Area filter";

    cv::namedWindow(win, cv::WINDOW_NORMAL);

    cv::createTrackbar("Min", win, nullptr, limit);
    cv::createTrackbar("Max", win, nullptr, limit);

    cv::setTrackbarPos("Max", win, limit);
    
    cv::Mat result;

    while(1){
        int low = cv::getTrackbarPos("Min",win);
        int high = cv::getTrackbarPos("Max",win);

        result = img.clone();

        for(size_t i = 0;i <contours.size(); ++i){
            if(areas[i] <= 0 || areas[i] < low || areas[i] > high){
                continue;
            }
            cv::drawContours(result,contours,static_cast<int>(i),

            cv::Scalar(0,0,220), 2);

            cv::Rect box = cv::boundingRect(contours[i]);

            cv::Point pos(box.x, std::max(18,box.y - 3));

            cv::putText(result,cv::format("%.1f",areas[i]),pos,cv::FONT_HERSHEY_SIMPLEX,
                    0.55, cv::Scalar(130,0,90),2);
        }
        cv::imshow(win, result);
        if((cv::waitKey(30) & 255) == 'q'){
            break;
        }
    }
    if(cv::imwrite("output/part2_contour_area.png", result) != 0 ){
        return 0;
    }
    else{
        return 1;
    }
}