#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DIFF 1e-10

#define START 62
#define END 64
#define INTERSECTION 67
#define SMALLER 109
#define BIGGER_OR_SAME 111

typedef struct point {

    double x;
    double y;

    int segment_number;
    int segment_number_for_intersection;
    int type;

} point;

typedef struct segment {

    point *start_point;
    point *end_point;

} segment;

typedef struct intersected_pairs {
    int first_num;
    int second_num;
} intersected_pairs;

point* create_point(int number, int number2, int type, double x, double y) {

    point *new;

    new = (point*) malloc(sizeof(point));
    
    new->segment_number = number;
    new->segment_number_for_intersection = number2;
    new->type = type;
    new->x = x;
    new->y = y;

    return new;

}

int compare_two_points(point *first_point, point *second_point) {

    int p1, p2;

    if (fabs(first_point->x - second_point->x) > DIFF) {
        return (first_point->x < second_point->x) ? SMALLER : BIGGER_OR_SAME;
    }

    if (fabs(first_point->y - second_point->y) > DIFF) {
        return (first_point->y < second_point->y) ? SMALLER : BIGGER_OR_SAME;
    }

    p1 = (first_point->type == END) ? 1 : ((first_point->type == INTERSECTION) ? 2: 3);
    p2 = (second_point->type == END) ? 1 : ((second_point->type == INTERSECTION) ? 2: 3); 

    return (p1 < p2) ? SMALLER : BIGGER_OR_SAME;

}

double double_min(double val1, double val2) {
    return val1>val2 ? val2: val1;
}

double double_max(double val1, double val2) {
    return val1<val2 ? val2: val1;
}

int int_min(int value1, int value2) {
    return value1>value2 ? value2: value1;
}

int int_max(int value1, int value2) {
    return value1<value2 ? value2: value1;
}

double direction(double p1_x, double p1_y, double p2_x, double p2_y, double p3_x, double p3_y) {
    
    double vector_from_p1_to_p2_x, vector_from_p1_to_p2_y;
    double vector_from_p1_to_p3_x, vector_from_p1_to_p3_y;

    vector_from_p1_to_p2_x = p2_x - p1_x;
    vector_from_p1_to_p2_y = p2_y - p1_y;

    vector_from_p1_to_p3_x = p3_x - p1_x;
    vector_from_p1_to_p3_y = p3_y - p1_y;

    return vector_from_p1_to_p2_x*vector_from_p1_to_p3_y - vector_from_p1_to_p2_y*vector_from_p1_to_p3_x;

}

int on_segment(double p1_x, double p1_y, double p2_x, double p2_y, double p3_x, double p3_y) {
    return (double_min(p1_x, p2_x) <= p3_x) && (p3_x <= double_max(p1_x, p2_x)) && (double_min(p1_y, p2_y) <= p3_y) && (p3_y <= double_max(p1_y, p2_y));
}


int does_segments_intersect(double first_segment_start_x, double first_segment_start_y, double first_segment_end_x, double first_segment_end_y, double second_segment_start_x, double second_segment_start_y, double second_segment_end_x, double second_segment_end_y) {

    double d1, d2, d3, d4;

    d1 = direction(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_start_x, first_segment_start_y);
    d2 = direction(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_end_x, first_segment_end_y);
    d3 = direction(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_start_x, second_segment_start_y);
    d4 = direction(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_end_x, second_segment_end_y);


    if (((d1 > DIFF && d2 < -DIFF) || (d1 < -DIFF && d2 > DIFF)) && ((d3 > DIFF && d4 < -DIFF) || (d3 < -DIFF && d4 > DIFF))) {
        return 1;
    } else if (fabs(d1) < DIFF && on_segment(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_start_x, first_segment_start_y)) {
        return 1;
    } else if (fabs(d2) < DIFF && on_segment(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_end_x, first_segment_end_y)) {
        return 1;
    } else if (fabs(d3) < DIFF && on_segment(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_start_x, second_segment_start_y)) {
        return 1;
    } else if (fabs(d4) < DIFF && on_segment(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_end_x, second_segment_end_y)) {
        return 1;
    } else {
        return 0;
    }


}

