#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <thread>


std::queue<std::string> lines;
bool exit_flag {false};
std::mutex mtx;
std::condition_variable cv;

void receiver_thread(const std::string& fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) {
        std::cout << "file " << fileName << " is not opened!\n";
        return;
    }
    std::string line;

    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [](){ 
            return !lines.empty() || exit_flag;
        });
        
        if (exit_flag && lines.empty()) {
            break;
        }

        line = std::move(lines.front());
        lines.pop();
        lock.unlock();
        file << line << "\n";
    }

    file.close();
}

int main(int argc, const char* argv[]) {
    std::cout << "Write your lines below. Empty line stops the cycle.\n";

    std::thread receiver(receiver_thread, "output.txt");

    std::string buffer;
    while(std::getline(std::cin, buffer)) {
        if (buffer.empty()) {
            break;
        }

        std::unique_lock lock(mtx);
        // move clears the buffer
        lines.push(std::move(buffer));
        lock.unlock();
        cv.notify_one();
    }

    std::unique_lock lock(mtx);
    exit_flag = true;
    lock.unlock();
    cv.notify_one();

    receiver.join();
    std::cout << "Finish\n";
    return 0;
}
