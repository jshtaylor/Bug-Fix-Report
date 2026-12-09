/* keygen.cpp */
// Author: Mateo

#include "ReallyLongInt.h"
#include "numberTheory.h"
#include "primegen.h"

#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>

using namespace std;

int main(int argc, char** argv)
{
   if(argc != 3){
      cout << "You're using this program incorrectly.  Please consult the documentation." << endl;
      return 1;
   }

   cout << "Working..." << endl;

   ofstream publicOut(argv[1]); // output file for public key
   ofstream privateOut(argv[2]); // output file for private key

   // 1. Check that both output files opened before running
   if(!publicOut || !privateOut){
      cerr << "Error: Could not open output key files." << endl;
      return 1;
   }

   ReallyLongInt p = make_large_prime();
   ReallyLongInt q = make_large_prime();
   cout << "Using p: " << p << endl;
   cout << "Using q: " << q << endl;
   

   if(p < 100000 && !isPrime(p))
   {
      cout << p << " is not prime!" << endl;
      exit(1);
   }

   if(q < 100000 && !isPrime(q))
   {
      cout << q << " is not prime!" << endl;
      exit(1);
   }
   

   

   // compute the keys based on large prime numbers p and q
   ReallyLongInt product = p*q;
   ReallyLongInt phi = (p - 1)*(q - 1);

   ReallyLongInt e(0);
   ReallyLongInt x;
   ReallyLongInt y;
   for(ReallyLongInt i = 2; i < phi && e == 0; i++)
   {
      if(extendedEuclid(i, phi, &x, &y) == 1)
      {
	 e = i;
      }
   }

   ReallyLongInt d;
   if(x < 0)
   {
      d = phi + x;
   }
   else
   {
      d = x;
   }

   if(d < e)
   {
      ReallyLongInt tmp = e;
      e = d;
      d = tmp;
   }

   // write the keys to the output files
   // the key has two parts: the exponent (e) and the product (d)
   publicOut << e << " " << product << endl;
   privateOut << d << " " << product << endl;

   // 2. Safely resolve and print the absolute paths
   char *absPathPUB = realpath(argv[1], NULL);
   if(absPathPUB) {
      cout << "Wrote public key to '" << absPathPUB << "'" << endl;
      free(absPathPUB);
   }

   char *absPathPRI = realpath(argv[2], NULL);
   if(absPathPRI) {
      cout << "Wrote private keys to '" << absPathPRI << "'" << endl;
      free(absPathPRI);
   }
}
