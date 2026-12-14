import csv
from pathlib import Path
from collections import defaultdict

import matplotlib.pyplot as plt

# Пути к файлам
PROJECT_DIR = Path(__file__).resolve().parent.parent
CSV_FILE = PROJECT_DIR / "results" / "benchmark_results.csv"
RESULTS_DIR = PROJECT_DIR / "results"

RESULTS_DIR.mkdir(exist_ok=True)

# Читаем результаты benchmark
data = []

with open(CSV_FILE, "r", newline="", encoding="utf-8") as file:
    reader = csv.DictReader(file)

    for row in reader:
        data.append({
            "size": int(row["array_size"]),
            "threads": int(row["threads"]),
            "time": float(row["time_ms"]),
            "speedup": float(row["speedup"]),
            "matches": int(row["matches"])
        })

if not data:
    raise ValueError("CSV file contains no benchmark results")

sizes = sorted(set(row["size"] for row in data))
thread_counts = sorted(set(row["threads"] for row in data))

# Группируем результаты
by_size = defaultdict(list)
by_threads = defaultdict(list)

for row in data:
    by_size[row["size"]].append(row)
    by_threads[row["threads"]].append(row)


# 1. Время поиска в зависимости от количества потоков
plt.figure(figsize=(10, 6))

for size in sizes:
    rows = sorted(by_size[size], key=lambda x: x["threads"])
    plt.plot(
        [r["threads"] for r in rows],
        [r["time"] for r in rows],
        marker="o",
        label=f"{size:,} lines"
    )

plt.xlabel("Number of threads")
plt.ylabel("Execution time (ms)")
plt.title("Execution Time vs Number of Threads")
plt.yscale("log")
plt.xticks(thread_counts)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(RESULTS_DIR / "execution_time.png", dpi=300)
plt.close()


# 2. Ускорение относительно последовательного поиска
plt.figure(figsize=(10, 6))

for size in sizes:
    rows = sorted(by_size[size], key=lambda x: x["threads"])
    plt.plot(
        [r["threads"] for r in rows],
        [r["speedup"] for r in rows],
        marker="o",
        label=f"{size:,} lines"
    )

plt.plot(
    thread_counts,
    thread_counts,
    linestyle="--",
    label="Ideal speedup"
)

plt.xlabel("Number of threads")
plt.ylabel("Speedup")
plt.title("Speedup vs Number of Threads")
plt.xticks(thread_counts)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(RESULTS_DIR / "speedup.png", dpi=300)
plt.close()


# 3. Время поиска в зависимости от размера массива
plt.figure(figsize=(10, 6))

for threads in thread_counts:
    rows = sorted(by_threads[threads], key=lambda x: x["size"])
    plt.plot(
        [r["size"] for r in rows],
        [r["time"] for r in rows],
        marker="o",
        label=f"{threads} threads"
    )

plt.xlabel("Array size (lines)")
plt.ylabel("Execution time (ms)")
plt.title("Execution Time vs Array Size")
plt.xscale("log")
plt.yscale("log")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(RESULTS_DIR / "time_vs_size.png", dpi=300)
plt.close()


# 4. Эффективность использования потоков
plt.figure(figsize=(10, 6))

for size in sizes:
    rows = sorted(by_size[size], key=lambda x: x["threads"])

    plt.plot(
        [r["threads"] for r in rows],
        [r["speedup"] / r["threads"] * 100 for r in rows],
        marker="o",
        label=f"{size:,} lines"
    )

plt.axhline(100, linestyle="--", label="Ideal efficiency")
plt.xlabel("Number of threads")
plt.ylabel("Parallel efficiency (%)")
plt.title("Parallel Efficiency vs Number of Threads")
plt.xticks(thread_counts)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(RESULTS_DIR / "efficiency.png", dpi=300)
plt.close()

print("All charts were successfully saved to results/")
