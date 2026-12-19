#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using Matrix = vector<vector<long long>>;

Matrix add(Matrix A, Matrix B) {
    int n = A.size(); Matrix C(n, vector<long long>(n));
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) C[i][j]=A[i][j]+B[i][j];
    return C;
}
Matrix sub(Matrix A, Matrix B) {
    int n = A.size(); Matrix C(n, vector<long long>(n));
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) C[i][j]=A[i][j]-B[i][j];
    return C;
}
Matrix conventional(const Matrix& A, const Matrix& B) {
    int n=A.size(); Matrix C(n, vector<long long>(n,0));
    for(int i=0;i<n;i++) for(int k=0;k<n;k++) for(int j=0;j<n;j++) C[i][j]+=A[i][k]*B[k][j];
    return C;
}
Matrix strassen(const Matrix& A, const Matrix& B) {
    int n=A.size();
    if(n==1) return {{A[0][0]*B[0][0]}};
    int k=n/2;
    Matrix a11(k,vector<long long>(k)),a12=a11,a21=a11,a22=a11;
    Matrix b11=a11,b12=a11,b21=a11,b22=a11;
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) {
        a11[i][j]=A[i][j]; a12[i][j]=A[i][j+k];
        a21[i][j]=A[i+k][j]; a22[i][j]=A[i+k][j+k];
        b11[i][j]=B[i][j]; b12[i][j]=B[i][j+k];
        b21[i][j]=B[i+k][j]; b22[i][j]=B[i+k][j+k];
    }
    Matrix m1=strassen(add(a11,a22),add(b11,b22));
    Matrix m2=strassen(add(a21,a22),b11);
    Matrix m3=strassen(a11,sub(b12,b22));
    Matrix m4=strassen(a22,sub(b21,b11));
    Matrix m5=strassen(add(a11,a12),b22);
    Matrix m6=strassen(sub(a21,a11),add(b11,b12));
    Matrix m7=strassen(sub(a12,a22),add(b21,b22));
    Matrix c11=add(sub(add(m1,m4),m5),m7);
    Matrix c12=add(m3,m5), c21=add(m2,m4);
    Matrix c22=add(sub(add(m1,m3),m2),m6);
    Matrix C(n,vector<long long>(n));
    for(int i=0;i<k;i++) for(int j=0;j<k;j++) {
        C[i][j]=c11[i][j]; C[i][j+k]=c12[i][j];
        C[i+k][j]=c21[i][j]; C[i+k][j+k]=c22[i][j];
    }
    return C;
}
void print(const Matrix& M) { for(auto &row:M){for(auto x:row) cout<<x<<" "; cout<<"\n";} }
int main() {
    int n; cout<<"Enter matrix size (power of 2): "; cin>>n;
    if(n<=0 || (n&(n-1))!=0){cout<<"Invalid matrix size!\n"; return 0;}
    Matrix A(n,vector<long long>(n)),B=A;
    cout<<"Enter Matrix A:\n"; for(auto &r:A) for(auto &x:r) cin>>x;
    cout<<"Enter Matrix B:\n"; for(auto &r:B) for(auto &x:r) cin>>x;
    auto start=chrono::high_resolution_clock::now(); Matrix C1=conventional(A,B);
    auto mid=chrono::high_resolution_clock::now(); Matrix C2=strassen(A,B);
    auto finish=chrono::high_resolution_clock::now();
    cout<<"\nConventional Result:\n"; print(C1);
    cout<<"\nStrassen Result:\n"; print(C2);
    cout<<(C1==C2 ? "\nResults match.\n" : "\nResults do not match.\n");
    cout<<"Conventional time: "<<chrono::duration<double,micro>(mid-start).count()<<" microseconds\n";
    cout<<"Strassen time: "<<chrono::duration<double,micro>(finish-mid).count()<<" microseconds\n";
}
