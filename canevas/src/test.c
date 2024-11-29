#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"
#include "algo.h"
#include "../include/list.h"

/////////////////////////////////////////////////////////////////////////////
///////////////////////////// TEST RATIONEL /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

static void tests_Relationnel_GetSet() {
	struct Rational a, b, c;
	set_numerator(&a, 1); set_denominator(&a, 2);
	set_numerator(&b, 4); set_denominator(&b, 3);
	set_numerator(&c, -6); set_denominator(&c, 1);

	if (get_numerator(a) != 1 || get_denominator(a) != 2)
		ShowMessage("Exception found in set/get with a<b", 1);
	if (get_numerator(b) != 4 || get_denominator(b) != 3)
		ShowMessage("Exception found in set/get with a>b ", 1);
	if (get_numerator(c) != -6 || get_denominator(c) != 1)
		ShowMessage("Exception found in set/get with negative number", 1);
}

static void tests_Relationnel_Conditionnel() {
	struct Rational a = {1,2}, b = {4,3};

	// 1/2 < 4/3 , 1/2 != 4/3
	if (gt(a, b) || !lt(a, b) || eq(a, b))
		ShowMessage("Exception found in Conditional basic", 1);
	// 1/2 <= 4/3
	if (gte(a, b) || !lte(a, b) || !neq(a,b))
		ShowMessage("Exception found in Conditional composite", 1);

	// 1/2 == 1/2
	if (!gte(a, a) || !lte(a, a) || neq(a, a) || gt(a, a) || lt(a, a))
		ShowMessage("Exception found in Conditional equal", 1);

	struct Rational c = {-1, 2};

	if (gt(c, a) || !lt(c, a) || eq(c, a))
		ShowMessage("Exception found in negative Conditional", 1);

}

static void tests_Relationnel_Simplifier() {
	struct Rational c = {96, 52}, cSimplify = {24, 13};
	simplify(&c);
	if (neq(c, cSimplify))
		ShowMessage("Exception found in Simplifier with positive numbers", 1);

	struct Rational d = {-57, -39}, dSimplify = {19, 13};
	simplify(&d);
	if (neq(d, dSimplify))
		ShowMessage("Exception found in Simplifier with negative numbers", 1);

	struct Rational e = {100, -200}, eSimplify = {-1, 2};
	simplify(&e);
	if (neq(e, eSimplify))
		ShowMessage("Exception found in Simplifier with denominator negative numbers", 1);

	struct Rational f = {0, 6}, fSimplify = {0, 1};
	simplify(&f);
	if (neq(f, fSimplify))
		ShowMessage("Exception found in Simplifier with numerator 0", 1);

	struct Rational g = {7, 11}, gSimplify = {7, 11};
	simplify(&g);
	if (neq(g, gSimplify))
		ShowMessage("Exception found in Simplifier with simplified numbers", 1);
}

static void tests_Relationnel_Operation() {
	struct Rational a = {1,2}, b = {4,3};
	struct Rational aAddB = {11, 6}, aSubB = {-5, 6}, aMulB = {2, 3}, aDivB = {3, 8};

	// 1/2 + 4/3 = 11/6
	if (neq(radd(a,b), aAddB))
		ShowMessage("Exception found in Addition", 1);

	// 1/2 - 4/3 = -5/6
	if (neq(rsub(a,b), aSubB))
		ShowMessage("Exception found in Subtraction", 1);

	// 1/2 * 4/3 = 2/3
	if (neq(rmul(a,b), aMulB))
		ShowMessage("Exception found in Multiplication", 1);

	// 1/2 DIV 4/3 = 3/8
	if (neq(rdiv(a, b), aDivB))
		ShowMessage("Exception found in Division", 1);

	struct Rational c = {0, 1}, d = {1, 2}, cSubD = {-1, 2};

	// 0/1 + 1/2 = 1/2
	if (neq(radd(c,d), d))
		ShowMessage("Exception found in Addition with 0", 1);

	// 0/1 - 1/2 = -1/2
	if (neq(rsub(c,d), cSubD))
		ShowMessage("Exception found in Substraction with 0", 1);

	// 0/1 * 1/2 = 0/1
	if (neq(rmul(c,d), c))
		ShowMessage("Exception found in Multiplication with 0", 1);

	// 0/1 DIV 1/2 = 0/1
	if (neq(rdiv(c,d), c))
		ShowMessage("Exception found in Division with 0", 1);
}

