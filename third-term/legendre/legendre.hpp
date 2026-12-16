#include <fstream>

using namespace std;

class LegendreException: std::exception {

protected:

   const char *message;

public:

    LegendreException();

    const char* what() const noexcept override;
    
};

class LegendreExceptionDegreeProblem: public LegendreException {

protected:

    int current_degree;
    int max_degree;

public:

    LegendreExceptionDegreeProblem(int value_max_degree, int value_current_degree);

    const char* what() const noexcept override;

    int get_max_degree() const;

    int get_current_degree() const;

};

class LegendreExceptionMemoryProblem: public LegendreException {

protected:

    int max_degree;

public:

    LegendreExceptionMemoryProblem(int value_max_degree);

    const char* what() const noexcept override;

    int get_max_degree() const;

};

class LegendreExceptionDivisionByZero: public LegendreException {

protected: 

    int current_degree;
    
    double previous_value;

public:

    LegendreExceptionDivisionByZero(int value_current_degree, double value_previous_value);

    const char* what() const noexcept override;

    int get_current_degree() const;

    double get_previous_value() const;


};

class LegendreExceptionTooFewArgs: public LegendreException {

protected:

    int needed_count;
    int actual_count;

public:

    LegendreExceptionTooFewArgs(int value_actual_count);

    const char* what() const noexcept override;

    int get_needed_count() const;
    
    int get_actual_count() const;

};

class LegendreSolver {

    int max_degree;

    double *polynom;

public: 

    LegendreSolver(int max_degree_value);

    ~LegendreSolver();

    double legendre(int degree, double x);

};

