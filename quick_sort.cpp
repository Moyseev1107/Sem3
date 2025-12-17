#include "quick_sort.h"



template int partition<int>(std::vector<int>&, int, int);
template int partition<double>(std::vector<double>&, int, int);

template void quickSort<int>(std::vector<int>&, int, int);
template void quickSort<double>(std::vector<double>&, int, int);

template void quickSort<int>(std::vector<int>&);
template void quickSort<double>(std::vector<double>&);