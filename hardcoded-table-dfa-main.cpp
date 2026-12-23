
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    const int NUM_STATES = 25;

    int transition[NUM_STATES][2] = {
        { -1,  1 },
        {  2, -1 },
        { -1,  3 },
        {  4,  5 },
        {  6,  7 },
        {  8, -1 },
        {  9, 10 },
        { 11, -1 },
        {  9, 10 },
        {  9, 10 },
        { 12, -1 },
        { 13, 14 },
        { 15, 16 },
        {  9, 10 },
        { 17, -1 },
        {  9, 10 },
        {  9, 10 },
        { 18, 19 },
        {  9, 10 },
        { 20, -1 },
        { 21, 22 },
        {  9, 10 },
        { 23, -1 },
        { 24, 24 },
        {  9, 10 }
    };

    bool isAccepting[NUM_STATES] = {
        false, false, false, false, true,
        false, true,  false, true,  true,
        false, true,  true,  true,  false,
        true,  true,  true,  true,  false,
        true,  true,  false, true,  true
    };

    ifstream MyReadFile("filename.txt");
    string word = "";
    char ch;

    while (MyReadFile.get(ch))
    {
        if (ch == 'a' || ch == 'b')
        {
            word = word + ch;
        }
        else if (word != "")
        {
            int state = 0;
            bool valid = true;

            for (int i = 0; i < (int)word.length(); i++)
            {
                int col = (word[i] == 'a') ? 0 : 1;
                state = transition[state][col];

                if (state == -1)
                {
                    valid = false;
                    break;
                }
            }

            if (valid && isAccepting[state])
                cout << word << " : Accepted" << endl;
            else
                cout << word << " : Rejected" << endl;

            word = "";
        }
    }

    if (word != "")
    {
        int state = 0;
        bool valid = true;

        for (int i = 0; i < (int)word.length(); i++)
        {
            int col = (word[i] == 'a') ? 0 : 1;
            state = transition[state][col];

            if (state == -1)
            {
                valid = false;
                break;
            }
        }

        if (valid && isAccepting[state])
            cout << word << " : Accepted" << endl;
        else
            cout << word << " : Rejected" << endl;
    }

    MyReadFile.close();
    return 0;
}
