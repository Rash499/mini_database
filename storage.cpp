#include "storage.h"
#include <fstream>
#include <filesystem>
namespace fs = std::filesystem;

string Storage::metaPath(const string &table) const {
    return dataDir + "/" + table + ".meta";
}
string Storage::dataPath(const string &table) const {
    return dataDir + "/" + table + ".data";
}

bool Storage::tableExists(const string &table) const {
    return fs::exists(metaPath(table));
}

bool Storage::createTable(const string &table, const Schema &schema){
    if(tableExists(table)) return false;
    fs::create_directories(dataDir);
    return schema.save(metaPath(table));
}

bool Storage::insertRow(const string &table, const vector<string> &row){
    if(!tableExists(table)) return false;
    ofstream out(dataPath(table), ios::app);
    if(!out) return false;
    for(size_t i=0;i<row.size();i++){
        if(i) out << ",";
        out << row[i];
    }
    out << "\n";
    return true;
}

vector<vector<string>> Storage::selectAll(const string &table){
    vector<vector<string>> result;
    if(!tableExists(table)) return result;
    ifstream in(dataPath(table));
    string line;
    while(getline(in,line)){
        vector<string> row;
        string val;
        for(char c: line){
            if(c==','){ row.push_back(val); val.clear(); }
            else val.push_back(c);
        }
        row.push_back(val);
        result.push_back(row);
    }
    return result;
}

bool Storage::deleteTable(const string &table){
    if(!tableExists(table)) return false;
    fs::remove(metaPath(table));
    fs::remove(dataPath(table));
    return true;
}

vector<string> Storage::listTables() const {
    vector<string> tables;
    if (!fs::exists(dataDir)) return tables;
    for (const auto &entry : fs::directory_iterator(dataDir)) {
        if (entry.path().extension() == ".meta") {
            tables.push_back(entry.path().stem().string());
        }
    }
    return tables;
}

bool Storage::clearTableData(const string &table) {
    if (!tableExists(table)) return false;
    ofstream out(dataPath(table), ios::trunc); // Open file in truncate mode
    return out.good();
}
