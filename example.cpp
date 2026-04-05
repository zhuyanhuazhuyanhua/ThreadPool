#include <iostream>
#include <vector>
#include <chrono>
#include "ThreadPool.h"

int main()
{
    ThreadPool pool(4);
    std::vector<std::future<int>> results;

    for (int i = 0; i < 8; ++i) {
        // 传入优先级：这里用 i 本身（i 越大，优先级越高）
        results.emplace_back(
            pool.enqueue(i, [i]() {  // 👈 注意：第一个参数是 priority
                std::cout << "hello " << i << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
                std::cout << "world " << i << std::endl;
                return i * i;
            })
        );
    }

    for (auto&& result : results)
        std::cout << result.get() << ' ';
    std::cout << std::endl;

    return 0;
}