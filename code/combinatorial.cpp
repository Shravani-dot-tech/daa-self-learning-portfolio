#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int n,r; vector<int>a,cur;
void permutations(vector<int>& p, vector<bool>& used) {
    if((int)p.size()==n){for(int x:p)cout<<x<<" ";cout<<"\n";return;}
    for(int i=0;i<n;i++) if(!used[i]) {
        used[i]=true; p.push_back(a[i]); permutations(p,used);
        p.pop_back(); used[i]=false;
    }
}
void combinations(int start) {
    if((int)cur.size()==r){for(int x:cur)cout<<x<<" ";cout<<"\n";return;}
    for(int i=start;i<n;i++){cur.push_back(a[i]);combinations(i+1);cur.pop_back();}
}
void subsets(int i) {
    if(i==n){cout<<"{ ";for(int x:cur)cout<<x<<" ";cout<<"}\n";return;}
    cur.push_back(a[i]);subsets(i+1);cur.pop_back();subsets(i+1);
}
int main(){
    cout<<"Enter number of elements: ";cin>>n;
    if(n<0){cout<<"Invalid input!\n";return 0;}
    a.resize(n);cout<<"Enter distinct integers: ";for(int &x:a)cin>>x;
    vector<int> t=a;sort(t.begin(),t.end());
    if(adjacent_find(t.begin(),t.end())!=t.end()){cout<<"Please enter distinct integers!\n";return 0;}
    cout<<"Enter combination size r: ";cin>>r;
    if(r<0||r>n){cout<<"Invalid value of r!\n";return 0;}
    vector<int> p;vector<bool> used(n,false);
    cout<<"\nAll Permutations:\n";permutations(p,used);
    cur.clear();cout<<"\nAll Combinations:\n";combinations(0);
    cur.clear();cout<<"\nAll Subsets:\n";subsets(0);
}
