#include<bits/stdc++.h>
#define int long long
using namespace std;

int T;
int px1,py1,px2,py2,px3,py3;
int qx1,qy1,qx2,qy2,qx3,qy3;
const int Q=12;
set<array<int,6>> vis;

__int128 cross128(int ax,int ay,int bx,int by){
    return(__int128)ax*by-(__int128)ay*bx;
}

void init(){
    queue<array<int,6>> q;
    array<int,6> start={1,0,0,1,0,0};
    vis.insert(start);
    q.push(start);
    while(!q.empty()){
        auto cur=q.front();
        q.pop();
        int A=cur[0],B=cur[1],C=cur[2],D=cur[3],E=cur[4],F=cur[5];
        int r[6];

        r[0]=(-C)%Q; if(r[0]<0) r[0]+=Q;
        r[1]=(-D)%Q; if(r[1]<0) r[1]+=Q;
        r[2]=(-A)%Q; if(r[2]<0) r[2]+=Q;
        r[3]=(-B)%Q; if(r[3]<0) r[3]+=Q;
        r[4]=(E+A+C)%Q; if(r[4]<0) r[4]+=Q;
        r[5]=(F+B+D)%Q; if(r[5]<0) r[5]+=Q;
        array<int,6> s1={r[0],r[1],r[2],r[3],r[4],r[5]};
        if(vis.find(s1)==vis.end()){
            vis.insert(s1);
            q.push(s1);
        }

        r[0]=(-A+C)%Q; if(r[0]<0) r[0]+=Q;
        r[1]=(-B+D)%Q; if(r[1]<0) r[1]+=Q;
        r[2]=C;
        r[3]=D;
        r[4]=E;
        r[5]=F;
        array<int,6> s2={r[0],r[1],r[2],r[3],r[4],r[5]};
        if(vis.find(s2)==vis.end()){
            vis.insert(s2);
            q.push(s2);
        }

        r[0]=A;
        r[1]=B;
        r[2]=(A-C)%Q; if(r[2]<0) r[2]+=Q;
        r[3]=(B-D)%Q; if(r[3]<0) r[3]+=Q;
        r[4]=E;
        r[5]=F;
        array<int,6> s3={r[0],r[1],r[2],r[3],r[4],r[5]};
        if(vis.find(s3)==vis.end()){
            vis.insert(s3);
            q.push(s3);
        }
    }
}

void solve(){
    cin>>px1>>py1>>px2>>py2>>px3>>py3;
    cin>>qx1>>qy1>>qx2>>qy2>>qx3>>qy3;

    int ex1=px2-px1;
    int ey1=py2-py1;
    int ex2=px3-px1;
    int ey2=py3-py1;

    __int128 det=cross128(ex1,ey1,ex2,ey2);

    int dx2=qx2-qx1;
    int dy2=qy2-qy1;
    int dx3=qx3-qx1;
    int dy3=qy3-qy1;
    int dx0=qx1-px1;
    int dy0=qy1-py1;

    __int128 numA=cross128(dx2,dy2,ex2,ey2);
    __int128 numB=cross128(ex1,ey1,dx2,dy2);
    __int128 numC=cross128(dx3,dy3,ex2,ey2);
    __int128 numD=cross128(ex1,ey1,dx3,dy3);
    __int128 numE=cross128(dx0,dy0,ex2,ey2);
    __int128 numF=cross128(ex1,ey1,dx0,dy0);

    if(numA%det!=0||numB%det!=0||numC%det!=0||
       numD%det!=0||numE%det!=0||numF%det!=0){
        cout<<"No\n";
        return;
    }

    int a=numA/det;
    int b=numB/det;
    int c=numC/det;
    int d=numD/det;
    int e=numE/det;
    int f=numF/det;

    int mat[6][4]={
        {1,0,0,1},
        {0,-1,-1,0},
        {-1,1,0,1},
        {1,0,1,-1},
        {0,-1,1,-1},
        {-1,1,-1,0}
    };

    int id=-1;
    for(int i=0;i<6;i++){
        if(mat[i][0]==a&&mat[i][1]==c&&mat[i][2]==b&&mat[i][3]==d){
            id=i;
            break;
        }
    }

    if(id==-1){
        cout<<"No\n";
        return;
    }

    e=((e%Q)+Q)%Q;
    f=((f%Q)+Q)%Q;
    a=((mat[id][0]%Q)+Q)%Q;
    b=((mat[id][1]%Q)+Q)%Q;
    c=((mat[id][2]%Q)+Q)%Q;
    d=((mat[id][3]%Q)+Q)%Q;

    array<int,6> target={a,b,c,d,e,f};
    if(vis.find(target)!=vis.end()){
        cout<<"Yes\n";
    }else{
        cout<<"No\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    init();
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}