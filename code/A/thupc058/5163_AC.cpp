#include <iostream>
#include <string>
using namespace std;

int main()
{
    int N;
    string a,b;
    cin >> N;
    int result[N];
    for (int i=0; i<N; i++){
        int judge = 0;
        cin >> a >> b;
        int A[26]={0},B[26]={0};
        for (int j=0; j<a.length(); j++) A[a[j]-'a']++;
        for (int j=0; j<b.length(); j++) B[b[j]-'a']++;
        for (int j=0; j<26; j++){
            if (A[j]%2 != B[j]%2){
                result[i] = 0;
                judge = 1;
                break;
            }
        }
        if (judge==1) continue;
        result[i] = 1;
    }
    for (int i=0; i<N; i++) cout << result[i];
    return 0;
}
