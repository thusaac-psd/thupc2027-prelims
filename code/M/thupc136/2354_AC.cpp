#include <bits/stdc++.h>
#define int long long
#define Luogu return
#define _DEQUE_ 0
#define inf 1e18
#define mod 0x3B800001
#define pii pair<int,int>
#define lf(a,b) (a+b-1)/b*b/b
#define ld(a,b) a/b
#define F(i,l,r) for(int i=l;i<=r;i++)
#define E(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define ob pop_back
#define pf push_front
#define of pop_front
#define se second
#define fi first
using namespace std;
mt19937 rnd(time(0));

const int G=3;

int read(){
    int s=0,f=1;
    char c;
    c=getchar();
    while(!isdigit(c)){
        if(c=='-'){
            f=-1;
        }
        c=getchar();
    }
    while(isdigit(c)){
        s*=10;
        s+=(c-'0');
        c=getchar();
    }
    return s*f;
}

int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}

string trim(string s){
    int pos=s.find_first_not_of('0');
    if (pos==string::npos)return "0";
    return s.substr(pos);
}

bool isGreaterOrEqual(string a, string b) {
    if (a.size()!=b.size())return a.size()>b.size();
    return a >= b;
}

string add(string a, string b){
    int i=a.size()-1,j=b.size()-1;
    int carry=0;
    string res="";
    while(i>=0||j>=0||carry){
        int sum=carry;
        if(i>=0)sum+=a[i--]-'0';
        if(j>=0)sum+=b[j--]-'0';
        res+=(sum%10)+'0';
        carry=sum/10;
    }
    reverse(res.begin(),res.end());
    return res;
}

string sub(string a, string b){
    int i=a.size()-1,j=b.size()-1;
    int borrow=0;
    string res="";
    while(i>=0){
        int diff=(a[i]-'0')-borrow;
        if(j>=0)diff-= (b[j]-'0');
        if(diff<0) {
            diff+=10;
            borrow= 1;
        }else{
            borrow=0;
        }
        res+=(diff+'0');
        i--;
        j--;
    }
    reverse(res.begin(),res.end());
    return trim(res);
}

string mul(string a, string b) {
    if(a=="0"||b=="0")return "0";
    int n=a.size(),m=b.size();
    string res(n+m,'0');
    E(i,n-1,0){
        E(j,m-1,0){
            int mull=(a[i]-'0')*(b[j]-'0');
            int pos1=i+j;
            int pos2=i+j+1;
            int sum=mull+(res[pos2]-'0');
            res[pos2]=(sum%10)+'0';
            res[pos1]+=sum/10;
        }
    }
    return trim(res);
}

string div(string a, string b) {
    if(!isGreaterOrEqual(a,b))return "0";
    string res="";
    string remainder="";
    F(i,0,(int)a.size()-1){
        remainder+=a[i];
        remainder=trim(remainder);
        int q=0;
        E(digit,9,0) {
            string product=mul(b,string(1,char('0'+digit)));
            if (isGreaterOrEqual(remainder, product)) {
                q=digit;
                break;
            }
        }
        string to_sub=mul(b,string(1,char('0'+q)));
        remainder=sub(remainder,to_sub);
        res+=char('0'+q);
    }

    return trim(res);
}

void fre(string a,string b){
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout<<"Mirror";





    Luogu _DEQUE_;
}
