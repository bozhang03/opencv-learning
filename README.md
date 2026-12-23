# OpenCV 学习笔记 · C++

从第一张图片到摄像头实时读码，按主题整理的 18 个独立练习。每个源文件都有自己的 main 函数，文件名就是构建目标名。早期写法保存在 Git 历史里。

## 先试一次四码识别

![打乱顺序的四张 AprilTag 练习图](assets/four_tags_shuffled.png)

在 Ubuntu 22.04 上准备 C++17、CMake 3.16+ 和 OpenCV 4（含 aruco 模块）。在仓库根目录运行以下命令。

```bash
sudo apt install build-essential cmake libopencv-dev libopencv-contrib-dev
cmake -S . -B build
cmake --build build --target four_tag_review -j2
./build/four_tag_review assets/four_tags_shuffled.png
./build/four_tag_review assets/four_tags_missing.png
```

程序用四个角的平均横坐标判断标签落在哪个区域。试着对比两次输出，少了一张码时，对应区域应该显示“未找到”，右侧标签仍在原来的区域。这个练习假设画面从左到右均分成四格，适用于仓库里的练习图。使用 36h11 字典。

有图形桌面时，在命令末尾加 `--show` 可以看边框和编号。编译全部练习用 `cmake --build build -j2`，例如运行 `./build/shapes`。始终从仓库根目录启动，以便程序找到 assets。摄像头练习使用设备 0。

## 练习索引

| 源码 | 练习内容 |
| --- | --- |
| [basics/viewer.cpp](basics/viewer.cpp) | 查看图片 |
| [basics/image_video.cpp](basics/image_video.cpp) | 同步显示图片和视频 |
| [basics/playback.cpp](basics/playback.cpp) | 逐帧播放并计数 |
| [basics/flip.cpp](basics/flip.cpp) | 缩放与水平、垂直翻转 |
| [basics/read_image.cpp](basics/read_image.cpp) | 读入标签图片并检查空图 |
| [processing/channels.cpp](processing/channels.cpp) | 灰度与 BGR 通道分离 |
| [processing/filters.cpp](processing/filters.cpp) | 均值、高斯和中值滤波 |
| [processing/morphology.cpp](processing/morphology.cpp) | Canny 边缘、膨胀与腐蚀 |
| [processing/threshold_compare.cpp](processing/threshold_compare.cpp) | 拖动滑条比较二值化阈值 |
| [color/hsv.cpp](color/hsv.cpp) | HSV 颜色分割与目标偏移判断 |
| [color/video_review.cpp](color/video_review.cpp) | 逐帧筛选红色目标，观察反光干扰 |
| [geometry/shapes.cpp](geometry/shapes.cpp) | 用顶点数、宽高比和圆形度分类 |
| [geometry/contour_area.cpp](geometry/contour_area.cpp) | 比较轮廓面积，标出最大轮廓的旋转矩形 |
| [geometry/warp.cpp](geometry/warp.cpp) | 手动指定四个角，校正透视 |
| [geometry/video_roi.cpp](geometry/video_roi.cpp) | 右半幅 ROI 与原图坐标换算 |
| [apriltag/tag_review.cpp](apriltag/tag_review.cpp) | 单图识别 ID |
| [apriltag/four_tag_review.cpp](apriltag/four_tag_review.cpp) | 分四个区域统计标签，处理漏检和重复 |
| [apriltag/camera_review.cpp](apriltag/camera_review.cpp) | 摄像头实时打印帧号和 ID |

## 两个复习实验

- 运行 `./build/video_review`，按空格推进。依次观察红块、红块加白色反光、只有反光三帧。前两帧中心横坐标应接近 65，第三帧应显示“未找到”。用浏览器打开本地的[轮廓与外接框示意图](geometry/contour-to-box.html)，对照掩膜、轮廓和画框结果。
- 运行 `./build/threshold_compare`，左侧阈值固定为 40，拖动右侧滑条，观察白色像素数如何变化。再运行 `./build/contour_area`，检查蓝色旋转矩形框住了哪个图形。

## 整理说明

个人学习练习，包含课程跟练、独立重写和辅助演示。发布版统一了 CMake 和素材路径，修正了早期练习里误写的视频扩展名和图片名。几何图和纸张图是为本仓库绘制的测试素材，实际测量值取决于输入图片。OpenCV 接口可查阅[官方教程](https://docs.opencv.org/4.x/)。代码采用 [MIT 许可](LICENSE)。
