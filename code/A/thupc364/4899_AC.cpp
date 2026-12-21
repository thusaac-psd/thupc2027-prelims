#include <iostream>
#include <vector>
#include <string>
int main(){
    int T;
    std::cin >> T;
    std::string answer;
    for(int i = 0; i < T; ++i){
        std::string str_A;
        std::string str_B;
        std::cin >> str_A;
        std::cin >> str_B;
        std::vector<int> A_vec(26, 0);
        std::vector<int> B_vec(26, 0);
        for(char c : str_A){
            A_vec[c - 'a']++;
        }
        for(char c : str_B){
            B_vec[c - 'a']++;
        }
        bool res = true;
        for(int j = 0; j < 26; ++j){
            if((A_vec[j] - B_vec[j]) % 2 != 0){
                res = false;
                break;
            }
        }
        if(res){
            answer.append("1");
        }
        else{
            answer.append("0");
        }
    }
    std::cout << answer << std::endl;
    return 0;
}
