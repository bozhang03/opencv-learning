#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    Mat img;
    img = imread("assets/shapes.png");
    if(img.empty()){
        cout<<"读不到图片"<<endl;
        return -1;
    }
    cout<<"读到图片"<<endl;

    Mat meaning;
    blur(img,meaning,Size(9,9));
    imshow("Original",img);
    imshow("Mean",meaning);

    Mat gaussianImg;
    GaussianBlur(img,gaussianImg,Size(9,9),0);
    imshow("Original",img);
    imshow("gaussian",gaussianImg);

    Mat medianImg;
    medianBlur(img,medianImg,9);
    imshow("Original",img);
    imshow("median",medianImg);


    waitKey(0);

    return 0;
}
