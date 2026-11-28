#pragma once
#include<opencv2/opencv.hpp>
#include<vector>
#include<string>
class PnpSolver
{
public:
    PnpSolver(const std::string& cameraParamsPath,float tagSize);
    void solveAndDraw(cv::Mat& image,const std::vector<cv::Point2f>& imageCorners);
private:
    cv::Mat m_cameraMatrix;
    cv::Mat m_distCoeffs;
    float m_tagSize;
    std::vector<cv::Point3f> m_cubePoints;
};
