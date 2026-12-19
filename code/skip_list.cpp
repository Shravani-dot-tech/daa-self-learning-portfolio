#include <iostream>
#include <set>
#include <cstdlib>
#include <ctime>
using namespace std;
const int MAX_LEVEL=4;
struct Node{int key;Node* next[MAX_LEVEL+1];};
class SkipList{
    Node* head; int level;
    Node* makeNode(int x){Node*p=new Node;p->key=x;for(int i=0;i<=MAX_LEVEL;i++)p->next[i]=nullptr;return p;}
    int randomLevel(){int l=0;while((rand()%2)&&l<MAX_LEVEL)l++;return l;}
public:
    SkipList(){level=0;head=makeNode(-1);}
    bool insert(int x){
        Node* update[MAX_LEVEL+1];Node* p=head;
        for(int i=level;i>=0;i--){while(p->next[i]&&p->next[i]->key<x)p=p->next[i];update[i]=p;}
        p=p->next[0];if(p&&p->key==x)return false;
        int nl=randomLevel();if(nl>level){for(int i=level+1;i<=nl;i++)update[i]=head;level=nl;}
        Node*q=makeNode(x);for(int i=0;i<=nl;i++){q->next[i]=update[i]->next[i];update[i]->next[i]=q;}return true;
    }
    bool search(int x)const{Node*p=head;for(int i=level;i>=0;i--)while(p->next[i]&&p->next[i]->key<x)p=p->next[i];p=p->next[0];return p&&p->key==x;}
    bool erase(int x){
        Node* update[MAX_LEVEL+1];Node*p=head;
        for(int i=level;i>=0;i--){while(p->next[i]&&p->next[i]->key<x)p=p->next[i];update[i]=p;}
        p=p->next[0];if(!p||p->key!=x)return false;
        for(int i=0;i<=level;i++){if(update[i]->next[i]!=p)break;update[i]->next[i]=p->next[i];}
        delete p;while(level>0&&!head->next[level])level--;return true;
    }
    void display()const{Node*p=head->next[0];if(!p){cout<<"Empty\n";return;}while(p){cout<<p->key<<" ";p=p->next[0];}cout<<"\n";}
    ~SkipList(){Node*p=head;while(p){Node*q=p->next[0];delete p;p=q;}}
};
int main(){
    srand((unsigned)time(nullptr));SkipList sl;set<int> tree;int ch,x;
    do{
        cout<<"\n1.Insert 2.Search 3.Delete 4.Display 5.Compare 6.Exit\nChoice: ";cin>>ch;
        switch(ch){
            case 1:cout<<"Value: ";cin>>x;if(sl.insert(x))cout<<"Inserted in Skip List.\n";else cout<<"Duplicate rejected.\n";
                   tree.insert(x);break;
            case 2:cout<<"Value: ";cin>>x;cout<<(sl.search(x)?"Found in Skip List.\n":"Not found in Skip List.\n");
                   cout<<(tree.count(x)?"Found in balanced tree.\n":"Not found in balanced tree.\n");break;
            case 3:cout<<"Value: ";cin>>x;if(sl.erase(x))cout<<"Deleted from Skip List.\n";else cout<<"Not found.\n";
                   tree.erase(x);break;
            case 4:cout<<"Skip List: ";sl.display();cout<<"Balanced tree: ";for(int v:tree)cout<<v<<" ";cout<<"\n";break;
            case 5:cout<<"Skip List: expected O(log n), worst O(n).\nstd::set: O(log n) search/insert/delete.\n";break;
            case 6:cout<<"Exiting.\n";break;
            default:cout<<"Invalid choice.\n";
        }
    }while(ch!=6);
}
