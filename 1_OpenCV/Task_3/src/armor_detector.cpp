#include <opencv2/core/types.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <filesystem>
#include "armor_detector.hpp"



cv::Point2f Center(const std::vector<cv::Point2f>& points){
    cv::Point2f a = points[2] - points[0];
    cv::Point2f b = points[3] - points[1];

    double bottomnumber = a.x * b.y - a.y * b.x;
    if(std::fabs(bottomnumber) < 1e-6){
        return (points[0] + points[1] + points[2] + points[3]) * 0.25;
    }
    double t = ((points[1] - points[0]).x * b.y - (points[1] - points[0]).y * b.x)/bottomnumber;
    return points[0] + a * static_cast<float>(t);
}

bool Save(const std::string& path, const cv::Mat& image) {
    if (!cv::imwrite(path, image)) {
        std::cerr << "Cannot save " << path << '\n';
        return false;
    }
    return true;
}

bool Draw(const cv::Mat& bgr, const std::string& base, cv::Mat& marked) {
    cv::Mat mask;
    marked = bgr.clone(); 
    std::vector<Armor> boards = Binary(bgr, mask);

    if (!base.empty()) {
        if (!Save(base + "_mask.png", mask)) {
            return false;
        }
        std::cout << base << " armors=" << boards.size() << '\n';
    }

    for (const Armor& board : boards) {
        const std::vector<cv::Point2f>& points = board.corners;

        for (int i = 0; i < 4; ++i) {
            cv::line(marked, points[i], points[(i + 1) % 4],
                     cv::Scalar(0, 255, 0), 2);
            cv::circle(marked, points[i], 5, cv::Scalar(0, 255, 255), cv::FILLED);
        }

        cv::Point2f center = Center(points);
        cv::circle(marked, center,6,cv::Scalar(0,0,255),cv::FILLED);
        std::string colorName = "BLUE";
        if (board.red) {
            colorName = "RED";
        }
        cv::putText(marked, colorName,
                    points[0] + cv::Point2f(0, -10),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 2);
    }

    return true;
}

bool Image(const std::filesystem::path& file) {
    cv::Mat image = cv::imread(file.string(), cv::IMREAD_COLOR);
    if (image.empty()) {
        std::cerr << "Cannot read " << file.string() << '\n';
        return false;
    }

    std::string base = "test/" + file.stem().string();
    cv::Mat marked;
    if (!Draw(image, base, marked)) {
        return false;
    }
    /*
    cv::imshow("win", marked);
    while(true){
        int key = cv::waitKey(30);
        if(key == 'q'){
            break;
        }
    }
    cv::destroyAllWindows();
    */
    return Save(base + "_marked.png", marked);
}

bool Video(const std::filesystem::path& file) {
    cv::VideoCapture capture(file.string());
    cv::Mat frame;
    if (!capture.read(frame)) {
        std::cerr << "Cannot read " << file.string() << '\n';
        return false;
    }

    double fps = capture.get(cv::CAP_PROP_FPS);
    if (!std::isfinite(fps) || fps <= 0.0) {
        fps = 30.0;
    }

    std::string path = "test/" + file.stem().string() + "_marked.avi";
    int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G');
    cv::VideoWriter writer(path, codec, fps, frame.size());
    if (!writer.isOpened()) {
        std::cerr << "Cannot write " << path << '\n';
        return false;
    }
/*
    int delay = cvRound(1000.0 / fps);

    if (delay < 1) {
        delay = 1;
    }
*/
    cv::Mat marked;
    do {
        if (!Draw(frame, "", marked)) {
            return false;
        }
        writer.write(marked);
/*
        cv::imshow("radio", marked);
        int key = cv::waitKey(delay);
        if(key == 'q'){
            break;
        }
*/
    } while (capture.read(frame));
    /*cv::destroyAllWindows();*/
    std::cout << path << '\n';
    return true;
}


int main() {

    std::filesystem::create_directories("test");

    const std::string paths[6] = {
        "imgs/blue_straight_ahead.png",
        "imgs/blue_tilted_left.png",
        "imgs/blue_tilted_right.png",
        "imgs/red_straight_ahead.png",
        "imgs/red_tilted_left.png",
        "imgs/red_tilted_right.png"
    };

    for (int i = 0; i < 6; i++) {
        if (!Image(paths[i])) {
            return 1;
        }
    }

    if (!Video("videos/armor.avi")) {
        return 1;
    }

    return 0;
}