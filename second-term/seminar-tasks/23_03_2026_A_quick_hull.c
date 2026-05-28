#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DIFF 1e-9

typedef struct point {
    double x;
    double y;

} point;

point *pivot_point;

typedef struct stack_node {
    point *point_in_stack; 
    struct stack_node *next;

} stack_node;

void push(stack_node **top_element, point *point_to_push) {
    struct stack_node *new_element_to_push = (stack_node*) malloc(sizeof(stack_node)); 
    
    new_element_to_push->point_in_stack = point_to_push;
    new_element_to_push->next = *top_element;
    (*top_element) = new_element_to_push;
    
}

point* top(stack_node *top_element) {
    return top_element->point_in_stack;
}

void pop(stack_node **top_element) {

    stack_node *tmp = (*top_element);
    if (tmp) {
        (*top_element) = (*top_element)->next;
        free(tmp);
    }
    
}

int rotation_predicate(point *p1, point *p2, point *p3) {

    double value = (p2->x - p1->x)*(p3->y - p1->y) - (p2->y - p1->y)*(p3->x - p1->x);
    
    if (value > DIFF) {
        return 1;
    } else if (value < -DIFF) {
        return -1;
    } else {
        return 0;
    }
}

double point_and_line_distance(point *first_line_point, point *second_line_point, point *just_point) {

    return fabs((just_point->y - first_line_point->y)*(second_line_point->x - first_line_point->x) - (second_line_point->y - first_line_point->y)*(just_point->x - first_line_point->x));

}

void quick_hull(stack_node **hull, point **points, point *first_line_point, point *second_line_point, int count_of_points) {

    double max_distance = 0.0;
    double current_distance;

    int index = -1;
    int i;

    for (i=0; i<count_of_points; i++) {

        current_distance = point_and_line_distance(first_line_point, second_line_point, points[i]);

        if (rotation_predicate(first_line_point, second_line_point, points[i]) == -1 && current_distance > max_distance) {
            max_distance = current_distance;
            index = i;
        }

    }

    if (index >= 0) {

        quick_hull(hull, points, points[index], second_line_point, count_of_points);
        push(hull, points[index]);
        quick_hull(hull, points, first_line_point, points[index], count_of_points);


    }


}

stack_node* quick_hull_outer(point **points, int count_of_points) {

    stack_node *hull = NULL;

    int right_bottom_index, left_top_index;
    int i;

    if (count_of_points < 3) {
        push(&hull, points[0]);
        if (count_of_points == 2) push(&hull, points[1]);
        return hull;
    }

    right_bottom_index = 0;
    left_top_index = 0;


    for (i=0; i<count_of_points; i++) {

        if ((fabs(points[i]->x - points[right_bottom_index]->x) < DIFF && points[i]->y < points[right_bottom_index]->y) || (points[i]->x > points[right_bottom_index]->x)) right_bottom_index = i;

        if ((fabs(points[i]->x - points[left_top_index]->x) < DIFF && points[i]->y > points[left_top_index]->y) || (points[i]->x < points[left_top_index]->x)) left_top_index = i;

    }

    quick_hull(&hull, points, points[left_top_index], points[right_bottom_index], count_of_points);
    push(&hull, points[left_top_index]);
    
    quick_hull(&hull, points, points[right_bottom_index], points[left_top_index], count_of_points);
    push(&hull, points[right_bottom_index]);

    return hull;

}

void put_convex_hull_to_array(stack_node *element, point **hull_array, int *count_of_points_in_hull) {

    stack_node *tmp;

    while (element) {
        hull_array[(*count_of_points_in_hull)] = element->point_in_stack;
        (*count_of_points_in_hull) = (*count_of_points_in_hull) + 1;
        tmp = element;
        element = element->next;
        free(tmp);
    }

}

double get_polar_angle(point *pivot_point, point *point_to_calculate_angle) {
    return -atan2((point_to_calculate_angle->y-pivot_point->y),(pivot_point->x-point_to_calculate_angle->x));
}

double get_squared_dist_to_pivot(point *pivot_point, point *point_to_calc_dist) {
    return pow(pivot_point->x - point_to_calc_dist->x, 2) + pow(pivot_point->y - point_to_calc_dist->y, 2);
}

int qsort_comparator(const void *first_point, const void *second_point) {

    double angle_pivot_first;
    double angle_pivot_second;
    double dist_to_pivot_first;
    double dist_to_pivot_second;

    point *p1 = *(point**)first_point;
    point *p2 = *(point**)second_point;

    angle_pivot_first = get_polar_angle(pivot_point, p1);
    angle_pivot_second = get_polar_angle(pivot_point, p2);
    dist_to_pivot_first = get_squared_dist_to_pivot(pivot_point, p1);
    dist_to_pivot_second = get_squared_dist_to_pivot(pivot_point, p2);

    if (fabs(angle_pivot_first - angle_pivot_second) > DIFF) {
        if (angle_pivot_first < angle_pivot_second) return -1;
        return 1;
    }

    if (dist_to_pivot_first < dist_to_pivot_second) return -1;
    if (dist_to_pivot_second > dist_to_pivot_second) return 1;
    return 0;

}

void correct_traversal(point **hull_array, int count_of_points_in_hull) {

    point *tmp;

    int right_bottom_index = 0;
    int i;

    for (i=0; i<count_of_points_in_hull; i++) {
        if ((fabs(hull_array[i]->x - hull_array[right_bottom_index]->x) < DIFF && hull_array[i]->y < hull_array[right_bottom_index]->y) || (hull_array[i]->x > hull_array[right_bottom_index]->x)) right_bottom_index = i;
    }

    tmp = hull_array[0];
    hull_array[0] = hull_array[right_bottom_index];
    hull_array[right_bottom_index] = tmp;

    pivot_point = hull_array[0];

    qsort(hull_array+1, count_of_points_in_hull-1, sizeof(point*), qsort_comparator);

    for (i=0; i<count_of_points_in_hull; i++) printf("%lf %lf\n", hull_array[i]->x, hull_array[i]->y);


}

int main(void) {

    stack_node *top_stack_point = NULL;

    point **points;
    point **hull_array;

    double current_x, current_y;

    int count_of_points_in_hull = 0;
    int count_of_points;
    int i;

    scanf("%d", &count_of_points);

    if (count_of_points == 0) return 0;

    points = (point**) malloc(count_of_points*sizeof(point*));
    hull_array = (point**) calloc(count_of_points, sizeof(point*));

    for (i=0; i<count_of_points; i++) {
        scanf("%lf %lf", &current_x, &current_y);

        points[i] = (point*) malloc(sizeof(point));
        points[i]->x = current_x;
        points[i]->y = current_y;        

    }

    top_stack_point = quick_hull_outer(points, count_of_points);
    put_convex_hull_to_array(top_stack_point, hull_array, &count_of_points_in_hull);
    correct_traversal(hull_array, count_of_points_in_hull);

    for (i=0; i<count_of_points; i++) free(points[i]);
    free(points);

    return 0;
}