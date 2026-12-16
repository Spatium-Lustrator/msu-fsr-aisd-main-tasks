#include "legendre.hpp"

LegendreException::LegendreException() { message = "Error occured!"; };

const char* LegendreException::what() const noexcept { return message; };

LegendreExceptionDegreeProblem::LegendreExceptionDegreeProblem(int value_max_degree, int value_current_degree) {

    max_degree = value_max_degree;
    current_degree = value_current_degree;

};

const char* LegendreExceptionDegreeProblem::what() const noexcept { return message; };

int LegendreExceptionDegreeProblem::get_current_degree() const { return max_degree; };

int LegendreExceptionDegreeProblem::get_max_degree() const { return current_degree; };

LegendreExceptionMemoryProblem::LegendreExceptionMemoryProblem(int value_max_degree) {

    max_degree = value_max_degree;

};

const char* LegendreExceptionMemoryProblem::what() const noexcept { return message; };

int LegendreExceptionMemoryProblem::get_max_degree() const { return max_degree; };

LegendreExceptionDivisionByZero::LegendreExceptionDivisionByZero(int value_current_degree, double value_previous_value) {

    current_degree = value_current_degree;
    previous_value = value_previous_value;

};

const char* LegendreExceptionDivisionByZero::what() const noexcept { return message; };

int LegendreExceptionDivisionByZero::get_current_degree() const { return current_degree; };

double LegendreExceptionDivisionByZero::get_previous_value() const { return previous_value; };

LegendreExceptionTooFewArgs::LegendreExceptionTooFewArgs(int value_actual_count) {

    actual_count = value_actual_count;
    needed_count = 3;

}; 

const char* LegendreExceptionTooFewArgs::what() const noexcept { return message; };

int LegendreExceptionTooFewArgs::get_actual_count() const { return actual_count; };

int LegendreExceptionTooFewArgs::get_needed_count() const { return needed_count; };


LegendreSolver::LegendreSolver(int max_degree_value) {

    if (max_degree_value < 2) throw LegendreExceptionDegreeProblem(max_degree_value, -1);

    polynom = new double[max_degree_value];
    max_degree = max_degree_value;

    if (polynom == nullptr) throw LegendreExceptionMemoryProblem(max_degree);

};

LegendreSolver::~LegendreSolver() {

    delete[] polynom;

}

double LegendreSolver::legendre(int degree, double x) {

        int n;

        if (degree >= max_degree || degree < 0) throw LegendreExceptionDegreeProblem(max_degree, degree);

        polynom[0] = 1;
        polynom[1] = x;

        for (n=1; n<degree+1; n++) {
            
            if (n+1 == 0) throw LegendreExceptionDivisionByZero(n, polynom[n-1]);
            polynom[n+1] = ((2*n+1)/((double)(n+1)))*x*polynom[n] - (n/((double)(n+1)))*polynom[n-1];
        
        }

        return polynom[degree];

};


