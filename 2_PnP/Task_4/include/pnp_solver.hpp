#pragma once
#include "armor_detector.hpp"
#include <opencv2/core.hpp>
#include <Eigen/Dense>
#include <opencv4/opencv2/core/mat.hpp>
#include <vector>

//相机分辨率
inline constexpr int IMAGE_WIDTH = 1440;
inline constexpr int IMAGE_HEIGHT = 1080;

// 装甲板尺寸，单位mm
inline constexpr double ARMOR_WIDTH = 135.0;
inline constexpr double ARMOR_HEIGHT = 56.0;

//相机内参
inline const cv::Mat camera_matrix = (cv::Mat_<double>(3,3) << 1809.584143903192, 0.0,
                                 727.7179257565464, 0.0, 1808.2242910714954, 529.3493960104993,
                                 0.0, 0.0, 1.0);

//畸变参数
inline const cv::Mat distortion_coefficients = (cv::Mat_<double>(1,5) << -0.08695602957813783, 0.20527197015284263,
    0.001896806425535351, 0.001008791390232495, 0.0);

//位姿解算结果
struct Pose{
    cv::Vec3d rvec{}; //旋转向量
    cv::Vec3d tvec{}; //平移向量
    Eigen::Vector3d rpy = Eigen::Vector3d::Zero(); //欧拉角
};

//PnP解算函数声明
bool SolverPnP(const Armor& board,
               const cv::Mat& cameraMatrix,
               const cv::Mat& distCoeffs,
               Pose& pose);