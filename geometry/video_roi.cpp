#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main()
{
    VideoCapture cap("Resources/test.mp4");
    if(!cap.isOpened()){
        cout<<"读不到视频"<<endl;
        return -1;
    }
    Mat frame,framegray,frameroi;
    while(true){
        cap.read(frame);
        if(frame.empty())break;
        cvtColor(frame, framegray, COLOR_BGR2GRAY);
        Rect roi(frame.cols/2, 0, frame.cols/2, frame.rows );
        frameroi = frame(roi);
        Mat preview = frame.clone();
        rectangle(preview , roi, Scalar(0,255,0),2);
        Point localPoint(100,50);
        Point globalPoint(roi.x+localPoint.x, roi.y+localPoint.y);
        circle(frameroi,localPoint,5,Scalar(0, 0 ,255),FILLED);
        circle(preview,globalPoint,5,Scalar(0, 0 ,255),FILLED);



        imshow("视频窗口",preview);
        imshow("Gray",framegray);
        imshow("roi",frameroi);
        if(waitKey(30)==27)break;
    }
    
   
    

    return 0;
}