int calculate_intersection_point(point *intersection_point, double first_segment_start_x, double first_segment_start_y, double first_segment_end_x, double first_segment_end_y, double second_segment_start_x, double second_segment_start_y, double second_segment_end_x, double second_segment_end_y) {
    
    double A1, B1, C1;
    double A2, B2, C2;
    double determinant;

    A1 = first_segment_end_y - first_segment_start_y;
    B1 = first_segment_start_x - first_segment_end_x;
    C1 = A1*first_segment_start_x + B1*first_segment_start_y;

    A2 = second_segment_end_y - second_segment_start_y;
    B2 = second_segment_start_x - second_segment_end_x;
    C2 = A2*second_segment_start_x + B2*second_segment_start_y;

    determinant = A1*B2 - A2*B1;

    if (fabs(determinant) < DIFF) return 0;

    intersection_point->x = (B2*C1 - B1*C2) / determinant;
    intersection_point->y = (A1*C2 - A2*C1) / determinant;

    return 1;

}

typedef struct avl_tree_node {

    int segment_number;
    int height;

    point *start_point;
    point *end_point;

    struct avl_tree_node *parent;
    struct avl_tree_node *left;
    struct avl_tree_node *right;

} avl_tree_node;

avl_tree_node* create_avl_tree_node(int segment_number, point *start_point, point *end_point) {

    avl_tree_node *new;

    new = (avl_tree_node*) malloc(sizeof(avl_tree_node));

    new->segment_number = segment_number;
    new->start_point = start_point;
    new->end_point = end_point;
    new->left = NULL;
    new->right = NULL;
    new->height = 1;

    return new;

}

int get_height(avl_tree_node *node) {
    
    if (node == NULL) return 0;

    return node->height;
}

int get_diff_between_heights_between_left_and_right(avl_tree_node *node) {

    if (node == NULL) return 0;

    return get_height(node->left) - get_height(node->right);

}

avl_tree_node* right_rotation(avl_tree_node *node) {

    avl_tree_node *node_left_child, *node_left_right_grandchild;

    node_left_child = node->left;
    node_left_right_grandchild = node_left_child->right;

    node_left_child->right = node;
    node->left = node_left_right_grandchild;

    node_left_child->parent = node->parent;
    node->parent = node_left_child;
    if (node_left_right_grandchild != NULL) node_left_right_grandchild->parent = node;

    node->height = int_max(get_height(node->left), get_height(node->right)) + 1;
    node_left_child->height = int_max(get_height(node_left_child->left), get_height(node_left_child->right)) + 1;

    return node_left_child;

}

avl_tree_node* left_rotation(avl_tree_node *node) {

    avl_tree_node *node_right_child, *node_right_left_grandchild;

    node_right_child = node->right;
    node_right_left_grandchild = node_right_child->left;

    node_right_child->left = node;
    node->right = node_right_left_grandchild;

    node_right_child->parent = node->parent;
    node->parent = node_right_child;
    if (node_right_left_grandchild != NULL) node_right_left_grandchild->parent = node;

    node->height = int_max(get_height(node->left), get_height(node->right)) + 1;
    node_right_child->height = int_max(get_height(node_right_child->left), get_height(node_right_child->right)) + 1;

    return node_right_child;

}

double get_y_of_intersection_with_sweeping_line(avl_tree_node *node, double current_sweeping_line_x) {

    if (fabs(node->end_point->x - node->start_point->x) < DIFF) return node->start_point->y;

    return node->start_point->y + ((current_sweeping_line_x - node->start_point->x)*(node->end_point->y - node->start_point->y) / (node->end_point->x - node->start_point->x));

}

int compare_avl_nodes(avl_tree_node *first_node, avl_tree_node *second_node, double current_sweeping_line_x) {

    double first_y, second_y;
    
    first_y = get_y_of_intersection_with_sweeping_line(first_node, current_sweeping_line_x);
    second_y = get_y_of_intersection_with_sweeping_line(second_node, current_sweeping_line_x);

    if (fabs(first_y - second_y) < DIFF) {
        
        if (first_node->segment_number < second_node->segment_number) return SMALLER;

        return BIGGER_OR_SAME;
    }

    if (first_y < second_y) return SMALLER;

    return BIGGER_OR_SAME;

}

avl_tree_node* get_min_node(avl_tree_node *node) {

    if (node == NULL) return NULL;
    while (node->left != NULL) node = node->left;
    return node;

}