static void tests_Relationnel_MaxMin() {
	struct Rational a = {1,2}, b = {3,4};
	if (neq(rmax(a,b), b))
		ShowMessage("Exception found in Max", 1);
	if (neq(rmin(a,b), a))
		ShowMessage("Exception found in Min", 1);

	struct Rational c = {-1,2};
	if (neq(rmax(a,c), a))
		ShowMessage("Exception found in Max, does not work with negative", 1);
	if (neq(rmin(a,c), c))
		ShowMessage("Exception found in Max, does not work with negative", 1);
}

static void tests_Reationnel_Print() {
	struct Rational a; set_numerator(&a, 1); set_denominator(&a, 2);
	struct Rational b; set_numerator(&b, 0); set_denominator(&b, 123);
	struct Rational c; set_numerator(&c, 542); set_denominator(&c, 122);
	struct Rational d; set_numerator(&d, -5); set_denominator(&d, 6);
	struct Rational e; set_numerator(&e, 12); set_denominator(&e, 1);

	printf("Tests print Relationnel :\n");
	printf("a 1/2    : "); print_rational(a); printf("    | ");
	printf("b 0      : "); print_rational(b); printf("\n");
	printf("c 271/61 : "); print_rational(c); printf(" | ");
	printf("d -5/6   : "); print_rational(d); printf("\n");
	printf("e 12     : "); print_rational(e); printf("\n");

	printf("\n");
}

static int tests_Relationnel() {
	tests_Relationnel_GetSet();
	tests_Relationnel_Conditionnel();
	tests_Relationnel_Simplifier();
	tests_Relationnel_Operation();
	tests_Relationnel_MaxMin();
	tests_Reationnel_Print();

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
///////////////////////////////// TEST LIST /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

static int compare_lists(struct list_t * l1, void * l2[], unsigned int size) {
	if (get_list_size(l1) != size)
		return 0;

	if (get_list_size(l1) != 0 && get_list_head(l1) == NULL)
		return 0;

	if (get_list_head(l1) == NULL)
		return 1;

	struct list_node_t * curr = get_list_head(l1);
	unsigned int i = 0;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_successor(curr);
		i++;
	}

	curr = get_list_tail(l1);
	i = size-1;
	while (curr != NULL && l2) {
		if (get_list_node_data(curr) != l2[i])
			return 0;
		curr = get_predecessor(curr);
		i--;
	}
	return 1;
}

void test_list_insert_last() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	int * tab[3];
	tab[0] = i1; tab[1] = i2; tab[2] = i3;

	list_insert_last(L, i1);
	if (compare_lists(L, (void*) tab, 1) == 0) printf("problème");
	list_insert_last(L, i2);
	if (compare_lists(L, (void*) tab, 2) == 0) printf("problème");
	list_insert_last(L, i3);
	if (compare_lists(L, (void*) tab, 3) == 0) printf("problème");
}
static struct list_node_t * new_list_node(void * data) {
	struct list_node_t *node=(struct list_node_t *) malloc(sizeof(struct list_node_t));
	if(node==NULL){
		ShowMessage("Exception found in test_new_list_node",1);
		return NULL;
	}
	node->data=data;
	node->predecessor=NULL;
	node->successor=NULL;
	return node;
}

