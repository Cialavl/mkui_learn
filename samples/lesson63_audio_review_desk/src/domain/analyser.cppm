export module desk.analyser;
import std;
import mkui;
import desk.messages;
import desk.signal;

export namespace Audit {
    // 任务按值取得参数快照与两个端点。计算过程中不借用业务窗口。
    inline std::jthread analyse(Ticket job, Mk::Sender<Progress> progress, Mk::Sender<Result> result) {
        return std::jthread([job, progress, result](std::stop_token stop) {
            constexpr int blocks = 100;
            constexpr int size = 4096;
            constexpr int count = blocks * size;
            double power{};
            float peak{};
            for (int block = 0; block < blocks; ++block) {
                if (stop.stop_requested()) {
                    if (!result.post(Result{job, 0, 0, true})) std::println("取消回执未入队");
                    return;
                }
                for (int i = 0; i < size; ++i) {
                    const double t = double(block * size + i) / (count - 1);
                    const float value = selectedSample(job.settings, t);
                    peak = std::max(peak, std::abs(value));
                    power += double(value) * value;
                }
                // 进度可跳过，最终结果单独交付。小延时留出修改选区和取消的时间。
                if ((block + 1) % 5 == 0) (void)progress.post(Progress{job.number, block + 1});
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
            const Result finished{job, peak, float(std::sqrt(power / count)), stop.stop_requested()};
            // 队列短时满时只重试最终结果。关闭窗口后有明确的退出上限。
            for (int attempt = 0; attempt < 8; ++attempt) {
                if (result.post(finished)) return;
                if (stop.stop_requested()) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            std::println("任务 {} 最终结果未入队", job.number);
        });
    }
}
