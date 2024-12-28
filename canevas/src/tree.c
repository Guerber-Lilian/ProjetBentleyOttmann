#include "tree.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "util.h"

/********************************************************************
 * tree_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'un arbre binaire de recherche.
 * Le facteur d'équilibre est initialisé à zero.
 * 
 * @param[in] key Clé du nouveau nœud.
 * @param[in] data Donnée à affecter au nouveau nœud.
 * @return le nouveau nœud créé
 */
static struct tree_node_t * new_tree_node(void * key, void * data) {
	struct tree_node_t *new_node = malloc(sizeof(struct tree_node_t));
	set_left(new_node, NULL);
	set_right(new_node, NULL);
	set_tree_node_data(new_node, data);
	set_tree_node_key(new_node, key);
	return new_node;
}

void * get_tree_node_key(const struct tree_node_t * node) {
	assert(node);
	return node->key;
}

void * get_tree_node_data(const struct tree_node_t * node) {
	assert(node);
	return node->data;
}

struct tree_node_t * get_left(const struct tree_node_t * node) {
	assert(node);
	return node->left;
}

struct tree_node_t * get_right(const struct tree_node_t * node) {
	assert(node);
	return node->right;
}

void set_tree_node_key(struct tree_node_t * node, void * new_key) {
	assert(node);
	node->key = new_key;
}

void set_tree_node_data(struct tree_node_t * node, void * new_data) {
	assert(node);
	node->data = new_data;
}

void set_left(struct tree_node_t * node, struct tree_node_t * new_left) {
	assert(node);
	node->left = new_left;
}

void set_right(struct tree_node_t * node, struct tree_node_t * new_right) {
	assert(node);
	node->right = new_right;
}

/*********************************************************************
 * tree_t
 *********************************************************************/

struct tree_t * new_tree() {
	struct tree_t *new_tree = malloc(sizeof(struct tree_t));
	set_root(new_tree, NULL);
	new_tree->size = 0;
	return new_tree;
}

int tree_is_empty(const struct tree_t * T) {
	assert(T);
	return T->size == 0;
}

unsigned int get_tree_size(const struct tree_t * T) {
	assert(T);
	return T->size;
}

struct tree_node_t * get_root(const struct tree_t * T) {
	assert(T);
	return T->root;
}

void increase_tree_size(struct tree_t * T) {
	assert(T);
	T->size++;
}

void decrease_tree_size(struct tree_t * T) {
	assert(T);
	T->size--;
}

void set_root(struct tree_t * T, struct tree_node_t * new_root) {
	assert(T);
	T->root=new_root;
}

/**
 * Libérer récursivement le sous-arbre raciné au nœud \p curr .
 * Dans le cas où le pointeur de fonction \p freeKey (respectivement
 * \p freeData ) n'est pas NULL, la mémoire de la clé (respectivement de la
 * donnée) du nœud actuel est aussi libérée.
 * NB : procédure récursive.
 * 
 * @param[in] curr
 * @param[in] freeKey 
 * @param[in] freeData 
 */
static void delete_tree_node(struct tree_node_t * curr, void (*freeKey)(void *), void (*freeData)(void *)) {

	if (curr == NULL)
		return;

	delete_tree_node(get_left(curr), freeKey, freeData);
	delete_tree_node(get_right(curr), freeKey, freeData);
	if (freeKey != NULL)
		freeKey(curr->key);
	if (freeData != NULL)
		freeData(curr->data);
	free(curr);
}

// NB : Utiliser la procédure récursive delete_tree_node.
void delete_tree(struct tree_t * T, void (*freeKey)(void *), void (*freeData)(void *)) {
	assert(T);
	if (T->root != NULL)
		delete_tree_node(T->root, freeKey, freeData);

	T->root = NULL;
	T->size = 0;
}

/**
 * Afficher récursivement le sous-arbre raciné au nœud \p curr en utilisant un
 * ordre infixe.
 * NB : procédure récursive.
 *
 * @param[in] curr 
 * @param[in] viewKey 
 * @param[in] viewData 
 */
static void view_tree_inorder(struct tree_node_t * curr, void (*viewKey)(const void *), void (*viewData)(const void *)) {
	if (curr == NULL)
		return;

	view_tree_inorder(curr->left, viewKey, viewData);
	printf("{");
	if (viewKey != NULL)
		viewKey(curr->key);
	printf(",");
	if (viewData != NULL)
		viewData(curr->data);
	printf("}\n");
	view_tree_inorder(curr->right, viewKey, viewData);
}

// NB : Utiliser la procédure récursive view_tree_inorder.
void view_tree(const struct tree_t * T, void (*viewKey)(const void * key), void (*viewData)(const void * data)) {
	assert(T);
	view_tree_inorder(T->root, viewKey, viewData);
}