/////////////////////////
static void test_new_list_node(void *data) {
	struct list_node_t *new = new_list_node(data);
	if(new==NULL){
		ShowMessage("Exception found in test_new_list_node",1);
		return;
	}
	if(new->data!=data)
		ShowMessage("Exception found in test_new_list_node",1);
	if(new->predecessor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	if(new->successor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	free(new);
	}

void test_set_successor(struct list_node_t * node, struct list_node_t * new_successor){
	if(node==NULL) {
		ShowMessage("Exception found in test_set_successor",1);
		return;
	}
	set_successor(node,new_successor);
	if(node->successor!=new_successor)
		ShowMessage("Exception found in test_set_successor",1);
}

void test_set_list_node_data(struct list_node_t * node, void * new_data) {
	if(node==NULL) {
		ShowMessage("Exception found in test_set_list_node_data",1);
		return;
	}
	set_list_node_data(node,new_data);
	if(node->data!=new_data)
		ShowMessage("Exception found in test_set_list_node_data",1);
}

void test_set_predecessor (struct list_node_t * node, struct list_node_t * new_predecessor) {
	if(node==NULL) {
		ShowMessage("Exception found in test_set_predecessor",1);
		return;
	}
	set_successor(node,new_predecessor);
	if(node->successor!=new_predecessor)
		ShowMessage("Exception found in test_set_predecessor",1);
}
void test_get_predecessor(const struct list_node_t * node) {
	if(get_predecessor(node)!=node->predecessor)
		ShowMessage("Exception found in test_get_predecessor",1);
}
void test_get_successor(const struct list_node_t * node) {
	if(get_successor(node)!=node->successor)
		ShowMessage("Exception found in test_get_successor",1);
}
void test_new_list() {
	struct list_t *new = new_list();
	if(new==NULL) {
		ShowMessage("Exception found in test_new_list",1);
		return;
	}
	if(new->head!=NULL)
		ShowMessage("Exception found in test_new_list",1);
	if(new->tail!=NULL)
		ShowMessage("Exception found in test_new_list",1);
	if(new->size!=0)
		ShowMessage("Exception found in test_new_list",1);
	free(new);
}
void test_get_list_size() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	struct list_t * L = new_list();
	if(get_list_size(L)!=0)
		ShowMessage("Exception found in test_get_list_size",1);
	list_insert_last(L,i1);
	if(get_list_size(L)!=1)
		ShowMessage("Exception found in test_get_list_size",1);
	list_insert_last(L,i2);
	if(get_list_size(L)!=2)
		ShowMessage("Exception found in test_get_list_size",1);
	list_insert_last(L,i3);
	if(get_list_size(L)!=3)
		ShowMessage("Exception found in test_get_list_size",1);
}
void test_get_list_head() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	struct list_t *L=new_list();
	if(get_list_head(L)!=NULL)
		ShowMessage("Exception found in test_get_list_head",1);
	list_insert_first(L,i1);
	if(get_list_node_data(get_list_head(L))!=i1)
		ShowMessage("Exception found in test_get_list_head",1);
	list_insert_first(L,i2);
	if(get_list_node_data(get_list_head(L))!=i2)
		ShowMessage("Exception found in test_get_list_head",1);
	list_insert_first(L,i3);
	if(get_list_node_data(get_list_head(L))!=i3)
		ShowMessage("Exception found in test_get_list_head",1);
}
void test_get_list_tail() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	struct list_t *L=new_list();
	if(get_list_tail(L)!=NULL)
		ShowMessage("Exception found in test_get_list_tail",1);
	list_insert_last(L,i1);
	if(get_list_node_data(get_list_tail(L))!=i1)
		ShowMessage("Exception found in test_get_list_tail",1);
	list_insert_last(L,i2);
	if(get_list_node_data(get_list_tail(L))!=i2)
		ShowMessage("Exception found in test_get_list_tail",1);
	list_insert_last(L,i3);
	if(get_list_node_data(get_list_tail(L))!=i3)
		ShowMessage("Exception found in test_get_list_tail",1);
}
void test_increase_list_size() {
	struct list_t *L=new_list();
	increase_list_size(L);
	if(L->size!=1)
		ShowMessage("Exception found in test_increase_list_size",1);
	increase_list_size(L);
	if(L->size!=2)
		ShowMessage("Exception found in test_increase_list_size",1);
}
void test_decrease_list_size() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_t *L=new_list();
	list_insert_last(L,i1);
	list_insert_last(L,i2);
	decrease_list_size(L);
	if(L->size!=1)
		ShowMessage("Exception found in test_decrease_list_size",1);
	decrease_list_size(L);
	if(L->size!=0)
		ShowMessage("Exception found in test_decrease_list_size",1);
}
void test_set_list_size() {
	struct list_t *L=new_list();
	set_list_size(L,5);
	if(L->size!=5)
		ShowMessage("Exception found in test_set_list_size",1);
	set_list_size(L,0);
	if(L->size!=0)
		ShowMessage("Exception found in test_set_list_size",1);
}
void test_set_list_head() {
	struct list_t *L=new_list();
	struct list_t *L1=new_list();
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *n1=new_list_node(i1);
	struct list_node_t *n2=new_list_node(i1);
	set_list_head(L,n1);
	if(L->head!=n1)
		ShowMessage("Exception found in test_set_list_head",1);
	list_insert_last(L1,i1);
	set_list_head(L,n2);
	if(L->head!=n2)
		ShowMessage("Exception found in test_set_list_head",1);
}
void test_set_list_tail() {
	struct list_t *L=new_list();
	struct list_t *L1=new_list();
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *n1=new_list_node(i1);
	struct list_node_t *n2=new_list_node(i1);
	set_list_tail(L,n1);
	if(L->tail!=n1)
		ShowMessage("Exception found in test_set_list_tail",1);
	list_insert_last(L1,i1);
	set_list_tail(L,n2);
	if(L->tail!=n2)
		ShowMessage("Exception found in test_set_list_head",1);
}
void test_list_insert_first(struct list_t * L, void * data) {
	unsigned size=L->size;
	struct list_node_t *stockhead = L->head;
	list_insert_first(L,data);
	if(size+1!=L->size)
		ShowMessage("Exception found in test_insert_first1",1);
	if(L->size==1) {
		if(L->head!=L->tail)
			ShowMessage("Exception found in test_insert_first2",1);
	}
	if(L->head->data!=data)
		ShowMessage("Exception found in test_insert_first3",1);
	if(L->head->successor!=stockhead)
		ShowMessage("Exception found in test_insert_first4",1);
	if(L->head->predecessor!=NULL)
		ShowMessage("Exception found in test_insert_first5",1);
}

