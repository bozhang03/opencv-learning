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
    createTrackbar("S Min", "Trackbars", &smin,179);
    createTrackbar("S Max", "Trackbars", &smax,179);
    createTrackbar("H Min", "Trackbars", &hmin,255);
    createTrackbar("H Max", "Trackbars", &hmax, 255);
    createTrackbar("V Min", "Trackbars", &vmin,255);
    createTrackbar("V Max", "Trackbars", &vmax,255);
    while(true){
    Scalar lower(hmin, smin, vmin);
    Scalar upper(hmax, smax, vmax);
    inRange(imgHSV, lower, upper, mask);

    imshow("Original", img);
    imshow("ImgHSV",imgHSV);
    imshow("MASK", mask);
    if(waitKey(30) == 27)break ;
    }
    return 0;
}
