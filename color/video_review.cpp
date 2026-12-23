#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

int main()
{
   VideoCapture cap("reflection_demo.avi");
   if(!cap.isOpened()){
    cout<<"读不到视频"<<endl;
    return -1;
   }

   Mat frame;
   Mat gray;
   Mat binary;
   int frameCount = 0;
   while(true){
    cap.read(frame);
    if(frame.empty())break;
    ++frameCount;
    cout<<frameCount<<endl;
    cvtColor(frame,gray,COLOR_BGR2GRAY);
    inRange(frame,Scalar(0,0,160),Scalar(120,120,255),binary);
    cout << "白色像素数：" << countNonZero(binary) << endl;
    vector<vector<Point>> contours;
    findContours(binary,contours,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);

     
        Rect bestBox;
        for(size_t i=0;i < contours.size();++i)
        { 
            Rect box = boundingRect(contours[i]);
            if(box.width >= 10 && box.height >= 10 && box.area() > bestBox.area())
            {
                bestBox = box;
            }
        }
            if(bestBox.area() > 0 && bestBox.x > 0){
            rectangle(frame,bestBox,Scalar(0,255,0), 2);
            int centerX = bestBox.x + bestBox.width / 2;
            cout<<"帧号"<<frameCount<<",x=" << centerX <<endl;
           }
           else{
        
            cout<<"帧号"<<frameCount<<"，未找到"<<endl;
           }          
        
        
     
    imshow("视频窗口",frame);
    imshow("Gray",gray);
    imshow("Binary",binary);
    if(waitKey(0) == 27) break;
   }
   
    return 0;
}
