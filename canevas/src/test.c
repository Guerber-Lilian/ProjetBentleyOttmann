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
////////////////////////////////// UTILS ////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

static int tests_succés = 0;
static int tests_general = 0;

static void CheckTest(char* Message, int condition) {
	if (condition)
		ShowMessage(Message, 0);
	else
		tests_succés++;
	tests_general++;
}

/////////////////////////////////////////////////////////////////////////////
///////////////////////////// TEST RATIONEL /////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

static void tests_Relationnel_GetSet() {
	struct Rational a, b, c;
	set_numerator(&a, 1); set_denominator(&a, 2);
	set_numerator(&b, 4); set_denominator(&b, 3);
	set_numerator(&c, -6); set_denominator(&c, 1);

	CheckTest("Exception found in set/get with a<b", get_numerator(a) != 1 || get_denominator(a) != 2);
	CheckTest("Exception found in set/get with a>b ", get_numerator(b) != 4 || get_denominator(b) != 3);
	CheckTest("Exception found in set/get with negative number",get_numerator(c) != -6 || get_denominator(c) != 1);
}

static void tests_Relationnel_Conditionnel() {
	const struct Rational a = {1,2}, b = {4,3};

	// 1/2 < 4/3 , 1/2 != 4/3
	CheckTest("Exception found in Conditional basic", gt(a, b) || !lt(a, b) || eq(a, b));
	// 1/2 <= 4/3
	CheckTest("Exception found in Conditional composite", gte(a, b) || !lte(a, b) || !neq(a,b));
	// 1/2 == 1/2
	CheckTest("Exception found in Conditional equal", !gte(a, a) || !lte(a, a) || neq(a, a) || gt(a, a) || lt(a, a));

	struct Rational c = {-2, 3};

	// -1/2 < 1/2, -1/2 != 1/2
	CheckTest("Exception found in negative Conditional", gt(c, a) || !lt(c, a) || eq(c, a));
}

static void tests_Relationnel_Simplifier() {
	struct Rational c = {96, 52};
	const struct Rational cSimplify = {24, 13};
	simplify(&c);
	CheckTest("Exception found in Simplifier with positive numbers", neq(c, cSimplify));

	struct Rational d = {-57, -39};
	const struct Rational dSimplify = {19, 13};
	simplify(&d);
	CheckTest("Exception found in Simplifier with negative numbers", neq(d, dSimplify));

	struct Rational e = {100, -200};
	const struct Rational eSimplify = {-1, 2};
	simplify(&e);
	CheckTest("Exception found in Simplifier with denominator negative numbers", neq(e, eSimplify));

	struct Rational f = {0, 6};
	const struct Rational fSimplify = {0, 1};
	simplify(&f);
	CheckTest("Exception found in Simplifier with numerator 0", neq(f, fSimplify));

	struct Rational g = {7, 11};
	const struct Rational gSimplify = {7, 11};
	simplify(&g);
	CheckTest("Exception found in Simplifier with simplified numbers", neq(g, gSimplify));

}

static void tests_Relationnel_Operation() {
	const struct Rational a = {1,2}, b = {4,3};
	const struct Rational aAddB = {11, 6}, aSubB = {-5, 6}, aMulB = {2, 3}, aDivB = {3, 8};

	// 1/2 + 4/3 = 11/6
	CheckTest("Exception found in Addition", neq(radd(a,b), aAddB));
	// 1/2 - 4/3 = -5/6
	CheckTest("Exception found in Subtraction", neq(rsub(a,b), aSubB));
	// 1/2 * 4/3 = 2/3
	CheckTest("Exception found in Multiplication", neq(rmul(a,b), aMulB));
	// 1/2 DIV 4/3 = 3/8
	CheckTest("Exception found in Division", neq(rdiv(a, b), aDivB));

	const struct Rational c = {0, 1}, d = {1, 2}, cSubD = {-1, 2};

	// 0/1 + 1/2 = 1/2
	CheckTest("Exception found in Addition with 0", neq(radd(c,d), d));
	// 0/1 - 1/2 = -1/2
	CheckTest("Exception found in Substraction with 0", neq(rsub(c,d), cSubD));
	// 0/1 * 1/2 = 0/1
	CheckTest("Exception found in Multiplication with 0", neq(rmul(c,d), c));
	// 0/1 DIV 1/2 = 0/1
	CheckTest("Exception found in Division with 0", neq(rdiv(c,d), c));
}

static void tests_Relationnel_MaxMin() {
	const struct Rational a = {1,2}, b = {3,4};
	CheckTest("Exception found in Max", neq(rmax(a,b), b));
	CheckTest("Exception found in Min", neq(rmin(a,b), a));

	const struct Rational c = {-1,2};
	CheckTest("Exception found in Max, does not work with negative", neq(rmax(a,c), a));
	CheckTest("Exception found in Max, does not work with negative", neq(rmin(a,c), c));
}

static void tests_Reationnel_Print() {
	struct Rational a; set_numerator(&a, 1); set_denominator(&a, 2);
	struct Rational b; set_numerator(&b, 0); set_denominator(&b, 123);
	struct Rational c; set_numerator(&c, 542); set_denominator(&c, 122);
	struct Rational d; set_numerator(&d, -5); set_denominator(&d, 6);
	struct Rational e; set_numerator(&e, 12); set_denominator(&e, 1);

	printf("Tests print Relationnel :\n");
	printf("a 1/2    : "); print_rational(a); printf("\n");
	printf("b 0      : "); print_rational(b); printf("\n");
	printf("c 271/61 : "); print_rational(c); printf("\n");
	printf("d -5/6   : "); print_rational(d); printf("\n");
	printf("e 12     : "); print_rational(e); printf("\n");

	printf("\n");
}

