#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
// #include <bits/stdc++.h>

using namespace std;

class WordGuesser{
private:
    string selectedWord;
    string guessedWord;
    int incorrectAttempts;
    int correctAttempts;
    int maxIncorrectAttempts;
public:
    WordGuesser(vector<string> wordList, int maxIncorrectAttempts = 5){
        srand(time(nullptr));
        int random_index = std::rand() % wordList.size();
        selectedWord = wordList[random_index];
        guessedWord = string(selectedWord.size(), '_');
        incorrectAttempts = 0;
        correctAttempts = 0;
        this->maxIncorrectAttempts = maxIncorrectAttempts;
        
        bool isComplete = false;
    }

    bool guessLetter(char guessedLetter){
        for(int i = 0; i<selectedWord.size(); i++){
            if(selectedWord[i] == guessedLetter && guessedWord[i] == '_'){
                guessedWord[i] = guessedLetter;
                correctAttempts++;
                return true;
            }
        }
        incorrectAttempts++;
        return false;
    }

    bool isComplete() {
        return selectedWord == guessedWord;
    }

    bool hasAttemptsLeft() {
        return incorrectAttempts < maxIncorrectAttempts;
    }

    void displayWord(){
        for(auto letter: guessedWord) cout<<letter<<" ";
        cout<<endl;
    }
    
    void displayCorrectWord(){
        for(auto letter: selectedWord) cout<<letter<<" ";
        cout<<endl;
    }
};

int main(){
    vector<string> wordList = {"car", "bus", "huzz"};
    WordGuesser game(wordList, 5);
    while(!game.isComplete() && game.hasAttemptsLeft()){
        game.displayWord();
        char guessedLetter;
        cin>>guessedLetter;
        if(game.guessLetter(guessedLetter)){
            cout<<"Correct"<<endl;
        }
        else{
            cout<<"Incorrect"<<endl;
        }
    }
    if(game.isComplete()){
        cout<<"You won"<<endl;
        game.displayCorrectWord();
    }
    else{
        cout<<"You failed"<<endl;
    }

    return 0;
}