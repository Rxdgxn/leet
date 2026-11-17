#include "../include.h"

class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        set<int> free_servers; // for searching, use lb (i % k), or fallback to the first element
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy_servers; // (time_when_free, server)
        unordered_map<int, int> served_requests;

        vector<int> ret;
        int most_requests = 0;

        auto range = std::views::iota(0, k);
        free_servers = set<int>(range.begin(), range.end());

        for (int i = 0; i < arrival.size(); i++) {
            while (!busy_servers.empty() && busy_servers.top().first <= arrival[i]) {
                auto [_, s] = busy_servers.top();
                free_servers.insert(s);
                busy_servers.pop();
            }

            if (free_servers.empty()) {
                continue;
            }

            auto s = free_servers.lower_bound(i % k);
            if (s == free_servers.end()) {
                s = free_servers.begin();
            }

            int server = *s;
            free_servers.erase(s);
            served_requests[server]++;
            busy_servers.push({arrival[i] + load[i], server});

            if (served_requests[server] > most_requests) {
                most_requests = served_requests[server];
                ret = {server};
            }
            else if (served_requests[server] == most_requests) {
                ret.push_back(server);
            }
        }

        return ret;
    }
};