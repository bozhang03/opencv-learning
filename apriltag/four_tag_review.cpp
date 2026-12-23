#include <array>
#include <iostream>
#include <string_view>
#include <vector>

#include <opencv2/aruco.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>

int main(int argc, char* argv[])
{
    const bool showImage = argc == 3 && std::string_view(argv[2]) == "--show";
    if (argc != 2 && !showImage) {
        std::cerr << "用法: four_tag_review 图片路径 [--show]\n";
        return 1;
    }

    cv::Mat image = cv::imread(argv[1]);
    if (image.empty()) {
        std::cerr << "读不到图片: " << argv[1] << '\n';
        return 1;
    }

    const auto dictionary =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);
    std::vector<int> ids;
    std::vector<std::vector<cv::Point2f>> corners;
    cv::aruco::detectMarkers(image, dictionary, corners, ids);

    // 练习图从左到右均分为 A、B、C、D 四个固定矿位。
    constexpr std::array<char, 4> slots{'A', 'B', 'C', 'D'};
    std::array<std::vector<int>, slots.size()> slotIds;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        float centerX = 0.0f;
        for (const auto& corner : corners[i]) {
            centerX += corner.x;
        }
        centerX /= corners[i].size();
        if (centerX >= 0 && centerX < image.cols) {
            const auto slot = static_cast<std::size_t>(centerX * slots.size() / image.cols);
            slotIds[slot].push_back(ids[i]);
        }
    }

    for (std::size_t slot = 0; slot < slots.size(); ++slot) {
        std::cout << slots[slot] << ": ";
        if (slotIds[slot].empty()) {
            std::cout << "未找到\n";
        } else if (slotIds[slot].size() == 1) {
            std::cout << "ID = " << slotIds[slot].front() << '\n';
        } else {
            std::cout << "无效（同一矿位检测到多个标签）\n";
        }
    }
    std::cout << std::flush;

    if (showImage) {
        if (!ids.empty()) {
            cv::aruco::drawDetectedMarkers(image, corners, ids);
            for(int i = 0;i < ids.size();i++)
            {
               std::cout<<ids[i]<<std::endl;
            }
        }
        cv::imshow("Four AprilTags", image);
        cv::waitKey(0);
    }
    return 0;
}
