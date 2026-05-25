#include <cmath>
#include <iostream>
#include <mpi.h>

#include "config.hpp"
#include "integral_calculator.hpp"
#include "mpi_helpers.hpp"

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Распределяем нагрузку
    long long local_samples = distribute_points(
        config::TOTAL_SAMPLES, rank, size
    );

    // Инициализируем ГПСЧ с уникальным seed
    auto rng = create_rng(rank + config::RNG_SEED_OFFSET);

    // Синхронизация перед замером времени
    MPI_Barrier(MPI_COMM_WORLD);
    double t_start = MPI_Wtime();

    // Основной расчёт
    double local_sum = monte_carlo_integral_step(rng, local_samples);

    double t_end = MPI_Wtime();
    double local_elapsed = t_end - t_start;

    // Сбор результатов
    double total_sum = 0.0;
    double max_elapsed = 0.0;

    reduce_result(local_sum, &total_sum, MPI_SUM);
    reduce_result(local_elapsed, &max_elapsed, MPI_MAX);

    // Вывод результата
    if (rank == 0) {
        double integral_est = total_sum / config::TOTAL_SAMPLES;
        double exact_value = 1.0 / 3.0;
        double error = std::fabs(integral_est - exact_value);

        std::cout << "=== Оценка интеграла x^2 на [0, 1] (Monte Carlo) ===\n";
        std::cout << "Процессов MPI:     " << size << "\n";
        std::cout << "Всего точек:       " << config::TOTAL_SAMPLES << "\n";
        std::cout << "Оценка интеграла:  " << integral_est << "\n";
        std::cout << "Точное значение:   " << exact_value << "\n";
        std::cout << "Погрешность:       " << error << "\n";
        std::cout << "Время (с):         " << max_elapsed << "\n";

        if (size > 1) {
            double speedup = (max_elapsed > 0) ?
                (local_elapsed * size) / max_elapsed : 0;
            std::cout << "Ускорение:         ~" << speedup << "x\n";
        }
        std::cout << "======================================================\n";
    }

    // Очистка
    gsl_rng_free(rng);
    MPI_Finalize();
    return 0;
}
