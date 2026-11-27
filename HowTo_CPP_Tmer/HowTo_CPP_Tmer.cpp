#include <iostream>
#include <chrono>
#include <future>
#include <thread>
#include <stop_token>
#include <condition_variable>
#include <mutex>
#include <utility>

using namespace std::chrono_literals;

template <class Rep, class Period, class Callable>
std::future<void> TimerAsync(
    std::chrono::duration<Rep, Period> duration,
    Callable&& callback,
    std::stop_token stopToken = {})
{
    return std::async(std::launch::async,
        [duration, cb = std::forward<Callable>(callback), stopToken]() mutable
        {
            std::mutex mtx;
            std::condition_variable_any cv;
            std::unique_lock lock(mtx);

            // Sleeps for 'duration', but wakes up immediately if stopToken is triggered
            bool canceled = cv.wait_for(lock, stopToken, duration, [] { return false; });

            if (!canceled)
            {
                cb();
            }
        });
}

int main()
{
    std::stop_source stopSource;

    // Pass stopSource.get_token() if you want the ability to cancel
    auto future = TimerAsync(5min, []() { std::cout << "Timer ended\n"; }, stopSource.get_token());

    int secondsElapsed = 0;
    while (true)
    {
        std::cout << "working...\n";
        std::this_thread::sleep_for(1s);

        // Example: Cancel the 5-minute timer after 3 seconds
        if (++secondsElapsed == 3)
        {
            std::cout << "Canceling timer early...\n";
            stopSource.request_stop();
        }

        if (future.wait_for(1ms) == std::future_status::ready)
        {
            break;
        }
    }

    std::cout << "Done.\n";
    std::getchar();
}
