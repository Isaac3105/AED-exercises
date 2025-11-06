#include <iostream>
#include <stack>
#include <vector>

int main(){
  std::string sentence;
  std::stack<size_t> bracket = {};
  std::stack<size_t> braces = {};
  std::stack<size_t> pars = {};

  std::vector<std::pair<std::string, std::pair<size_t, size_t>>> res1;

  std::getline(std::cin, sentence);

  bool error = false;
  bool untouched = true;

  for (size_t i = 0; i < sentence.size(); i++){
    switch (sentence[i]){
      case '{':
        braces.push(i);
        if(untouched) untouched = false;
        break;
      case '}':
        if(untouched) untouched = false;
        if (braces.empty()){
          error = true;
        } else {
          res1.push_back({"{} ",{braces.top(), i}});
          braces.pop();
        }
        break;
      case '[':
        if(untouched) untouched = false;
        bracket.push(i);
        break;
      case ']':
        if(untouched) untouched = false;
        if (bracket.empty()){  
          error = true;
        } else {
          res1.push_back({"[] ", {bracket.top(), i}});
          bracket.pop();
        }
        break;
      case '(':
        if(untouched) untouched = false;
        pars.push(i);
        break;
      case ')':
        if(untouched) untouched = false;
        if (pars.empty()){  
          error = true;
        } else {
          res1.push_back({"() ", {pars.top(), i}});
          pars.pop();
        }
        break;
    }
  }
  
  if (!pars.empty() || !bracket.empty() || !braces.empty() || error){
    std::cout << "badly matched pairs" << std::endl;
    return 0;
  } else if(untouched) {
    std::cout << "no brides and grooms to marry" << std::endl;
    return 0;
  }

  for (size_t i = 0; i < res1.size(); i++){
    std::cout << res1[i].first << res1[i].second.first << " " << res1[i].second.second << std::endl;
  }
}