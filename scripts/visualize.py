#!/usr/bin/env python3

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

plt.style.use('seaborn-v0_8-whitegrid')
plt.rcParams['figure.figsize'] = (10, 6)
plt.rcParams['font.size'] = 12

def plot_comparison(data_file='../data/experiment.csv', output='comparison.png'):
    df = pd.read_csv(data_file)
    
    stream_0 = df[df['stream_id'] == 0]
    
    fig, ax = plt.subplots()
    
    ax.plot(stream_0['step'], stream_0['exact'], 
            'o-', label='Точное значение F₀', linewidth=2, markersize=8)
    ax.plot(stream_0['step'], stream_0['hll_estimate'], 
            's--', label='HyperLogLog', linewidth=2, markersize=8)
    ax.plot(stream_0['step'], stream_0['hll_pp_estimate'],
            '^:', label='HyperLogLog++', linewidth=2, markersize=8)
    
    ax.set_xlabel('Шаг (момент времени t)')
    ax.set_ylabel('Количество уникальных элементов')
    ax.set_title('Сравнение оценки HyperLogLog с точным значением')
    ax.legend()
    
    plt.tight_layout()
    plt.savefig(output, dpi=150)
    plt.close()
    print(f'Сохранён {output}')

def plot_statistics(data_file='../data/statistics.csv', output='statistics.png'):
    df = pd.read_csv(data_file)
    
    fig, ax = plt.subplots()
    
    steps = df['step']
    
    ax.plot(steps, df['mean_exact'], 'k-', label='Точное значение', linewidth=2)
    
    mean_hll = df['mean_hll']
    std_hll = df['stddev_hll']
    
    ax.plot(steps, mean_hll, 'b-', label='E[N_t] HyperLogLog', linewidth=2)
    ax.fill_between(steps, mean_hll - std_hll, mean_hll + std_hll,
                    alpha=0.3, color='blue', label='±σ HyperLogLog')
    
    mean_pp = df['mean_hll_pp']
    std_pp = df['stddev_hll_pp']
    
    ax.plot(steps, mean_pp, 'r--', label='E[N_t] HyperLogLog++', linewidth=2)
    ax.fill_between(steps, mean_pp - std_pp, mean_pp + std_pp,
                    alpha=0.2, color='red', label='±σ HyperLogLog++')
    
    ax.set_xlabel('Шаг (момент времени t)')
    ax.set_ylabel('Количество уникальных элементов')
    ax.set_title('Статистика оценки: среднее и стандартное отклонение')
    ax.legend(loc='upper left')
    
    plt.tight_layout()
    plt.savefig(output, dpi=150)
    plt.close()
    print(f'Сохранён {output}')

def plot_error_analysis(data_file='../data/experiment.csv', output='error.png'):
    df = pd.read_csv(data_file)
    
    df['error_hll'] = abs(df['hll_estimate'] - df['exact']) / df['exact'] * 100
    df['error_pp'] = abs(df['hll_pp_estimate'] - df['exact']) / df['exact'] * 100
    
    grouped = df.groupby('step').agg({
        'error_hll': ['mean', 'std'],
        'error_pp': ['mean', 'std']
    }).reset_index()
    
    grouped.columns = ['step', 'error_hll_mean', 'error_hll_std', 
                       'error_pp_mean', 'error_pp_std']
    
    fig, ax = plt.subplots()
    
    theoretical_104 = 1.04 / np.sqrt(1024) * 100
    theoretical_130 = 1.30 / np.sqrt(1024) * 100
    
    ax.axhline(y=theoretical_104, color='green', linestyle='--', 
               label=f'Теор. 1.04/√m = {theoretical_104:.2f}%')
    ax.axhline(y=theoretical_130, color='orange', linestyle='--',
               label=f'Теор. 1.30/√m = {theoretical_130:.2f}%')
    
    ax.errorbar(grouped['step'], grouped['error_hll_mean'], 
                yerr=grouped['error_hll_std'], fmt='o-', 
                label='HyperLogLog', capsize=5)
    ax.errorbar(grouped['step'], grouped['error_pp_mean'],
                yerr=grouped['error_pp_std'], fmt='s-',
                label='HyperLogLog++', capsize=5)
    
    ax.set_xlabel('Шаг')
    ax.set_ylabel('Относительная ошибка (%)')
    ax.set_title('Анализ ошибки оценки')
    ax.legend()
    
    plt.tight_layout()
    plt.savefig(output, dpi=150)
    plt.close()
    print(f'Сохранён {output}')

def main():
    print('Генерация графиков...')
    
    try:
        plot_comparison()
        plot_statistics()
        plot_error_analysis()
        print('Готово!')
    except FileNotFoundError as e:
        print(f'Ошибка: {e}')
        print('Сначала запустите hll_analysis для генерации данных')

if __name__ == '__main__':
    main()