void test_list_insert_lastt(struct list_t * L, void * data) {
	unsigned size=L->size;
	struct list_node_t *stocktail = L->tail;
	list_insert_last(L,data);
	if(size+1!=L->size)
		ShowMessage("Exception found in test_insert_last",1);
	if(L->size==1) {
		if(L->head!=L->tail)
			ShowMessage("Exception found in test_insert_last2",1);
	}
	if(L->tail->data!=data)
		ShowMessage("Exception found in test_insert_last3",1);
	if(L->tail->predecessor!=stocktail)
		ShowMessage("Exception found in test_insert_last4",1);
	if(L->tail->successor!=NULL)
		ShowMessage("Exception found in test_insert_last5",1);
}
void test_list_insert_after(struct list_t * L, void * data, struct list_node_t * node){
	unsigned size=L->size;
	struct list_node_t *stock = node->successor;
	list_insert_after(L,data,node);
	if(size+1!=L->size)
		ShowMessage("Exception found in test_insert_after1",1);
	if(L->size==1) {
		if(L->head!=L->tail)
			ShowMessage("Exception found in test_insert_after2",1);
	}
	if(stock==NULL) {
		if(L->tail->data==data)
			ShowMessage("Exception found in test_insert_after5",1);
	}
	if(L->size>1&&stock!=NULL){
	if(node->successor->data!=data)
		ShowMessage("Exception found in test_insert_after3",1);
	if(stock->predecessor->data!=data)
		ShowMessage("Exception found in test_insert_after4",1);
	}
}
void test_setter() {
	void *data1=(void*) 5;
	void *data2=(void*) 3;
	void *data3=(void*) new_list_node(data1);
	struct list_node_t *node1=new_list_node(data1);
	struct list_node_t *node2=new_list_node(data2);
	test_set_successor(node1,node2);
	test_set_successor(node1,NULL);
	test_set_predecessor(node1,node2);
	test_set_predecessor(node1,NULL);
	test_set_list_node_data(node1,data1);
	test_set_list_node_data( node2,data3);
	//test dans la fonction set_data bien fonctionnelle
	//test_set_list_node_data(node2,NULL);
}
void test_getter() {
	void *data1=(void*) 5;
	void *data3=(void*) new_list_node(data1);
	struct list_node_t *node1=new_list_node(data1);
	struct list_node_t *node2=new_list_node(data3);
	set_predecessor(node1,node2);
	get_predecessor(node1);
	get_predecessor(node2);
	get_successor(node1);
	get_successor(node2);
}
void test_new_node() {
	void *data1=(void*) 5;
	void *data3=(void*) new_list_node(data1);
	test_new_list_node(data1);
	test_new_list_node(data3);
	test_new_list_node(NULL);
	free(data3);
}
void test_insert() {
	void *data1=(void*) 5;
	void *data2=(void*) 3;
	void *data3=(void*) new_list_node(data1);
	//void *data4=(void*) 6;
	//void *data5=(void*) 7;
	struct list_t *listfirst = new_list();
	test_list_insert_first(listfirst,data2);
	test_list_insert_first(listfirst,data1);
	test_list_insert_first(listfirst,data3);
	free(listfirst);
	struct list_t *listlast = new_list();
	test_list_insert_lastt(listlast,data2);
	test_list_insert_lastt(listlast,data1);
	test_list_insert_lastt(listlast,data3);
	test_list_insert_last();
	//test_list_insert_after(listlast,data4,listlast->head);
	free(listlast);
	struct list_t *listafter = new_list();
	//erreur mais je sais pas si on peut le faire dans une liste vide
	//test_list_insert_after(listafter,data1,NULL);
	free(listafter);
}

