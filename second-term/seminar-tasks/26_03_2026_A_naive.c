#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define diff 1e-6

typedef struct segment {

    int number;

    double start_x;
    double start_y;

    double end_x;
    double end_y;

} segment;

double min(double val1, double val2) {
    return val1>val2 ? val2: val1;
}

double max(double val1, double val2) {
    return val1<val2 ? val2: val1;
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
    return (min(p1_x, p2_x) <= p3_x) && (p3_x <= max(p1_x, p2_x)) && (min(p1_y, p2_y) <= p3_y) && (p3_y <= max(p1_y, p2_y));
}


int does_segments_intersect(double first_segment_start_x, double first_segment_start_y, double first_segment_end_x, double first_segment_end_y, double second_segment_start_x, double second_segment_start_y, double second_segment_end_x, double second_segment_end_y) {

    double d1, d2, d3, d4;

    d1 = direction(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_start_x, first_segment_start_y);
    d2 = direction(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_end_x, first_segment_end_y);
    d3 = direction(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_start_x, second_segment_start_y);
    d4 = direction(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_end_x, second_segment_end_y);

    if (((d1 > diff && d2 < -diff) || (d1 < -diff && d2 > diff)) && ((d3 > diff && d4 < -diff) || (d3 < -diff && d4 > diff))) {
        return 1;
    } else if (fabs(d1) < diff && on_segment(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_start_x, first_segment_start_y)) {
        return 1;
    } else if (fabs(d2) < diff && on_segment(second_segment_start_x, second_segment_start_y, second_segment_end_x, second_segment_end_y, first_segment_end_x, first_segment_end_y)) {
        return 1;
    } else if (fabs(d3) < diff && on_segment(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_start_x, second_segment_start_y)) {
        return 1;
    } else if (fabs(d4) < diff && on_segment(first_segment_start_x, first_segment_start_y, first_segment_end_x, first_segment_end_y, second_segment_end_x, second_segment_end_y)) {
        return 1;
    } else {
        return 0;
    }


}


segment* create_segment(int number, double start_x, double start_y, double end_x, double end_y) {

    segment *new;

    new = (segment*) malloc(sizeof(segment));
    new->number = number;
    new->start_x = start_x;
    new->start_y = start_y;
    new->end_x = end_x;
    new->end_y = end_y;

    return new;

}

void print_intersecting_pairs(segment **segments, int count_of_segments) {

    int i, j;

    for (i=0; i<count_of_segments; i++) {
        for (j=i+1; j<count_of_segments; j++) {
            if (does_segments_intersect(segments[i]->start_x, segments[i]->start_y, segments[i]->end_x, segments[i]->end_y, segments[j]->start_x, segments[j]->start_y, segments[j]->end_x, segments[j]->end_y)) {
                printf("%d %d\n", i+1, j+1);
            }
        }
    }

}

int main(void) {

    segment **segments;

    double current_start_x, current_start_y;
    double current_end_x, current_end_y;

    int count_of_segments;
    int current_number;
    int i;

    scanf("%d", &count_of_segments);

    segments = (segment**) calloc(count_of_segments, sizeof(segment*));

    for (i=0; i<count_of_segments; i++) {

        scanf("%d %lf %lf %lf %lf", &current_number, &current_start_x, &current_start_y, &current_end_x, &current_end_y);

        segments[current_number-1] = create_segment(current_number, current_start_x, current_start_y, current_end_x, current_end_y);

    }

    print_intersecting_pairs(segments, count_of_segments);

    for (i=0; i<count_of_segments; i++) free(segments[i]);
    free(segments);


    return 0;
}