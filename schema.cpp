#include "schema.h"
#include <fstream>
#include <sstream>

bool Schema::save(const string &path) const {
    ofstream out(path);
    if(!out) return false;
    out << fields.size() << "\n";
    for(auto &f : fields) {
        out << f.first << " " << f.second << "\n";
    }
    return true;
}

Schema Schema::load(const string &path) {
    ifstream in(path);
    Schema s;
    if(!in) return s;
    size_t n;
    in >> n;
    for(size_t i=0;i<n;i++){
        string name, type;
        in >> name >> type;
        s.fields.push_back({name, type});
    }
    return s;
}
