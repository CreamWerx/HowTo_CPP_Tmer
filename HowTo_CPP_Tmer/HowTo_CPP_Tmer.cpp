#include <iostream>
#include <chrono>
#include <future>   
#include <functional>
#include <thread>

using namespace std::chrono_literals;

template <class _rep, class _period>
std::future<void> TimerAsync(std::chrono::duration<_rep, _period> duration, std::function<void()> callback)
{
    return std::async(std::launch::async, [duration, callback]()
        {
            std::this_thread::sleep_for(duration);
            callback(); 
        });
}


int main()
{
    auto future = TimerAsync(5s, []() {std::cout << "Timer ended\n";});

    while (true)
    {
        std::cout << "working...\n";
        std::this_thread::sleep_for(1s);

        // to end app
        /*auto status = future.wait_for(1ms);
        if (status == std::future_status::ready)
        {
            break;
        }*/
    }   

    auto line = std::getchar();
}

