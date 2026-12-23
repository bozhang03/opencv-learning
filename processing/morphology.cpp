#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat img;
    img = imread("Resources/lamboo.png");
    if(img.empty()){cout<<"图片读不到"<<endl;return -1;}

    Mat imgCanny,imgDil,imgErode;
    Canny(img,imgCanny, 25,75);

    Mat kernel = getStructuringElement(MORPH_RECT,Size(3,3));
    dilate(imgCanny,imgDil,kernel);
    erode(imgDil,imgErode,kernel);

    imshow("Canny",imgCanny);
    imshow("Dilated",imgDil);
    imshow("Image Dilation",imgErode);
    imshow("Original",img);

    waitKey(0);

    return 0;
}
