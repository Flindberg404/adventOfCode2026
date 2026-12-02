#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

bool cmp(pair<int, int>& A, pair<int, int>& B){
    return A.second < B.second;
}

int main() {

    ifstream f("input.txt");

    if (!f.is_open()){
        cerr << "Error opening file";
        return 1;
    }


    map<int, int> m;
    string s;
    int temp;

    while (getline(f,s)){
        int id = stoi(s);
        temp = m[id];
        m[id] = temp +1;
    }


    vector<pair<int, int>> vec;
    for (auto& it : m){
        vec.push_back(it);
    }

    sort(vec.begin(), vec.end(), cmp);

    int answer = vec[0].first * vec[1].first * vec[2].first;


    for (const auto& [key, value] : vec ){

        cout << key << " : " << value << endl;
    }

    cout << "answer: " << answer << endl;

    f.close();

    return 0;
}