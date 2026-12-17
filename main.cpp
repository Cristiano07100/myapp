
#include <iostream>
#include <opencv2/highgui.hpp>
#include "core/FileSource.h"
int main()
{
   FileSource src("D:/projectCode/xiangJiBiaoDing/Rescources", true);
    if (!src.open()) {
        std::cout << "open failed\n";
        return -1;
    }
     std::cout << "name=" << src.name() << "\n";

    cv::Mat frame;
    for (int i = 0; i < 5; i++) {
        if (!src.grab(frame)) { std::cout << "grab failed at " << i << "\n"; break; }
        std::cout << "frame " << i << ": " << frame.cols << "x" << frame.rows << "\n";
        cv::imshow("FileSource", frame);
        cv::waitKey(300);
    }
    src.close();
    return 0;

}