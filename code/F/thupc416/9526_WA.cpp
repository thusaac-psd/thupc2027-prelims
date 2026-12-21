#include<bits/stdc++.h>
using namespace std;
#define int long long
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
int T,n,a[200005],g,sum,xx,yy,ans[200005][4],tmp;
int gcd(int x,int y){
    if(!y)return x;
    return gcd(y,x%y); 
}
vector<int>mp[65][65];
int Min(int x,int y,int z){
    if(x<y){
        if(x<z)return x;
        return z;
    }else{
        if(y<z)return y;
        return z;
    }
}
bool dfs(int x){
    if(x==yy){
        for(int i=0;i<xx;i++){
            if(mp[x][i].size()%3!=0)return false;
            for(int j=0;j<mp[x][i].size();j+=3){
                ans[++tmp][0]=3;
                ans[tmp][1]=mp[x][i][j];
                ans[tmp][2]=mp[x][i][j+1];
                ans[tmp][3]=mp[x][i][j+2];
                mp[x][i+1].push_back(Min(mp[x][i][j],mp[x][i][j+1],mp[x][i][j+2]));
            }
        }
        if(mp[yy][xx].size()==1)return true;
        return false;
    }
    for(int i=xx;i>=0;i--){
        if(mp[x][i].size()%2==1){
            int num=3,j;
            for(j=i-1;j>=0;j--){
                if(mp[x][j].size()>=num){
                    for(int k=mp[x][j].size()-1;num>0;num-=3){
                        ans[++tmp][0]=3;
                        ans[tmp][1]=mp[x][j][k];
                        ans[tmp][2]=mp[x][j][k-1];
                        ans[tmp][3]=mp[x][j][k-2];
                        mp[x][j].pop_back();mp[x][j].pop_back();mp[x][j].pop_back();
                        mp[x][j+1].push_back(Min(ans[tmp][1],ans[tmp][2],ans[tmp][3]));
                        k-=3;
                    }
                    break;
                }else{
                    num-=mp[x][j].size(); 
                }
                num*=3;
            }
            if(num)return false;
            j++;
            for(;j<i;j++){
                for(int k=0;k<mp[x][j].size();k+=3){
                    ans[++tmp][0]=3;
                    ans[tmp][1]=mp[x][j][k];
                    ans[tmp][2]=mp[x][j][k+1];
                    ans[tmp][3]=mp[x][j][k+2];
                    mp[x][j+1].push_back(Min(ans[tmp][1],ans[tmp][2],ans[tmp][3]));
                }
                mp[x][j].clear();
            }
        }
        for(int j=0;j<mp[x][i].size();j+=2){
            ans[++tmp][0]=2;
            ans[tmp][1]=mp[x][i][j];
            ans[tmp][2]=mp[x][i][j+1];
            mp[x+1][i].push_back(min(ans[tmp][1],ans[tmp][2]));
        }
        mp[x][i].clear();
    }
    return dfs(x+1);
}
signed main(){
    T=read();
    while(T--){
        n=read();
        tmp=sum=xx=yy=0;
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        g=a[1];
        for(int i=1;i<=n;i++){
            g=gcd(g,a[i]);
        }
        for(int i=1;i<=n;i++){
            a[i]/=g;
            sum+=a[i];
        }
        while(!(sum%2)){
            yy++;
            sum/=2;
        }
        while(!(sum%3)){
            xx++;
            sum/=3;
        }
        if(sum!=1){
            puts("No");
            continue;
        }
        for(int i=0;i<=xx;i++){
            for(int j=0;j<=yy;j++){
                mp[i][j].clear();
            }
        }
        int flag=0;
        for(int i=1;i<=n;i++){
            int c=0,d=0; 
            while(!(a[i]%2)){
                c++;
                a[i]/=2;
            }
            while(!(a[i]%3)){
                d++;
                a[i]/=3;
            }
            if(a[i]!=1){
                flag=1;
                break;
            }
            mp[c][d].push_back(i);
        }
        if(flag){
            puts("No");
            continue;
        }
        if(dfs(0)){
            puts("Yes");
            write(tmp);
            putchar('\n');
            for(int i=1;i<=tmp;i++){
                for(int j=0;j<=ans[i][0];j++){
                    write(ans[i][j]);
                    putchar(' ');
                } 
                putchar('\n');
            } 
        }else{
            puts("No");
        }
    }
    return 0;
}