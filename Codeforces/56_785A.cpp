#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;
unordered_map<string, short> faces;


inline void init()
{
    faces["Tetrahedron"] = 4;
    faces["Cube"] = 6;
    faces["Octahedron"] = 8;
    faces["Dodecahedron"] = 12;
    faces["Icosahedron"] = 20;
}


int main()
{
    init();
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, sum_faces = 0;
    cin >> n;
    
    while (n--)
    {
        string figure;
        cin >> figure;
        sum_faces += faces[figure];
    }

    cout << sum_faces; 
}