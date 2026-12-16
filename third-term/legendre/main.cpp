#include <fstream>
#include <iostream>

#include "legendre.hpp"

using namespace std;

int main(int argc, char** argv) {

    int polynom_degree;
    
    double point;

    LegendreSolver solver(42);

    try {

        if (argc < 3) throw LegendreExceptionTooFewArgs(argc);

        ifstream inFile(argv[1]);
        ofstream outFile(argv[2]);

        inFile >> polynom_degree;
        inFile >> point;

        outFile << solver.legendre(polynom_degree, point);

    } catch (const LegendreExceptionTooFewArgs &error) {

        cout << error.what() << " Too few args " << "needed count: " << error.get_needed_count() << " actual count: " << error.get_actual_count() << endl;

    } catch (const LegendreExceptionMemoryProblem &error) {

        cout << error.what() << " Memory problem " << "degree: " << error.get_max_degree()  << endl;

    } catch (const LegendreExceptionDivisionByZero &error) {

        cout << error.what() << " Division by zero " << "current degree: " << error.get_current_degree() << " prev value: " << error.get_previous_value() << endl;

    } catch (const LegendreExceptionDegreeProblem &error) {

        cout << error.what() << " Degree problem " << "current degree: " << error.get_current_degree() << " max degree: " << error.get_max_degree() << endl;

    }

    return 0;
    
};