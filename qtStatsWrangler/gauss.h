#pragma once

#include <iostream>
#include <vector>

typedef std::vector<std::vector<double>> vMatrix;

void gaussSolve(vMatrix eq, std::vector<double> &roots);