static int tests_Relationnel() {
	printf("==============================\n");
	printf("      Tests Relationelle\n");
	printf("==============================\n");
	tests_Relationnel_GetSet();
	tests_Relationnel_Conditionnel();
	tests_Relationnel_Simplifier();
	tests_Relationnel_Operation();
	tests_Relationnel_MaxMin();
	printf("Tests Relationelles : %d/%d\n\n", tests_succés, tests_general);
	tests_Reationnel_Print();
	printf("==============================\n");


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
static void test_new_list_node() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2=2;
	int * tab[2];
	tab[0] = i1; tab[1] = i2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(tab);
	CheckTest("Exception found in test_new_list_node", node1->data!=i1);
	CheckTest("Exception found in test_new_list_node", node1->predecessor!=NULL);
	CheckTest("Exception found in test_new_list_node", node1->successor!=NULL);
	CheckTest("Exception found in test_new_list_node", node2->data!=tab);
	CheckTest("Exception found in test_new_list_node", node2->predecessor!=NULL);
	CheckTest("Exception found in test_new_list_node", node2->successor!=NULL);

	free(node1);
	free(node2);
}

void test_set_successor(){
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_successor(node1,node2);
	CheckTest("Exception found in test_set_successor", node1->successor!=node2);

	set_successor(node1,NULL);
	CheckTest("Exception found in test_set_successor", node1->successor!=NULL);

}

void test_set_list_node_data() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	int * tab[2];
	tab[0] = i1; tab[1] = i2;
	struct list_node_t *node1=new_list_node(i1);
	set_list_node_data(node1,i2);
	CheckTest("Exception found in test_set_list_node_data", node1->data!=i2);

	set_list_node_data(node1,tab);
	CheckTest("Exception found in test_set_list_node_data", node1->data!=tab);

}

void test_set_predecessor () {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_predecessor(node1,node2);
	CheckTest("Exception found in test_set_predecessor", node1->predecessor!=node2);

	set_predecessor(node1,NULL);
	CheckTest("Exception found in test_set_predecessor",node2->predecessor!=NULL);

}
void test_get_predecessor() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_predecessor(node1,node2);
	CheckTest("Exception found in test_get_predecessor",get_predecessor(node1)!=node2);
	CheckTest("Exception found in test_get_predecessor",get_predecessor(node2)!=NULL);

}
void test_get_successor() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_successor(node1,node2);
	CheckTest("Exception found in test_get_predecessor", get_successor(node1)!=node2);
	CheckTest("Exception found in test_get_predecessor", get_successor(node2)!=NULL);

}
void test_new_list() {
	struct list_t *new = new_list();
	if(new==NULL) {
		ShowMessage("Exception found in test_new_list",1);
		return;
	}
	CheckTest("Exception found in test_new_list", new->head!=NULL);
	CheckTest("Exception found in test_new_list", new->tail!=NULL);
	CheckTest("Exception found in test_new_list", new->size!=0);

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
	CheckTest("Exception found in test_get_list_size", get_list_size(L)!=0);

	list_insert_last(L,i1);
	CheckTest("Exception found in test_get_list_size", get_list_size(L)!=1);

	list_insert_last(L,i2);
	CheckTest("Exception found in test_get_list_size", get_list_size(L)!=2);

	list_insert_last(L,i3);
	CheckTest("Exception found in test_get_list_size", get_list_size(L)!=3);

}
void test_get_list_head() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	struct list_t *L=new_list();
	CheckTest("Exception found in test_get_list_head", get_list_head(L)!=NULL);

	list_insert_first(L,i1);
	CheckTest("Exception found in test_get_list_head", get_list_node_data(get_list_head(L))!=i1);

	list_insert_first(L,i2);
	CheckTest("Exception found in test_get_list_head", get_list_node_data(get_list_head(L))!=i2);

	list_insert_first(L,i3);
	CheckTest("Exception found in test_get_list_head", get_list_node_data(get_list_head(L))!=i3);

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
	CheckTest("Exception found in test_increase_list_size", L->size!=1);

	increase_list_size(L);
	CheckTest("Exception found in test_increase_list_size", L->size!=2);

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
	CheckTest("Exception found in test_decrease_list_size", L->size!=1);

	decrease_list_size(L);
	CheckTest("Exception found in test_decrease_list_size", L->size!=0);

}
void test_set_list_size() {
	struct list_t *L=new_list();
	set_list_size(L,5);
	CheckTest("Exception found in test_set_list_size", L->size!=5);

	set_list_size(L,0);
	CheckTest("Exception found in test_set_list_size", L->size!=0);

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
	CheckTest("Exception found in test_set_list_head", L->head!=n1);

	list_insert_last(L1,i1);
	set_list_head(L,n2);
	CheckTest("Exception found in test_set_list_head", L->head!=n2);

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
	CheckTest("Exception found in test_set_list_tail", L->tail!=n1);

	list_insert_last(L1,i1);
	set_list_tail(L,n2);
	CheckTest("Exception found in test_set_list_head", L->tail!=n2);

}
/*void test_list_insert_first(struct list_t * L, void * data) {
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
}*/
void test_list_insert_first() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	int * tab[3];
	tab[0] = i1; tab[1] = NULL; tab[2] = NULL;
	CheckTest("Exception found in test_insert_first1", compare_lists(L, (void*) tab, 0) == 0);

	list_insert_first(L,i1);
	CheckTest("Exception found in test_remove_first2", compare_lists(L, (void*) tab, 1) == 0);

	list_insert_first(L,i2);
	tab[0] = i2;
	tab[1]=i1;
	CheckTest("Exception found in test_remove_first3", compare_lists(L, (void*) tab, 2) == 0);

	list_insert_first(L,i3);
	tab[0] = i3;
	tab[1] = i2;
	tab[2] = i1;
	CheckTest("Exception found in test_remove_first5", compare_lists(L, (void*) tab, 3) == 0);

}
/*void test_list_insert_lastt(struct list_t * L, void * data) {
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
}*/
void test_list_insert_after(){
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int * i4 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	struct list_t * L = new_list();
	int * tab[4];
	tab[0] = i1; tab[1] = i2; tab[2] = i3; tab[3] = i4;

	list_insert_last(L, i1);
	list_insert_after(L,i2,L->head);
	CheckTest("Exception found in test_insert_after1",compare_lists(L, (void*) tab, 2) == 0);

	list_insert_after(L, i3,L->tail);
	CheckTest("Exception found in test_insert_after2",compare_lists(L, (void*) tab, 3) == 0);

	list_insert_after(L, i4,L->head->successor);
	int *temp=tab[2];
	tab[2]=tab[3];
	tab[3]=temp;
	CheckTest("Exception found in test_insert_after3", compare_lists(L, (void*) tab, 4) == 0);

}

