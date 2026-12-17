#pragma once

#include "IFrameSource.h"
#include <string>
#include <vector>

class FileSource:public IFrameSource
{
public:
    explicit FileSource(const std::string& dir, bool loop = true);
    bool open()override;                // 打开来源
    bool grab(cv::Mat& frame) override;  // 取下一帧，取到 true / 没了 false
    void close() override;               // 关闭
    std::string name() const override { return "File"; }   // "File" / "Video"
private:

    std::string dir_; //图片文件夹
    std::vector<std::string>files_;//文件夹里所有图片路径
    size_t idx_ = 0;               // 下一张要读的是第几张
    bool loop_ = true;             // 读完一圈要不要重头再来
};
