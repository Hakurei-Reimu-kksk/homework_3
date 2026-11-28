#include"Detector.hpp"
#include"pnp_solver.hpp"
#include<iostream>
int main()
{
    Detector detector;
    PnpSolver pnpSolver("camera_params.yaml",0.05f);
    std::cout<<"任务：识别AprilTag并绘制3D立体框"<<std::endl;
    cv::Mat img=cv::imread("tag_image.jpg");
    if(img.empty())
    {
        std::cerr<<"无法读取图片，请检查路径。"<<std::endl;
        return -1;
    }
    std::vector<cv::Point2f> targetCorners;
    bool found=detector.detect(img,targetCorners);
    cv::Mat resultImg=detector.getResultImage();
    if(found)
    {
        std::cout<<"成功识别到AprilTag，正在进行PnP解算..."<<std::endl;
        pnpSolver.solveAndDraw(resultImg,targetCorners);
    }
    else
    {
        std::cout<<"未识别到AprilTag。"<<std::endl;
    }
    cv::imshow("Image_raw",detector.getRawImage());
    cv::imshow("Image_binary",detector.getBinaryImage());
    cv::imshow("result",resultImg);
    cv::waitKey(0);
    return 0;
}
