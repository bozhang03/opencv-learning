#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    Mat img = imread("assets/shapes.png");
    if(img.empty())  {cout<<"读不到图"<<endl; return -1;}

    Mat img2;
    resize(img, img2, Size(300,300));

    Mat imgH;
    flip(img2, imgH, 1);

    Mat imgV;
    flip(img2, imgV, 0);

    imshow("水平翻转", imgH);
    imshow("垂直翻转", imgV);

    imwrite("flip_h.jpg", imgH);
    imwrite("flip_v.jpg", imgV);
    cout<<"以保存 flip_h.jpg和 flip_v.jpg"<<endl;

    waitKey(0);

    return 0;
}
