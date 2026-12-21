#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int f=1,u=0;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){u=u*10+ch-'0';ch=getchar();}
    return u*f;
}
void write(int x){
    if(x<10){putchar(x+'0');return;}
    write(x/10);
    putchar(x%10+'0');
}
int T,ha[30][2];
string s,t; 
signed main(){
    T=read();
    while(T--){
        cin>>s>>t;
        for(int i=0;i<=26;i++)ha[i][0]=ha[i][1]=0;
        for(int i=0;i<s.size();i++){
            ha[s[i]-'a'][0]++;
        }
        for(int i=0;i<t.size();i++){
            ha[t[i]-'a'][1]++;
        }
        int flag=1;
        for(int i=0;i<=26;i++){
            if(ha[i][0]%2!=ha[i][1]%2){
                flag=0;
                break;
            }
        }
        write(flag);
    }
    return 0;
}