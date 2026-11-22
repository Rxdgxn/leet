#include "../include.h"

class SQL {
public:
    SQL(vector<string>& names, vector<int>& columns) {
        for (int i = 0; i < names.size(); i++) {
            db[names[i]] = Table(columns[i]);
            db[names[i]].rows.reserve(2000);
        }
    }
    
    bool ins(string name, vector<string> row) {
        auto it = db.find(name);
        if (it == db.end()) {
            return false;
        }

        auto& table = it->second;
        if (table.columns != row.size()) {
            return false;
        }

        table.rows.emplace_back(std::move(row));
        return true;
    }
    
    void rmv(string name, int rowId) {
        auto it = db.find(name);

        if (it != db.end()) {
            auto& table = it->second;
            table.rows[rowId - 1] = {}; // this is ok since columns[i] > 0
        }
    }
    
    string sel(string name, int rowId, int columnId) {
        auto it = db.find(name);
        if (it == db.end()) {
            return "<null>";
        }

        auto& table = it->second;
        if (table.rows[rowId - 1].empty() || table.rows[rowId - 1].size() <= columnId - 1) {
            return "<null>";
        }

        return table.rows[rowId - 1][columnId - 1];
    }
    
    vector<string> exp(string name) {
        auto it = db.find(name);
        if (it == db.end()) {
            return {};
        }

        auto& table = it->second;

        vector<string> ret;
        ret.reserve(table.rows.size());

        for (int i = 0; i < table.rows.size(); i++) {
            if (table.rows[i].empty()) {
                continue;
            }

            string r = to_string(i + 1) + ",";

            for (auto& w : table.rows[i]) {
                r += w;
                r += ",";
            }

            r.pop_back();
            ret.push_back(r);
        }

        return ret;
    }

private:
    struct Table {
        int columns;
        vector<vector<string>> rows = {};

        Table() {}
        Table(int c) : columns(c) {}
    };

    unordered_map<string, Table> db;
};