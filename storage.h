#ifndef STORAGE_H
#define STORAGE_H

#include "schema.h"
#include <string>
#include <vector>
using namespace std;

struct Storage {
    string dataDir;
    Storage(const string &d="data"): dataDir(d) {}

    bool tableExists(const string &table) const;
    bool createTable(const string &table, const Schema &schema);
    bool insertRow(const string &table, const vector<string> &row);
    vector<vector<string>> selectAll(const string &table);
    bool deleteTable(const string &table);
    vector<string> listTables() const;
    bool clearTableData(const string &table);

    string metaPath(const string &table) const;
    string dataPath(const string &table) const;
};

#endif
