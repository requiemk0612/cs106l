#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <utility>
#include <set>
#include <cctype>
#include <sstream>
using namespace std;

void OpenUserFile(ifstream& file);

string GetFileContents(ifstream& file);

map<string, size_t> GenerateKeywordReport(string text);

set<string> LoadKeywords();

void PreprocessString(string& text);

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
        cout << "please enter your path: " << endl;
        getline(cin, path);
        file.open(path.c_str());
        if (file.is_open()) return;
        else {
            cout << "the file don't open! " << endl;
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
    set<string> keywords = LoadKeywords(); 
    string word; stringstream tokenizer;
    map<string, size_t> result;

    PreprocessString(text);
    tokenizer << text;

    while (tokenizer >> word) {
        if (keywords.count(word)) 
            ++result[word];
    }

    return result;
    
}

// showcase all the reserved words
set<string> LoadKeywords() {
    ifstream table("keywords.txt");
    while(!table.is_open()) {
        cout << "what's wrong with you???";
    }
    string line;
    set<string> result;
    while(getline(table, line)) {
        result.insert(line);
    }
    return result;
}

// replace all punctuation with whitespace
void PreprocessString(string& text) {
    for(size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '_' && ispunct(text[i])) {
            text[i] = ' ';
        }
    }
}

