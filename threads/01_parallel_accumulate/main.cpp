#include <vector>
#include <iostream>
#include <type_traits>
#include <string>
#include <thread>
#include <numeric>
#include <mutex>

std::mutex mutex;

template <typename It,
          typename ValueType = typename std::iterator_traits<It>::value_type,
          typename = std::enable_if_t<std::is_arithmetic_v<ValueType>>>
void printRangeWithSum(It from, It to, ValueType sum) {
    std::lock_guard<std::mutex> lock(mutex);
    std::cout << "For range: [ ";
    for (auto it = from; it != to; ++it) {
        std::cout << *it << " ";
    }
    std::cout << "] sum is " << sum << "\n";
}

template <typename It,
          typename ValueType = typename std::iterator_traits<It>::value_type,
          typename = std::enable_if_t<std::is_arithmetic_v<ValueType>>>
void calc(It from, It to, ValueType& result) {
    ValueType local_sum = 0; // to avoid false sharing in processor cache
    for (auto it = from; it != to; ++it) {
        local_sum += *it;
    }
    result = local_sum;
    printRangeWithSum(from, to, local_sum);
}

int main(int argc, const char* argv[]) {
    int length = 100;

    // first argument is app name
    if (argc < 2) {
        std::cout << "awaited for one argument: data length, so length is set to 100\n"; 
    } else {
        try {
            size_t pos = 0;
            length = std::stoi(argv[1], &pos);

            if (argv[1][pos] != '\0') {
                std::cerr << "error symbols in the argument\n";
                return 1;
            }

            if (length <= 0) {
                std::cerr << "error length\n";
                return 1;
            }
        } catch(std::exception& e) {
            std::cerr << e.what() << "\n";
            return 1;
        }
    }

    std::vector<int> data(length);
    int value = 0;
    for (auto& element : data) {
        element = value++;
    }
    std::cout << "vector size " << data.size() 
        << " capacity " << data.capacity() << "\n[ ";
    for (const auto& elem : data) {
        std:: cout << elem << " ";
    }
    std::cout << "]\n";

    const int min_per_thread = 25;
    const int max_threads = (length + min_per_thread - 1) / min_per_thread;
    std::cout << "threads count by data size: " << max_threads << "\n";

    const int hardware_threads = std::thread::hardware_concurrency();
    std::cout << "threads count by hardware: " << hardware_threads << "\n";

    const int threads_count = std::min(
        hardware_threads != 0 ? hardware_threads : 2, max_threads);
    std::cout << "threads count: " << threads_count << "\n";

    // current thread is the last one
    std::vector<std::thread> threads(threads_count - 1);
    std::vector<int> results(threads_count);

    int block_size = length / threads_count;
    int thread_index = 0;
    std::vector<int>::iterator from = data.begin();
    for (int i=0; i<(threads_count - 1); ++i) {
        std::vector<int>::iterator to = from;
        // shift iterator
        std::advance(to, block_size);

        threads[thread_index] = std::thread(calc<std::vector<int>::iterator>, 
            from, to, std::ref(results[thread_index]));

        from = to;
        thread_index++;
    }

    // calculate last part
    calc(from, data.end(), results[threads_count - 1]);

    for (auto& t: threads) {
        t.join();
    }

    int result = std::accumulate(results.begin(), results.end(), 0);
    std::cout << "final result: " << result << "\n";
    return 0;
}
