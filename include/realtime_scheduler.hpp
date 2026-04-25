#ifndef YantraFlow_REALTIME_SCHEDULER_HPP
#define YantraFlow_REALTIME_SCHEDULER_HPP

#include <pthread.h>
#include <chrono>
#include <thread>
#include <vector>
#include <memory>
#include <iostream>

#ifdef __linux__
#include <sched.h>
#endif

class RealtimeTask {
public:
    virtual ~RealtimeTask() = default;
    virtual void execute() = 0;
    virtual const char* name() const = 0;
    virtual int priority() const = 0;
};

class RealtimeScheduler {
private:
    std::vector<std::pair<std::unique_ptr<RealtimeTask>, pthread_t>> tasks_;

public:
    void add_periodic_task(
        std::unique_ptr<RealtimeTask> task,
        int period_ms,
        int cpu_affinity
    ) {
        pthread_t thread;

        struct ThreadArgs {
            RealtimeScheduler* scheduler;
            RealtimeTask* task_ptr;
            int period_ms;
        };

        ThreadArgs* args = new ThreadArgs{this, task.get(), period_ms};

        auto thread_func = [](void* arg) -> void* {
            auto args = static_cast<ThreadArgs*>(arg);
            auto task = args->task_ptr;
            int period = args->period_ms;

            std::cout << "[Scheduler] Started task: " << task->name() << "\n";

            while (true) {
                auto start = std::chrono::high_resolution_clock::now();
                
                // Execute core logic!
                task->execute();
                
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::high_resolution_clock::now() - start
                );
                
                if (elapsed.count() < period) {
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(period - std::max(0LL, static_cast<long long>(elapsed.count())))
                    );
                } else {
                    std::cerr << "[WARNING] " << task->name() << " missed deadline! Taking " 
                              << elapsed.count() << "ms (budget: " << period << "ms)\n";
                }
            }
            delete args;
            return nullptr;
        };

        pthread_create(&thread, nullptr, thread_func, args);

#ifdef __linux__
        // Apply real-time scheduling (won't work natively on Windows)
        struct sched_param param;
        param.sched_priority = task->priority();
        if (pthread_setschedparam(thread, SCHED_FIFO, &param) != 0) {
            std::cerr << "Warning: Could not set SCHED_FIFO for " << task->name() 
                      << ". Run with sudo privileges?\n";
        }

        // Set CPU affinity
        cpu_set_t cpu_set;
        CPU_ZERO(&cpu_set);
        CPU_SET(cpu_affinity, &cpu_set);
        if (pthread_setaffinity_np(thread, sizeof(cpu_set), &cpu_set) != 0) {
            std::cerr << "Warning: Could not set CPU affinity.\n";
        }
#else
        std::cout << "[Scheduler] Emulating RT on non-Linux OS for: " << task->name() << "\n";
#endif

        tasks_.push_back({std::move(task), thread});
    }

    void join_all() {
        for (auto& pair : tasks_) {
            pthread_join(pair.second, nullptr);
        }
    }
};

#endif
