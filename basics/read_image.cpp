#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
using namespace std;
using namespace cv;

int main()
{ 
    Mat img;
    img = imread("assets/tag_3.png");
    if(img.empty()){
        cout<<"读不到图片"<<endl;
        return -1;
    }
    cout<<"读到图片"<<endl;    

    imshow("Tag",img);
    auto dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);
    waitKey(0);

 
    return 0;
}