#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
using namespace cv;
using namespace std;

int main()
{ 
    Mat img = imread("Resources/shapes.png");
    if (img.empty()) {
        cerr << "图片读取失败" << endl;
        return 1;
    }
    Mat imgGray, binary;
    cvtColor(img, imgGray,COLOR_BGR2GRAY);
    threshold(imgGray, binary,40,255,THRESH_BINARY);

    vector<vector<Point>> contours;
    findContours(binary, contours,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    cout<<"轮廓数量："<<contours.size() <<endl;

    if(contours.empty())return 0;
    double minArea = contourArea(contours[0]);
    double maxArea = 0;
    int maxIndex = 0;
    int minIndex = 0;
    for(int  i = 0;i < contours.size();i++)
    {
        double area = contourArea(contours[i]);
        if(area > maxArea){
            maxArea = area;
            maxIndex = i;
        }

        if(area < minArea){
            minArea = area;
            minIndex = i;
        }
    }
    cout<<"编号是"<<maxIndex<<" "<<"最大面积是"<<maxArea<<endl;
    cout<<"编号是"<<minIndex<<" "<<"最小面积是"<<minArea<<endl;

    Rect minBox = boundingRect(contours[minIndex]);
    double minRatio = static_cast<double>(minBox.height) / minBox.width;
    Rect maxBox = boundingRect(contours[maxIndex]);
    double maxRatio = static_cast<double>(maxBox.height) / maxBox.width;
    cout<<"最大轮廓高宽比"<<maxRatio<<" "<<"最小轮廓高宽比"<<minRatio<<endl;

    RotatedRect rotatedBox = minAreaRect(contours[maxIndex]);
    Point2f points[4];
    rotatedBox.points(points);
    for(int i = 0;i < 4;i++)
    {
        line(img,points[i], points[(i+1)%4],Scalar(255,0,0),2);
    }
  

    imshow("Q2", img);
    imshow("Gray", imgGray);
    imshow("BINARY",binary);
    
    waitKey(0);
    return 0;
}
