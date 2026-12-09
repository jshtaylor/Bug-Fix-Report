/* numberTheory.h */
// Author: Mateo

#ifndef NUMBER_THEORY
#define NUMBER_THEORY

#include <cmath>
#include <climits>

template<class X>
bool isPrime(const X& x);

template<class X>
X extendedEuclid(const X& a, const X& b, X* x, X* y);

template<class X>
X modPower(const X& base, const X& exponent, const X& modulo);


// normally we don't like to #include a cpp file, but
// this is necessary to compile in the prod. env.
#include "numberTheory.tpp"

#endif