/**
 * Insérer un nouveau nœud de clé \p key et de donnée \p data au sous-arbre
 * binaire de recherche raciné au nœud \p curr .
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes .
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key 
 * @param[in] data 
 * @param[in] precedes
 */
//voir cour algo
static void insert_tree_node(struct tree_node_t ** curr, void * key, void * data,
							int (*precedes)(const void *, const void *)) {
	/*if (*curr == NULL)
		*curr = new_tree_node(key, data);
	else {
		if (precedes(key, (*curr)->key))
			insert_tree_node(&(*curr)->left, key, data, precedes);
		else
			insert_tree_node(&(*curr)->right, key, data, precedes);
	}
	*/
	struct tree_node_t *temp;
	if(*curr==NULL)
		*curr=new_tree_node(key,data);
	else {
		if(precedes(key,get_tree_node_key(*curr))) {
			temp= get_left(*curr);
			insert_tree_node(&temp,key,data,precedes);
			set_left(*curr,temp);
		}
		if(precedes(get_tree_node_key(*curr),key)) {
			temp= get_right(*curr);
			insert_tree_node(&temp,key,data,precedes);
			set_right(*curr,temp);
		}
	}
}

// NB : Utiliser la fonction récursive insert_tree_node.
void tree_insert(struct tree_t * T, void * key, void * data, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	insert_tree_node(&T->root, key, data, precedes);
	increase_tree_size(T);
}

struct tree_node_t * tree_find_min(struct tree_node_t * curr) {
	assert(curr);
	if(get_left(curr)==NULL)
		return curr;
	return tree_find_min(get_left(curr));
}

struct tree_node_t * tree_find_max(struct tree_node_t * curr) {
	assert(curr);
	if(get_right(curr)==NULL)
		return curr;
	return tree_find_max(get_right(curr));
}

struct tree_node_t * tree_find_node(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	/*struct tree_node_t *currTemp = curr;

	while (currTemp != NULL) {
		if (currTemp->key == key)
			return currTemp;
		if(precedes(key,currTemp->key))
			currTemp = currTemp->left;
		else
			currTemp = currTemp->right;
	}
	return NULL;
	*/
	struct tree_node_t *ng=NULL;
	struct tree_node_t *nd=NULL;
	if(precedes(key,get_tree_node_key(curr))&&get_left(curr)!=NULL)
		ng = tree_find_node(get_left(curr),key,precedes);
	if(precedes(get_tree_node_key(curr),key)&&get_right(curr)!=NULL)
		nd = tree_find_node(get_right(curr),key,precedes);
	if(ng==NULL&&nd==NULL) {
		if(get_tree_node_key(curr)==key)
			return curr;
	}
	if(ng!=NULL)
		return ng;
	if(nd!=NULL)
		return nd;
	return NULL;
}

struct tree_node_t * tree_find_predecessor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	struct tree_node_t *tg =NULL;
	struct tree_node_t *td = NULL;
	if(precedes(key,get_tree_node_key(curr))&&get_left(curr)!=NULL)
		tg = tree_find_predecessor(get_left(curr),key,precedes);
	if(precedes(get_tree_node_key(curr),key)&&get_right(curr)!=NULL)
		td = tree_find_predecessor(get_right(curr),key,precedes);
	if(td==NULL&&tg==NULL) {
		if(precedes(get_tree_node_key(curr),key))
			return curr;
	}
	if(tg!=NULL)
		return tg;
	if(td!=NULL)
		return td;
	if(get_tree_node_key(curr)==key&&get_left(curr)!=NULL)
		return tree_find_max(get_left(curr));
	return NULL;

	/*struct tree_node_t *tg =NULL;
	struct tree_node_t *td = NULL;
	if(get_left(curr)!=NULL)
		tg = tree_find_predecessor(get_left(curr),key,precedes);
	if(get_right(curr)!=NULL)
		td = tree_find_predecessor(get_right(curr),key,precedes);
	if(td==NULL&&tg==NULL) {
		if(precedes(get_tree_node_key(curr),key))
			return curr;
	}
	if(precedes(get_tree_node_key(curr),key)&&(get_tree_node_key(curr)>tg||get_tree_node_key(curr)>td))
		return curr;
	if(tg!=NULL)
		return tg;
	if(td!=NULL)
		return td;
	return NULL;
	*/
}

