#pragma once
#include<opencv2/opencv.hpp>
#include<vector>
class Detector
{
public:
    Detector();
    bool detect(const cv::Mat& src,std::vector<cv::Point2f>& outCorners);
    cv::Mat getRawImage() const {return m_image_raw;}
    cv::Mat getBinaryImage() const {return m_image_binary;}
    cv::Mat getResultImage() const {return m_result;}
private:
    cv::Mat m_image_raw;
    cv::Mat m_image_binary;
    cv::Mat m_result;
};
