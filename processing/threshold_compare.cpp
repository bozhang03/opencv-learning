#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;

int main()
{
    Mat img = imread("Resources/shapes.png"), gray;
    if (img.empty()) {
        std::cerr << "请在 homework6_q2 目录运行" << std::endl;
        return 1;
    }
    cvtColor(img, gray, COLOR_BGR2GRAY);

    // 左图固定为 40，右图的阈值可用滑条调节。
    Mat left, right;
    threshold(gray, left, 40, 255, THRESH_BINARY);
    const std::string window = "Q2 - Threshold comparison";
    namedWindow(window);
    createTrackbar("Right", window, nullptr, 255);
    setTrackbarPos("Right", window, 120);
    int previous = -1;
    while (true) {
        int value = getTrackbarPos("Right", window);
        if (value != previous) {
            threshold(gray, right, value, 255, THRESH_BINARY);
            Mat view(425, 976, CV_8UC3, Scalar(37, 30, 24));
            for (int i = 0; i < 2; ++i) {
                const Mat& mask = i == 0 ? left : right;
                int limit = i == 0 ? 40 : value;
                int x = 12 + i * 482;
                std::string label = "Gray > " + std::to_string(limit) + "     White pixels: " + std::to_string(countNonZero(mask));
                putText(view, label, Point(x+8, 33), FONT_HERSHEY_SIMPLEX, 0.65, Scalar(200,240,245), 1, LINE_AA);
                Mat small;
                resize(mask, small, Size(470,343), 0, 0, INTER_NEAREST);
                cvtColor(small, view(Rect(x, 49, 470, 343)), COLOR_GRAY2BGR);
                if (previous == -1) std::cout << label << std::endl;
            }
            putText(view, "Move the slider to change the right side.    ESC: exit", Point(20,414), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(200,210,215), 1, LINE_AA);
            if (previous == -1) imwrite("build/threshold_compare.png", view);
            imshow(window, view);
            previous = value;
        }
        if (waitKey(30) == 27) break;
        if (getWindowProperty(window, WND_PROP_VISIBLE) == 0) break;
    }
}
