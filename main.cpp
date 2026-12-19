
#include <iostream>
#include <chrono>
#include <opencv2/highgui.hpp>
#include "core/FileSource.h"
#include "core/FrameQueue.h"

// 当前时间戳（微秒），单调时钟
static int64_t nowUs()
{
    using namespace std::chrono;
    return duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}

int main()
{
    FileSource src("D:/projectCode/xiangJiBiaoDing/Rescources", true);
    if (!src.open()) { std::cout << "open failed\n"; return -1; }

    FrameQueue q(3);        // 容量故意给小，方便看到丢帧
    cv::Mat m;
    uint64_t id = 0;

    for (int i = 0; i < 20; i++) {
        // ---- 采集：出图 → 贴标签 → 入队 ----
        if (!src.grab(m)) break;
        Frame f;
        f.image = m;
        f.id    = id++;
        f.tsUs  = nowUs();
        q.put(std::move(f));

        // ---- 模拟"算法忙"：每 3 帧才消费一次 ----
        if (i % 3 == 0) {
            Frame out;
            if (q.take(out, 200) == TakeStatus::Ok) {
                int64_t lat = nowUs() - out.tsUs;
                std::cout << "take id=" << out.id << " lat=" << lat
                          << "us dropped=" << q.dropped() << "\n";
                cv::imshow("queue", out.image);
                cv::waitKey(300);
            }
        }
    }

    src.close();
    std::cout << "final dropped=" << q.dropped() << "\n";
    return 0;
}