void test_list_remove_last() {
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
	list_insert_last(L, i2);
	list_insert_last(L, i3);
	CheckTest("Exception found in test_remove_last", compare_lists(L, (void*) tab, 3) == 0);

	int *data1=(int*)list_remove_last(L);
	CheckTest("Exception found in test_remove_last", data1!=i3);
	CheckTest("Exception found in test_remove_last", compare_lists(L, (void*) tab, 2) == 0);

	int *data2=(int*)list_remove_last(L);
	CheckTest("Exception found in test_remove_last", data2!=i2);
	CheckTest("Exception found in test_remove_last", compare_lists(L, (void*) tab, 1) == 0);

	int *data3=(int*)list_remove_last(L);
	CheckTest("Exception found in test_remove_last", data3!=i1);
	CheckTest("Exception found in test_remove_last", compare_lists(L, (void*) tab, 0) == 0);
}
void test_list_remove_first() {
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
	list_insert_last(L, i2);
	list_insert_last(L, i3);
	CheckTest("Exception found in test_remove_first1", compare_lists(L, (void*) tab, 3) == 0);

	int *data1=(int*)list_remove_first(L);
	CheckTest("Exception found in test_remove_first2", data1!=i1);

	tab[0] = tab[1];
	tab[1]=tab[2];
	CheckTest("Exception found in test_remove_first3", compare_lists(L, (void*) tab, 2) == 0);

	int *data2=(int*)list_remove_first(L);
	CheckTest("Exception found in test_remove_first4", data2!=i2);

	tab[0] = tab[1];
	CheckTest("Exception found in test_remove_first5", compare_lists(L, (void*) tab, 1) == 0);

	int *data3=(int*)list_remove_first(L);
	CheckTest("Exception found in test_remove_first6", data3!=i3);
	CheckTest("Exception found in test_remove_first7", compare_lists(L, (void*) tab, 0) == 0);

}
void test_remove() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int * i4 = malloc(sizeof(int));
	int * i5=malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	*i5=5;
	struct list_t * L = new_list();
	int * tab[5];
	tab[0] = i1; tab[1] = i2; tab[2] = i3; tab[3]=i4;tab[4]=i5;
	list_insert_last(L, i1);
	list_insert_last(L, i2);
	list_insert_last(L, i3);
	list_insert_last(L,i4);
	list_insert_last(L,i5);

	CheckTest("Exception found in test_remove", compare_lists(L, (void*) tab, 5) == 0);

	int *data1=(int*)list_remove_node(L,L->head->successor->successor);
	CheckTest("Exception found in test_remove_first2", data1!=i3);

	tab[2]=tab[3];
	tab[3]=tab[4];
	CheckTest("Exception found in test_remove_first3", compare_lists(L, (void*) tab, 4) == 0);

	int *data2=(int*)list_remove_node(L,L->tail->predecessor->predecessor);
	CheckTest("Exception found in test_remove_first4", data2!=i2);

	tab[1] = tab[2];
	tab[2] = tab [3];
	CheckTest("Exception found in test_remove_first5", compare_lists(L, (void*) tab, 3) == 0);

	int *data3=(int*)list_remove_node(L,L->tail);
	CheckTest("Exception found in test_remove_first6", data3!=i5);
	CheckTest("Exception found in test_remove_first7", compare_lists(L, (void*) tab, 2) == 0);

	int *data4=(int*)list_remove_node(L,L->head);
	CheckTest("Exception found in test_remove_first8", data4!=i1);

	tab[0]=tab[1];
	CheckTest("Exception found in test_remove_first9", compare_lists(L, (void*) tab, 1) == 0);

	int *data5=(int*)list_remove_node(L,L->head);
	CheckTest("Exception found in test_remove_first10", data5!=i4);
	CheckTest("Exception found in test_remove_first11", compare_lists(L, (void*) tab, 0) == 0);

}
void test_list_find_node() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	int * i4 = malloc(sizeof(int));
	int * i5 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	*i5=5;
	struct list_t * L = new_list();
	list_insert_last(L, i1);
	list_insert_last(L, i2);
	list_insert_last(L, i3);
	list_insert_last(L,i4);
	CheckTest("Exception found in test_find_node", list_find_node(L,i1)!=L->head);
	CheckTest("Exception found in test_find_node", list_find_node(L,i3)!=L->head->successor->successor);
	CheckTest("Exception found in test_find_node", list_find_node(L,i4)!=L->tail);
	CheckTest("Exception found in test_find_node", list_find_node(L,i2)!=L->tail->predecessor->predecessor);
	CheckTest("Exception found in test_find_node", list_find_node(L,i5)!=NULL);
}
void test_swap_node_data() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	struct list_node_t *node1 = new_list_node(i1);
	struct list_node_t *node2 = new_list_node(i2);
	struct list_node_t *node3 = new_list_node(i1);
	struct list_node_t *node4 = new_list_node(node3);
	list_swap_nodes_data(node1,node2);
	CheckTest("Exception found in test_swap_node_data", node1->data!=i2||node2->data!=i1);
	list_swap_nodes_data(node1,node4);
	CheckTest("Exception found in test_swap_node_data", node1->data!=node3||node4->data!=i2);
}

