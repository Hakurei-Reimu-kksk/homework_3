#include"pnp_solver.hpp"
#include<iostream>
PnpSolver::PnpSolver(const std::string& cameraParamsPath,float tagSize):m_tagSize(tagSize)
{
    cv::FileStorage fs(cameraParamsPath,cv::FileStorage::READ);
    if(!fs.isOpened())
    {
        std::cerr<<"Warning: Cannot open camera params. Using default."<<std::endl;
        m_cameraMatrix=(cv::Mat_<double>(3,3)<<600,0,320,0,600,240,0,0,1);
        m_distCoeffs=cv::Mat::zeros(1,5,CV_64F);
    }
    else
    {
        fs["camera_matrix"]>>m_cameraMatrix;
        fs["distortion_coefficients"]>>m_distCoeffs;
        fs.release();
    }
    float half_s=m_tagSize/2.0;
    float h=m_tagSize;
    m_cubePoints={
        cv::Point3f(-half_s,-half_s,0),cv::Point3f(half_s,-half_s,0),
        cv::Point3f(half_s,half_s,0),cv::Point3f(-half_s,half_s,0),
        cv::Point3f(-half_s,-half_s,-h),cv::Point3f(half_s,-half_s,-h),
        cv::Point3f(half_s,half_s,-h),cv::Point3f(-half_s,half_s,-h)
    };
}
void PnpSolver::solveAndDraw(cv::Mat& image,const std::vector<cv::Point2f>& imageCorners)
{
    if(imageCorners.size()!=4) return;
    std::vector<cv::Point3f> objPoints={
        cv::Point3f(-m_tagSize/2,-m_tagSize/2,0),
        cv::Point3f(m_tagSize/2,-m_tagSize/2,0),
        cv::Point3f(m_tagSize/2,m_tagSize/2,0),
        cv::Point3f(-m_tagSize/2,m_tagSize/2,0)
    };
    cv::Mat rvec,tvec;
    bool success=cv::solvePnP(objPoints,imageCorners,m_cameraMatrix,m_distCoeffs,rvec,tvec);
    if(success)
    {
        std::vector<cv::Point2f> projectedPoints;
        cv::projectPoints(m_cubePoints,rvec,tvec,m_cameraMatrix,m_distCoeffs,projectedPoints);
        
        int edges[12][2]={{0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7}};
        for(int i=0;i<12;i++)
        {
            cv::Scalar color=(i<4)?cv::Scalar(0,255,0):((i<8)?cv::Scalar(255,0,0):cv::Scalar(0,165,255));
            cv::line(image,projectedPoints[edges[i][0]],projectedPoints[edges[i][1]],color,2);
        }
        cv::drawFrameAxes(image,m_cameraMatrix,m_distCoeffs,rvec,tvec,m_tagSize*0.5);
    }
}
