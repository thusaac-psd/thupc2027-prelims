#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define pb push_back
#define ll long long
#define int ll
struct Node {
    int x,y;
};
int det(Node a,Node b) {
    return a.x*b.y-a.y*b.x;
}
void solve() {
    Node st[3];
    Node target[3];
    for (int i=0;i<3;i++) {
        cin>>st[i].x>>st[i].y;
    }
    for (int i=0;i<3;i++) {
        cin>>target[i].x>>target[i].y;
    }
    Node base[6][3]={
        {{st[0].x,st[0].y},{st[1].x,st[1].y},{st[2].x,st[2].y}},
        {{st[1].x+st[2].x-st[0].x,st[1].y+st[2].y-st[0].y},{st[1].x,st[1].y},{st[2].x,st[2].y}},
        {{st[0].x,st[0].y},{st[0].x+st[2].x-st[1].x,st[0].y+st[2].y-st[1].y},{st[2].x,st[2].y}},
        {{st[0].x,st[0].y},{st[1].x,st[1].y},{st[0].x+st[1].x-st[2].x,st[0].y+st[1].y-st[2].y}},
        {{st[1].x+st[2].x-st[0].x,st[1].y+st[2].y-st[0].y},{2*st[2].x-st[0].x,2*st[2].y-st[0].y},{st[2].x,st[2].y}},
        {{st[1].x+st[2].x-st[0].x,st[1].y+st[2].y-st[0].y},{st[1].x,st[1].y},{2*st[1].x-st[0].x,2*st[1].y-st[0].y}}
    };
    Node res[6][3];
    for (int i=0;i<6;i++) {
        for (int j=0;j<3;j++) {
            res[i][j].x=base[i][j].x-target[j].x;
            res[i][j].y=base[i][j].y-target[j].y;
        }
    }
    for (int i=0;i<6;i++) {
        bool flag=1;
        for (int j=1;j<3;j++) {
            if (res[i][j].x!=res[i][j-1].x||res[i][j].y!=res[i][j-1].y)flag=0;
        }
        if (flag) {
            Node t={res[i][0].x,res[i][0].y};
            Node u={2*st[0].x-st[1].x-st[2].x,2*st[0].y-st[1].y-st[2].y};
            Node v={2*st[1].x-st[0].x-st[2].x,2*st[1].y-st[0].y-st[2].y};
            int d=det(u,v);
            if (d!=0) {
                int d1=det(t,v);
                int d2=det(u,t);
                if (d1%d==0&&d2%d==0) {
                    cout<<"Yes"<<endl;
                    return;
                }
            }
            else {
                if (u.x==0&&u.y==0&&v.x==0&&v.y==0) {
                    if (t.x==0&&t.y==0) {
                        cout<<"Yes"<<endl;
                        return;
                    }
                }
                if (det(u,t)==0) {
                    int gu=__gcd(u.x,u.y);
                    int gv=__gcd(v.x,v.y);
                    Node base;
                    int p,q;
                    if (gu!=0) {
                        base={u.x/gu,u.y/gu};
                        p=gu;
                    }
                    else {
                        base={v.x/gv,v.y/gv};
                        p=0;
                    }
                    q=(base.x!=0?v.x/base.x:v.y/base.y);
                    int g=__gcd(p,q);
                    int k=(base.x!=0?t.x/base.x:t.y/base.y);
                    if (k%g==0) {
                        cout<<"Yes"<<endl;
                        return;
                    }
                }
            }
        }
    }
    cout<<"No"<<endl;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;
    cin>>t;
    while (t--)solve();
}