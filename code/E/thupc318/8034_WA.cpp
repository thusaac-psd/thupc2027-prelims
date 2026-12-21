#include <bits/stdc++.h>

// int read(){
//     int igt=0,sgn=1;
//     char c=getchar();
//     while(c<'0' or c>'9'){
//         if(c=='-'){
//             sgn=-1;
//         }
//         c=getchar();
//     }
//     while(c<='9' and c>='0'){
//         igt=(igt<<3)+(igt<<1)+c-'0';
//         c=getchar();
//     }
//     return igt*sgn;
// }

typedef long long ll;

using namespace std;

const int maxn=int(1e5+5);

int ans[maxn];
int rec[maxn];

int main() {
    //freopen("output.txt","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    //int n=read();
    int n;
    cin>>n;
    int m=(n-1)/2+1;
    int ret=0;

    cout<<m<<endl;

    if(n==2){
        cout<<"1 1"<<endl;
        //ret=read();
        cin>>ret;
        if(ret==1){
            cout<<"1"<<endl; 
        }
        else{
            cout<<"2"<<endl;
        }
        return 0;
    }

    cout<<"1 2"<<endl;
    rec[1]=1;

    int i=2;
    int j = 1;
    for(i=2;i+3<=n;i+=2){
        cout<<i<<' '<<i+2<<"\n";
        j++;
        rec[j]=i;
    }

    cout<<i<<' '<<i+1<<endl;
    rec[m]=i;

    bool flag1=0;

    string s;
    cin>>s;
    for(i=1;i<=m;i++){
        ans[i]=s[i-1]-'0';
        if(ans[i]==1){
            flag1=1;
        }   
    }

    if(!flag1){
        cout<<n<<endl;
        return 0;
    }

    for(i=1;i<m;i++){
        if(i==1 and ans[i]==1 and ans[i+1]==0){
            cout<<"1"<<endl;
            return 0;
        }   
        if(ans[i]==1){
            if(ans[i+1]==1){
                cout<<rec[i+1]<<endl;
                return 0;
            }
            else{
                cout<<rec[i]+1<<endl;
                return 0;
            }
        }
    }

    return 0;
}