#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat img =imread("assets/shapes.png");
    if(img.empty()) {cout<<"图读不到"<<endl;return -1;}

    VideoCapture cap{"assets/reflection_demo.avi"};
    if(!cap.isOpened()) {cout<<"视频读不到"<<endl; return -1;}

    Mat frame;
    int frameCount = 0;
    while (true){
        cap.read(frame);
        if(frame.empty())break;
        ++frameCount;


        imshow("图片窗口",img);
        imshow("视频窗口",frame);

        if(waitKey(0) == 27)break;
        cout<<frameCount<<endl;

    }
    destroyAllWindows();
    return 0;
}
