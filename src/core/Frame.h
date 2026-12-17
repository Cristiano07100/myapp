
#pragma once
#include <iostream>
#include  <opencv2/core.hpp>
#include <cstdint>
struct Frame
{
    cv::Mat image;  //一帧图
    uint64_t id = 0;  //第几帧
    int64_t  tsUs = 0; //采集的时刻
};