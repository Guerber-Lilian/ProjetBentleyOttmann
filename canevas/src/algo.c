#include "algo.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"

// ATTENTION : Pour simplifier vos algorithmes, pensez à comparer les deux points
// de chaque segment à l'aide de la fonction point_precedes et enregistrer le point
// qui précède sur le membre endpoint1 de la struct Segment, tandis que l'autre
// point sur le membre endpoint2 de la struct Segment.
struct list_t * load_segments(const char * input_filename) {
	// Ouvre input car on est sur windows (a voir comment travailler avec linux)
	//char chemin [100];
	//snprintf(chemin,100,"data/%s",input_filename);
	FILE* input  = fopen(input_filename, "r");
	if (input == NULL)
		ShowMessage("input n'existe pas. Impossible de travailler avec.", 1);

	struct list_t *segments = new_list();

	long long int R1_x, R1_y, R2_x, R2_y, R3_x, R3_y, R4_x, R4_y;

	while (fscanf(input, "%lld/%lld,%lld/%lld %lld/%lld,%lld/%lld\n", &R1_x, &R1_y, &R2_x, &R2_y, &R3_x, &R3_y, &R4_x, &R4_y) != EOF) {
		struct Rational R1; set_numerator(&R1, R1_x); set_denominator(&R1, R1_y);
		struct Rational R2; set_numerator(&R2, R2_x); set_denominator(&R2, R2_y);
		struct Rational R3; set_numerator(&R3, R3_x); set_denominator(&R3, R3_y);
		struct Rational R4; set_numerator(&R4, R4_x); set_denominator(&R4, R4_y);

		struct Point *P1 = new_point(R1,R2);
		struct Point *P2 = new_point(R3,R4);
		struct Segment *S;
		if(point_precedes(P1,P2))
			S = new_segment(P1, P2);
		else
			S = new_segment(P2,P1);
		list_insert_last(segments, S);
	}

	fclose(input);
	return segments;
}

void save_intersections(const char * output_filename, const struct list_t * intersections) {
	FILE *output = fopen(output_filename,"w");
	struct list_node_t *temp=get_list_head(intersections);
	while(temp!=NULL) {
		struct Point *point=get_list_node_data(temp);
		fprintf(output,"%lld/%lld,%lld/%lld\n",get_numerator(get_x(point)),get_denominator(get_x(point)),
			get_numerator(get_y(point)),get_denominator(get_y(point)));
		temp=get_successor(temp);
	}
	fclose(output);
}

struct list_t * all_pairs(const struct list_t * segments) {
	assert(segments);
	struct list_t *res =new_list();
	struct list_node_t *temp1 = get_list_head(segments);
	struct list_node_t *temp2 = get_successor(temp1);
	while (temp1!=NULL) {
		temp2=get_successor(temp1);
		while (temp2!=NULL) {
			struct Point *p=get_intersection_point(get_list_node_data(temp1),get_list_node_data(temp2));
			if(p!=NULL)
				list_insert_last(res,p);
			temp2 = get_successor(temp2);
		}
		temp1=get_successor(temp1);
	}
	return res;
}

///////////////////////////////////////////////////////////////////////////////
//////////////////// ALGORITHME DE Bentley-Ottmann ///////////////////////////
///////////////////////////////////////////////////////////////////////////////

/*struct Event * new_event(int type, struct Point * event_point, struct Segment * s1, struct Segment * s2) {
	struct Event *newevent = malloc(sizeof(struct Event));
	newevent->type = type;
	newevent->event_point = event_point;
	newevent->s1 = s1;
	newevent->s2 = s2;

	return newevent;
}

int get_event_type(const struct Event * event) {
	assert(event);
	return event->type;
}

struct Point * get_event_point(const struct Event * event) {
	assert(event);
	return event->event_point;
}

struct Segment * get_event_segment1(const struct Event * event) {
	assert(event);
	// TODO
}

struct Segment * get_event_segment2(const struct Event * event) {
	assert(event);
	// TODO
}

/**
 * Initialise la structure des événements (arbre binaire de recherche) avec les
 * événements connus d'avance (début et fin des segments de la liste
 * \p segments ).
 * Pour rappel, l'arbre est ordonné selon l'ordre impliqué par la fonction
 * point_precedes.
 *
 * @param[in] segments
 * @return l'arbre des événements connus d'avance
 */
/*static struct tree_t * initialize_events(const struct list_t * segments) {
	assert(segments);
	struct tree_t *event_tree = new_tree();

	while(segments != NULL) {
		struct Segment *temp = get_list_head(segments)->data;
		tree_insert(event_tree, temp->endpoint1, new_event(1, temp->endpoint1, temp, NULL), point_precedes);
		tree_insert(event_tree, temp->endpoint2, new_event(2, temp->endpoint2, temp, NULL), point_precedes);
		list_remove_first(segments);
	}

	return event_tree;
}*/

/**
 * Vérifie si les segments \p s1 et \p s2 s'intersectent après la position de
 * l'événement \p event . Si oui et si cette intersection n'est pas détectée
 * auparavant, elle sera ajoutée dans la structure des événements (\p events ),
 * ainsi que dans la liste des intersections (\p intersections ).
 *
 * @param[in] s1
 * @param[in] s2
 * @param[in] event
 * @param[in,out] events
 * @param[in,out] intersections
 */
/*static void test_and_set_intersection(struct Segment * s1, struct Segment * s2, struct Event * event, struct tree_t * events, struct list_t * intersections) {
	assert(s1);
	assert(s2);
	assert(event);
	assert(events);
	assert(intersections);

	struct Point *point_intersection = get_intersection_point(s1, s2);
	if (point_intersection == NULL)
		return;

	if (point_precedes(event->event_point, point_intersection)) {
		tree_insert(events, point_intersection, new_event(0, point_intersection, s1, s2), point_precedes);
		list_insert_first(intersections, point_intersection);
	}
}*/

/**
 * Gestion de l'événement \p event de type intersection.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
/*static void handle_intersection_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}*/

/**
 * Gestion de l'événement \p event de type begin.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
/*static void handle_begin_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}*/

/**
 * Gestion de l'événement \p event de type end.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
/*static void handle_end_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}

struct list_t * BentleyOttmann(const struct list_t * segments) {
	assert(segments);
	// TODO
}*/
