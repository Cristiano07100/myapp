#include "FileSource.h"
#include <opencv2/imgcodecs.hpp>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

FileSource::FileSource(const std::string &dir, bool loop)
{
    this->dir_=dir;
    this->loop_=loop;
}

bool FileSource::open()
{
    this->files_.clear();
    this->idx_=0;
    //c++17文件夹遍历
    for (const auto& entry : fs::directory_iterator(dir_)) {
        if (!entry.is_regular_file()) continue;
        std::string ext = entry.path().extension().string();
        if (ext == ".jpg" || ext == ".png" || ext == ".bmp" || ext == ".jpeg")
            files_.push_back(entry.path().string());
    }
    std::sort(files_.begin(), files_.end());   // 按文件名排序：left01, left02...
    return !files_.empty();

}

bool FileSource::grab(cv::Mat &frame)
{
    if(this->idx_>=this->files_.size())
    {
        if(!this->loop_)
        {
            return false;
        }
        this->idx_=0;
    }
    //读取图片
    cv::Mat img =cv::imread(this->files_[this->idx_]);
    if(img.empty()) return false;
    frame =img;
    this->idx_++;
    return true;
}

void FileSource::close()
{
    this->files_.clear();
    this->idx_=0;

}

