#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <utility>
using namespace std;

void OpenUserFile(ifstream& file);

string GetFileContents(ifstream& file);

map<string, size_t> GenerateKeywordReport(string text);


int main() {
    ifstream input;
    OpenUserFile(input);
    map<string, size_t> cnt = GenerateKeywordReport(GetFileContents(input));
    for(map<string, size_t>::iterator itr = cnt.begin(); 
        itr != cnt.end(); ++itr) {
            cout << itr->first << ": " << itr->second << endl;
        }
}

void OpenUserFile(ifstream& file) {
    while(true) {
        string path = "";
        cout << "plz enter your path";
        getline(cin, path);
        file.open(path.c_str());
        if (file.is_open()) return;
        else {
            cout << "the file don't open";
            file.clear();
        }
    }
}

string GetFileContents(ifstream& file) {
    string result, line;
    while(getline(file, line)) {
        result += line + "\n";
    }
    return result;
}

map<string, size_t> GenerateKeywordReport(string text) {
    
}

