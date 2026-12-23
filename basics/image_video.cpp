#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    Mat img;
    img = imread("assets/shapes.png");

    if(img.empty()){
        cout<<"图片读不到"<<endl;
        return -1;
    }

    VideoCapture cap("assets/reflection_demo.avi");

    if(!cap.isOpened()){
        cout<<"视频读不到"<<endl;
        return -1;
    }

   Mat frame;
   while(true){
    cap.read(frame);
    if(frame.empty())break;
    imshow("图片窗口",img);
    imshow("视频窗口",frame);
    if(waitKey(30)>=0)break;
   }
   destroyAllWindows();
   return 0;
}
