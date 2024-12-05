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
	if(node1->data!=i1)
		ShowMessage("Exception found in test_new_list_node",1);
	if(node1->predecessor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	if(node1->successor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	if(node2->data!=tab)
		ShowMessage("Exception found in test_new_list_node",1);
	if(node2->predecessor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	if(node2->successor!=NULL)
		ShowMessage("Exception found in test_new_list_node",1);
	free(node1);
	free(node2);
	printf("\n");
	printf("test_new_list_node complete");
}

void test_set_successor(){
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_successor(node1,node2);
	if(node1->successor!=node2)
		ShowMessage("Exception found in test_set_successor",1);
	set_successor(node1,NULL);
	if(node1->successor!=NULL)
		ShowMessage("Exception found in test_set_successor",1);
	printf("\n");
	printf("test_set_successor complete");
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
	if(node1->data!=i2)
		ShowMessage("Exception found in test_set_list_node_data",1);
	set_list_node_data(node1,tab);
	if(node1->data!=tab)
		ShowMessage("Exception found in test_set_list_node_data",1);
	printf("\n");
	printf("test_set_node_data complete");
}

void test_set_predecessor () {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_predecessor(node1,node2);
	if(node1->predecessor!=node2)
		ShowMessage("Exception found in test_set_predecessor",1);
	set_predecessor(node1,NULL);
	if(node2->predecessor!=NULL)
		ShowMessage("Exception found in test_set_predecessor",1);
	printf("\n");
	printf("test_set_successor complete");
}
void test_get_predecessor() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_predecessor(node1,node2);
	if(get_predecessor(node1)!=node2)
		ShowMessage("Exception found in test_get_predecessor",1);
	if(get_predecessor(node2)!=NULL)
		ShowMessage("Exception found in test_get_predecessor",1);
	printf("\n");
	printf("test_get_predecessor complete");
}
void test_get_successor() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	struct list_node_t *node1=new_list_node(i1);
	struct list_node_t *node2=new_list_node(i2);
	set_successor(node1,node2);
	if(get_successor(node1)!=node2)
		ShowMessage("Exception found in test_get_predecessor",1);
	if(get_successor(node2)!=NULL)
		ShowMessage("Exception found in test_get_predecessor",1);
	printf("\n");
	printf("test_get_successor complete");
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
	printf("\n");
	printf("test_new_list complete");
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
	printf("\n");
	printf("test_get_list_size complete");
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
	printf("\n");
	printf("test_get_list_head complete");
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
	printf("\n");
	printf("test_get_list_tail complete");
}
void test_increase_list_size() {
	struct list_t *L=new_list();
	increase_list_size(L);
	if(L->size!=1)
		ShowMessage("Exception found in test_increase_list_size",1);
	increase_list_size(L);
	if(L->size!=2)
		ShowMessage("Exception found in test_increase_list_size",1);
	printf("\n");
	printf("test_increase_list_size complete");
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
	printf("\n");
	printf("test_decrease_list_size complete");
}
void test_set_list_size() {
	struct list_t *L=new_list();
	set_list_size(L,5);
	if(L->size!=5)
		ShowMessage("Exception found in test_set_list_size",1);
	set_list_size(L,0);
	if(L->size!=0)
		ShowMessage("Exception found in test_set_list_size",1);
	printf("\n");
	printf("test_set_list_size complete");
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
	printf("\n");
	printf("test_set_list_head complete");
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
	printf("\n");
	printf("test_set_list_tail complete");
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
	if (compare_lists(L, (void*) tab, 0) == 0)
		ShowMessage("Exception found in test_insert_first1",1);
	list_insert_first(L,i1);
	if (compare_lists(L, (void*) tab, 1) == 0)
		ShowMessage("Exception found in test_remove_first2",1);
	list_insert_first(L,i2);
	tab[0] = i2;
	tab[1]=i1;
	if (compare_lists(L, (void*) tab, 2) == 0)
		ShowMessage("Exception found in test_remove_first3",1);
	list_insert_first(L,i3);
	tab[0] = i3;
	tab[1] = i2;
	tab[2] = i1;
	if (compare_lists(L, (void*) tab, 3) == 0)
		ShowMessage("Exception found in test_remove_first5",1);
	printf("\n");
	printf("test_list_insert_first complete");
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
		if (compare_lists(L, (void*) tab, 2) == 0)
			ShowMessage("Exception found in test_insert_after1",1);
		list_insert_after(L, i3,L->tail);
		if (compare_lists(L, (void*) tab, 3) == 0)
			ShowMessage("Exception found in test_insert_after2",1);
		list_insert_after(L, i4,L->head->successor);
		int *temp=tab[2];
		tab[2]=tab[3];
		tab[3]=temp;
		if (compare_lists(L, (void*) tab, 4) == 0)
			ShowMessage("Exception found in test_insert_after3",1);
	printf("\n");
	printf("test_list_insert_after complete");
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
	if (compare_lists(L, (void*) tab, 3) == 0)
		ShowMessage("Exception found in test_remove_last",1);
	int *data1=(int*)list_remove_last(L);
	if(data1!=i3)
		ShowMessage("Exception found in test_remove_last",1);
	if (compare_lists(L, (void*) tab, 2) == 0)
		ShowMessage("Exception found in test_remove_last",1);
	int *data2=(int*)list_remove_last(L);
	if(data2!=i2)
		ShowMessage("Exception found in test_remove_last",1);
	if (compare_lists(L, (void*) tab, 1) == 0)
		ShowMessage("Exception found in test_remove_last",1);
	int *data3=(int*)list_remove_last(L);
	if(data3!=i1)
		ShowMessage("Exception found in test_remove_last",1);
	if (compare_lists(L, (void*) tab, 0) == 0)
		ShowMessage("Exception found in test_remove_last",1);
	printf("\n");
	printf("test_list_remove_last complete");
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
	if (compare_lists(L, (void*) tab, 3) == 0)
		ShowMessage("Exception found in test_remove_first1",1);
	int *data1=(int*)list_remove_first(L);
	if(data1!=i1)
		ShowMessage("Exception found in test_remove_first2",1);
	tab[0] = tab[1];
	tab[1]=tab[2];
	if (compare_lists(L, (void*) tab, 2) == 0)
		ShowMessage("Exception found in test_remove_first3",1);
	int *data2=(int*)list_remove_first(L);
	if(data2!=i2)
		ShowMessage("Exception found in test_remove_first4",1);
	tab[0] = tab[1];
	if (compare_lists(L, (void*) tab, 1) == 0)
		ShowMessage("Exception found in test_remove_first5",1);
	int *data3=(int*)list_remove_first(L);
	if(data3!=i3)
		ShowMessage("Exception found in test_remove_first6",1);
	if (compare_lists(L, (void*) tab, 0) == 0)
		ShowMessage("Exception found in test_remove_first7",1);
	printf("\n");
	printf("test_list_remove_first complete");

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
	if (compare_lists(L, (void*) tab, 5) == 0)
		ShowMessage("Exception found in test_remove",1);
	int *data1=(int*)list_remove_node(L,L->head->successor->successor);
	if(data1!=i3)
		ShowMessage("Exception found in test_remove_first2",1);
	tab[2]=tab[3];
	tab[3]=tab[4];
	if (compare_lists(L, (void*) tab, 4) == 0)
		ShowMessage("Exception found in test_remove_first3",1);
	int *data2=(int*)list_remove_node(L,L->tail->predecessor->predecessor);
	if(data2!=i2)
		ShowMessage("Exception found in test_remove_first4",1);
	tab[1] = tab[2];
	tab[2] = tab [3];
	if (compare_lists(L, (void*) tab, 3) == 0)
		ShowMessage("Exception found in test_remove_first5",1);
	int *data3=(int*)list_remove_node(L,L->tail);
	if(data3!=i5)
		ShowMessage("Exception found in test_remove_first6",1);
	if (compare_lists(L, (void*) tab, 2) == 0)
		ShowMessage("Exception found in test_remove_first7",1);
	int *data4=(int*)list_remove_node(L,L->head);
	if(data4!=i1)
		ShowMessage("Exception found in test_remove_first8",1);
	tab[0]=tab[1];
	if (compare_lists(L, (void*) tab, 1) == 0)
		ShowMessage("Exception found in test_remove_first9",1);
	int *data5=(int*)list_remove_node(L,L->head);
	if(data5!=i4)
		ShowMessage("Exception found in test_remove_first10",1);
	if (compare_lists(L, (void*) tab, 0) == 0)
		ShowMessage("Exception found in test_remove_first11",1);
	printf("\n");
	printf("test_remove complete");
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
	if(list_find_node(L,i1)!=L->head)
		ShowMessage("Exception found in test_find_node",1);
	if(list_find_node(L,i3)!=L->head->successor->successor)
		ShowMessage("Exception found in test_find_node",1);
	if(list_find_node(L,i4)!=L->tail)
		ShowMessage("Exception found in test_find_node",1);
	if(list_find_node(L,i2)!=L->tail->predecessor->predecessor)
		ShowMessage("Exception found in test_find_node",1);
	if(list_find_node(L,i5)!=NULL)
		ShowMessage("Exception found in test_find_node",1);
	printf("\n");
	printf("test_list_find_node complete");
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
	if(node1->data!=i2||node2->data!=i1)
		ShowMessage("Exception found in test_swap_node_data",1);
	list_swap_nodes_data(node1,node4);
	if(node1->data!=node3||node4->data!=i2)
		ShowMessage("Exception found in test_swap_node_data",1);
	printf("\n");
	printf("test_swap_node_data complete");
}

void test_view_list() {
	int * i1 = malloc(sizeof(int));
	int * i2 = malloc(sizeof(int));
	int * i3 = malloc(sizeof(int));
	*i1 = 1;
	*i2 = 2;
	*i3 = 3;

	struct list_t * L = new_list();
	printf("\n");
	view_list(L,viewInt);
	printf("\n");
	list_insert_last(L, i1);
	view_list(L,viewInt);
	printf("\n");
	list_insert_last(L, i2);
	view_list(L,viewInt);
	printf("\n");
	list_insert_last(L, i3);
	view_list(L,viewInt);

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
	printf("\n");
	printf("test_view_list complete");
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
	if(L->head!=NULL)
		ShowMessage("Exception found in test_delete_list1",1);
	if(L->tail!=NULL)
		ShowMessage("Exception found in test_delete_list2",1);
	printf("\n");
	printf("test_delete_list complete");
}
void test_list() {
	test_view_list();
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
	printf("pizza");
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
//////////////////////////////// MAIN /////////////////////////////////
///////////////////////////////////////////////////////////////////////

int main() {
	//tests_Relationnel
	tests_Relationnel();
	//test_list;
	test_list();
	return 0;
}