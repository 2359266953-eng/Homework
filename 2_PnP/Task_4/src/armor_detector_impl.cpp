#include <armor_detector.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include <vector>
#include <algorithm>
#include <cmath>

struct Light{
    cv::Point2f top;
    cv::Point2f bottom;
    cv::Point2f center;
    double length;
    double width;
    double radians;
    bool red;
};

//弧度转角度
double TranstoDegree(double radians){
    return radians * 180.0 / M_PI;
}

//比较四个顶点纵坐标大小
bool CompareY(const cv::Point2f& a,const cv::Point2f& b){
    return a.y < b.y;
}

//寻找灯条
std::vector<Light> FindLights(const cv::Mat& bgr,const cv::Mat& mask){
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    std::vector<Light> lights;
    for(const auto& edge : contours){
        if(edge.size() < 3){
            continue;
        }

        cv::RotatedRect rectangle = cv::minAreaRect(edge);
        cv::Point2f points[4];
        rectangle.points(points); // [0]左上 [1]右上 [2]右下 [3]左下

        std::sort(points, points + 4, CompareY);

        Light light{};
        light.top = (points[0] + points[1]) * 0.5;
        light.bottom = (points[2] + points[3]) * 0.5;
        light.center = (light.top + light.bottom) * 0.5;
        light.length = cv::norm(light.top - light.bottom);
        if(light.length < 10 ){
            continue;
        }

        light.width = cv::norm(points[1] - points[0]);
        double rate = light.width / light.length;
        cv::Point2f vec = light.bottom - light.top;
        light.radians = std::atan2(std::fabs(vec.x),std::fabs(vec.y));
        double degree = TranstoDegree(light.radians);
        if(rate < 0.05 ||rate > 0.4 || degree > 40){
            continue;
        }

        cv::Rect roi = cv::boundingRect(edge);
        cv::Rect BGR(0,0,bgr.cols,bgr.rows);
        if(roi.empty() || (roi & BGR) != roi){
            continue;
        }
        cv::Mat result = cv::Mat::zeros(roi.size(), CV_8UC1);
        std::vector<std::vector<cv::Point>> onecontour{edge};
        cv::drawContours(result, onecontour, 0, cv::Scalar(255), cv::FILLED, cv::LINE_8, cv::noArray(), 0, -roi.tl());
        cv::Mat bgr_roi = bgr(roi);
        cv::Scalar avg = cv::mean(bgr_roi,result);
        double difference = avg[2] - avg[0];
        if(std::fabs(difference) < 40){
            continue;
        }
        else if(difference > 0){
            light.red = true;
        }
        else{
            light.red = false;
        }
        lights.push_back(light);
    }
    return lights;
}

//判断灯条之间有无多余灯条
bool NeedlessLight(const std::vector<Light>& lights,std::vector<Light>::size_type i,std::vector<Light>::size_type j){
    const Light& first = lights[i];
    const Light& second = lights[j];

    std::vector<cv::Point> result{
        first.top,
        first.bottom,
        second.top,
        second.bottom
    };
    cv::Rect2f box = cv::boundingRect(result);

    for(std::vector<Light>::size_type k = 0;k<lights.size();k++){
        if(k==i || k==j){
            continue;
        }

        const Light& otherlight = lights[k];
        if(box.contains(otherlight.top) || box.contains(otherlight.bottom) || box.contains(otherlight.center)){
            return true;
        }
    }
    return false;
}

//判断两根灯条是不是在一个装甲板上
bool IsArmor(const Light& first,const Light& second){
    double shorter = std::min(first.length,second.length);
    double longer = std::max(first.length,second.length);
    constexpr double minlonger = 30.0;
    if(longer < minlonger){
        return false;
    }
    double rate1 = shorter / longer;

    cv::Point2f vec = second.center - first.center;
    double avglength = (first.length + second.length) * 0.5;
    double rate2 = cv::norm(vec) / avglength;
    double radians = std::atan2(fabs(vec.y), fabs(vec.x));
    double degree = TranstoDegree(radians);
    if(rate1 >=0.55 && rate2 >= 0.8 && rate2 <= 5 && degree <= 40){
        return true;
    }

    return false; 
}

//判断两根灯条是否匹配
std::vector<Armor> MatchLights(const std::vector<Light>& lights){
    std::vector<Armor> boards;
    
    for(std::vector<Light>::size_type i = 0;i<lights.size();i++){
        for(std::vector<Light>::size_type j = i + 1;j<lights.size();j++){
            Light left = lights[i];
            Light right = lights[j];

            if((left.red != right.red) || !IsArmor(left, right)){
                continue;
            }
            if(NeedlessLight(lights, i, j)){
                continue;
            }
            if(left.center.x > right.center.x){
                Light temp = left;
                left = right;
                right = temp;
            }
            Armor board;
            board.corners = {
                left.top,
                left.bottom,
                right.bottom,
                right.top
            };
            board.red = left.red;
            if(cv::isContourConvex(board.corners)){
                boards.push_back(board);
            }
        }
    }
    return boards;
}

//图像转灰度图并且二值化
std::vector<Armor> Binary(const cv::Mat& bgr, cv::Mat& mask){
    mask.release();
    if(bgr.empty() || bgr.type() != CV_8UC3){
        return {};
    }
    cv::Mat gray;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

    const int thresholds[3] = {145,197,215};
    for (int i = 0; i<=2; i++) {
        int low = thresholds[i];
        
        cv::inRange(gray, cv::Scalar(low), cv::Scalar(255), mask);

        std::vector<Light> lights = FindLights(bgr, mask);
        std::vector<Armor> boards = MatchLights(lights);
        if(!boards.empty()){
            return boards;
        }
    }
    return {};
}

extern "C" std::vector<std::vector<cv::Point2i>> Detect(const cv::Mat& bgr) {
    cv::Mat mask;
    std::vector<Armor> boards = Binary(bgr, mask);
    std::vector<std::vector<cv::Point2i>> result(boards.size());

     for (std::vector<Armor>::size_type i = 0; i < boards.size(); i++) {

        result[i].resize(4);

        for (int j = 0; j < 4; j++) {

            result[i][j].x = cvRound(boards[i].corners[j].x);
            result[i][j].y = cvRound(boards[i].corners[j].y);

        }
    }

    return result;
}