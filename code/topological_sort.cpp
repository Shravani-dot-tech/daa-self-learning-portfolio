#include <iostream>
#include <vector>
#include <stack>
using namespace std;
const int MAXV=10;
vector<int> adj[MAXV];
int state[MAXV]; // 0 = unvisited, 1 = visiting, 2 = finished
stack<int> order;
bool hasCycle=false;
void dfs(int u){
    state[u]=1;
    for(int v:adj[u]){
        if(state[v]==0) dfs(v);
        else if(state[v]==1) hasCycle=true;
    }
    state[u]=2; order.push(u);
}
int main(){
    int V,E;cout<<"Enter number of vertices: ";cin>>V;
    if(V<=0||V>MAXV){cout<<"Invalid number of vertices!\n";return 0;}
    cout<<"Enter number of edges: ";cin>>E;
    if(E<0||E>V*V){cout<<"Invalid number of edges!\n";return 0;}
    cout<<"Enter directed edges (u v):\n";
    for(int i=0,u,v;i<E;i++){
        cin>>u>>v;
        if(u<0||u>=V||v<0||v>=V){cout<<"Invalid edge!\n";return 0;}
        adj[u].push_back(v);
    }
    for(int i=0;i<V;i++) if(state[i]==0) dfs(i);
    if(hasCycle){cout<<"Cycle detected. Topological ordering is not possible.\n";return 0;}
    cout<<"Topological Order: ";
    while(!order.empty()){cout<<order.top()<<" ";order.pop();}
    cout<<"\n";
}