void test_view_list() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	printf("Liste Vide : ");
	view_list(L,viewInt);
	printf("\n");

	printf("Liste 1 element [1] : ");
	list_insert_last(L, i1);
	view_list(L,viewInt);
	printf("\n");

	printf("Liste 2 elements [1,2] : ");
	list_insert_last(L, i2);
	view_list(L,viewInt);
	printf("\n");

	printf("Liste 3 elements [1,2,3] : ");
	list_insert_last(L, i3);
	view_list(L,viewInt);
	printf("\n");

	//fonctionnel avec rationnele mais message d'ereur dans l'invite de commande car le parametre de
	//print_rational ne correspond pas a celui attendu par la fonction view_list
	/*struct Rational * i4 = malloc(sizeof(struct Rational));
	struct Rational * i5 = malloc(sizeof(struct Rational));
	struct Rational * i6 = malloc(sizeof(struct Rational));
	set_numerator(i4,609865);
	set_denominator(i4,9442794892);
	set_numerator(i5,6098650494);
	set_denominator(i5,9442794892);
	set_numerator(i6,609865047);
	set_denominator(i6,9442799294);
	struct list_t *L2=new_list();
	list_insert_last(L2, i4);
	list_insert_last(L2, i5);
	list_insert_last(L2, i6);
	view_list(L2,print_rational);
	*/

}
void test_delete_list() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	list_insert_last(L, i1);
	list_insert_last(L, i2);
	list_insert_last(L, i3);

	delete_list(L,freeInt);
	CheckTest("Exception found in test_delete_list1", L->head!=NULL);
	CheckTest("Exception found in test_delete_list2", L->tail!=NULL);
}
void test_list() {
	tests_general = 0;
	tests_succés = 0;
	printf("==============================\n");
	printf("        Tests Listes\n");
	printf("==============================\n");
	test_new_list();
	test_get_list_size();
	test_get_list_head();
	test_get_list_tail();
	test_decrease_list_size();
	test_increase_list_size();
	test_set_list_size();
	test_set_list_head();
	test_set_list_tail();
	test_list_remove_last();
	test_list_remove_first();
	test_list_insert_after();
	test_remove();
	test_list_find_node();
	test_swap_node_data();
	test_delete_list();
	test_set_successor();
	test_set_predecessor();
	test_set_list_node_data();
	test_get_predecessor();
	test_get_successor();
	test_new_list_node();
	test_list_insert_first();
	printf("Tests Listes : %d/%d\n\n", tests_succés, tests_general);
	test_view_list();
	printf("==============================\n");

}
/*void test_setter() {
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
	printf("raclette");
}*/
/*void test_getter() {
	void *data1=(void*) 5;
	void *data3=(void*) new_list_node(data1);
	struct list_node_t *node1=new_list_node(data1);
	struct list_node_t *node2=new_list_node(data3);
	set_predecessor(node1,node2);
	get_predecessor(node1);
	get_predecessor(node2);
	get_successor(node1);
	get_successor(node2);
	printf("eau");
}*/

/*void test_new_node() {
	void *data1=(void*) 5;
	void *data3=(void*) new_list_node(data1);
	test_new_list_node(data1);
	test_new_list_node(data3);
	test_new_list_node(NULL);
	free(data3);
}*/
/*void test_insert() {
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
	printf("fromage");
}*/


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

	CheckTest("Creation returns null, Error in tests_geometry_creation", Point1 == NULL);
	CheckTest("Creation initialise wrong values, Error in tests_geometry_creation", neq(get_x(Point1),x) || neq(get_y(Point1), y));

	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);

	set_x(Point1, x); set_y(Point1, y);
	CheckTest("Setters does not change values correctly, Error in tests_geometry_get_set", neq(get_x(Point1), x) || neq(get_y(Point1), y));

	free(Point1);
}

void tests_geometry_Point_precedes() {
	struct Rational x; set_numerator(&x, 1); set_denominator(&x,2);
	struct Rational y; set_numerator(&y, 3); set_denominator(&y, 4);
	// Point 1 = 1/2,3/4
	const struct Point *Point1 = new_point(x, y);

	set_numerator(&x, 5); set_denominator(&x, 6);
	set_numerator(&y, 7); set_denominator(&y, 8);
	// Point 2 = 5/6, 7/8;
	const struct Point *Point2 = new_point(x, y);

	set_numerator(&x, 4); set_denominator(&x, 8);
	set_numerator(&y, 6); set_denominator(&y, 8);
	// Point 3 = 4/8,6/8 = 1/2,3/4 = Point 1
	const struct Point *Point3 = new_point(x, y);

	CheckTest("Point Precede donne un resultat erroné, Error in tests_geometry_precedes", point_precedes(Point1, Point2) != 1);
	CheckTest("Point Precede donne un resultat erroné quand egaux, Error in tests_geometry_precedes", point_precedes(Point1, Point1) != 0);
	CheckTest("Point Precede donne un resultat erroné quand non-simplifié, Error in tests_geometry_precedes", point_precedes(Point1, Point3) != 0);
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
	CheckTest("creation Segment invalide, Error in tests_geometry_Segment_creation", !compare_Point(get_endpoint1(segment1), Point1) || !compare_Point(get_endpoint2(segment1), Point2));
	CheckTest("creation Segment invalide, Error in tests_geometry_Segment_creation", compare_Segments(segment1, segment2));

	// TESTS SETTERS CHANGEMENT DE VALEURS
	set_endpoint1(segment1, Point2); set_endpoint2(segment1, Point1);
	CheckTest("Setter Segment invalide, Error in test_geometry_Segment_Setter", !compare_Segments(segment1, segment2));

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

	const struct Segment *segment1 = new_segment(Point1, Point2);
	const struct Segment *segment2 = new_segment(Point2, Point1);

	printf("Tests print Point :\n");
	printf("Point1 1/2,3/4 : "); print_point(Point1); printf("\n");
	printf("Point2 5/6,7/8 : "); print_point(Point2); printf("\n");

	printf("\n");

	printf("Tests print Segment :\n");
	printf("Segment 1 1/2,3/4 5/6,7/8 : "); print_segment(segment1); printf("\n");
	printf("Segment 2 5/6,7/8 1/2,3/4 : "); print_segment(segment2); printf("\n");

	printf("\n");

}

