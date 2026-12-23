#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;

int main()
{
    Mat img = imread("Resources/lambo.png");
    if (img.empty()) {
        cerr << "图片读不到" << endl;
        return 1;
    }

    Mat imgHSV, mask;
    cvtColor(img, imgHSV, COLOR_BGR2HSV);
    int smin = 0, hmin = 0, vmin = 0;
    int hmax = 179,smax = 255, vmax = 255;
    namedWindow("Trackbars", WINDOW_NORMAL);
    createTrackbar("S Min", "Trackbars", &smin,255);
    createTrackbar("S Max", "Trackbars", &smax,255);
    createTrackbar("H Min", "Trackbars", &hmin,179);
    createTrackbar("H Max", "Trackbars", &hmax,179);
    createTrackbar("V Min", "Trackbars", &vmin,255);
    createTrackbar("V Max", "Trackbars", &vmax,255);
    int tolerance = 5;
    createTrackbar("Tolerance", "Trackbars", &tolerance,100);
    while(true){
    Scalar lower(hmin, smin, vmin);
    Scalar upper(hmax, smax, vmax);
    inRange(imgHSV, lower, upper, mask);
    vector<vector<Point>> contours;
    findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    Mat preview = img.clone();
    double bestArea = 0;
    Rect bestBox;
    for(int i = 0;i <contours.size(); i++)
    {
        double area = contourArea(contours[i]);
        
        if( area > 1000 && area > bestArea){
            bestArea = area;
            bestBox = boundingRect(contours[i]);
        }
    }
    if(bestArea > 0){
        rectangle(preview, bestBox, Scalar(0,255,0), 2);
        int centerX = bestBox.x + bestBox.width/2;
        int centerY = bestBox.y + bestBox.height/2;
        circle(preview, Point(centerX,centerY),5,Scalar(0,0,255),FILLED);
        cout<<"中心坐标（"<<centerX<<","<<centerY<<")"<<endl;
      
        
        if(centerX > img.cols/2+tolerance){
            cout<<"输出偏右"<<"偏移"<<centerX-img.cols/2<<"像素"<<endl;
        }
        else if(centerX < img.cols/2-tolerance){
            cout<<"输出偏左"<<"偏移"<<img.cols/2-centerX<<"像素"<<endl;
        }
        else{
            cout<<"目标居中"<<endl;
        }
    }
    else{
    cout<<"未找到目标"<<endl;
    }


    imshow("Original", img);
    imshow("ImgHSV",imgHSV);
    imshow("MASK", mask);
    imshow("Box",preview);
    if(waitKey(30) == 27)break ;
    }
    return 0;
}
