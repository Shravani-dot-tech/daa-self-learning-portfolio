#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;
const int MAXN=10;
int n, cost[MAXN][MAXN], bestCost=INT_MAX;
vector<int> path, bestPath;
bool used[MAXN];

// A simple admissible lower bound: for every unvisited city, include
// its cheapest outgoing edge to a different city; also include the
// cheapest edge from the current city to an unvisited city.
// This bound is intentionally basic and can be loose.
int lowerBound(int current, int currentCost){
    int bound=currentCost;
    int minFromCurrent=INT_MAX;
    for(int v=0;v<n;v++) if(!used[v] && v!=current)
        minFromCurrent=min(minFromCurrent,cost[current][v]);
    if(minFromCurrent==INT_MAX) return bound+cost[current][0];
    bound+=minFromCurrent;
    for(int u=0;u<n;u++) if(!used[u]){
        int mn=INT_MAX;
        for(int v=0;v<n;v++) if(v!=u) mn=min(mn,cost[u][v]);
        if(mn!=INT_MAX) bound+=mn;
    }
    return bound;
}
void searchTour(int current,int count,int currentCost){
    if(count==n){
        if(cost[current][0]>=INT_MAX-currentCost) return;
        int total=currentCost+cost[current][0];
        if(total<bestCost){bestCost=total;bestPath=path;bestPath.push_back(0);}
        return;
    }
    if(lowerBound(current,currentCost)>=bestCost) return;
    vector<int> choices;
    for(int v=1;v<n;v++) if(!used[v]) choices.push_back(v);
    sort(choices.begin(),choices.end(),[&](int a,int b){return cost[current][a]<cost[current][b];});
    for(int v:choices){
        if(cost[current][v]>=INT_MAX-currentCost) continue;
        int nextCost=currentCost+cost[current][v];
        if(nextCost>=bestCost) continue;
        used[v]=true;path.push_back(v);
        searchTour(v,count+1,nextCost);
        path.pop_back();used[v]=false;
    }
}
int main(){
    cout<<"Enter number of cities (maximum 10): ";cin>>n;
    if(n<2||n>MAXN){cout<<"Invalid number of cities!\n";return 0;}
    cout<<"Enter cost matrix:\n";
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){
        cin>>cost[i][j];
        if(cost[i][j]<0){cout<<"Costs must be non-negative.\n";return 0;}
    }
    fill(used,used+MAXN,false);used[0]=true;path.push_back(0);
    searchTour(0,1,0);
    if(bestCost==INT_MAX){cout<<"No tour found.\n";return 0;}
    cout<<"Minimum tour cost: "<<bestCost<<"\nBest tour: ";
    for(int x:bestPath)cout<<x<<" ";
    cout<<"\n";
}
