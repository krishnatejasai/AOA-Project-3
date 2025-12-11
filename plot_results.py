#!/usr/bin/env python3
"""
Script to generate plots for experimental results
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import curve_fit
import sys

def plot_problem1(data_file, output_prefix):
    """Plot results for Problem 1 (Max-Flow)"""
    # Read data
    df = pd.read_csv(data_file)

    fig, axes = plt.subplots(1, 2, figsize=(14, 5))

    # Plot 1: Running time vs number of vertices
    ax1 = axes[0]
    ax1.scatter(df['Vertices'], df['Time_ms'], color='blue', s=50, alpha=0.6, label='Measured')

    # Fit theoretical curve O(V * E^2)
    def theoretical_ve2(v, c):
        # Approximate E ≈ V (for sparse graphs)
        return c * v * (v ** 2)

    try:
        popt, _ = curve_fit(theoretical_ve2, df['Vertices'], df['Time_ms'])
        v_fit = np.linspace(df['Vertices'].min(), df['Vertices'].max(), 100)
        ax1.plot(v_fit, theoretical_ve2(v_fit, *popt), 'r--', label=f'O(V³) fit', linewidth=2)
    except:
        pass

    ax1.set_xlabel('Number of Vertices (V)', fontsize=12)
    ax1.set_ylabel('Time (ms)', fontsize=12)
    ax1.set_title('Problem 1: Max-Flow Running Time', fontsize=14, fontweight='bold')
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # Plot 2: Running time vs number of edges
    ax2 = axes[1]
    ax2.scatter(df['Edges'], df['Time_ms'], color='green', s=50, alpha=0.6, label='Measured')

    # Fit quadratic curve for E^2
    def theoretical_e2(e, c):
        return c * e * e

    try:
        popt, _ = curve_fit(theoretical_e2, df['Edges'], df['Time_ms'])
        e_fit = np.linspace(df['Edges'].min(), df['Edges'].max(), 100)
        ax2.plot(e_fit, theoretical_e2(e_fit, *popt), 'r--', label=f'O(E²) fit', linewidth=2)
    except:
        pass

    ax2.set_xlabel('Number of Edges (E)', fontsize=12)
    ax2.set_ylabel('Time (ms)', fontsize=12)
    ax2.set_title('Problem 1: Max-Flow vs Edge Count', fontsize=14, fontweight='bold')
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig(f'{output_prefix}_problem1.png', dpi=300, bbox_inches='tight')
    print(f"Saved {output_prefix}_problem1.png")

    # Print statistics
    print("\n=== Problem 1 Statistics ===")
    print(f"Vertices range: {df['Vertices'].min()} - {df['Vertices'].max()}")
    print(f"Edges range: {df['Edges'].min()} - {df['Edges'].max()}")
    print(f"Time range: {df['Time_ms'].min():.3f}ms - {df['Time_ms'].max():.3f}ms")
    print(f"Max flow range: {df['MaxFlow'].min()} - {df['MaxFlow'].max()}")

def plot_problem2(data_file, output_prefix):
    """Plot results for Problem 2 (Steiner Tree)"""
    # Read data
    df = pd.read_csv(data_file)
    
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))

    # Plot 1: Running time vs number of vertices
    ax1 = axes[0]
    ax1.scatter(df['Vertices'], df['Time_ms'], color='red', s=50, alpha=0.6, label='Measured')

    # Fit exponential-like curve for greedy algorithm
    def theoretical_greedy(v, c, d):
        return c * v * np.log(v + 1) + d

    try:
        popt, _ = curve_fit(theoretical_greedy, df['Vertices'], df['Time_ms'], maxfev=10000)
        v_fit = np.linspace(df['Vertices'].min(), df['Vertices'].max(), 100)
        ax1.plot(v_fit, theoretical_greedy(v_fit, *popt), 'b--', label='O(k·V log V) fit', linewidth=2)
    except:
        pass

    ax1.set_xlabel('Number of Vertices (V)', fontsize=12)
    ax1.set_ylabel('Time (ms)', fontsize=12)
    ax1.set_title('Problem 2: Greedy Steiner Tree Running Time', fontsize=14, fontweight='bold')
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # Plot 2: Running time vs number of terminals
    ax2 = axes[1]
    ax2.scatter(df['Terminals'], df['Time_ms'], color='purple', s=50, alpha=0.6, label='Measured')

    # Linear fit with terminals
    if len(df['Terminals'].unique()) > 2:
        z = np.polyfit(df['Terminals'], df['Time_ms'], 1)
        p = np.poly1d(z)
        t_fit = np.linspace(df['Terminals'].min(), df['Terminals'].max(), 100)
        ax2.plot(t_fit, p(t_fit), 'r--', label=f'Linear fit', linewidth=2)

    ax2.set_xlabel('Number of Terminals (k)', fontsize=12)
    ax2.set_ylabel('Time (ms)', fontsize=12)
    ax2.set_title('Problem 2: Running Time vs Terminal Count', fontsize=14, fontweight='bold')
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig(f'{output_prefix}_problem2.png', dpi=300, bbox_inches='tight')
    print(f"Saved {output_prefix}_problem2.png")

    # Print statistics
    print("\n=== Problem 2 Statistics ===")
    print(f"Vertices range: {df['Vertices'].min()} - {df['Vertices'].max()}")
    print(f"Edges range: {df['Edges'].min()} - {df['Edges'].max()}")
    print(f"Terminals range: {df['Terminals'].min()} - {df['Terminals'].max()}")
    print(f"Time range: {df['Time_ms'].min():.3f}ms - {df['Time_ms'].max():.3f}ms")
    print(f"Cost range: {df['MinCost'].min()} - {df['MinCost'].max()}")

def main():
    import os

    # Use current directory
    problem1_file = 'problem1_data.csv'
    problem2_file = 'problem2_data.csv'

    if os.path.exists(problem1_file):
        plot_problem1(problem1_file, 'plot')
    else:
        print(f"Warning: {problem1_file} not found")

    if os.path.exists(problem2_file):
        plot_problem2(problem2_file, 'plot')
    else:
        print(f"Warning: {problem2_file} not found")

    print("\nPlotting complete!")

if __name__ == '__main__':
    main()
