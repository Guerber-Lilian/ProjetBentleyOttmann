#include "rational.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

long long get_numerator(struct Rational r) {
	// TODO
}

long long get_denominator(struct Rational r) {
	// TODO
}

void set_numerator(struct Rational * r, long long new_numerator) {
	assert(r);
	// TODO
}

void set_denominator(struct Rational * r, long long new_denominator) {
	assert(r);
	// TODO

}

/**
 * Restitue le Plus Grand Diviseur Commun de \p a et \p b .
 *
 * @param[in] a
 * @param[in] b
 * @return PGCD(a,b)
 */
static long long gcd(long long a, long long b) {
	// TODO
}

void simplify(struct Rational * r) {
	assert(r);
	// TODO
}

int gt(struct Rational a, struct Rational b) {
	return a.numerator * b.denominator > a.denominator * b.numerator;
}

int lt(struct Rational a, struct Rational b) {
	return a.numerator * b.denominator < a.denominator * b.numerator;
}

int gte(struct Rational a, struct Rational b) {
	return gt(a, b) || eq(a, b);
}

int lte(struct Rational a, struct Rational b) {
	return lt(a, b) || eq(a, b);
}

int eq(struct Rational a, struct Rational b) {
	return a.numerator * b.denominator == a.denominator * b.numerator;
}

int neq(struct Rational a, struct Rational b) {
	return !eq(a, b);
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	// Pour deux fraction A/B et C/D, le resultat de l'addition sera A*D+C*B/2*B*D
	set_numerator(&a, a.numerator * b.denominator + b.numerator * a.denominator);
	set_numerator(&a, a.denominator * b.denominator);
	simplify(&a);
	return a;
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	// Pour deux fraction A/B et C/D, le resultat de la soustraction sera A*D-C*B/2*B*D
	set_numerator(&a, a.numerator * b.numerator);
	set_numerator(&a, a.denominator * b.denominator);
	simplify(&a);
	return a;
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
  	set_numerator(&a, a.numerator * b.numerator);
    set_numerator(&a, a.denominator * b.denominator);
    simplify(&a);
    return a;
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	set_numerator(&a, a.numerator * b.denominator);
	set_numerator(&a, a.denominator * b.numerator);
	simplify(&a);
	return a;
}

struct Rational rmax(struct Rational a, struct Rational b) {
	if (gt(a, b) == 1)
		return a;
	else
		return b;
}

struct Rational rmin(struct Rational a, struct Rational b) {
	if (lt(a, b) == 1)
		return a;
	else
		return b;
}

void print_rational(struct Rational r) {
	printf("%lld/%lld", r.numerator, r.denominator);
}