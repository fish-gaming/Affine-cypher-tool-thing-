//Program Name: Affine Decoder
//Purpose: Write, compile, and run a simple C++ program to do shit with affine cyphers 
//Author: James
//Date Last Modified: [8/28/25]

// I made this for a cryptography class, it took 2 1/2 hours.
// It would have taken an hour less if I was smarter and could read.

#include <iostream>
#include <ctype.h>
#include <iomanip>
#include <fstream>
#include <algorithm>
using namespace std;

void encrypt(string decText, int a, int b);
void decrypt(string encText, int a, int b);
void bruteDecrypt(string encText);

int main() {

    string message = "";
    int a;
    int b;
    int watUWant;
    
    cout << "What is the Message(NO SPACES): ";
    cin >> message; 
    
    transform(message.begin(), message.end(), message.begin(), ::toupper);

    cout << "Enter 1 to encrypt, Enter 2 to decrypt, Enter 3 to brute force decrypt: ";
    cin >> watUWant;
    
    if(watUWant == 1)
    {
        cout << "What is the value for A: ";
        cin >> a;
        cout << "What is the value for B: ";
        cin >> b;
        encrypt(message, a, b);
    }
    else if(watUWant == 2)
    {
        cout << "What is the value for A: ";
        cin >> a;
        cout << "What is the value for B: ";
        cin >> b;
        decrypt(message, a ,b);
    }
    else if(watUWant == 3)
    {
        bruteDecrypt(message);
    }
    else
    {
        cout << "ERROR: Invalid choice" << endl;
        return 50;
    }

    return 0;
}

void encrypt(string decText, int a, int b)
{
    ifstream inFile;
    ofstream outFile;
    char outName[200];

    string encrypted = "";

    cout << "Enter output file name: ";
    cin >> outName;

    outFile.open(outName);

    if (!outFile)
    {
        cout << "ERROR: Failed to open output file "<< outName << "." << endl;
    }

    outFile << "A key: " << a << " B key: " << b << "| Unencrypted message: " << decText << endl;
    outFile << "Encrypting" << endl << endl;

    for (int i = 0; i < decText.length(); i++)
    {
        encrypted += (char) ((((a * decText[i]) + b) % 26) + 65);
    }

    outFile << "A = " << a << "\tB = " << b << "\t| Message = " << encrypted << endl;
    
    inFile.close();
    outFile.close();

    cout << "Done." << endl;
}

void decrypt(string encText, int a, int b)
{
    ifstream inFile;
    ofstream outFile;
    char outName[200];

    string decrypted = "";
    int aInverse = 0;
    int flag = 0;

    cout << "Enter output file name: ";
    cin >> outName;

    outFile.open(outName);

    if (!outFile)
    {
        cout << "ERROR: Failed to open output file "<< outName << "." << endl;
    }

    outFile << "A key: " << a << " B key: " << b << "| Encrypted message: " << encText << endl;
    outFile << "Decrypting" << endl << endl;

    for (int i = 0; i < 26; i++)
    {
        flag = (a * i) % 26;
        if (flag == 1)
        {
            aInverse = i;
        }
    }

    for (int i = 0; i < encText.length(); i++)
    {
        decrypted += (char) (((aInverse * ((encText[i] - b)) % 26)) + 65);
    }

    outFile << "A = " << a << "\tB = " << b << "\t| Message = " << decrypted << endl;
    
    inFile.close();
    outFile.close();

    cout << "Done." << endl;
}

void bruteDecrypt(string encText)
{
    ifstream inFile;
    ofstream outFile;
    char outName[200];
    int attemptNum = 1;

    cout << "Enter output file name: ";
    cin >> outName;

    outFile.open(outName);

    if (!outFile)
    {
        cout << "ERROR: Failed to open output file "<< outName << "." << endl;
    }

    outFile << "Encrypted message: " << encText << endl;
    outFile << "Decrypting via brute force." << endl << endl;

    for(int b = 1; b < 26; b++)
    {

        for(int a = 1; a < 26; a += 2)
        {
            if(a == 13)
            {
                a = 15;
            }

            string decrypted = "";
            int aInverse = 0;
            int flag = 0;

            for (int i = 0; i < 26; i++)
            {
                flag = (a * i) % 26;
                if (flag == 1)
                {
                    aInverse = i;
                }
            }

            for (int i = 0; i < encText.length(); i++)
            {
                decrypted += (char) (((aInverse * ((encText[i] - b)) % 26)) + 65);
            }   

            cout << "Attempt Number: " << attemptNum << endl;
            attemptNum++;
            outFile << "A = " << a << "\tB = " << b << "\t| Message = " << decrypted << endl;
            outFile << endl;
        }
        outFile << endl;
    }

    inFile.close();
    outFile.close();

    cout << "Done." << endl;
}