avl_tree_node* get_max_node(avl_tree_node *node) {

    if (node == NULL) return NULL;
    while (node->right != NULL) node = node->right;
    return node;
}

avl_tree_node* insert_to_avl_tree(avl_tree_node *parent, avl_tree_node *node, avl_tree_node *node_to_insert, double current_sweeping_line_x) {

    int DIFF_between_heights;

    if (node == NULL) {
        node_to_insert->parent = parent;
        return node_to_insert;
    }

    if (compare_avl_nodes(node_to_insert, node, current_sweeping_line_x) == SMALLER) {
        node->left = insert_to_avl_tree(node, node->left, node_to_insert, current_sweeping_line_x);
    } else {
        node->right = insert_to_avl_tree(node, node->right, node_to_insert, current_sweeping_line_x);
    }

    node->height = int_max(get_height(node->left), get_height(node->right)) + 1;

    DIFF_between_heights = get_diff_between_heights_between_left_and_right(node);

    if (DIFF_between_heights > 1 && get_diff_between_heights_between_left_and_right(node->left) >= 0) return right_rotation(node);

    if (DIFF_between_heights > 1 && get_diff_between_heights_between_left_and_right(node->left) < 0) {

        node->left = left_rotation(node->left);
        return right_rotation(node);

    }

    if (DIFF_between_heights < -1 && get_diff_between_heights_between_left_and_right(node->right) <= 0) return left_rotation(node);

    if (DIFF_between_heights < -1 && get_diff_between_heights_between_left_and_right(node->right) > 0) {

        node->right = right_rotation(node->right);
        return left_rotation(node);

    }

    return node;


}

avl_tree_node* remove_from_avl_tree(segment **segments, avl_tree_node *node, int target_segment_number, double current_sweeping_line_x) {

    avl_tree_node tmp, *another_tmp;
    avl_tree_node *node_to_free;

    int diff_between_heights;

    if (node == NULL) return NULL;


    tmp.segment_number = target_segment_number;
    tmp.start_point = segments[target_segment_number-1]->start_point;
    tmp.end_point = segments[target_segment_number-1]->end_point;

    if (target_segment_number != node->segment_number) {
        if (compare_avl_nodes(&tmp, node, current_sweeping_line_x) == SMALLER) {
            node->left = remove_from_avl_tree(segments, node->left, target_segment_number, current_sweeping_line_x);
        } else {
            node->right = remove_from_avl_tree(segments, node->right, target_segment_number, current_sweeping_line_x);
        }

    } else {
        if ((node->left == NULL) || (node->right == NULL)) {
            another_tmp = node->left ? node->left : node->right;

            if (another_tmp == NULL) { 
                free(node);
                node = NULL;

            } else { 
                another_tmp->parent = node->parent;
                node_to_free = node;
                node = another_tmp;
                free(node_to_free);
            }
        } else {
            another_tmp = get_min_node(node->right);

            node->segment_number = another_tmp->segment_number;
            node->start_point = another_tmp->start_point;
            node->end_point = another_tmp->end_point;

            node->right = remove_from_avl_tree(segments, node->right, another_tmp->segment_number, current_sweeping_line_x);
        }
    } 

    if (node == NULL) return NULL;

    node->height = int_max(get_height(node->left), get_height(node->right)) + 1;
    diff_between_heights = get_diff_between_heights_between_left_and_right(node);

    if (diff_between_heights > 1 && get_diff_between_heights_between_left_and_right(node->left) >= 0)
        return right_rotation(node);

    if (diff_between_heights > 1 && get_diff_between_heights_between_left_and_right(node->left) < 0) {
        node->left = left_rotation(node->left);
        return right_rotation(node);
    }

    if (diff_between_heights < -1 && get_diff_between_heights_between_left_and_right(node->right) <= 0)
        return left_rotation(node);

    if (diff_between_heights < -1 && get_diff_between_heights_between_left_and_right(node->right) > 0) {
        node->right = right_rotation(node->right);
        return left_rotation(node);
    }

    return node;

}