void tests_geometry_intersection() {
	// CAS DE BASE :
	// Point 1 = 0,0; Point 2 = 4,4 ==> Segment 1
	struct Rational x1 = {0,1}, y1 = {0,1}, x2 = {4,1}, y2 = {4,1};
	struct Point *Point1 = new_point(x1, y1), *Point2 = new_point(x2, y2);

	// Point 1 = 0,4, Point 2 = 4,0 ==> Segment2
	struct Point *Point3 = new_point(x1, y2),*Point4 = new_point(y2, x1);

	struct Segment *segment1 = new_segment(Point1, Point2), *segment2 = new_segment(Point3, Point4);

	// Point d'intersection voulue : 2,2
	struct Point *intersection = get_intersection_point(segment1, segment2);

	struct Rational xInter = {2,1};
	struct Point *intersectionVoulue = new_point(xInter, xInter);

	CheckTest("point intersection invalide Cas général. Error dans tests_geometry_intersection", !compare_Point(intersectionVoulue, intersection));

	// CAS NON SIMPLIFIE NEGATIF
	// Point 1 = (-2,-3) ; Point 2 = (2,1) ==> Segment1
	struct Rational nx1 = {-2, 1}, ny1 = {-6, 2}, nx2 = {2,1}, ny2 = {1,1};
	struct Point *nPoint1 = new_point(nx1, ny1), *nPoint2 = new_point(nx2, ny2);

	// Point 1 = (-2,-10) ; Point 2 = (0,2) ==> Segment2
	struct Rational nx3 = {-2,1}, ny3 = {-60,6}, nx4 = {0,1}, ny4 = {12,6};
	struct Point *nPoint3 = new_point(nx3, ny3), *nPoint4 = new_point(nx4, ny4);

	struct Segment *nsegment1 = new_segment(nPoint1, nPoint2), *nsegment2 = new_segment(nPoint3, nPoint4);
	intersection = get_intersection_point(nsegment1, nsegment2);

	// Point intersection voulue : 0.6,1.6
	struct Rational nxInter = {-6, 10}, nyInter = {-16,10};
	struct Point *nintersectionVoulue = new_point(nxInter, nyInter);

	CheckTest("Intersection invalide pour point non simplifié", !compare_Point(intersection, nintersectionVoulue));

}

void test_segment_precedes() {
	// CAS DE BASE
	const struct Rational x1 = {0, 1}, y1 = {0,1}, x2 = {2,1}, y2 = {4,1};
	struct Point *Point1 = new_point(x1, y1), *Point2 = new_point(x2, y2);

	const struct Rational x3 = {1,1}, y3 = {0,1}, x4 = {4,1}, y4 = {2,1};
	struct Point *Point3 = new_point(x3,y3), *Point4 = new_point(x4,y4);

	const struct Segment *segment1 = new_segment(Point1, Point2), *segment2 = new_segment(Point3, Point4);

	const struct Rational x0 = {3,2};
	CheckTest("Erreur dans cas general Segment Precedes", !segment_precedes(segment1, segment2, x0));

	// Point 1 = 0,0; Point 2 = 4,4 ==> Segment 1 // Point 1 = 0,4, Point 2 = 4,0 ==> Segment2
	const struct Rational ix1 = {0,1}, iy1 = {0,1}, ix2 = {4,1}, iy2 = {4,1};
	struct Point *iPoint1 = new_point(ix1, iy1), *iPoint2 = new_point(ix2, iy2);
	struct Point *iPoint3 = new_point(ix1, iy2),*iPoint4 = new_point(iy2, ix1);

	const struct Segment *isegment1 = new_segment(iPoint1, iPoint2), *isegment2 = new_segment(iPoint3, iPoint4);
	const struct Rational ix0 = {2,1};

	CheckTest("Erreur dans cas intersection Segment Precedes", !segment_precedes(isegment1, isegment2, ix0));
}

void tests_geometry() {
	tests_general = 0;
	tests_succés = 0;
	printf("==============================\n");
	printf("        Tests Geometry\n");
	printf("==============================\n");
	tests_geometry_Point_creation_get_set();
	tests_geometry_Segment_creation_get_set();
	tests_geometry_Point_precedes();
	tests_geometry_intersection();
	test_segment_precedes();
	printf("Tests Geometry : %d/%d\n\n", tests_succés, tests_general);
	tests_geometry_printf();
	tests_geometry_intersection();
	printf("==============================\n");
}
void test_file_input() {
	struct list_t *segment=load_segments("input");
	view_list(segment,print_segment);
}
void test_file_output() {
	struct Rational * i4 = malloc(sizeof(struct Rational));
	struct Rational * i5 = malloc(sizeof(struct Rational));
	struct Rational * i6 = malloc(sizeof(struct Rational));
	set_numerator(i4,6);
	set_denominator(i4,9);
	set_numerator(i5,60986);
	set_denominator(i5,9442794892);
	set_numerator(i6,609865047);
	set_denominator(i6,9442799294);
	struct Point *p1 = new_point(*i4,*i5);
	struct Point *p2 = new_point(*i5,*i6);
	struct Point *p3 = new_point(*i4,*i6);
	struct list_t *L2=new_list();
	list_insert_last(L2, p1);
	list_insert_last(L2, p2);
	list_insert_last(L2, p3);
	save_intersections("test",L2);
}
void test_all_pairs() {
	struct list_t *segment_input=load_segments("input");
	struct list_t *segment_output=all_pairs(segment_input);
	save_intersections("intersect",segment_output);
}
///////////////////////////////////////////////////////////////////////
//////////////////////////////// TREE /////////////////////////////////
///////////////////////////////////////////////////////////////////////
static struct tree_node_t * new_tree_node(void * key, void * data) {
	struct tree_node_t *new_node = malloc(sizeof(struct tree_node_t));
	set_left(new_node, NULL);
	set_right(new_node, NULL);
	set_tree_node_data(new_node, data);
	set_tree_node_key(new_node, key);
	return new_node;
}

void test_new_tree_node() {
	int *key = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	struct Segment *i2= malloc(sizeof(struct Segment));
	const struct Rational x1 = {0, 1}, y1 = {0,1}, x2 = {2,1}, y2 = {4,1};
	struct Point *Point1 = new_point(x1, y1), *Point2 = new_point(x2, y2);
	struct Segment *segment1 = new_segment(Point1, Point2);
	*key=15;
	*i1 = 1;
	i2=segment1;
	struct tree_node_t *node1 = new_tree_node(key,i1);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_data(node1)!=i1);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_key(node1)!=key);
	CheckTest("Exception found in test_new_tree_node",get_left(node1)!=NULL);
	CheckTest("Exception found in test_new_tree_node",get_right(node1)!=NULL);
	struct tree_node_t *node2 = new_tree_node(key,i2);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_data(node2)!=i2);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_key(node2)!=key);
	CheckTest("Exception found in test_new_tree_node",get_left(node2)!=NULL);
	CheckTest("Exception found in test_new_tree_node",get_right(node2)!=NULL);
	struct tree_node_t *node3 = new_tree_node(NULL,NULL);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_data(node3)!=NULL);
	CheckTest("Exception found in test_new_tree_node",get_tree_node_key(node3)!=NULL);
	CheckTest("Exception found in test_new_tree_node",get_left(node3)!=NULL);
	CheckTest("Exception found in test_new_tree_node",get_right(node3)!=NULL);
}

