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

void set_numerator(struct Rational *r, long long new_numerator) {
    assert(r);
    r->numerator = new_numerator;
}

void set_denominator(struct Rational *r, long long new_denominator) {
    assert(r);
    if (new_denominator == 0)
        ShowMessage("denominator cannot be 0", 1);
    r->denominator = new_denominator;
}

/**
 * Restitue le Plus Grand Diviseur Commun de \p a et \p b .
 *
 * @param[in] a
 * @param[in] b
 * @return PGCD(a,b)
 */
static long long gcd(long long a, long long b) {
    while (b != 0) {
        long long rem = b;
        b = a % b;
        a = rem;
    }
    return a;
}


void simplify(struct Rational *r) {
    assert(r);

    if (r->denominator < 0) {
        set_numerator(r, -r->numerator);
        set_denominator(r, -r->denominator);
    }

    long long gcdr = gcd(llabs(r->numerator), llabs(r->denominator));
    set_numerator(r, r->numerator / gcdr);
    set_denominator(r, r->denominator / gcdr);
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
    set_numerator(&a, (a.numerator * b.denominator) + (b.numerator * a.denominator));
    set_denominator(&a, a.denominator * b.denominator);
    simplify(&a);
    return a;
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
    // Pour deux fraction A/B et C/D, le resultat de la soustraction sera A*D-C*B/2*B*D
    set_numerator(&a, (a.numerator * b.denominator) - (b.numerator * a.denominator));
    set_denominator(&a, a.denominator * b.denominator);
    simplify(&a);
    return a;
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
    // (a1/a2)*(b1/b2) = (a1*b1)/(a2*b2)
    set_numerator(&a, a.numerator * b.numerator);
    set_denominator(&a, a.denominator * b.denominator);
    simplify(&a);
    return a;
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
    // (a1/a2)/(b1/b2) = (a1*b2)/(a2*b1)
    set_numerator(&a, a.numerator * b.denominator);
    set_denominator(&a, a.denominator * b.numerator);
    simplify(&a);
    return a;
}

struct Rational rmax(struct Rational a, struct Rational b) {
    if (gt(a, b) == 1)
        return a;
    return b;
}

struct Rational rmin(struct Rational a, struct Rational b) {
    if (lt(a, b) == 1)
        return a;
    return b;
}

void print_rational(struct Rational r) {
    simplify(&r);
    printf("%lld", r.numerator);
    if (r.denominator != 1 && r.numerator != 0)
        printf("/%lld", r.denominator);
}
