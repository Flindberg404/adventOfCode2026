#include <fstream>
#include <iostream>
#include <map>
#include <vector>


using namespace std;

int main([[maybe_unused]] int argc, char *argv[]){
    string sequence = "roygbvroygbv";
    int N = sequence.length();

    string path = argv[1] + string(".txt");

    ifstream f(path);
    if (!f.is_open()){
        cerr << "Error opening file";
        return 1;
    }
    string input;
    getline(f,input);

    int part = stoi(argv[2]);

    if(part == 2){
        map<char, int> m;
        int temp;
        for (char ch : input){
            temp = m[ch];
            m[ch] = temp + 1;
        }

        vector<pair<char, int>> vec;
        for (auto& it : m){
            vec.push_back(it);
        }

        for (const auto& [key, value] : vec ){
            cout << key << " : " << value << endl;
        }

        char prev = 'r';
        int steps = 0;
        string seq = "roygbv";
        for (char ch : "rvbgyo"){
            int num = m[ch];
            if (num == 0){
                continue;
            }
            steps = steps + ((num - 1) * 6);

            int toNext = seq.find(ch) - seq.find(prev);
            cout << "From " << prev << " -> " << ch << " = " << toNext << endl;
            if(toNext == 0){
                steps += 6;
            }
            else if (toNext < 0){
                steps += (6 + toNext);
            }
            else{
                steps += toNext;
            }

            prev = ch;
        }

        cout << "Steps taken: " << steps << endl;
        return 0;
    }

    char prev = 'r';

    int steps = 0;
    for(char ch : input){
        int start = 0;
        int end = 0;


        for(int i = 0; i < N; i++){
            char cur = sequence[i];
            if (prev == cur){
                start = i;
                //cout << "found prev" << endl;
                break;
            }
        }


        //cout << "prev :" << prev << " : " << start << endl;
        for(int i = start + 1; i < N; i++){
            char cur = sequence[i];
            if (ch == cur){
                end = i;
                break;
            }

        }
        //cout << "next :" << ch << " : " << end << endl;


        steps = steps + (end-start);
        prev = ch;
    }

    cout << "Steps taken: " << steps << endl;
    return 0;
}