void test_new_tree() {
	struct tree_t *t1 = new_tree();
	CheckTest("Exception found in test_nex_tree",get_root(t1)!=NULL);
	CheckTest("Exception found in test_nex_tree",get_tree_size(t1)!=0);
}

void test_insert_tree() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*i1=1;
	*i2=2;
	*i3=3;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("exception found in test_insert_tree",get_tree_node_key(get_root(t1))!=key1);
	CheckTest("exception found in test_insert_tree",get_tree_node_data(get_root(t1))!=i1);
	tree_insert(t1,key2,i2,intSmallerThan);
	CheckTest("exception found in test_insert_tree",get_tree_node_key(get_left(get_root(t1)))!=key2);
	CheckTest("exception found in test_insert_tree",get_tree_node_data(get_left(get_root(t1)))!=i2);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("exception found in test_insert_tree",get_tree_node_key(get_right(get_root(t1)))!=key3);
	CheckTest("exception found in test_insert_tree",get_tree_node_data(get_right(get_root(t1)))!=i3);
}

int compare_tree(struct tree_node_t *curr1, struct tree_node_t *curr2) {
	if(curr1==NULL && curr2==NULL)
		return 1;
	if(curr1==NULL || curr2==NULL)
		return 0;
	int tg = compare_tree(get_left(curr1),get_left(curr2));
	int td = compare_tree(get_right(curr1),get_right(curr2));
	if(td==1&&tg==1)
		return(get_tree_node_key(curr1)==get_tree_node_key(curr2) && get_tree_node_data(curr1)==get_tree_node_data(curr2));
	return 0;
}
void test_compare_tree() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4=20;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	struct tree_t *t2 = new_tree();
	tree_insert(t2,key1,i1,intSmallerThan);
	CheckTest("exception found in test_compare_tree",!compare_tree(get_root(t1),get_root(t2)));
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t2,key2,i2,intSmallerThan);
	CheckTest("exception found in test_compare_tree",!compare_tree(get_root(t1),get_root(t2)));
	tree_insert(t1,key3,i3,intSmallerThan);
	tree_insert(t2,key3,i3,intSmallerThan);
	CheckTest("exception found in test_compare_tree",!compare_tree(get_root(t1),get_root(t2)));
	tree_insert(t2,key4,i4,intSmallerThan);
	CheckTest("exception found in test_compare_tree",compare_tree(get_root(t1),get_root(t2)));
}

void test_get_tree_node_key() {
	int *key1 = malloc(sizeof(int));
	*key1 = 10;
	int *i1 = malloc(sizeof(int));
	*i1=1;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	CheckTest("exception found in test_get_tree_node_key",get_tree_node_key(node1)!=key1);
	int *key2 = malloc(sizeof(int));
	key2 = NULL;
	int *i2 = malloc(sizeof(int));
	*i2=2;
	struct tree_node_t *node2 = new_tree_node(key2,i2);
	CheckTest("exception found in test_get_tree_node_key",get_tree_node_key(node2)!=key2);
}

void test_get_tree_node_data() {
	int *key1 = malloc(sizeof(int));
	*key1 = 10;
	int *i1 = malloc(sizeof(int));
	*i1=1;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	CheckTest("exception found in test_get_tree_node_data",get_tree_node_data(node1)!=i1);
	int *key2 = malloc(sizeof(int));
	*key2 = 5;
	int *i2 = malloc(sizeof(int));
	i2=NULL;
	struct tree_node_t *node2 = new_tree_node(key2,i2);
	CheckTest("exception found in test_get_tree_node_data",get_tree_node_data(node2)!=i2);
}

void test_get_left() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*i1=1;
	*i2=2;
	*i3=3;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_get_left",get_tree_node_key(get_left(get_root(t1)))!=key2);
	CheckTest("Exception found in test_get_left",get_left(get_left(get_root(t1)))!=NULL);
}

void test_get_right() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*i1=1;
	*i2=2;
	*i3=3;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_get_left",get_tree_node_key(get_right(get_root(t1)))!=key3);
	CheckTest("Exception found in test_get_left",get_right(get_right(get_root(t1)))!=NULL);
}

void test_set_tree_node_key() {
	int *key1 = malloc(sizeof(int));
	*key1 = 10;
	int *i1 = malloc(sizeof(int));
	*i1=1;
	int *key2 = malloc(sizeof(int));
	*key2=5;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	set_tree_node_key(node1,key2);
	CheckTest("Exception found in test_set_tree_node_key",get_tree_node_key(node1)!=key2);
	set_tree_node_key(node1,NULL);
	CheckTest("Exception found in test_set_tree_node_key",get_tree_node_key(node1)!=NULL);
}

void test_set_tree_node_data() {
	int *key1 = malloc(sizeof(int));
	*key1 = 10;
	int *i1 = malloc(sizeof(int));
	*i1=1;
	int *i2 = malloc(sizeof(int));
	*i2=2;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	set_tree_node_data(node1,i2);
	CheckTest("Exception found in test_set_tree_node_key",get_tree_node_data(node1)!=i2);
	set_tree_node_data(node1,NULL);
	CheckTest("Exception found in test_set_tree_node_key",get_tree_node_data(node1)!=NULL);
}

void test_set_left() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*i1=1;
	*i2=2;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	struct tree_node_t *node2 = new_tree_node(key2,i2);
	set_left(node1,node2);
	CheckTest("Exception found in test_set_left",get_left(node1)!=node2);
	set_left(node1,NULL);
	CheckTest("Exception found in test_set_left",get_left(node1)!=NULL);
}