avl_tree_node* get_upper_neighbor(avl_tree_node *node) {

    avl_tree_node *tmp;

    if (node == NULL) return NULL;

    if (node->right != NULL) {
        tmp = get_min_node(node->right);
        return tmp;
    }

    tmp = node->parent;

    while (tmp != NULL && node == tmp->right) {
        node = tmp;
        tmp = tmp->parent;
    }

    return tmp;

}

avl_tree_node* get_bottom_neighbor(avl_tree_node *node) {


    avl_tree_node *tmp;
    if (node == NULL) return NULL;
    if (node->left != NULL) return get_max_node(node->left);

    tmp = node->parent;
    while (tmp != NULL && node == tmp->left) {
        node = tmp;
        tmp = tmp->parent;
    }
    return tmp;

}

typedef struct heap_box {
    
    point **array;
    int size;
    int capacity;
    
} heap_box;


heap_box *create_heap(int capacity) {
    heap_box *heap = (heap_box*) malloc(sizeof(heap_box));
    
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (point**) calloc(capacity, sizeof(point*));
    
    return heap;
}

void swap(point **a, point **b) {
    point *another_tmp = *a;
    *a = *b;
    *b = another_tmp;
}

void sift_down(heap_box *heap, int i) {
    
    int smallest = i;
    int left = 2*i+1;
    int right = 2*i+2;

    if (left < heap->size && compare_two_points(heap->array[left], heap->array[smallest]) == SMALLER) {
        smallest = left;
    }

    if (right < heap->size && compare_two_points(heap->array[right], heap->array[smallest]) == SMALLER) {
        smallest = right;
    }

    if (smallest != i){
        swap(&heap->array[i], &heap->array[smallest]);
        sift_down(heap, smallest);
    }
}

void sift_up(heap_box *heap, int i) {

    while (i != 0 && compare_two_points(heap->array[(i-1)/2], heap->array[i]) == BIGGER_OR_SAME) {
            swap(&heap->array[i], &heap->array[(i-1)/2]);
            i = (i-1) / 2;
    }
}

void insert_to_heap(heap_box *heap, point *value) {
    if (heap->size == heap->capacity) {
    } else {
        heap->size++;
        int i = heap->size - 1;
        heap->array[i] = value;

        sift_up(heap, i);

        
    }
}

point* view_min(heap_box *heap) {
    if (heap->size <= 0) {
        printf("CANNOT\n");

    } else {
        return heap->array[0];

    }
}

point* get_min(heap_box *heap) {
    point *result;

    if (heap->size <= 0) {
        printf("CANNOT\n");

    } else if (heap->size == 1) {
        heap->size--;  
        return heap->array[0];

    } else {

        result = heap->array[0];
        heap->array[0] = heap->array[heap->size - 1];
        heap->size--;
        sift_down(heap, 0);
        return result;

    }

}

int is_duplicate(heap_box *points, int first_segment_number, int second_segment_number) {
    
    int current_first_segment_number, current_second_segment_number;
    int flag = 0;
    int i;

    for (i=0; i<points->size && !flag; i++) {
        if (points->array[i]->type == INTERSECTION) {
            current_first_segment_number = points->array[i]->segment_number;
            current_second_segment_number = points->array[i]->segment_number_for_intersection;

            flag = flag || ((current_first_segment_number == first_segment_number && current_second_segment_number == second_segment_number) || (current_first_segment_number == second_segment_number && current_second_segment_number == first_segment_number));

        }
    }

    return flag;
}

void check_and_add_intersection(avl_tree_node *first_node, avl_tree_node *second_node, heap_box *points, double current_sweeping_line_x) {

    point *intersection_point;
    point *tmp;

    double intersection_x, intersection_y;

    int result;

    intersection_point = (point*) malloc(sizeof(point));

    if (first_node == NULL || second_node == NULL || first_node == second_node) return;

    if (first_node->segment_number == second_node->segment_number) return;

    if (does_segments_intersect(first_node->start_point->x, first_node->start_point->y, first_node->end_point->x, first_node->end_point->y, second_node->start_point->x, second_node->start_point->y, second_node->end_point->x, second_node->end_point->y)) {
        result = calculate_intersection_point(intersection_point, first_node->start_point->x, first_node->start_point->y, first_node->end_point->x, first_node->end_point->y, second_node->start_point->x, second_node->start_point->y, second_node->end_point->x, second_node->end_point->y);
        if (result && intersection_point->x > current_sweeping_line_x) {
            if (!is_duplicate(points, first_node->segment_number, second_node->segment_number)) {

                tmp = create_point(first_node->segment_number, second_node->segment_number, INTERSECTION, intersection_point->x, intersection_point->y);
                insert_to_heap(points, tmp);

            }

        }
    }

}

