#ifndef _EVALUATOR_FUNCTIONS_H_
#define _EVALUATOR_FUNCTIONS_H_

#include <stddef.h>

/* Use C linkage (no name mangling) when included from C++ code */
#ifdef __cplusplus
extern "C"
{
#endif

double eval_min(const double* data, size_t size);
double eval_max(const double* data, size_t size);
double eval_mean(const double* data, size_t size);
double eval_sum(const double* data, size_t size);

#ifdef __cplusplus
}
#endif

#endif /*_EVALUATOR_FUNCTIONS_H_ */