void test_set_right() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*i1=1;
	*i2=2;
	struct tree_node_t *node1 = new_tree_node(key1,i1);
	struct tree_node_t *node2 = new_tree_node(key2,i2);
	set_right(node1,node2);
	CheckTest("Exception found in test_set_right",get_right(node1)!=node2);
	set_right(node1,NULL);
	CheckTest("Exception found in test_set_right",get_right(node1)!=NULL);
}

void test_tree_is_empty() {
	int *key1 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	*key1 = 10;
	*i1=1;
	struct tree_t *t1 = new_tree();
	CheckTest("Exception found in test_tree_is_empty",tree_is_empty(t1)!=1);
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_tree_is_empty",tree_is_empty(t1)!=0);
}

void test_get_tree_size() {
	int *key1 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	*key1 = 10;
	*i1=1;
	struct tree_t *t1 = new_tree();
	CheckTest("Exception found in test_get_tree_size",get_tree_size(t1)!=0);
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_get_tree_size",get_tree_size(t1)!=1);
}

void test_get_tree_root() {
	int *key1 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	*key1 = 10;
	*i1=1;
	struct tree_t *t1 = new_tree();
	CheckTest("Exception found in test_get_tree_root",(get_root(t1))!=NULL);
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_get_tree_root",get_tree_node_key(get_root(t1))!=key1);
}

void test_tree_increase_size() {
	struct tree_t *t1 = new_tree();
	CheckTest("Exception found in test_tree_increase_size",get_tree_size(t1)!=0);
	increase_tree_size(t1);
	CheckTest("Exception found in test_tree_increase_size",get_tree_size(t1)!=1);
}

void test_tree_decrease_size() {
	struct tree_t *t1 = new_tree();
	increase_tree_size(t1);
	CheckTest("Exception found in test_tree_decrease_size",get_tree_size(t1)!=1);
	decrease_tree_size(t1);
	CheckTest("Exception found in test_tree_decrease_size",get_tree_size(t1)!=0);
}

void test_set_root() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	*key1 = 10;
	*key2=5;
	*i1=1;
	*i2=2;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_set_root",get_tree_node_key(get_root(t1))!=key1);
	set_root(t1,new_tree_node(key2,i2));
	CheckTest("Exception found in test_set_root",get_tree_node_key(get_root(t1))!=key2);
	set_root(t1,NULL);
	CheckTest("Exception found in test_set_root",get_root(t1)!=NULL);
}

void test_view_tree() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*i1=1;
	*i2=2;
	*i3=3;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	view_tree(t1,viewInt,viewInt);
}

void test_tree_find_min() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4= 1;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_tree_find_min",get_tree_node_key(tree_find_min(get_root(t1)))!=key1);
	tree_insert(t1,key2,i2,intSmallerThan);
	CheckTest("Exception found in test_tree_find_min",get_tree_node_key(tree_find_min(get_root(t1)))!=key2);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_tree_find_min",get_tree_node_key(tree_find_min(get_root(t1)))!=key2);
	tree_insert(t1,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_find_min",get_tree_node_key(tree_find_min(get_root(t1)))!=key4);
}

void test_tree_find_max() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4= 20;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	CheckTest("Exception found in test_tree_find_max",get_tree_node_key(tree_find_max(get_root(t1)))!=key1);
	tree_insert(t1,key2,i2,intSmallerThan);
	CheckTest("Exception found in test_tree_find_max",get_tree_node_key(tree_find_max(get_root(t1)))!=key1);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_tree_find_max",get_tree_node_key(tree_find_max(get_root(t1)))!=key3);
	tree_insert(t1,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_find_max",get_tree_node_key(tree_find_max(get_root(t1)))!=key4);
}

void test_tree_find_node() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*i1=1;
	*i2=2;
	*i3=3;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_tree_find_node",get_tree_node_key(tree_find_node(get_root(t1),key1,intSmallerThan))!=key1);
	CheckTest("Exception found in test_tree_find_node",get_tree_node_key(tree_find_node(get_root(t1),key2,intSmallerThan))!=key2);
	CheckTest("Exception found in test_tree_find_node",get_tree_node_key(tree_find_node(get_root(t1),key3,intSmallerThan))!=key3);
}

void test_tree_find_predecessor() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4 = 20;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	tree_insert(t1,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_find_predecessor",get_tree_node_key(tree_find_predecessor(get_root(t1),key1,intSmallerThan))!=key2);
	CheckTest("Exception found in test_tree_find_predecessor",get_tree_node_key(tree_find_predecessor(get_root(t1),key3,intSmallerThan))!=key1);
	CheckTest("Exception found in test_tree_find_predecessor",get_tree_node_key(tree_find_predecessor(get_root(t1),key4,intSmallerThan))!=key3);
	CheckTest("Exception found in test_tree_find_predecessor",tree_find_predecessor(get_root(t1),key2,intSmallerThan)!=NULL);
}

void test_tree_find_successor() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4=20;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	tree_insert(t1,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_find_successor",get_tree_node_key(tree_find_successor(get_root(t1),key1,intSmallerThan))!=key3);
	CheckTest("Exception found in test_tree_find_successor1",get_tree_node_key(tree_find_successor(get_root(t1),key2,intSmallerThan))!=key1);
	CheckTest("Exception found in test_tree_find_successor2",get_tree_node_key(tree_find_successor(get_root(t1),key3,intSmallerThan))!=key4);
	CheckTest("Exception found in test_tree_find_successor",tree_find_successor(get_root(t1),key4,intSmallerThan)!=NULL);
}

