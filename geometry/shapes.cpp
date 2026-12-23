#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>

using namespace cv;
using namespace std;

int main()
{
    // 练习素材：在黑底上画一个白色三角形。
    Mat mask = Mat::zeros(360, 480, CV_8UC1);
    vector<Point> triangle = {{80, 80}, {20, 200}, {140, 200}};
    fillConvexPoly(mask, triangle, Scalar(255));
    Rect square(180,100,100,100);
    rectangle(mask,square,Scalar(255),FILLED);
    Rect rect(310 ,100,150,100);
    rectangle(mask,rect,Scalar(255),FILLED);
    circle(mask, Point(240, 280), 50, Scalar(255), FILLED);

    
    vector<vector<Point>> contours;
    findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    cout << "轮廓数量：" << contours.size() << endl;
    if (contours.empty()) {
        return 1;
    }

    cout << "第一条轮廓的点数：" << contours[0].size() << endl;
    
    for(int i = 0;i < contours.size(); i++)
{
    double area = contourArea(contours[i]);
    double peri = arcLength(contours[i], true);
    double circularity = 4 * CV_PI *area / (peri * peri);
    cout<<"圆形度"<<circularity <<endl;
    cout<<"图形周长："<<peri<<endl;
    vector<Point> approx;
    approxPolyDP(contours[i], approx, 0.02 * peri, true);
    cout << approx.size() << endl;
    Rect box = boundingRect(approx);
    string shapeName;
    if(circularity > 0.85)
    {
      shapeName = "Circle";
    }
    else if(approx.size() == 3){
        shapeName = "Triangle";
    }
    else if(approx.size() == 4){
        double ratio = static_cast<double>(box.width) / box.height;
        double tolerance = 0.05;
        if(ratio >= 1-tolerance && ratio <= 1 + tolerance ){
            shapeName ="Squarre";
        }
        else{
            shapeName = "Rect";
        }
        
    }
    else{
        shapeName = "Unknow";
    }
    putText(mask, shapeName, Point(box.x, box.y - 10),
        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255), 1);
}
    imshow("Triangle", mask);
    waitKey(0);
    return 0;
}
