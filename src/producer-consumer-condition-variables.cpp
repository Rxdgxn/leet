#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <queue>
#include <mutex>
#include <optional>
#include <thread>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

class BoundedBuffer {
public:
    explicit BoundedBuffer(size_t capacity) {
        freeSpace = capacity;
    }

    bool put(long long value) {
        unique_lock<mutex> lock(mtx);
        spaceAvailable.wait(lock, [&] {
            return freeSpace > 0 || closed;
        });

        if (closed) {
            return false;
        }

        freeSpace--;
        internal.push(value);
        dataAvailable.notify_one();

        return true;
    }

    optional<long long> take() {
        unique_lock<mutex> lock(mtx);
        dataAvailable.wait(lock, [&] {
            return !internal.empty() || closed;
        });

        if (closed && internal.empty()) {
            return nullopt;
        }

        freeSpace++;
        long long v = internal.front();
        internal.pop();
        spaceAvailable.notify_one();

        return {v};
    }

    void close() {
        unique_lock<mutex> lock(mtx);
        closed = true;

        dataAvailable.notify_all();
        spaceAvailable.notify_all();
    }

private:
    queue<long long> internal;
    condition_variable spaceAvailable, dataAvailable;
    std::mutex mtx;
    bool closed = false;
    size_t freeSpace;
};