void test_tree_remove() {
	int *key1 = malloc(sizeof(int));
	int *key2 = malloc(sizeof(int));
	int *key3 = malloc(sizeof(int));
	int *key4 = malloc(sizeof(int));
	int *i1 = malloc(sizeof(int));
	int *i2 = malloc(sizeof(int));
	int *i3 = malloc(sizeof(int));
	int *i4 = malloc(sizeof(int));
	*key1 = 10;
	*key2 = 5;
	*key3 = 15;
	*key4=20;
	*i1=1;
	*i2=2;
	*i3=3;
	*i4=4;
	struct tree_t *t1 = new_tree();
	struct tree_t *t2 = new_tree();
	struct tree_t *t3 = new_tree();
	struct tree_t *t4 = new_tree();
	tree_insert(t1,key1,i1,intSmallerThan);
	tree_insert(t1,key2,i2,intSmallerThan);
	tree_insert(t1,key3,i3,intSmallerThan);
	tree_insert(t1,key4,i4,intSmallerThan);
	tree_insert(t2,key1,i1,intSmallerThan);
	tree_insert(t2,key2,i2,intSmallerThan);
	tree_insert(t2,key3,i3,intSmallerThan);
	CheckTest("Exception found in test_tree_remove",tree_remove(t1,key4,intSmallerThan)!=i4);
	CheckTest("Exception found in test_tree_remove", compare_tree(get_root(t1),get_root(t2))!=1);
	tree_insert(t1,key4,i4,intSmallerThan);
	tree_insert(t3,key1,i1,intSmallerThan);
	tree_insert(t3,key2,i2,intSmallerThan);
	tree_insert(t3,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_remove",tree_remove(t1,key3,intSmallerThan)!=i3);
	CheckTest("Exception found in test_tree_remove", compare_tree(get_root(t1),get_root(t3))!=1);
	tree_insert(t1,key3,i3,intSmallerThan);
	tree_insert(t4,key3,i3,intSmallerThan);
	tree_insert(t4,key2,i2,intSmallerThan);
	tree_insert(t4,key4,i4,intSmallerThan);
	CheckTest("Exception found in test_tree_remove1",tree_remove(t1,key1,intSmallerThan)!=i1);
	CheckTest("Exception found in test_tree_remove2", compare_tree(get_root(t1),get_root(t4))!=1);
	struct tree_t *t5 = new_tree();
	tree_insert(t5,key1,i1,intSmallerThan);
	tree_insert(t5,key2,i2,intSmallerThan);
	tree_insert(t5,key3,i3,intSmallerThan);
	tree_insert(t5,key4,i4,intSmallerThan);
	view_tree(t5,viewInt,viewInt);
	printf("je suis la\n");
	viewInt(tree_remove(t5,key1,intSmallerThan));
	view_tree(t5,viewInt,viewInt);
	printf("je suis la\n");
	viewInt(tree_remove(t5,key2,intSmallerThan));
	view_tree(t5,viewInt,viewInt);
	printf("je suis la\n");
	viewInt(tree_remove(t5,key3,intSmallerThan));
	view_tree(t5,viewInt,viewInt);
	printf("je suis la\n");
	viewInt(tree_remove(t5,key4,intSmallerThan));
	printf("ici");
	view_tree(t5,viewInt,viewInt);
}

void test_tree() {
	tests_general = 0;
	tests_succés = 0;
	printf("\n==============================\n");
	printf("        Tests TREE\n");
	printf("==============================\n");
	test_new_tree_node();
	test_new_tree();
	test_compare_tree();
	test_insert_tree();
	test_get_tree_node_key();
	test_get_tree_node_data();
	test_get_left();
	test_get_right();
	test_set_tree_node_key();
	test_set_tree_node_data();
	test_set_left();
	test_set_right();
	test_tree_is_empty();
	test_get_tree_size();
	test_get_tree_root();
	test_tree_increase_size();
	test_decrease_list_size();
	test_set_root();
	test_view_tree();
	test_tree_find_min();
	test_tree_find_max();
	test_tree_find_node();
	test_tree_find_predecessor();
	test_tree_find_successor();
	test_tree_remove();
	printf("Tests Tree : %d/%d\n\n", tests_succés, tests_general);
}

static struct tree_t * initialize_events(const struct list_t * segments) {
	struct tree_t *event_tree = new_tree();
	struct list_node_t *curr = get_list_head(segments);
	while(curr!=NULL) {
		struct Segment *temp = get_list_node_data(curr);
		tree_insert(event_tree, temp->endpoint1, new_event(1, temp->endpoint1, temp, NULL), point_precedes);
		tree_insert(event_tree, temp->endpoint2, new_event(2, temp->endpoint2, temp, NULL), point_precedes);
		curr = get_successor(curr);
	}

	return event_tree;
}

void test_ottoman() {
	struct list_t *donne = new_list();
	struct list_t *intersection = new_list();
	struct Rational r1;
	set_numerator(&r1,1);
	set_denominator(&r1,1);
	struct Rational r2;
	set_numerator(&r2,1);
	set_denominator(&r2,1);
	struct Rational r3;
	set_numerator(&r3,4);
	set_denominator(&r3,1);
	struct Rational r4;
	set_numerator(&r4,4);
	set_denominator(&r4,1);
	struct Rational r5;
	set_numerator(&r5,1);
	set_denominator(&r5,1);
	struct Rational r6;
	set_numerator(&r6,4);
	set_denominator(&r6,1);
	struct Rational r7;
	set_numerator(&r7,4);
	set_denominator(&r7,1);
	struct Rational r8;
	set_numerator(&r8,1);
	set_denominator(&r8,1);
	struct Point *p1 = new_point(r1,r2);
	struct Point *p2 = new_point(r3,r4);
	struct Point *p3 = new_point(r5,r6);
	struct Point *p4 = new_point(r7,r8);
	struct Segment *s1=new_segment(p1,p2);
	struct Segment *s2=new_segment(p3,p4);
	list_insert_first(donne,s1);
	list_insert_first(donne,s2);
	struct tree_t *enviedecreuver=new_tree();
	enviedecreuver=initialize_events(donne);
	view_tree(enviedecreuver,print_point,NULL);
	printf("ici\n");
	tree_remove(enviedecreuver,get_endpoint1(s2),point_precedes);
	view_tree(enviedecreuver,print_point,NULL);
	//intersection = BentleyOttmann(donne);
	//view_list(intersection,print_point);
}

///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main() {
	//tests_Relationnel
	tests_Relationnel();
	//test_list;
	test_list();
	//tests_geometry
	tests_geometry();

	test_file_output();
	test_file_input();
	test_all_pairs();

	test_tree();
	//test_ottoman();
	// ATTENTION!!!
	// generate_collection devient TRES lent quand on a des segments + de ~50
	// mais genre vraiment lent, 30 minute lent. overide les parametre par defaut
	// Si tu veut generer des segment aleatoire
	return 0;
}