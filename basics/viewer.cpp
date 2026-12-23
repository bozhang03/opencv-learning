#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

int main()
{
    Mat img = imread("assets/shapes.png");
    if(img.empty()){
        cout<<"图片读不到，检查文件名"<<endl;
        return -1;
    }

    imshow("我的图片查看器",img);
    waitKey(0);
    return 0;
}
