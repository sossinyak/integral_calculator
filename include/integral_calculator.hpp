#pragma once

#include <gsl/gsl_rng.h>

/**
 * Выполняет локальную оценку интеграла x^2 на [0, 1] методом Монте-Карло
 * @param rng Инициализированный генератор GSL
 * @param samples_count Количество случайных точек для обработки
 * @return Сумма значений функции x^2 в сгенерированных точках
 */
double monte_carlo_integral_step(gsl_rng* rng, long long samples_count);

/**
 * Создаёт и настраивает генератор случайных чисел GSL
 * @param seed Уникальное зерно для процесса
 * @return Указатель на инициализированный генератор
 */
gsl_rng* create_rng(unsigned int seed);
