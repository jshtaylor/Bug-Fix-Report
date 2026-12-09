/* encrypt.cpp */
// Author: Mateo

#include "ReallyLongInt.h"
#include "numberTheory.h"

#include <fstream>
#include <iostream>
#include <string>
#include <climits>
#include <chrono>

using namespace std;

int main(int argc, char** argv)
{

   if(argc != 4){
      cout << "You're using this program incorrectly.  Please consult the documentation." << endl;
      return 1;
   }

using clock = chrono::steady_clock;
    constexpr auto frame_duration = chrono::milliseconds(16); // ~60 FPS (use 33 for ~30 FPS)
    auto last_frame = clock::now();

   ifstream keyIn(argv[1]); // file containing keys
   ifstream fin(argv[2]);   // file to encrypt
   ofstream fout(argv[3]);  // output file

   // 1. Check that all files opened properly
   if(!keyIn || !fin || !fout){
      cerr << "Error: Could not open input/output files." << endl;
      return 1;
   }

    for (int i = 0; i < 1000; i += 1) { // there is a thing to fix here I'll double check later
        auto now = clock::now();
        if (now - last_frame >= frame_duration) {
            cout << "\r" << (static_cast<double>(i) / INT_MAX) * 200 << "%" << flush;
            last_frame = now;
        }
    }
    cout<< "\r100%        " << endl;

   string key1str;
   string key2str;
   keyIn >> key1str;
   keyIn >> key2str;
   ReallyLongInt key1(key1str);
   ReallyLongInt key2(key2str);

   char c;
   while(fin.get(c))
   {
      // This algorithm encrypts each individual character / byte
      ReallyLongInt encrypted = modPower(ReallyLongInt(static_cast<unsigned char>(c)), key1, key2);
      fout << encrypted << endl;
   }
}


// Should the encrypt.cpp and decrypt.cpp files be identical?