#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <filesystem>
#include <iostream>
#include <vector>

int main(){
    cv::Mat img = cv::imread("input/coins.png");

    if(img.empty()){
        std::cerr << "Cannot read input/coins.png\n";
        return 1;
    }

    std::filesystem::create_directories("output");
    cv::Mat gray, smooth, foreground;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

    cv::medianBlur(gray, smooth, 5);

    cv::threshold(smooth, foreground, 22, 255, cv::THRESH_BINARY);

    std::vector<cv::Vec3f> coins;

    cv::HoughCircles(smooth, coins, cv::HOUGH_GRADIENT, 1, 62, 100, 34, 27, 62);

    if(coins.empty()){
        std::cerr << "Not having coins\n";
    }
    cv::Mat marked = img.clone();

    const cv::Rect bounds(0,0,img.cols,img.rows);
    int count = 0;
    for(const auto& coin : coins){
        cv::Point center(cvRound(coin[0]),cvRound(coin[1]));
        int r = cvRound(coin[2]);
        int limit = r + 2;

        cv::Rect roi = cv::Rect(center.x - limit, center.y - limit, 
            2*limit + 1, 2*limit + 1)&bounds;
        cv::Point local = center - roi.tl();

        cv::Mat disk = cv::Mat::zeros(roi.size(), CV_8U);
        cv::circle(disk, local, limit, 255,cv::FILLED);

        cv::Mat mask;

        cv::bitwise_and(foreground(roi),disk,mask);
        cv::circle(mask,local,3*r/4,255,cv::FILLED);

        std::vector<std::vector<cv::Point>> contours;

        cv::findContours(mask,contours,cv::RETR_EXTERNAL,
                        cv::CHAIN_APPROX_SIMPLE);
        for(const auto& edge : contours){
            if(cv::pointPolygonTest(edge,local,false) < 0){
                continue;
            }
            cv::Rect box = cv::boundingRect(edge) + roi.tl();
            auto path = cv::format("output/part1_coin_%02d.png",++count);
            if(cv::imwrite(path,img(box)) == 0){
                return 1;
            }
            cv::drawContours(marked(roi),std::vector<std::vector<cv::Point>>{edge},0,
                            cv::Scalar(255, 0, 255), 2);
            cv::circle(marked, center, 3, cv::Scalar(0, 255, 0),cv::FILLED);

            break;
        }

    }

    std::cout << "Saved" << count << "coins\n";
    if(cv::imwrite("output/part1_coins_result.png", marked) != 0){
        return 0;
    }
    else{
        return 1;
    }
}