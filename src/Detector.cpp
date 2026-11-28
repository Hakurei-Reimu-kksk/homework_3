#include"Detector.hpp"
#include<algorithm>
Detector::Detector() {}
bool Detector::detect(const cv::Mat& src,std::vector<cv::Point2f>& outCorners)
{
    if(src.empty()) return false;
    m_image_raw=src.clone();
    m_result=src.clone();
    outCorners.clear();
    cv::Mat gray;
    cv::cvtColor(src,gray,cv::COLOR_BGR2GRAY);
    cv::threshold(gray,m_image_binary,100,255,cv::THRESH_BINARY);
    cv::Mat binaryInv;
    cv::threshold(gray,binaryInv,100,255,cv::THRESH_BINARY_INV);
    cv::Mat kernel=cv::getStructuringElement(cv::MORPH_RECT,cv::Size(25,25));
    cv::Mat morphed;
    cv::morphologyEx(binaryInv,morphed,cv::MORPH_OPEN,kernel);
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(morphed,contours,cv::RETR_EXTERNAL,cv::CHAIN_APPROX_SIMPLE);
    for(const auto& contour:contours)
    {
        double area=cv::contourArea(contour);
        if(area<3000||area>200000) continue;
        std::vector<cv::Point> approx;
        cv::approxPolyDP(contour,approx,cv::arcLength(contour,true)*0.02,true);
        if(approx.size()==4)
        {
            std::vector<cv::Point2f> corners(4);
            for(int i=0;i<4;i++) corners[i]=approx[i];
            std::sort(corners.begin(),corners.end(),[](const cv::Point2f& a,const cv::Point2f& b){return (a.x+a.y)<(b.x+b.y);});
            cv::Point2f tl=corners[0];
            cv::Point2f br=corners[3];
            if(corners[1].x>corners[2].x) {outCorners={tl,corners[2],br,corners[1]};}
            else {outCorners={tl,corners[1],br,corners[2]};}
            for(int i=0;i<4;i++) cv::line(m_result,outCorners[i],outCorners[(i+1)%4],cv::Scalar(0,255,0),3);
            cv::circle(m_result,(outCorners[0]+outCorners[2])/2,5,cv::Scalar(0,0,255),-1);
            return true;
        }
    }
    return false;
}
