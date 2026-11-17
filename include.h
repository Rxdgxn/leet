#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <set>
#include <stack>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <cassert>
#include <thread>
#include <functional>
#include <mutex>
#include <semaphore>
#include <barrier>
#include <ranges>
using namespace std;

#define sort_v(v) sort((v).begin(), (v).end())

template <typename T>
void vout(vector<T> v, string del) {
    for (T val : v) cout << val << del;
    cout << "\n";
}