#include <iostream>
#include <string>
using namespace std;
const int CHARSET=256;
void buildBadChar(const string& p,int last[]){
    for(int i=0;i<CHARSET;i++)last[i]=-1;
    for(int i=0;i<(int)p.size();i++)last[(unsigned char)p[i]]=i;
}
void boyerMoore(const string& text,const string& pattern){
    int n=text.size(),m=pattern.size();if(m==0||m>n)return;
    int last[CHARSET];buildBadChar(pattern,last);int shift=0;bool found=false;
    while(shift<=n-m){
        int j=m-1;
        while(j>=0&&pattern[j]==text[shift+j])j--;
        if(j<0){
            if(found)cout<<" ";
            cout<<shift;found=true;
            shift += (shift+m<n) ? m-last[(unsigned char)text[shift+m]] : 1;
        }else{
            int move=j-last[(unsigned char)text[shift+j]];
            shift += (move>0)?move:1;
        }
    }
    if(!found) cout<<"No match found";
    cout<<"\n";
}
int main(){
    string text,pattern;
    cout<<"Enter text: ";cin>>text;
    cout<<"Enter pattern: ";cin>>pattern;
    cout<<"Pattern found at index: ";boyerMoore(text,pattern);
}