struct tree_node_t * tree_find_successor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	/*struct tree_node_t *tg =NULL;
	struct tree_node_t *td = NULL;
	if(get_left(curr)!=NULL)
		tg = tree_find_successor(get_left(curr),key,precedes);
	if(get_right(curr)!=NULL)
		td = tree_find_successor(get_right(curr),key,precedes);
	if(td==NULL&&tg==NULL) {
		if(precedes(key,get_tree_node_key(curr)))
			return curr;
	}
	if(precedes(key,get_tree_node_key(curr))&&(get_tree_node_key(curr)>tg||get_tree_node_key(curr)>td))
		return curr;
	if(tg!=NULL)
		return tg;
	if(td!=NULL)
		return td;
	return NULL;
	*/
	/*struct tree_node_t *tg =NULL;
	struct tree_node_t *td = NULL;
	if(precedes(get_tree_node_key(curr),key)&&get_left(curr)!=NULL)
		tg = tree_find_successor(get_left(curr),key,precedes);
	if(precedes(key,get_tree_node_key(curr))&&get_right(curr)!=NULL)
		td = tree_find_successor(get_right(curr),key,precedes);
	if(td==NULL&&tg==NULL) {
		if(precedes(key,get_tree_node_key(curr)))
			return curr;
	}
	if(precedes(key,get_tree_node_key(curr))&&(get_tree_node_key(curr)<tg||get_tree_node_key(curr)<td))
		return curr;
	if(tg!=NULL)
		return tg;
	if(td!=NULL)
		return td;
	return NULL;
	*/
	struct tree_node_t *tg =NULL;
	struct tree_node_t *td = NULL;
	if(precedes(key,get_tree_node_key(curr))&&get_left(curr)!=NULL)
		tg = tree_find_successor(get_left(curr),key,precedes);
	if(precedes(get_tree_node_key(curr),key)&&get_right(curr)!=NULL)
		td = tree_find_successor(get_right(curr),key,precedes);
	if(td==NULL&&tg==NULL) {
		if(precedes(key,get_tree_node_key(curr)))
			return curr;
	}
	if(tg!=NULL)
		return tg;
	if(td!=NULL)
		return td;
	if(get_tree_node_key(curr)==key&&get_right(curr)!=NULL)
		return tree_find_min(get_right(curr));
	return NULL;
}

/**
 * Supprimer le nœud de clé \p key du sous-arbre binaire de recherche raciné au
 * nœud \p curr . La donnée du nœud supprimé est restituée, tandis que la
 * mémoire du nœud avec clé \p key est libérée (mais pas la mémoire de la clé).
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes.
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key
 * @param[in] precedes
 * @return la donnée du nœud supprimé
 */
static void * remove_tree_node(struct tree_node_t ** curr, void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	/*void *datatemp = NULL;
	if(key==get_tree_node_key(*curr)) {
		datatemp = get_tree_node_data(*curr);
		free(*curr);
		return get_tree_node_data(datatemp);
	}
	if(precedes(key,get_tree_node_key(*curr)))
		return remove_tree_node(&(*curr)->left,key,precedes);
	if(!precedes(key,get_tree_node_key(*curr)))
		return remove_tree_node(&(*curr)->right,key,precedes);
	*/
	struct tree_node_t *temp;
	void *data;
	if(precedes(key,get_tree_node_key(*curr))&&get_left(*curr)!=NULL) {
		temp=get_left(*curr);
		data = remove_tree_node(&temp,key,precedes);
		set_left(*curr,temp);
		return data;
	}
	if(precedes(get_tree_node_key(*curr),key)&&get_right(*curr)!=NULL) {
		temp=get_right(*curr);
		data = remove_tree_node(&temp,key,precedes);
		set_right(*curr,temp);
		return data;
	}

	data=get_tree_node_data(*curr);

	if(get_tree_node_key(*curr)==key) {
		if(get_left(*curr)==NULL&&get_right(*curr)==NULL) {
			data=get_tree_node_data(*curr);
			free(*curr);
			*curr=NULL;
			return data;
		}
		if(get_left(*curr)!=NULL&&get_right(*curr)!=NULL) {
			struct tree_node_t *successor = tree_find_successor(*curr, key, precedes);
			temp = get_right(*curr);
			remove_tree_node(&temp, get_tree_node_key(successor), precedes);
			set_tree_node_data(*curr, get_tree_node_data(successor));
			set_tree_node_key(*curr, get_tree_node_key(successor));
			set_right(*curr, temp);
			return data;
		}

		if(get_left(*curr)==NULL) {
			temp=get_right(*curr);
			data=get_tree_node_data(*curr);
			free(*curr);
			*curr=temp;
			return data;
		}

		if(get_right(*curr)==NULL) {
			temp=get_left(*curr);
			data=get_tree_node_data(*curr);
			free(*curr);
			*curr=temp;
			return data;
		}
	}
	return NULL;
}

// NB : Utiliser la fonction récursive remove_tree_node.
void * tree_remove(struct tree_t * T, void * key, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	struct tree_node_t *root = get_root(T);
	decrease_tree_size(T);
	return remove_tree_node(&root,key,precedes);
}