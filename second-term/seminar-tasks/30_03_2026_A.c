#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define DIFF 1e-9
#define M2_TO_CM2 10000
#define START 11
#define END 12


typedef struct point_of_projection {

    int type_of_point;
    int belongs_to_rectangle_number; 
    double ordinate;

} point_of_projection;

typedef struct rectangle {

    double left_bottom_x;
    double left_bottom_y;

    double right_top_x;
    double right_top_y;

} rectangle;

double double_min(double val1, double val2) {
    return val1>val2 ? val2: val1;
}

double double_max(double val1, double val2) {
    return val1<val2 ? val2: val1;
}


point_of_projection* create_point_of_projection(int type, double y, int rectangle_number) {

    point_of_projection *new;

    new = (point_of_projection*) malloc(sizeof(point_of_projection));
    new->belongs_to_rectangle_number = rectangle_number;
    new->type_of_point = type;
    new->ordinate = y;

    return new;

}

rectangle* create_rectangle(double l_b_x, double l_b_y, double r_t_x, double r_t_y) {
    rectangle *new;

    new = (rectangle*) malloc(sizeof(rectangle));
    new->left_bottom_x = l_b_x;
    new->left_bottom_y = l_b_y;
    new->right_top_x = r_t_x;
    new->right_top_y = r_t_y;

    return new;
}

double calculate_square(double l_b_x, double l_b_y, double r_t_x, double r_t_y) {
    return (r_t_y - l_b_y)*(r_t_x - l_b_x);
}

double calculate_intersection_square(rectangle *first_rectangle, rectangle *second_rectangle) {

    double left, right;
    double bottom, top;
    double width, height;

    left = double_max(first_rectangle->left_bottom_x, second_rectangle->left_bottom_x);
    top = double_min(first_rectangle->right_top_y, second_rectangle->right_top_y);
    right = double_min(first_rectangle->right_top_x, second_rectangle->right_top_x);
    bottom = double_max(first_rectangle->left_bottom_y, second_rectangle->left_bottom_y);

    width = right - left;
    height = top - bottom;

    if (width < 0 || height < 0) return 0;

    return width*height;


}



int comparator_for_built_in_qsort(const void *first_point, const void *second_point) {

    point_of_projection *p1 = *(point_of_projection**)first_point;
    point_of_projection *p2 = *(point_of_projection**)second_point;

    if (fabs(p1->ordinate - p2->ordinate) > DIFF) {
        return p1->ordinate - p2->ordinate;
    } 

    return (p1->type_of_point == END) ? -1 : 1;

}

double find_projection_intersections_and_additional_square(rectangle **rectangles, rectangle **rectangles_and_stipes, point_of_projection **points, int *active_rectangles, int *count_of_rectangles_and_stripes, int count_of_points, int count_of_rectangles) {
    
    double total_additional_square = 0.0;
    double current_square;

    double new_l_b_x, new_l_b_y;
    double new_r_t_x, new_r_t_y;

    int current_point_number;
    int i, j;

    for (i=0; i<count_of_points; i++) {

        current_point_number = points[i]->belongs_to_rectangle_number; 

        switch (points[i]->type_of_point) {

            case START:
                active_rectangles[current_point_number] = 1;
                break;

            case END:

                for (j=0; j<count_of_rectangles; j++) {

                    if (active_rectangles[j] == 1 && j != current_point_number) {

                        new_l_b_x = double_min(rectangles[j]->right_top_x, rectangles[current_point_number]->right_top_x);
                        new_l_b_y = double_max(rectangles[j]->left_bottom_y, rectangles[current_point_number]->left_bottom_y);
                        new_r_t_x = double_max(rectangles[j]->left_bottom_x, rectangles[current_point_number]->left_bottom_x);
                        new_r_t_y = double_min(rectangles[j]->right_top_y, rectangles[current_point_number]->right_top_y);

                        rectangles_and_stipes[(*count_of_rectangles_and_stripes)] = create_rectangle(double_min(new_l_b_x, new_r_t_x), new_l_b_y, double_max(new_r_t_x, new_l_b_x), new_r_t_y);

                        (*count_of_rectangles_and_stripes) = (*count_of_rectangles_and_stripes) + 1;

                    }

                }

                active_rectangles[current_point_number] = 0;
                break;
            
            default:
                break;
        }

    }

    return total_additional_square;
}

int main(void) {

    rectangle **rectangles;
    rectangle **rectangles_and_stripes;

    point_of_projection **points;

    double current_left_bottom_x, current_left_bottom_y;
    double current_right_top_x, current_right_top_y;
    double horizontal_size, vertical_size;
    double square_plus, square_minus;
    double total_square = 0.0;

    int *current_active_rectangles;
    int count_of_rectangles;
    int count_of_rectangles_and_stripes;
    int count_of_projection_points = 0;
    int i,j;

    scanf("%d", &count_of_rectangles);

    count_of_rectangles_and_stripes = count_of_rectangles;

    rectangles = (rectangle**) calloc(count_of_rectangles, sizeof(rectangle*));
    rectangles_and_stripes = (rectangle**) calloc(count_of_rectangles*count_of_rectangles, sizeof(rectangle*));
    points = (point_of_projection**) calloc(count_of_rectangles*2, sizeof(point_of_projection*));
    current_active_rectangles = (int*) calloc(count_of_rectangles, sizeof(int));

    for (i=0; i<count_of_rectangles; i++) {
        
        scanf("%lf %lf %lf %lf", &current_left_bottom_x, &current_left_bottom_y, &horizontal_size, &vertical_size);
        current_right_top_x = current_left_bottom_x+horizontal_size;
        current_right_top_y = current_left_bottom_y+vertical_size;

        rectangles[i] = create_rectangle(current_left_bottom_x, current_left_bottom_y, current_right_top_x, current_right_top_y);
        rectangles_and_stripes[i] = rectangles[i];

        points[count_of_projection_points] = create_point_of_projection(START, current_left_bottom_y, i);
        count_of_projection_points++;
        points[count_of_projection_points] = create_point_of_projection(END, current_right_top_y, i);
        count_of_projection_points++;

    }

    qsort(points, count_of_projection_points, sizeof(point_of_projection*), comparator_for_built_in_qsort);

    find_projection_intersections_and_additional_square(rectangles, rectangles_and_stripes, points, current_active_rectangles, &count_of_rectangles_and_stripes, count_of_projection_points, count_of_rectangles);
    
    for (i=0; i<count_of_rectangles_and_stripes; i++) {
        square_plus = calculate_square(rectangles_and_stripes[i]->left_bottom_x, rectangles_and_stripes[i]->left_bottom_y, rectangles_and_stripes[i]->right_top_x, rectangles_and_stripes[i]->right_top_y);
        total_square += fabs(square_plus);

    }


    for (i=0; i<count_of_rectangles_and_stripes; i++) {
        for (j=i+1; j<count_of_rectangles_and_stripes; j++) {
            square_minus = calculate_intersection_square(rectangles_and_stripes[i], rectangles_and_stripes[j]);
            total_square -= square_minus;
        }
    }

    printf("%lf", total_square/M2_TO_CM2);

    for (i=0; i<count_of_rectangles; i++) free(rectangles[i]);
    for (i=0; i<count_of_projection_points; i++) free(points[i]);
    free(points);
    free(current_active_rectangles);
    free(rectangles);

    return 0;
}