#ifndef SCHEMA_H
#define SCHEMA_H

#include <string>
#include <vector>
#include <utility>
using namespace std;

struct Schema {
    vector<pair<string,string>> fields;   // (name, type)

    bool save(const string &path) const;
    static Schema load(const string &path);
};

#endif
