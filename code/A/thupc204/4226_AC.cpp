#include <iostream>
#include <string>
using namespace std;

string res;
string A;
string B;

int deleted(const string & str)
{
    int ret = 0;
    for(char s: str)
    {
        ret ^= 1u << (s - 'a');
    }

    return ret;
}

int main() {
    
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for(int i = 0;i < T;++i)
    {
        cin >> A >> B;
        if(deleted(A)  == deleted(B))
            res.push_back('1');
        else
            res.push_back('0');
    }

    cout << res;
    return 0;
}
