#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    int T;cin >> T;
    while(T--){ 
        string A,B;
        cin >> A >> B;
        int Acount[26] = {0}, Bcount[26] = {0};
        for(int i=0;i<A.size();i++){
            Acount[A[i] - 'a']++;
        }
        for(int i=0;i<B.size();i++){
            Bcount[B[i] - 'a']++;
        }
        bool judge = true;
        for(int i=0;i<26;i++){
            if(Acount[i] % 2 != Bcount[i] % 2){
                judge = false;
                break;
            }
        }
        if(judge){
            cout << '1';
        }else{
            cout << '0';
        }
    }
    return 0;
}