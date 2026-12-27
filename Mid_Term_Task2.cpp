#include<iostream>
#include<fstream>
using namespace std;

int main()
{
    string Code_line;
    ifstream MyReadFile("Task1.txt");
    while(getline(MyReadFile,Code_line))
    {
        cout << Code_line << endl;
    }

    MyReadFile.close();
}


