#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void loadDictionary(map<string, bool>& dictionary, int n){
    for(int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        dictionary.insert({s, true});
    }
}

bool goForward(const string& word, const map<string, bool>& dictionary){
    if(word.empty()) return true;

    auto it = dictionary.lower_bound(word);
    
    if(it != dictionary.end()){
        if(it->first.find(word) == 0){
            return true;
        }
    }
    return false;
}

void backtrack(vector<char>& letters, int idx, const map<string, bool>& dictionary, vector<string>& results) {
    
    if(idx == letters.size()) return;

    string current_word(letters.begin(), letters.begin() + idx);
    if(dictionary.count(current_word)) {
        results.push_back(current_word);
    }


    for(int i = idx; i < (int)letters.size(); ++i){
        swap(letters[idx], letters[i]);
        
        string prefix(letters.begin(), letters.begin() + idx + 1);

        if(goForward(prefix, dictionary)){
            backtrack(letters, idx + 1, dictionary, results);
        }

        swap(letters[idx], letters[i]);
    }
}

vector<string> findValidCombinations(const vector<char>& letters, const map<string, bool>& dictionary){
    vector<string> results;
    vector<char> letterss = letters;

    backtrack(letterss, 0, dictionary, results);

    return results;
}

void processQuery(const map<string, bool>& dictionary){
    int Q;
    cin >> Q;

    cin.ignore();

    while(Q--) {
        vector<char> letters;
        char c;
        string line;
        
        getline(cin, line);
        stringstream ss(line);

        while(ss >> c) {
            letters.push_back(c);
        }

        vector<string> Combinations = findValidCombinations(letters, dictionary);
        
        sort(Combinations.begin(), Combinations.end());
        Combinations.erase(unique(Combinations.begin(), Combinations.end()), Combinations.end());
        
        cout << Combinations.size() << '\n';
        for(string s : Combinations){
            cout << s << '\n';
        }
    }
}

void runGame(){
    map<string, bool> dictionary;
    int n;
    cin >> n;
    loadDictionary(dictionary, n);
    processQuery(dictionary);
}

int main() {
    runGame();
    return 0;
}