#include <iostream>
#include <string>
#include <deque>
#include <unordered_set>
#include <unordered_map>
using namespace std;


string Tranform(const string s0,int pos){
    string s=s0;
    for(int i=pos-1;i>=0;i--){
        if(s[i]==s[pos]){
            s[i] = (s[i] == '0' ? '1' : '0');
            break;
        }
    }
    for(int i=pos+1;i<s.length();i++){
        if(s[i]==s[pos]){
            s[i] = (s[i] == '0' ? '1' : '0');
            break;
        }
    }
    s[pos] = (s[pos] == '0' ? '1' : '0');
    return s;
}
int main() {
    string resultfinal="";
    int T;
    cin>>T;
    for(int i = 0;i<T;i++){
        deque<string> openlist;
        unordered_set <string> closelist;
        unordered_map <string,string> front;
        unordered_map <string,int> k;
        unordered_map <string,int> p;
        string s0,goal;
        int n;
        cin>>n>>goal;
        s0="";
        for(int j= 0;j<n;j++){
            s0+="0";
        }
        openlist.push_back(s0);
        closelist.insert(s0);
        k.insert({s0,0});
        do{
            if(openlist.empty()){
                resultfinal+=to_string(-1)+"\n";
                break;
            }
            string sc=openlist.front();
            if(sc==goal){
                resultfinal+=to_string(k[sc])+'\n';
                string sct=sc;
                string result="";
                while(sct!=s0){
                    result=to_string(p[sct])+" "+result;
                    sct=front[sct];
                }
                resultfinal+=result+"\n";
                break;
            }
            openlist.pop_front();
            for(int m = 0;m<sc.length();m++){
                string sn=Tranform(sc,m);
                if(closelist.find(sn)==closelist.end()){
                    openlist.push_back(sn);
                    k.insert({sn,k[sc]+1});
                    front.insert({sn,sc});
                    p.insert({sn,m+1});
                    closelist.insert(sn);
                }
            }
        }
        while(1);
    }
    cout<<resultfinal;
    return 0;
}
