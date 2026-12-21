#include <bits/stdc++.h>
using namespace std;
int n;
string s;
int main()
{
    cin>>n;
    if(n==2){
        cout<<"1\n1 1\n";
        cout.flush();
        cin>>s;
        if(s[0]=='1') cout<<"1\n";
        else cout<<"2\n";
        return 0;
    }
    cout<<(n+1)/2<<'\n';
    cout.flush();
    int i=2,j=n-1;
    while(i<=j)
    {
        cout<<i<<' '<<j<<'\n';
        i++;
        j--;
        cout.flush();
    }
    cout<<(n+1)/2+1<<' '<<n<<'\n';
    cout.flush();
    cin>>s;
    int p=1;
    for(int i=0;i+1<(int)s.size();i++)
    {
        if(s[i]=='0')
            break;
        p++;
    }
    if(s[(int)s.size()-1]=='0')
        cout<<p<<'\n';
    else
        cout<<n-p+1<<'\n';
    return 0;
}