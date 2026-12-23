#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>
using namespace std;
using namespace cv;

int main()
{
    Mat color;
    color = imread("assets/shapes.png");

    if(color.empty())
    {
        cout<<"读不到图片"<<endl;
        return -1;
    }
    cout<<"读图成功\n";
    Mat gray;
    cvtColor(color,gray,COLOR_BGR2GRAY);
    imshow("Gray",gray);

    vector<Mat> channels;
    split(color, channels);
    imshow("Blue", channels[0]);

    split(color, channels);
    imshow("green",channels[1]);

    split(color,channels);
    imshow("red",channels[2]);

    waitKey(0);

    return 0;
}
