#ifndef DBMS_H
#define DBMS_H

#include "storage.h"
#include <string>
#include <vector>
using namespace std;

struct DBMS {
    Storage st;
    DBMS(const string &dir="data"): st(dir) {}

    void run();
private:
    void execCreate(const vector<string> &tok);
    void execInsert(const vector<string> &tok);
    void execSelect(const vector<string> &tok);
    void execDrop(const vector<string> &tok);
    void execViewTables(); // New
    void execDeleteData(const vector<string> &tok); // New
    vector<string> tokenize(const string &line);
};

#endif