///////////////////////////////////////////////////////////////////////
//////////////////////////// GEOMETRY /////////////////////////////////
///////////////////////////////////////////////////////////////////////

// Tests Point
static int compare_Point(struct Point *p1, struct Point *p2) {
	if (eq(get_x(p1), get_x(p2)) && eq(get_y(p1), get_y(p2)))
		return 1;
	return 0;
}

static void tests_geometry_Point_creation_get_set() {
	struct Rational x = {1, 2};
	struct Rational y = {3, 4};

	struct Point *Point1 = new_point(x, y);

	if (Point1 == NULL)
		ShowMessage("Creation returns null, Error in tests_geometry_creation", 1);

	if (neq(get_x(Point1),x) || neq(get_y(Point1), y))
		ShowMessage("Creation initialise wrong values, Error in tests_geometry_creation", 1);

	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);

	set_x(Point1, x); set_y(Point1, y);

	if (neq(get_x(Point1), x) || neq(get_y(Point1), y))
		ShowMessage("Setters does not change values correctly, Error in tests_geometry_get_set", 1);


	free(Point1);
}

void tests_geometry_Point_precedes() {
	struct Rational x; set_numerator(&x, 1); set_denominator(&x,2);
	struct Rational y; set_numerator(&y, 3); set_denominator(&y, 4);
	// Point 1 = 1/2,3/4
	struct Point *Point1 = new_point(x, y);

	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);
	// Point 2 = 5/6, 7/8;
	struct Point *Point2 = new_point(x, y);

	set_numerator(&x, 4); set_denominator(&x, 8);
	set_numerator(&y, 6); set_denominator(&y, 8);
	// Point 3 = 4/8,6/8 = 1/2,3/4 = Point 1
	struct Point *Point3 = new_point(x, y);

	if (point_precedes(Point1, Point2) != 1)
		ShowMessage("Point Precede donne un resultat erroné, Error in tests_geometry_precedes", 1);

	if (point_precedes(Point1, Point1) != 0)
		ShowMessage("Point Precede donne un resultat erroné quand egaux, Error in tests_geometry_precedes", 1);

	if (point_precedes(Point1, Point3) != 0)
		ShowMessage("Point Precede donne un resultat erroné quand non-simplifié, Error in tests_geometry_precedes", 1);
}

// Tests Segments
int compare_Segments(struct Segment *s1, struct Segment *s2) {
	if (compare_Point(get_endpoint1(s1), get_endpoint1(s2)) && compare_Point(get_endpoint2(s1), get_endpoint2(s2)))
		return 1;
	return 0;
}

void tests_geometry_Segment_creation_get_set() {
	struct Rational x; set_numerator(&x, 1); set_denominator(&x,2);
	struct Rational y; set_numerator(&y, 3); set_denominator(&y, 4);
	struct Point *Point1 = new_point(x, y);
	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);
	struct Point *Point2 = new_point(x, y);

	struct Segment *segment1 = new_segment(Point1, Point2);
	struct Segment *segment2 = new_segment(Point2, Point1);

	// TESTS SETTERS DE BASE
	if (!compare_Point(get_endpoint1(segment1), Point1) || !compare_Point(get_endpoint2(segment1), Point2))
		ShowMessage("creation Segment invalide, Error in tests_geometry_Segment_creation", 1);

	if (compare_Segments(segment1, segment2))
		ShowMessage("creation Segment invalide, Error in tests_geometry_Segment_creation", 1);

	// TESTS SETTERS CHANGEMENT DE VALEURS
	set_endpoint1(segment1, Point2); set_endpoint2(segment1, Point1);

	if (!compare_Segments(segment1, segment2))
		ShowMessage("Setter Segment invalide, Error in test_geometry_Segment_Setter", 1);

	free_segment(segment1);
	free_segment(segment2);
}

