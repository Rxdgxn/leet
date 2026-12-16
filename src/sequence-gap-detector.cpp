#include <tuple>
#include <utility>
#include <vector>
#include <set>

using namespace std;

// Work out what a UDP feed did not deliver.
//
// seqs holds the sequence numbers that arrived, in ARRIVAL order, which
// may be out of order and may repeat. first_seq is where the capture is
// supposed to start.
//
// Return {missing, duplicates, received}:
//   missing     inclusive {low, high} ranges never seen, ascending,
//               covering first_seq up to the highest sequence received;
//               nothing past the highest received is missing
//   duplicates  arrivals carrying a sequence already seen
//   received    how many DISTINCT sequences arrived
//
// With no arrivals at all, return {{}, duplicates, 0}.
//
// The span between first_seq and the highest sequence can be tens of
// billions wide, so nothing here may be proportional to it.

typedef long long ll;

tuple<vector<pair<ll, ll>>, ll, ll> find_gaps(const vector<ll>& seqs, ll first_seq) {
    set<ll> unique;
    ll duplicates = 0;

    for (ll seq : seqs) {
        if (unique.find(seq) != unique.end()) {
            duplicates++;
        }
        unique.insert(seq);
    }

    ll expected_seq = first_seq;

    vector<pair<ll, ll>> ranges;
    ranges.reserve(unique.size() + 1);

    for (auto it = unique.begin(); it != unique.end(); it++) {
        ll seq = *it;

        if (expected_seq != seq) {
            if (it == unique.begin()) {
                ranges.push_back({first_seq, seq - 1});
            }
            else {
                ranges.push_back({*prev(it) + 1, seq - 1});
            }
        }

        expected_seq = seq + 1;
    }

    return {ranges, duplicates, unique.size()};
}
