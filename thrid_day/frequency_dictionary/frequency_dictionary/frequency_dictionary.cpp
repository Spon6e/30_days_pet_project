#include <unordered_map>
#include <iostream>
#include <vector>
#include <locale>
#include <string>
#include <algorithm>

std::unordered_map<std::string, int> parcing(const std::string& s, int& kol) {
    std::unordered_map<std::string, int> dictionary;
    auto i = s.begin();
    std::string currentWord;
    char currentLetter;
    while (i != s.end()) {
        currentLetter = *i;
        if (currentLetter >= 'A' && currentLetter <= 'Z') {
            currentLetter += 32;
        }
        if (currentLetter >= 'a' && currentLetter <= 'z') {
            currentWord += currentLetter;
        }
        else {
            if (!currentWord.empty()) {
                dictionary[currentWord] += 1;
                currentWord = "";
            }
        }
        ++i;
    }
    return dictionary;
}
std::vector<std::pair<std::string,int>> sortir(const std::unordered_map<std::string, int>& dictionary){
    int x = 0;
    for (const std::pair<std::string, int>& pa : dictionary) {
        if (x < pa.second) {
            x = pa.second;
        }
    }
    std::vector<std::vector<std::string>> firstSort(x+1);
    std::vector<std::pair<std::string, int>> finalyVec;
    for (const std::pair<std::string, int>& pa : dictionary) {
        firstSort[pa.second].push_back(pa.first);
    }
    for (auto& i : firstSort) {
        sort(i.begin(), i.end(), std::greater<std::string>());
    }
    for (int i = firstSort.size() - 1; i >= 0; --i) {
        while (!firstSort[i].empty()) {
            finalyVec.push_back(std::pair<std::string, int>(firstSort[i].back(), i));
            firstSort[i].pop_back();
        }
    }
    return finalyVec;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    std::string s;
    getline(std::cin, s);
    s += ' ';
    int kolSl = 0;
    std::unordered_map<std::string, int> myDictonary = parcing(s, kolSl);
    std::vector<std::pair<std::string, int>> readyAnswer = sortir(myDictonary);
    if (readyAnswer.empty()) {
        std::cout << "Слов нет";
    }
    else {
        for (int i = 0; i < readyAnswer.size(); i++) {
            std::cout << readyAnswer[i].first << " " << readyAnswer[i].second << std::endl;
        }
    }
    
}