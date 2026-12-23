#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main()
{
    Mat img = imread("Resources/document.png");
    if (img.empty()) {
        cerr << "读图失败，请从 opencv_course 目录运行" << endl;
        return 1;
    }
    Mat imgCanny, imgBlur, imgGray;
    cvtColor(img, imgGray,COLOR_BGR2GRAY);
    GaussianBlur(imgGray, imgBlur,Size(3,3), 0);
    Canny(imgBlur,imgCanny,25,75);
    vector<vector<Point>> contours;
    findContours(imgCanny, contours, RETR_LIST, CHAIN_APPROX_SIMPLE);
    drawContours(img, contours, -1, Scalar(0,255,0), 2);
    cout<<contours.size()<<endl;
    if(contours.empty())return 0;
    double minArea = contourArea(contours[0]);
    double maxArea = 0;
    int maxIndex = 0;
    int minIndex = 0;
    for(int i = 0;i < contours.size();i++)
    {
     double area = contourArea(contours[i]);
     if(area < minArea)
     {
        minArea = area;
        minIndex = i;
     }
     if(area > maxArea)
        {
            maxArea = area;
            maxIndex = i;
        }
     cout<< i <<" "<<area <<endl;   
    }
    cout << "最小面积：" << minArea << " 编号：" << minIndex << endl;
    cout << "最大面积：" << maxArea << " 编号：" << maxIndex << endl;
    Rect maxBox = boundingRect(contours[maxIndex]);
    double ratio = static_cast<double>(maxBox.height) / maxBox.width;
    cout<<ratio<<endl;
    double peri = arcLength(contours[maxIndex],true);
    vector <Point> approx;
    approxPolyDP(contours[maxIndex],approx,0.02 * peri, true);
    RotatedRect rotatedBox = minAreaRect(contours[maxIndex]);
    Point2f points[4];
    rotatedBox.points(points);
    for(int i = 0;i < 4;i++)
    {
        line(img,points[i], points[(i+1)%4],Scalar(255,0,0),2);
    }
   cout << "顶点数量：" << approx.size() << endl;

    // 在下面画出纸张左上角的红点
     circle(img,Point(100,50),5,Scalar(0,0,255),FILLED);
     circle(img,Point(300,50),5,Scalar(0,0,255),FILLED);
     circle(img,Point(50,250),5,Scalar(0,0,255),FILLED);
     circle(img,Point(350,250),5,Scalar(0,0,255),FILLED);

     Point2f src[4] = {
        {100,50},
        {300,50},
        {50,250},
        {350,250},
     };
     Point2f dst[4] = {
    {0, 0},       
    {299, 0},     
    {0, 299},     
    {299, 299}    
     };
     Mat imgWarp;
     Mat matrix = getPerspectiveTransform(src, dst);
     warpPerspective(img, imgWarp, matrix, Size(300, 300));

    imshow("Canny",imgCanny);
    imshow("Document", img);
    imshow("Wary",imgWarp);
    waitKey(0);
    return 0;
}
