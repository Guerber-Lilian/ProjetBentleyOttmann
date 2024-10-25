#include "rational.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

long long get_numerator(struct Rational r) {
	return r.numerator;
}

long long get_denominator(struct Rational r) {
	return r.denominator;
}

void set_numerator(struct Rational * r, long long new_numerator) {
	assert(r);
	*r = new_numerator;
}

void set_denominator(struct Rational * r, long long new_denominator) {
	assert(r);
	ShowMessage("denum = 0", new_denominator == 0);
	*r = new_denominator;
}

/**
 * Restitue le Plus Grand Diviseur Commun de \p a et \p b .
 *
 * @param[in] a
 * @param[in] b
 * @return PGCD(a,b)
 */
static long long gcd(long long a, long long b) {
	long long rest = a / b;
		while (rest != 0) {
			rem = a;
			a = b;
			b = rest;
			rest = a / b;
		}
		return b;
}


void simplify(struct Rational * r) {
	assert(r);
	int num = get_numerator(&r);
	int denum = get_denominator(&r);
	num = num / gcd;
	denum = denum / gcd;
	set_numerator(r, num);
	set_denominator(r, denum);
}

int gt(struct Rational a, struct Rational b) {
	// TODO
}

int lt(struct Rational a, struct Rational b) {
	// TODO
}

int gte(struct Rational a, struct Rational b) {
	// TODO
}

int lte(struct Rational a, struct Rational b) {
	// TODO
}

int eq(struct Rational a, struct Rational b) {
	// TODO
}

int neq(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmax(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmin(struct Rational a, struct Rational b) {
	// TODO
}

void print_rational(struct Rational r) {
	// TODO
}