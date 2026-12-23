#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>

using namespace std;
using namespace cv;

int main()
{
    VideoCapture cap(0);
    Mat img;
    
    auto dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);
    int fameCount = 0;
    while (true){
        if (!cap.read(img) || img.empty()) {
    cout << "读不到下一帧" << endl;
    break;
}
       cout<<"帧号="<< ++fameCount <<endl;
        imshow("Image",img);
    
        vector<int> ids;
        vector<vector<Point2f>> corners;
        cv::aruco::detectMarkers(img, dictionary,corners,ids);
        if (!ids.empty()) {
    for(int i = 0;i < ids.size();i++)
            {
               std::cout<<ids[i]<<std::endl;
            }
        }
        if(waitKey(1) == 27){
            break;
        };
    }
    return 0;
}
