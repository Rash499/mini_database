#include "dbms.h"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

vector<string> DBMS::tokenize(const string &line){
    vector<string> tok;
    string word;
    istringstream iss(line);
    while(iss >> word) {
        // remove trailing semicolon if present
        if (!word.empty() && word.back() == ';')
            word.pop_back();
        tok.push_back(word);
    }
    return tok;
}

void DBMS::execCreate(const vector<string> &tok){
    if(tok.size() < 3){
        cout << "Usage: CREATE TABLE name col:type ...\n";
        return;
    }
    string table = tok[2];
    Schema s;
    for(size_t i=3;i<tok.size();i++){
        auto pos = tok[i].find(':');
        if(pos == string::npos) continue;
        string name = tok[i].substr(0,pos);
        string type = tok[i].substr(pos+1);
        s.fields.push_back({name,type});
    }
    if(st.createTable(table,s))
        cout << "Table '" << table << "' created\n";
    else
        cout << "Failed to create table '" << table << "'\n";
}

void DBMS::execInsert(const vector<string> &tok){
    // Support: INSERT INTO table VALUES (1,'Alice','Smith');
    if(tok.size() < 4 || tok[1] != "INTO"){
        cout << "Usage: INSERT INTO table VALUES (...)\n";
        return;
    }

    string table = tok[2];

    // Join everything after VALUES
    auto it = find(tok.begin(), tok.end(), "VALUES");
    if(it == tok.end() || it+1 == tok.end()){
        cout << "INSERT syntax error: missing VALUES\n";
        return;
    }

    string all;
    for(auto jt=it+1; jt!=tok.end(); ++jt) all += *jt;

    // Expect parentheses
    if(all.front()!='(' || all.back()!=')'){
        cout << "INSERT syntax error: expected (..)\n";
        return;
    }
    all = all.substr(1, all.size()-2); // remove ()

    // Parse comma-separated values
    vector<string> row;
    string cur;
    bool inQuote=false;
    for(char c: all){
        if(c=='\''){ inQuote=!inQuote; continue; }
        if(c==',' && !inQuote){
            if(!cur.empty()) row.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    if(!cur.empty()) row.push_back(cur);

    // Trim whitespace and trailing ;
    for(auto &x: row){
        x.erase(0, x.find_first_not_of(" \t"));
        x.erase(x.find_last_not_of(" \t")+1);
        if (!x.empty() && x.back() == ';')
            x.pop_back();
    }

    if(st.insertRow(table,row))
        cout << "Row inserted into '" << table << "'\n";
    else
        cout << "Insert failed into '" << table << "'\n";
}

void DBMS::execSelect(const vector<string> &tok){
    if(tok.size()<2){ 
        cout<<"Usage: SELECT table  OR  SELECT * FROM table\n"; 
        return; 
    }

    string table;
    if(tok.size()==2){
        table = tok[1];
    } 
    else if(tok.size()>=4 && tok[1]=="*" && tok[2]=="FROM"){
        table = tok[3];
    } 
    else {
        cout<<"Invalid SELECT syntax\n";
        return;
    }

    auto rows = st.selectAll(table);
    if(rows.empty()){
        cout<<"No rows found in table '"<<table<<"'\n";
        return;
    }

    cout<<"Rows from table '"<<table<<"':\n";
    for(auto &r: rows){
        for(size_t i=0;i<r.size();i++){
            if(i) cout<<" | ";
            cout<<r[i];
        }
        cout<<"\n";
    }
}

void DBMS::execDrop(const vector<string> &tok){
    // Support: DROP TABLE name
    if(tok.size()<3 || tok[1]!="TABLE"){
        cout<<"Usage: DROP TABLE name\n";
        return;
    }
    string table=tok[2];
    if(st.deleteTable(table))
        cout<<"Table '"<<table<<"' dropped\n";
    else
        cout<<"Failed to drop table '"<<table<<"'\n";
}

void DBMS::execViewTables() {
    auto tables = st.listTables();
    if (tables.empty()) {
        cout << "No tables found.\n";
        return;
    }
    cout << "Tables:\n";
    for (const auto &table : tables) {
        cout << "- " << table << "\n";
    }
}

void DBMS::execDeleteData(const vector<string> &tok) {
    if (tok.size() < 3 || tok[1] != "FROM") {
        cout << "Usage: DELETE FROM table\n";
        return;
    }
    string table = tok[2];
    if (st.clearTableData(table))
        cout << "All data deleted from table '" << table << "'\n";
    else
        cout << "Failed to delete data from table '" << table << "'\n";
}

void DBMS::run(){
    cout<<"Mini-DBMS ready. Commands: CREATE, INSERT, SELECT, DROP, VIEW TABLES, DELETE, QUIT\n";
    string line;
    while(true){
        cout<<"> ";
        if(!getline(cin,line)) break;
        auto tok=tokenize(line);
        if(tok.empty()) continue;
        string cmd=tok[0];
        if(cmd=="QUIT") break;
        else if(cmd=="CREATE") execCreate(tok);
        else if(cmd=="INSERT") execInsert(tok);
        else if(cmd=="SELECT") execSelect(tok);
        else if(cmd=="DROP") execDrop(tok);
        else if(cmd=="VIEW" && tok.size() > 1 && tok[1] == "TABLES") execViewTables();
        else if(cmd=="DELETE" && tok.size() > 1 && tok[1] == "FROM") execDeleteData(tok);
        else cout<<"Unknown command\n";
    }
}
