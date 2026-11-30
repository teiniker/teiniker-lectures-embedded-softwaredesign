#include <evaluator_functions.h>

double eval_min(const double* data, size_t size)
{
    double min = data[0];

    for (size_t i = 1; i < size; i++)
    {
        if (data[i] < min)
        {
            min = data[i];
        }
    }

    return min;
}

double eval_max(const double* data, size_t size)
{
    double max = data[0];

    for (size_t i = 1; i < size; i++)
    {
        if (data[i] > max)
        {
            max = data[i];
        }
    }

    return max;
}

double eval_sum(const double* data, size_t size)
{
    double sum = 0.0;

    for (size_t i = 0; i < size; i++)
    {
        sum += data[i];
    }

    return sum;
}

double eval_mean(const double* data, size_t size)
{
    return eval_sum(data, size) / size;
}
