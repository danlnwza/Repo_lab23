#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<sstream>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(size_t i = 0; i < x.size(); i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename,
                        vector<string> &names,
                        vector<int> &scores,
                        vector<char> &grades){

    ifstream fin(filename);
    string line;

    while(getline(fin,line)){

        size_t pos = line.find(':');
        string name = line.substr(0,pos);

        int a,b,c;
        stringstream ss(line.substr(pos+1));
        ss >> a >> b >> c;

        int total = a + b + c;

        names.push_back(name);
        scores.push_back(total);
        grades.push_back(score2grade(total));
    }

    fin.close();
}

void getCommand(string &command, string &key){

    cout << "Please input your command:\n";

    string line;
    getline(cin,line);

    command = "";
    key = "";

    size_t i = 0;

    while(i < line.size() && line[i] != ' '){
        command += line[i];
        i++;
    }

    if(i < line.size()) i++;

    while(i < line.size()){
        key += line[i];
        i++;
    }
}

void searchName(vector<string> &names,
                vector<int> &scores,
                vector<char> &grades,
                string key){

    bool found = false;

    for(size_t i = 0; i < names.size(); i++){

        if(toUpperStr(names[i]) == key){

            cout << "---------------------------------\n";
            cout << names[i] << "'s score = " << scores[i] << "\n";
            cout << names[i] << "'s grade = " << grades[i] << "\n";
            cout << "---------------------------------\n";

            found = true;
            break;
        }
    }

    if(!found){
        cout << "---------------------------------\n";
        cout << "Cannot found.\n";
        cout << "---------------------------------\n";
    }
}

void searchGrade(vector<string> &names,
                 vector<int> &scores,
                 vector<char> &grades,
                 string key){

    bool found = false;

    cout << "---------------------------------\n";

    for(size_t i = 0; i < names.size(); i++){

        if(grades[i] == key[0]){
            cout << names[i] << " (" << scores[i] << ")\n";
            found = true;
        }

    }

    if(!found){
        cout << "Cannot found.\n";
    }

    cout << "---------------------------------\n";
}

int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}