avl_tree_node* find_node_in_avl(avl_tree_node *node, int target_segment_number, double current_sweeping_line_x, segment **segments) {
    
    avl_tree_node tmp;
    
    if (node == NULL) return NULL;
    if (node->segment_number == target_segment_number) return node;


    tmp.segment_number = target_segment_number;
    tmp.start_point = segments[target_segment_number - 1]->start_point;
    tmp.end_point = segments[target_segment_number - 1]->end_point;

    if (compare_avl_nodes(&tmp, node, current_sweeping_line_x) == SMALLER) {
        return find_node_in_avl(node->left, target_segment_number, current_sweeping_line_x, segments);
    } else {
        return find_node_in_avl(node->right, target_segment_number, current_sweeping_line_x, segments);
    }
}

void process_point(avl_tree_node **node, heap_box *points, segment **segments, point *current_point, intersected_pairs **pairs, int *count_of_pairs) {

    point *end_point;

    avl_tree_node *upper_neighbor, *bottom_neighbor;
    avl_tree_node *first_node_in_intersection, *second_node_in_intersection;
    avl_tree_node *higher_node, *lower_node;
    avl_tree_node *new_node, *node_to_remove;
    avl_tree_node *first_new_node, *second_new_node;

    int first_segment_number, second_segment_number;

    double current_sweeping_line_x;

    current_sweeping_line_x = current_point->x;

    if (current_point->type == START) {

        end_point = segments[current_point->segment_number - 1]->end_point;

        new_node = create_avl_tree_node(current_point->segment_number, current_point, end_point);

        *node = insert_to_avl_tree(NULL, *node, new_node, current_sweeping_line_x+DIFF*2);

        upper_neighbor = get_upper_neighbor(new_node);
        bottom_neighbor = get_bottom_neighbor(new_node);

        check_and_add_intersection(new_node, upper_neighbor, points, current_sweeping_line_x);
        check_and_add_intersection(new_node, bottom_neighbor, points, current_sweeping_line_x);

    } else if (current_point->type == END) {

        node_to_remove = find_node_in_avl(*node, current_point->segment_number, current_sweeping_line_x-DIFF*2, segments);
        if (node_to_remove != NULL) {
            upper_neighbor = get_upper_neighbor(node_to_remove);
            bottom_neighbor = get_bottom_neighbor(node_to_remove);

            first_segment_number = (upper_neighbor == NULL) ? -1: upper_neighbor->segment_number;
            second_segment_number = (bottom_neighbor == NULL) ? -1: bottom_neighbor->segment_number;
            
            *node = remove_from_avl_tree(segments, *node, current_point->segment_number, current_sweeping_line_x-DIFF*2);

            upper_neighbor = (first_segment_number != -1) ? find_node_in_avl(*node, first_segment_number, current_sweeping_line_x, segments): NULL;
            bottom_neighbor = (second_segment_number != -1) ? find_node_in_avl(*node, second_segment_number, current_sweeping_line_x, segments): NULL;

            check_and_add_intersection(upper_neighbor, bottom_neighbor, points, current_sweeping_line_x);
        }
        
    } else if (current_point->type == INTERSECTION) {

        first_node_in_intersection = find_node_in_avl(*node, current_point->segment_number, current_sweeping_line_x-DIFF*2, segments);
        if (first_node_in_intersection != NULL) {
            first_segment_number = first_node_in_intersection->segment_number;
            *node = remove_from_avl_tree(segments, *node, first_segment_number, current_sweeping_line_x-DIFF*2);
        }

        second_node_in_intersection = find_node_in_avl(*node, current_point->segment_number_for_intersection, current_sweeping_line_x-DIFF*2, segments);
        if (second_node_in_intersection != NULL) {
            second_segment_number = second_node_in_intersection->segment_number;
            *node = remove_from_avl_tree(segments, *node, second_segment_number, current_sweeping_line_x-DIFF*2);
        }

        if (first_node_in_intersection != NULL && second_node_in_intersection != NULL) {

            first_new_node = create_avl_tree_node(first_segment_number, segments[first_segment_number-1]->start_point, segments[first_segment_number-1]->end_point);
            *node = insert_to_avl_tree(NULL, *node, first_new_node, current_sweeping_line_x+DIFF*2);
            
            second_new_node = create_avl_tree_node(second_segment_number, segments[second_segment_number-1]->start_point, segments[second_segment_number-1]->end_point);
            *node = insert_to_avl_tree(NULL, *node, second_new_node, current_sweeping_line_x+DIFF*2);

            if (compare_avl_nodes(first_new_node, second_new_node, current_sweeping_line_x+DIFF*2) == SMALLER) {

                higher_node = second_new_node;
                lower_node = first_new_node;

            } else {

                higher_node = first_new_node;
                lower_node = second_new_node;

            }

            upper_neighbor = get_upper_neighbor(higher_node);
            bottom_neighbor = get_bottom_neighbor(lower_node);

            check_and_add_intersection(higher_node, upper_neighbor, points, current_sweeping_line_x);
            check_and_add_intersection(lower_node, bottom_neighbor, points, current_sweeping_line_x);

            pairs[*count_of_pairs] = (intersected_pairs*) malloc(sizeof(intersected_pairs));
            pairs[*count_of_pairs]->first_num = int_min(first_segment_number, second_segment_number);
            pairs[*count_of_pairs]->second_num = int_max(first_segment_number, second_segment_number);

            (*count_of_pairs) = (*count_of_pairs) + 1;

        }
    }
        

}

