#include "armor_detector.hpp"
#include "pnp_solver.hpp"
#include <cinttypes>
#include <opencv2/core/types.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <iostream>
#include <opencv4/opencv2/core/cvdef.h>
#include <vector>
#include <cmath>
#include <string>
#include <filesystem>
#include <Eigen/Dense>
#include <stdexcept>


//计算装甲板中心的方法改用了Eigen
cv::Point2f Center(const std::vector<cv::Point2f>& points){
    if(points.size() != 4){
        throw std::invalid_argument("需要四个角点");
    }
    Eigen::Vector2d p0(points[0].x, points[0].y);
    Eigen::Vector2d p1(points[1].x, points[1].y);
    Eigen::Vector2d p2(points[2].x, points[2].y);
    Eigen::Vector2d p3(points[3].x, points[3].y);

    Eigen::Vector2d a = p2 - p0;
    Eigen::Vector2d b = p3 - p1;

    Eigen::Matrix2d A;

    A.col(0) = a;
    A.col(1) = -b;

    auto lu = A.fullPivLu();

    if (!lu.isInvertible() ||
        std::abs(A.determinant()) < 1e-6) {

        return (points[0] + points[1] +
                points[2] + points[3]) * 0.25f;
    }

    Eigen::Vector2d t = lu.solve(p1 - p0);

    Eigen::Vector2d center = p0 + t(0) * a;

    return cv::Point2f(
        static_cast<float>(center.x()),
        static_cast<float>(center.y())
    );
}

//保存图片
bool Save(const std::string& path, const cv::Mat& image) {
    if (!cv::imwrite(path, image)) {
        std::cerr << "Cannot save " << path << '\n';
        return false;
    }
    return true;
}

//PnP解算
bool SolverPnP(const Armor& board,const cv::Mat& cameraMatrix,const cv::Mat& distCoeffs,Pose& pose){
    
    const std::vector<cv::Point2f>& imagePoints = board.corners;
    if(imagePoints.size() != 4){
        return false;
    }

    constexpr double w = ARMOR_WIDTH/2.0;
    constexpr double h = ARMOR_HEIGHT/2.0;
    const std::vector<cv::Point3d> objectPoints = {
        {-w,-h,0.0}, //左上
        {-w,h,0.0}, //左下
        {w,h,0.0}, //右下
        {w,-h,0.0} //右上
    };

    bool result = cv::solvePnP(objectPoints,imagePoints,cameraMatrix,distCoeffs,pose.rvec,pose.tvec,false,cv::SOLVEPNP_ITERATIVE);
    if(!result){
        return false;
    }

    //将旋转向量转换旋转矩阵，目的是求欧拉角
    cv::Matx33d R;
    cv::Rodrigues(pose.rvec,R);

    //再求欧拉角
    double roll = std::atan2(R(2,1), R(2,2));
    double pitch = std::atan2(-R(2,0), std::hypot(R(0,0), R(1,0)));
    double yaw = std::atan2(R(1,0), R(0,0));
    pose.rpy = Eigen::Vector3d(roll,pitch,yaw)*(180.0/CV_PI);
    return true;
}

//显示数据
static void PutRight(cv::Mat& img, const std::string& text, int y) {
    const int font = cv::FONT_HERSHEY_SIMPLEX;
    int baseline = 0;

    int width = cv::getTextSize(text, font, 0.6, 2, &baseline).width;

    cv::putText(img, text, {img.cols - width - 15, y},
                font, 0.6, cv::Scalar(0, 0, 255),
                2, cv::LINE_AA);
}

//描绘图像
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

    int count = 0;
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

        //加入PnP解算环节
        Pose pose;
        bool success = SolverPnP(board, camera_matrix, distortion_coefficients, pose);
        if(!success){
            continue;
        }
        int y = 30 + count*126;
        count++;
        //先把向量转化成字符串
        std::string rvecText = cv::format("rvec(rad):[%.3f, %.3f, %.3f]",
                                                      pose.rvec[0],
                                                      pose.rvec[1],
                                                      pose.rvec[2]);
        std::string tvecText = cv::format("tvec(mm):[%.3f, %.3f, %.3f]",
                                                      pose.tvec[0],
                                                      pose.tvec[1],
                                                      pose.tvec[2]);
        std::string rpyText = cv::format("rpy(deg):[%.3f, %.3f, %.3f]",
                                                      pose.rpy[0],
                                                      pose.rpy[1],
                                                      pose.rpy[2]);

        //在右上角显示解算信息

        PutRight(marked, rvecText, y+28);
        PutRight(marked, tvecText, y+56);
        PutRight(marked, rpyText, y+84);

        //显示三维坐标轴
        cv::drawFrameAxes(marked, camera_matrix, distortion_coefficients, pose.rvec, pose.tvec, 50.0f, 2);
    }

    return true;
}

//处理图片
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
    
    cv::imshow("win", marked);
    while(true){
        int key = cv::waitKey(30);
        if(key == 'q'){
            break;
        }
    }
    cv::destroyAllWindows();
    
    return Save(base + "_marked.png", marked);
}

//处理视频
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

    int delay = cvRound(1000.0 / fps);

    if (delay < 1) {
        delay = 1;
    }

    cv::Mat marked;
    do {
        if (!Draw(frame, "", marked)) {
            return false;
        }
        writer.write(marked);

        cv::imshow("radio", marked);
        int key = cv::waitKey(delay);
        if(key == 'q'){
            break;
        }

    } while (capture.read(frame));
    cv::destroyAllWindows();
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