void tests_geometry_printf() {
	struct Rational x; set_numerator(&x, 1); set_denominator(&x,2);
	struct Rational y; set_numerator(&y, 3); set_denominator(&y, 4);
	struct Point *Point1 = new_point(x, y);
	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);
	struct Point *Point2 = new_point(x, y);

	struct Segment *segment1 = new_segment(Point1, Point2);
	struct Segment *segment2 = new_segment(Point2, Point1);

	printf("Tests print Point :\n");
	printf("Point1 (1/2,3/4) : "); print_point(Point1); printf("\n");
	printf("Point2 (5/6,7/8) : "); print_point(Point2); printf("\n");

	printf("\n");

	printf("Tests print Segment :\n");
	printf("Segment 1 :"); print_segment(segment1); printf("\n");
	printf("Segment 2 :"); print_segment(segment2); printf("\n");

	printf("\n");

}

void tests_geometry_intersection() {
	struct Rational x; set_numerator(&x, 0); set_denominator(&x,1);
	struct Rational y; set_numerator(&y, 0); set_denominator(&y, 1);
	// Point 1 = 0,0
	struct Point *Point1 = new_point(x, y);

	set_numerator(&x, 4); set_denominator(&x, 1);
	set_numerator(&y, 4); set_denominator(&y, 1);
	// Point 2 = 4,4
	struct Point *Point2 = new_point(x, y);

	set_numerator(&x, 0); set_denominator(&x,1);
	set_numerator(&y, 4); set_denominator(&y, 1);
	// Point 1 = 0,4
	struct Point *Point3 = new_point(x, y);

	// Point 2 = 4,0
	struct Point *Point4 = new_point(y, x);

	struct Segment *segment1 = new_segment(Point1, Point2);
	struct Segment *segment2 = new_segment(Point3, Point4);

	// Point d'intersection voulue : 2,2
	struct Point *intersection = get_intersection_point(segment1, segment2);

	set_numerator(&x, 2); set_denominator(&x, 1);
	struct Point *intersectionVoulue = new_point(x, x);

	if (!compare_Point(intersectionVoulue, intersection))
		ShowMessage("point intersection invalide. Error dans tests_geometry_intersection", 1);

	set_numerator(&x, -2); set_denominator(&x, 1); set_numerator(&y, -6); set_denominator(&y, 2);
	set_x(Point1, x); set_y(Point1, y);

	set_numerator(&x, 2); set_denominator(&x, 1); set_numerator(&y, 1); set_denominator(&y, 1);
	set_x(Point2, x); set_y(Point2, y);

	set_numerator(&x, -2); set_denominator(&x, 1); set_numerator(&y, -60); set_denominator(&y, 6);
	set_x(Point3, x); set_y(Point3, y);

	set_numerator(&x, 0); set_denominator(&x, 1); set_numerator(&y, 12); set_denominator(&y, 6);
	set_x(Point4, x); set_y(Point4, y);

	set_endpoint1(segment1, Point1); set_endpoint2(segment1, Point2);
	set_endpoint1(segment2, Point3); set_endpoint2(segment2, Point4);

	intersection = get_intersection_point(segment1, segment2);

	set_numerator(&x, -6); set_denominator(&x, 10);
	set_numerator(&y, -16); set_denominator(&y, 10);
	set_x(intersectionVoulue, x); set_y(intersectionVoulue, y);

	if (!compare_Point(intersection, intersectionVoulue))
		ShowMessage("Intersection invalide pour point non simplifié", 1);
}

void tests_geometry() {
	tests_geometry_Point_creation_get_set();
	tests_geometry_Segment_creation_get_set();
	tests_geometry_Point_precedes();
	tests_geometry_printf();
	tests_geometry_intersection();
}



///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main() {
	//tests_Relationnel
	tests_Relationnel();
	//test_list;
	test_setter();
	test_getter();
	test_new_list();
	test_insert();
	test_new_node();
	test_get_list_size();
	test_get_list_head();
	test_get_list_tail();
	test_decrease_list_size();
	test_increase_list_size();
	test_set_list_size();
	test_set_list_head();
	test_set_list_tail();

	tests_geometry();
	return 0;
}