void get_intersected_segments(heap_box *points, avl_tree_node **status, segment **segments, intersected_pairs **pairs, int *count_of_pairs) {

    point *current_point;

    while (points->size > 0) {
        current_point = get_min(points);
        process_point(status, points, segments, current_point, pairs, count_of_pairs);
    }

}

int comparator_for_built_in_qsort(const void *first_pair, const void *second_pair) {

    intersected_pairs *p1 = *(intersected_pairs**)first_pair;
    intersected_pairs *p2 = *(intersected_pairs**)second_pair;

    if (p1->first_num != p2->first_num) {
        return p1->first_num - p2->first_num;
    } 

    return p1->second_num - p2->second_num;

}

int main(void) {

    int count_of_segments;
    int count_of_pairs = 0;
    int current_number;
    int i;

    double current_start_x, current_start_y;
    double current_end_x, current_end_y;

    intersected_pairs **pairs;

    point *current_start_point, *current_end_point;

    heap_box *points;
    
    avl_tree_node *current_active_segments;

    segment **segments;

    scanf("%d", &count_of_segments);

    points = (heap_box*) create_heap(count_of_segments*count_of_segments);
    segments = (segment**) calloc(count_of_segments*5, sizeof(segment*));
    pairs = (intersected_pairs**) calloc(count_of_segments*count_of_segments, sizeof(intersected_pairs*));
    current_active_segments = NULL;

    for (i=0; i<count_of_segments; i++) {

        scanf("%d %lf %lf %lf %lf", &current_number, &current_start_x, &current_start_y, &current_end_x, &current_end_y);

        current_start_point = create_point(current_number, -1, START, current_start_x, current_start_y);
        current_end_point = create_point(current_number, -1, END, current_end_x, current_end_y);

        insert_to_heap(points, current_start_point);
        insert_to_heap(points, current_end_point);

        segments[current_number-1] = (segment*) malloc(sizeof(segment));
        segments[current_number-1]->start_point = current_start_point;
        segments[current_number-1]->end_point = current_end_point;

    }

    get_intersected_segments(points, &current_active_segments, segments, pairs, &count_of_pairs);
    qsort(pairs, count_of_pairs, sizeof(intersected_pairs*), comparator_for_built_in_qsort);

    for (i=0; i<count_of_pairs; i++) {
        printf("%d %d\n", pairs[i]->first_num, pairs[i]->second_num);
    }

    for (i=0; i<count_of_pairs; i++) free(pairs[i]);
    for (i=0; i<count_of_segments*5; i++) {
        if (segments[i] != NULL) free(segments[i]);
    }
    free(segments);
    free(pairs);
    free(points);
    

    return 0;
}