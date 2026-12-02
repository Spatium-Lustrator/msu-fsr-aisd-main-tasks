#include <fstream>

using namespace std;

class LegendreSolver {

    int max_degree;

public: 

    double legendre(int degree, double x) {

        int n;

        double polynom_degrees_values[max_degree]; 

        polynom_degrees_values[0] = 0;
        polynom_degrees_values[1] = x;

        for (n=1; n<degree+1; n++) polynom_degrees_values[n+1] = ((2*n+1)/(n+1))*x*polynom_degrees_values[n] - (n/(n+1))*polynom_degrees_values[n-1];

        return polynom_degrees_values[degree];

    }

};

class LegendreException {

};

class LegendreExceptionDegreeProblem: LegendreException {

};

class LegendreExceptionDegreeProblemAboveMax: LegendreExceptionDegreeProblem {

};

class LegendreExceptionDegreeProblemBelowOrZero: LegendreExceptionDegreeProblem {

};

class LegendreExceptionDegreeProblemJustOne: LegendreExceptionDegreeProblem {

};



int main(int argc, char** argv) {

    int polynom_degree;
    
    double point;

    ifstream inFile(argv[1]);
    ofstream outFile(argv[2]);

    inFile >> polynom_degree;
    inFile >> point;



    return 0;
}