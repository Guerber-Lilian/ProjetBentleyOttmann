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
static void tests_Relationnel_GetSet(struct Rational a, struct Rational b) {
	if (get_numerator(a) != 1 || get_denominator(a) != 2)
		ShowMessage("Exception found in set/get with a<b", 1);
	if (get_numerator(b) != 4 || get_denominator(b) != 3)
		ShowMessage("Exception found in set/get with a>b ", 1);
}

static void tests_Relationnel_Conditionnel(struct Rational a, struct Rational b) {
	// 1/2 < 4/3 , 1/2 != 4/3
	if (gt(a, b) != 0 || lt(a, b) != 1 || eq(a, b) != 0)
		ShowMessage("Exception found in Conditional basic", 1);
	// 1/2 <= 4/3
	if (gte(a, b) != 0 || lte(a, b) != 1 || neq(a, b) != 1)
		ShowMessage("Exception found in Conditional composite", 1);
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
}

static void tests_Relationnel_Operation(struct Rational a, struct Rational b) {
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
}

static void tests_Relationnel_MaxMin(struct Rational a, struct Rational b) {
	if (neq(rmax(a,b), b))
		ShowMessage("Exception found in Max", 1);
	if (neq(rmin(a,b), a))
		ShowMessage("Exception found in Min", 1);
}

static int tests_Relationnel() {
	struct Rational a, b;
	set_numerator(&a, 1); set_denominator(&a, 2);
	set_numerator(&b, 4); set_denominator(&b, 3);

	tests_Relationnel_GetSet(a, b);
	tests_Relationnel_Conditionnel(a, b);
	tests_Relationnel_Simplifier();
	tests_Relationnel_Operation(a, b);
	tests_Relationnel_MaxMin(a, b);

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

/*void test_list_insert_last() {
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
}*/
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
	set_successor(node,new_successor);
	if(node->successor!=new_successor)
		ShowMessage("Exception found in test_set_successor",1);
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
///////////////////////////////////////////////////////////////////////
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main() {
	//test_list_insert_last();
	tests_Relationnel();
	//test_list;
	void *data1=(void*) 5;
	void *data2=(void*) 3;
	void *data3=(void*) new_list_node(data1);
	struct list_node_t *liste1=new_list_node(data1);
	struct list_node_t *liste2=new_list_node(data2);
	struct list_node_t *liste3=new_list_node(data3);
	struct list_t *listecomplete =new_list();
	set_list_head(listecomplete,liste1);
	set_list_tail(listecomplete,liste2);
	listecomplete->head->successor=liste3;
	listecomplete->tail->predecessor=liste3;
	listecomplete->size=3;
	test_new_list_node(data1);
	test_new_list_node(data3);
	test_new_list_node(NULL);
	test_set_successor(liste1,liste2);
	test_set_successor(liste1,NULL);
	test_new_list();
	test_list_insert_first(listecomplete,data1);
	free(liste1);
	free(liste2);
	printf("Run clean");

	return 0;
}